#include "SelectorK2NodeHelpers.h"

#include "EdGraphSchema_K2.h"
#include "K2Node_VariableGet.h"
#include "Kismet2/BlueprintEditorUtils.h"
#include "PropertyBagDetails.h"

#include "Selector.h"
#include "SelectorDataAsset.h"
#include "SelectorReturnType.h"

namespace UE::SelectorUncookedOnly
{
	UEdGraphPin* FindPinIn(const TArray<UEdGraphPin*>& Pins, const FName Name)
	{
		for (UEdGraphPin* Pin : Pins)
		{
			if (Pin && Pin->PinName == Name)
			{
				return Pin;
			}
		}
		return nullptr;
	}

	USelectorDataAsset* GetSelectorAsset(const UEdGraphPin* SelectorPin)
	{
		const UEdGraphPin* LinkedPin = SelectorPin && SelectorPin->LinkedTo.Num() > 0 ? SelectorPin->LinkedTo[0] : nullptr;
		const UK2Node_VariableGet* GetNode = LinkedPin ? Cast<UK2Node_VariableGet>(LinkedPin->GetOwningNode()) : nullptr;
		const FStructProperty* VariableProperty = GetNode ? CastField<FStructProperty>(GetNode->GetPropertyForVariable()) : nullptr;
		if (!VariableProperty || VariableProperty->Struct != FSelector::StaticStruct())
		{
			return nullptr;
		}

		// The value is set in class defaults. For a variable on self, read the most derived class, since a
		// Blueprint can set a default for a variable declared by a parent (e.g. a C++ base class).
		UClass* DefaultsClass = VariableProperty->GetOwnerClass();
		if (GetNode->VariableReference.IsSelfContext())
		{
			if (const UBlueprint* Blueprint = FBlueprintEditorUtils::FindBlueprintForNode(GetNode))
			{
				DefaultsClass = Blueprint->GeneratedClass ? Blueprint->GeneratedClass.Get() : DefaultsClass;
			}
		}
		else if (const UBlueprint* OwnerBlueprint = DefaultsClass ? Cast<UBlueprint>(DefaultsClass->ClassGeneratedBy) : nullptr)
		{
			// The property may come from the skeleton class, whose defaults aren't kept up to date.
			DefaultsClass = OwnerBlueprint->GeneratedClass ? OwnerBlueprint->GeneratedClass.Get() : DefaultsClass;
		}

		// Look the property up again: VariableProperty may belong to a skeleton class with another layout.
		const FStructProperty* DefaultsProperty = DefaultsClass ? FindFProperty<FStructProperty>(DefaultsClass, VariableProperty->GetFName()) : nullptr;
		const UObject* DefaultsObject = DefaultsClass ? DefaultsClass->GetDefaultObject(/*bCreateIfNeeded*/ false) : nullptr;
		if (!DefaultsProperty || DefaultsProperty->Struct != FSelector::StaticStruct() || !DefaultsObject)
		{
			return nullptr;
		}

		return DefaultsProperty->ContainerPtrToValuePtr<FSelector>(DefaultsObject)->Asset;
	}

	FName GetSelectorVariableName(const UEdGraphPin* SelectorPin)
	{
		const UEdGraphPin* LinkedPin = SelectorPin && SelectorPin->LinkedTo.Num() > 0 ? SelectorPin->LinkedTo[0] : nullptr;
		const UK2Node_VariableGet* GetNode = LinkedPin ? Cast<UK2Node_VariableGet>(LinkedPin->GetOwningNode()) : nullptr;
		return GetNode ? GetNode->GetVarName() : NAME_None;
	}

	FEdGraphPinType GetResultPinType(const USelectorDataAsset* Selector)
	{
		FEdGraphPinType WildcardType;
		WildcardType.PinCategory = UEdGraphSchema_K2::PC_Wildcard;

		if (!Selector)
		{
			return WildcardType;
		}

		const FSelectorReturnType& ReturnType = Selector->GetReturnType();
		if (ReturnType.ValueType.PropertyType == EPropertyBagPropertyType::None)
		{
			return WildcardType;
		}

		// Mirrors USelectorEntry::Initialize, which creates the bag property the same way.
		const FName Name = UE::Selector::ResultValuePropertyName;
		FPropertyBagPropertyDesc Desc;
		switch (ReturnType.ContainerType)
		{
		case EPropertyBagContainerType::Array:
		case EPropertyBagContainerType::Set:
			Desc = FPropertyBagPropertyDesc(Name, ReturnType.ContainerType, ReturnType.ValueType.PropertyType, ReturnType.ValueType.PropertyTypeObject);
			break;

		case EPropertyBagContainerType::Map:
			// For maps, ValueType holds the key and MapValueType holds the value.
			Desc = FPropertyBagPropertyDesc(Name, EPropertyBagContainerType::Map,
				ReturnType.MapValueType.PropertyType, ReturnType.MapValueType.PropertyTypeObject, CPF_Edit,
				ReturnType.ValueType.PropertyType, ReturnType.ValueType.PropertyTypeObject);
			break;

		default:
			Desc = FPropertyBagPropertyDesc(Name, ReturnType.ValueType.PropertyType, ReturnType.ValueType.PropertyTypeObject);
			break;
		}

		if (!UE::StructUtils::CanCreateValidGraphPinTypeForPropertyDesc(Desc))
		{
			return WildcardType;
		}

		return UE::StructUtils::GetPropertyDescAsPin(Desc);
	}

	FEdGraphPinType ComputeResultPinType(const UEdGraphPin* SelectorPin, const UEdGraphPin& ResultPin)
	{
		const FEdGraphPinType AssetType = GetResultPinType(GetSelectorAsset(SelectorPin));
		if (AssetType.PinCategory != UEdGraphSchema_K2::PC_Wildcard)
		{
			return AssetType;
		}

		// The asset is only known at runtime, so adopt the type of the connected pin.
		FEdGraphPinType InferredType;
		InferredType.PinCategory = UEdGraphSchema_K2::PC_Wildcard;

		if (ResultPin.LinkedTo.Num() > 0 && ResultPin.LinkedTo[0]->PinType.PinCategory != UEdGraphSchema_K2::PC_Wildcard)
		{
			InferredType = ResultPin.LinkedTo[0]->PinType;
			InferredType.bIsReference = false;
			InferredType.bIsConst = false;
		}
		return InferredType;
	}

	bool SetResultPinType(UEdGraphPin& ResultPin, const FEdGraphPinType& NewType, bool bBreakIncompatibleLinks)
	{
		if (ResultPin.PinType == NewType)
		{
			return false;
		}

		const UEdGraphSchema_K2* K2Schema = GetDefault<UEdGraphSchema_K2>();
		if (ResultPin.SubPins.Num() > 0)
		{
			K2Schema->RecombinePin(&ResultPin);
		}

		ResultPin.PinType = NewType;

		if (bBreakIncompatibleLinks)
		{
			for (UEdGraphPin* LinkedPin : TArray<UEdGraphPin*>(ResultPin.LinkedTo))
			{
				if (!K2Schema->ArePinsCompatible(&ResultPin, LinkedPin))
				{
					ResultPin.BreakLinkTo(LinkedPin);
				}
			}
		}
		return true;
	}
}
