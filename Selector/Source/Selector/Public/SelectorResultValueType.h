#pragma once

#include "CoreMinimal.h"
#include "Templates/SubclassOf.h"
#include "UObject/EnumProperty.h"
#include "UObject/SoftObjectPtr.h"
#include "UObject/UnrealType.h"

/**
 * Maps a C++ type to the FProperty a Selector Result bag uses for it, so a Result value can be read as T
 * (see FSelector::ForEachResult<T>).
 *
 *   Matches(Property)        true when the value stored for Property can be read as T.
 *   Read(Property, ValuePtr) the value at ValuePtr as T: a reference to the stored value, or a copy for raw object pointers.
 *
 * Supported: bool, (u)int8/16/32/64, float, double, FName, FString, FText, UENUM enum classes, TEnumAsByte,
 * USTRUCTs and core structs (FVector, ...), TObjectPtr<U>, U*, TSubclassOf<U>, TSoftObjectPtr<U>,
 * TSoftClassPtr<U>, and TArray / TSet / TMap of those (object elements as TObjectPtr<U>, not U*).
 * Objects and classes match when the stored type is U or a subclass; structs when it is T or a child struct.
 */
namespace UE::Selector
{
	template<typename T>
	struct TResultValueType
	{
		// The bag stores T itself, so Read returns a reference and T can be a container element.
		static constexpr bool bReadByReference = true;

		static bool Matches(const FProperty& Property)
		{
			if constexpr (std::is_same_v<T, bool>)
			{
				// Bag bools are native (whole byte), so they can be read as bool.
				const FBoolProperty* BoolProperty = CastField<FBoolProperty>(&Property);
				return BoolProperty && BoolProperty->IsNativeBool();
			}
			else if constexpr (std::is_same_v<T, int8>)    { return Property.IsA<FInt8Property>(); }
			else if constexpr (std::is_same_v<T, uint8>)   { return Property.IsA<FByteProperty>(); }
			else if constexpr (std::is_same_v<T, int16>)   { return Property.IsA<FInt16Property>(); }
			else if constexpr (std::is_same_v<T, uint16>)  { return Property.IsA<FUInt16Property>(); }
			else if constexpr (std::is_same_v<T, int32>)   { return Property.IsA<FIntProperty>(); }
			else if constexpr (std::is_same_v<T, uint32>)  { return Property.IsA<FUInt32Property>(); }
			else if constexpr (std::is_same_v<T, int64>)   { return Property.IsA<FInt64Property>(); }
			else if constexpr (std::is_same_v<T, uint64>)  { return Property.IsA<FUInt64Property>(); }
			else if constexpr (std::is_same_v<T, float>)   { return Property.IsA<FFloatProperty>(); }
			else if constexpr (std::is_same_v<T, double>)  { return Property.IsA<FDoubleProperty>(); }
			else if constexpr (std::is_same_v<T, FName>)   { return Property.IsA<FNameProperty>(); }
			else if constexpr (std::is_same_v<T, FString>) { return Property.IsA<FStrProperty>(); }
			else if constexpr (std::is_same_v<T, FText>)   { return Property.IsA<FTextProperty>(); }
			else if constexpr (std::is_enum_v<T>)
			{
				// UENUM enum class. Old-style (namespace) enums are stored as bytes: use TEnumAsByte.
				const FEnumProperty* EnumProperty = CastField<FEnumProperty>(&Property);
				return EnumProperty && EnumProperty->GetEnum() == StaticEnum<T>()
					&& EnumProperty->GetUnderlyingProperty()->GetElementSize() == sizeof(T);
			}
			else if constexpr (std::is_class_v<T>)
			{
				// USTRUCT or core struct (FVector, FTransform, ...). Fails to compile for other classes.
				const FStructProperty* StructProperty = CastField<FStructProperty>(&Property);
				return StructProperty && StructProperty->Struct && StructProperty->Struct->IsChildOf(TBaseStructure<T>::Get());
			}
			else
			{
				static_assert(sizeof(T) == 0, "Type can't be stored in a Selector Result.");
				return false;
			}
		}

		static const T& Read(const FProperty& Property, const void* ValuePtr)
		{
			return *static_cast<const T*>(ValuePtr);
		}
	};

	template<typename E>
	struct TResultValueType<TEnumAsByte<E>>
	{
		static constexpr bool bReadByReference = true;

		static bool Matches(const FProperty& Property)
		{
			const FByteProperty* ByteProperty = CastField<FByteProperty>(&Property);
			return ByteProperty && ByteProperty->Enum == StaticEnum<typename TEnumAsByte<E>::EnumType>();
		}

		static const TEnumAsByte<E>& Read(const FProperty& Property, const void* ValuePtr)
		{
			return *static_cast<const TEnumAsByte<E>*>(ValuePtr);
		}
	};

	template<typename U>
	struct TResultValueType<TObjectPtr<U>>
	{
		static constexpr bool bReadByReference = true;

		static bool Matches(const FProperty& Property)
		{
			// FObjectProperty, or FClassProperty (a UClass reference) when U is UClass or UObject.
			const FObjectProperty* ObjectProperty = CastField<FObjectProperty>(&Property);
			return ObjectProperty && ObjectProperty->PropertyClass && ObjectProperty->PropertyClass->IsChildOf(U::StaticClass());
		}

		static const TObjectPtr<U>& Read(const FProperty& Property, const void* ValuePtr)
		{
			return *static_cast<const TObjectPtr<U>*>(ValuePtr);
		}
	};

	/** Raw object pointer: read through the property (the bag stores a TObjectPtr), so returned by value. */
	template<typename U>
	struct TResultValueType<U*>
	{
		static_assert(TIsDerivedFrom<std::remove_cv_t<U>, UObject>::Value, "Only UObject pointers can be stored in a Selector Result.");

		static constexpr bool bReadByReference = false;

		static bool Matches(const FProperty& Property)
		{
			return TResultValueType<TObjectPtr<std::remove_cv_t<U>>>::Matches(Property);
		}

		static U* Read(const FProperty& Property, const void* ValuePtr)
		{
			return static_cast<U*>(CastFieldChecked<FObjectProperty>(&Property)->GetObjectPropertyValue(ValuePtr));
		}
	};

	template<typename U>
	struct TResultValueType<TSubclassOf<U>>
	{
		static constexpr bool bReadByReference = true;

		static bool Matches(const FProperty& Property)
		{
			const FClassProperty* ClassProperty = CastField<FClassProperty>(&Property);
			return ClassProperty && ClassProperty->MetaClass && ClassProperty->MetaClass->IsChildOf(U::StaticClass());
		}

		static const TSubclassOf<U>& Read(const FProperty& Property, const void* ValuePtr)
		{
			// TSubclassOf only holds a TObjectPtr<UClass>, the layout FClassProperty stores.
			return *static_cast<const TSubclassOf<U>*>(ValuePtr);
		}
	};

	template<typename U>
	struct TResultValueType<TSoftObjectPtr<U>>
	{
		static constexpr bool bReadByReference = true;

		static bool Matches(const FProperty& Property)
		{
			const FSoftObjectProperty* SoftProperty = CastField<FSoftObjectProperty>(&Property);
			return SoftProperty && !Property.IsA<FSoftClassProperty>()
				&& SoftProperty->PropertyClass && SoftProperty->PropertyClass->IsChildOf(U::StaticClass());
		}

		static const TSoftObjectPtr<U>& Read(const FProperty& Property, const void* ValuePtr)
		{
			// TSoftObjectPtr only holds an FSoftObjectPtr, the layout FSoftObjectProperty stores.
			return *static_cast<const TSoftObjectPtr<U>*>(ValuePtr);
		}
	};

	template<typename U>
	struct TResultValueType<TSoftClassPtr<U>>
	{
		static constexpr bool bReadByReference = true;

		static bool Matches(const FProperty& Property)
		{
			const FSoftClassProperty* SoftClassProperty = CastField<FSoftClassProperty>(&Property);
			return SoftClassProperty && SoftClassProperty->MetaClass && SoftClassProperty->MetaClass->IsChildOf(U::StaticClass());
		}

		static const TSoftClassPtr<U>& Read(const FProperty& Property, const void* ValuePtr)
		{
			return *static_cast<const TSoftClassPtr<U>*>(ValuePtr);
		}
	};

	template<typename E>
	struct TResultValueType<TArray<E>>
	{
		static_assert(TResultValueType<E>::bReadByReference, "Container elements must match the stored type exactly: use TObjectPtr<U> instead of U*.");

		static constexpr bool bReadByReference = true;

		static bool Matches(const FProperty& Property)
		{
			const FArrayProperty* ArrayProperty = CastField<FArrayProperty>(&Property);
			return ArrayProperty && TResultValueType<E>::Matches(*ArrayProperty->Inner);
		}

		static const TArray<E>& Read(const FProperty& Property, const void* ValuePtr)
		{
			return *static_cast<const TArray<E>*>(ValuePtr);
		}
	};

	template<typename E>
	struct TResultValueType<TSet<E>>
	{
		static_assert(TResultValueType<E>::bReadByReference, "Container elements must match the stored type exactly: use TObjectPtr<U> instead of U*.");

		static constexpr bool bReadByReference = true;

		static bool Matches(const FProperty& Property)
		{
			const FSetProperty* SetProperty = CastField<FSetProperty>(&Property);
			return SetProperty && TResultValueType<E>::Matches(*SetProperty->ElementProp);
		}

		static const TSet<E>& Read(const FProperty& Property, const void* ValuePtr)
		{
			return *static_cast<const TSet<E>*>(ValuePtr);
		}
	};

	template<typename K, typename V>
	struct TResultValueType<TMap<K, V>>
	{
		static_assert(TResultValueType<K>::bReadByReference && TResultValueType<V>::bReadByReference,
			"Container elements must match the stored type exactly: use TObjectPtr<U> instead of U*.");

		static constexpr bool bReadByReference = true;

		static bool Matches(const FProperty& Property)
		{
			const FMapProperty* MapProperty = CastField<FMapProperty>(&Property);
			return MapProperty && TResultValueType<K>::Matches(*MapProperty->KeyProp) && TResultValueType<V>::Matches(*MapProperty->ValueProp);
		}

		static const TMap<K, V>& Read(const FProperty& Property, const void* ValuePtr)
		{
			return *static_cast<const TMap<K, V>*>(ValuePtr);
		}
	};
}
