// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "SelectorReturnType.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
static_assert(!UE_WITH_CONSTINIT_UOBJECT, "This generated code can only be compiled with !UE_WITH_CONSTINIT_UOBJECT");
void EmptyLinkFunctionForGeneratedCodeSelectorReturnType() {}

// ********** Begin Cross Module References ********************************************************
COREUOBJECT_API UEnum* Z_Construct_UEnum_CoreUObject_EPropertyBagContainerType(ETypeConstructPhase);
COREUOBJECT_API UEnum* Z_Construct_UEnum_CoreUObject_EPropertyBagPropertyType(ETypeConstructPhase);
COREUOBJECT_API UClass* Z_Construct_UClass_UObject(ETypeConstructPhase);
// ********** End Cross Module References **********************************************************

// ********** Begin Same Module References *********************************************************
UPackage* Z_Construct_UPackage__Script_Selector(ETypeConstructPhase);
SELECTOR_API UScriptStruct* Z_Construct_UScriptStruct_FSelectorPropertyType(ETypeConstructPhase);
SELECTOR_API UScriptStruct* Z_Construct_UScriptStruct_FSelectorReturnType(ETypeConstructPhase);
// ********** End Same Module References ***********************************************************
#define UHT_STRUCT_BASE(INIT) UE::CodeGen::ConstInit::TCompiledInObjectPtr<const FStructBaseChain>(UE::Private::AsStructBaseChain(INIT))

// ********** Begin ScriptStruct FSelectorPropertyType *********************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UScriptStruct_FSelectorPropertyType_Statics
struct UHT_STATICS
{
	static inline consteval int32 GetStructSize() { return DataSizeOf<FSelectorPropertyType>(); }
	static inline consteval int16 GetStructAlignment() { return alignof(FSelectorPropertyType); }
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "ModuleRelativePath", "Public/SelectorReturnType.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_PropertyType_MetaData[] = {
		{ "Category", "Type" },
		{ "ModuleRelativePath", "Public/SelectorReturnType.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_PropertyTypeObject_MetaData[] = {
		{ "Category", "Type" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// UClass, UScriptStruct, UEnum, etc.\n" },
#endif
		{ "ModuleRelativePath", "Public/SelectorReturnType.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "UClass, UScriptStruct, UEnum, etc." },
#endif
	};
#endif // WITH_METADATA

// ********** Begin ScriptStruct FSelectorPropertyType constinit property declarations *************
	static const UECodeGen_Private::FBytePropertyParams NewProp_PropertyType_Underlying;
	static const UECodeGen_Private::FEnumPropertyParams NewProp_PropertyType;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_PropertyTypeObject;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End ScriptStruct FSelectorPropertyType constinit property declarations ***************
	static void* NewStructOps()
	{
		return (UScriptStruct::ICppStructOps*)new UScriptStruct::TCppStructOps<FSelectorPropertyType>();
	}
	static const UECodeGen_Private::FStructParams StructParams;
}; // struct UHT_STATICS

// ********** Begin ScriptStruct FSelectorPropertyType Property Definitions ************************
const UECodeGen_Private::FBytePropertyParams UHT_STATICS::NewProp_PropertyType_Underlying = { "UnderlyingType", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Byte, nullptr, nullptr, 1, 0, nullptr, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FEnumPropertyParams UHT_STATICS::NewProp_PropertyType = { "PropertyType", nullptr, (EPropertyFlags)0x0010000000000001, UECodeGen_Private::EPropertyGenFlags::Enum, nullptr, nullptr, 1, STRUCT_OFFSET(FSelectorPropertyType, PropertyType), Z_Construct_UEnum_CoreUObject_EPropertyBagPropertyType, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_PropertyType_MetaData), NewProp_PropertyType_MetaData) }; // 16f18966b5a4ae91a721dd13855d7773add50a93
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_PropertyTypeObject = { "PropertyTypeObject", nullptr, (EPropertyFlags)0x0114000000000001, UECodeGen_Private::EPropertyGenFlags::Object | UECodeGen_Private::EPropertyGenFlags::ObjectPtr, nullptr, nullptr, 1, STRUCT_OFFSET(FSelectorPropertyType, PropertyTypeObject), Z_Construct_UClass_UObject, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_PropertyTypeObject_MetaData), NewProp_PropertyTypeObject_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_PropertyType_Underlying,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_PropertyType,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_PropertyTypeObject,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End ScriptStruct FSelectorPropertyType Property Definitions **************************
const UECodeGen_Private::FStructParams UHT_STATICS::StructParams = {
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_Selector,
	nullptr,
	&NewStructOps,
	"SelectorPropertyType",
	UHT_STATICS::PropPointers,
	UE_ARRAY_COUNT(UHT_STATICS::PropPointers),
	DataSizeOf<FSelectorPropertyType>(),
	alignof(FSelectorPropertyType),
	RF_Public|RF_Transient|RF_MarkAsNative,
	EStructFlags(0x00000001),
	METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)
};
static FStructRegistrationInfo Z_Registration_Info_UScriptStruct_FSelectorPropertyType;
UScriptStruct* Z_Construct_UScriptStruct_FSelectorPropertyType(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Outer)
	{
		if (!Z_Registration_Info_UScriptStruct_FSelectorPropertyType.OuterSingleton)
		{
			Z_Registration_Info_UScriptStruct_FSelectorPropertyType.OuterSingleton = GetStaticStruct(Z_Construct_UScriptStruct_FSelectorPropertyType, (UObject*)Z_Construct_UPackage__Script_Selector(ETypeConstructPhase::Outer), TEXT("SelectorPropertyType"));
		}
		return Z_Registration_Info_UScriptStruct_FSelectorPropertyType.OuterSingleton;
	}
	if (!Z_Registration_Info_UScriptStruct_FSelectorPropertyType.InnerSingleton)
	{
		UECodeGen_Private::ConstructUScriptStruct(Z_Registration_Info_UScriptStruct_FSelectorPropertyType.InnerSingleton, UHT_STATICS::StructParams);
	}
	return CastChecked<UScriptStruct>(Z_Registration_Info_UScriptStruct_FSelectorPropertyType.InnerSingleton);
}
#undef UHT_STATICS
// ********** End ScriptStruct FSelectorPropertyType ***********************************************

// ********** Begin ScriptStruct FSelectorReturnType ***********************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UScriptStruct_FSelectorReturnType_Statics
struct UHT_STATICS
{
	static inline consteval int32 GetStructSize() { return DataSizeOf<FSelectorReturnType>(); }
	static inline consteval int16 GetStructAlignment() { return alignof(FSelectorReturnType); }
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "ModuleRelativePath", "Public/SelectorReturnType.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_ContainerType_MetaData[] = {
		{ "Category", "Return Type" },
		{ "ModuleRelativePath", "Public/SelectorReturnType.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_ValueType_MetaData[] = {
		{ "Category", "Return Type" },
		{ "ModuleRelativePath", "Public/SelectorReturnType.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_MapValueType_MetaData[] = {
		{ "Category", "Return Type" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Used only when ContainerType == Map. ValueType will store the key type of the map\n" },
#endif
		{ "EditCondition", "ContainerType == EPropertyBagContainerType::Map" },
		{ "EditConditionHides", "" },
		{ "ModuleRelativePath", "Public/SelectorReturnType.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Used only when ContainerType == Map. ValueType will store the key type of the map" },
#endif
	};
#endif // WITH_METADATA

// ********** Begin ScriptStruct FSelectorReturnType constinit property declarations ***************
	static const UECodeGen_Private::FBytePropertyParams NewProp_ContainerType_Underlying;
	static const UECodeGen_Private::FEnumPropertyParams NewProp_ContainerType;
	static const UECodeGen_Private::FStructPropertyParams NewProp_ValueType;
	static const UECodeGen_Private::FStructPropertyParams NewProp_MapValueType;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End ScriptStruct FSelectorReturnType constinit property declarations *****************
	static void* NewStructOps()
	{
		return (UScriptStruct::ICppStructOps*)new UScriptStruct::TCppStructOps<FSelectorReturnType>();
	}
	static const UECodeGen_Private::FStructParams StructParams;
}; // struct UHT_STATICS

// ********** Begin ScriptStruct FSelectorReturnType Property Definitions **************************
const UECodeGen_Private::FBytePropertyParams UHT_STATICS::NewProp_ContainerType_Underlying = { "UnderlyingType", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Byte, nullptr, nullptr, 1, 0, nullptr, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FEnumPropertyParams UHT_STATICS::NewProp_ContainerType = { "ContainerType", nullptr, (EPropertyFlags)0x0010000000000001, UECodeGen_Private::EPropertyGenFlags::Enum, nullptr, nullptr, 1, STRUCT_OFFSET(FSelectorReturnType, ContainerType), Z_Construct_UEnum_CoreUObject_EPropertyBagContainerType, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_ContainerType_MetaData), NewProp_ContainerType_MetaData) }; // 54e418a4a09b469460491c93aa09b37ca2338283
const UECodeGen_Private::FStructPropertyParams UHT_STATICS::NewProp_ValueType = { "ValueType", nullptr, (EPropertyFlags)0x0010000000000001, UECodeGen_Private::EPropertyGenFlags::Struct, nullptr, nullptr, 1, STRUCT_OFFSET(FSelectorReturnType, ValueType), Z_Construct_UScriptStruct_FSelectorPropertyType, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_ValueType_MetaData), NewProp_ValueType_MetaData) }; // 102dc7bd1bc8d84d9fac892dfa2ae1b39e6b237f
const UECodeGen_Private::FStructPropertyParams UHT_STATICS::NewProp_MapValueType = { "MapValueType", nullptr, (EPropertyFlags)0x0010000000000001, UECodeGen_Private::EPropertyGenFlags::Struct, nullptr, nullptr, 1, STRUCT_OFFSET(FSelectorReturnType, MapValueType), Z_Construct_UScriptStruct_FSelectorPropertyType, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_MapValueType_MetaData), NewProp_MapValueType_MetaData) }; // 102dc7bd1bc8d84d9fac892dfa2ae1b39e6b237f
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_ContainerType_Underlying,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_ContainerType,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_ValueType,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_MapValueType,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End ScriptStruct FSelectorReturnType Property Definitions ****************************
const UECodeGen_Private::FStructParams UHT_STATICS::StructParams = {
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_Selector,
	nullptr,
	&NewStructOps,
	"SelectorReturnType",
	UHT_STATICS::PropPointers,
	UE_ARRAY_COUNT(UHT_STATICS::PropPointers),
	DataSizeOf<FSelectorReturnType>(),
	alignof(FSelectorReturnType),
	RF_Public|RF_Transient|RF_MarkAsNative,
	EStructFlags(0x00000001),
	METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)
};
static FStructRegistrationInfo Z_Registration_Info_UScriptStruct_FSelectorReturnType;
UScriptStruct* Z_Construct_UScriptStruct_FSelectorReturnType(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Outer)
	{
		if (!Z_Registration_Info_UScriptStruct_FSelectorReturnType.OuterSingleton)
		{
			Z_Registration_Info_UScriptStruct_FSelectorReturnType.OuterSingleton = GetStaticStruct(Z_Construct_UScriptStruct_FSelectorReturnType, (UObject*)Z_Construct_UPackage__Script_Selector(ETypeConstructPhase::Outer), TEXT("SelectorReturnType"));
		}
		return Z_Registration_Info_UScriptStruct_FSelectorReturnType.OuterSingleton;
	}
	if (!Z_Registration_Info_UScriptStruct_FSelectorReturnType.InnerSingleton)
	{
		UECodeGen_Private::ConstructUScriptStruct(Z_Registration_Info_UScriptStruct_FSelectorReturnType.InnerSingleton, UHT_STATICS::StructParams);
	}
	return CastChecked<UScriptStruct>(Z_Registration_Info_UScriptStruct_FSelectorReturnType.InnerSingleton);
}
#undef UHT_STATICS
// ********** End ScriptStruct FSelectorReturnType *************************************************

// ********** Begin Registration *******************************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_CompiledInDeferFile_FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_Selector_Public_SelectorReturnType_h__Script_Selector_Statics
struct UHT_STATICS
{
	static constexpr FStructRegisterCompiledInInfo ScriptStructInfo[] = {
		{ Z_Construct_UScriptStruct_FSelectorPropertyType, Z_Construct_UScriptStruct_FSelectorPropertyType_Statics::NewStructOps, TEXT("SelectorPropertyType"),&Z_Registration_Info_UScriptStruct_FSelectorPropertyType, CONSTRUCT_RELOAD_VERSION_INFO(FStructReloadVersionInfo, sizeof(FSelectorPropertyType), 271435709U) },
		{ Z_Construct_UScriptStruct_FSelectorReturnType, Z_Construct_UScriptStruct_FSelectorReturnType_Statics::NewStructOps, TEXT("SelectorReturnType"),&Z_Registration_Info_UScriptStruct_FSelectorReturnType, CONSTRUCT_RELOAD_VERSION_INFO(FStructReloadVersionInfo, sizeof(FSelectorReturnType), 3113222099U) },
	};
}; // UHT_STATICS 
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_Selector_Public_SelectorReturnType_h__Script_Selector_299d8aca96d38b12de37da0d375f023903317be4{
	TEXT("/Script/Selector"),
	nullptr, 0,
	UHT_STATICS::ScriptStructInfo, UE_ARRAY_COUNT(UHT_STATICS::ScriptStructInfo),
	nullptr, 0,
	nullptr, 0,
};
#undef UHT_STATICS
// ********** End Registration *********************************************************************
#undef UHT_STRUCT_BASE

PRAGMA_ENABLE_DEPRECATION_WARNINGS
