// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "Selector.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
static_assert(!UE_WITH_CONSTINIT_UOBJECT, "This generated code can only be compiled with !UE_WITH_CONSTINIT_UOBJECT");
void EmptyLinkFunctionForGeneratedCodeSelector() {}

// ********** Begin Cross Module References ********************************************************
// ********** End Cross Module References **********************************************************

// ********** Begin Same Module References *********************************************************
UPackage* Z_Construct_UPackage__Script_Selector(ETypeConstructPhase);
SELECTOR_API UScriptStruct* Z_Construct_UScriptStruct_FSelector(ETypeConstructPhase);
SELECTOR_API UClass* Z_Construct_UClass_USelectorDataAsset(ETypeConstructPhase);
SELECTOR_API UClass* Z_Construct_UClass_USelectorRuntimeInstance(ETypeConstructPhase);
// ********** End Same Module References ***********************************************************
#define UHT_STRUCT_BASE(INIT) UE::CodeGen::ConstInit::TCompiledInObjectPtr<const FStructBaseChain>(UE::Private::AsStructBaseChain(INIT))

// ********** Begin ScriptStruct FSelector *********************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UScriptStruct_FSelector_Statics
struct UHT_STATICS
{
	static inline consteval int32 GetStructSize() { return DataSizeOf<FSelector>(); }
	static inline consteval int16 GetStructAlignment() { return alignof(FSelector); }
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "BlueprintType", "true" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * One user of a Selector asset. Each variable of this type has its own selection state and its own\n * copy of the asset's context, so two variables (or two actors) using the same asset don't interfere.\n *\n * The runtime state is created on first use, outered to the object passed as Owner. The selector\n * editor's debugger lists these variables during play, before and after their first Select.\n */" },
#endif
		{ "ModuleRelativePath", "Public/Selector.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "One user of a Selector asset. Each variable of this type has its own selection state and its own\ncopy of the asset's context, so two variables (or two actors) using the same asset don't interfere.\n\nThe runtime state is created on first use, outered to the object passed as Owner. The selector\neditor's debugger lists these variables during play, before and after their first Select." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Asset_MetaData[] = {
		{ "Category", "Selector" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Selector data asset this selector runs. */" },
#endif
		{ "ModuleRelativePath", "Public/Selector.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Selector data asset this selector runs." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Runtime_MetaData[] = {
		{ "ModuleRelativePath", "Public/Selector.h" },
	};
#endif // WITH_METADATA

// ********** Begin ScriptStruct FSelector constinit property declarations *************************
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Asset;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Runtime;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End ScriptStruct FSelector constinit property declarations ***************************
	static void* NewStructOps()
	{
		return (UScriptStruct::ICppStructOps*)new UScriptStruct::TCppStructOps<FSelector>();
	}
	static const UECodeGen_Private::FStructParams StructParams;
}; // struct UHT_STATICS

// ********** Begin ScriptStruct FSelector Property Definitions ************************************
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_Asset = { "Asset", nullptr, (EPropertyFlags)0x0114000000000005, UECodeGen_Private::EPropertyGenFlags::Object | UECodeGen_Private::EPropertyGenFlags::ObjectPtr, nullptr, nullptr, 1, STRUCT_OFFSET(FSelector, Asset), Z_Construct_UClass_USelectorDataAsset, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Asset_MetaData), NewProp_Asset_MetaData) };
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_Runtime = { "Runtime", nullptr, (EPropertyFlags)0x0144000000002000, UECodeGen_Private::EPropertyGenFlags::Object | UECodeGen_Private::EPropertyGenFlags::ObjectPtr, nullptr, nullptr, 1, STRUCT_OFFSET(FSelector, Runtime), Z_Construct_UClass_USelectorRuntimeInstance, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Runtime_MetaData), NewProp_Runtime_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Asset,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Runtime,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End ScriptStruct FSelector Property Definitions **************************************
const UECodeGen_Private::FStructParams UHT_STATICS::StructParams = {
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_Selector,
	nullptr,
	&NewStructOps,
	"Selector",
	UHT_STATICS::PropPointers,
	UE_ARRAY_COUNT(UHT_STATICS::PropPointers),
	DataSizeOf<FSelector>(),
	alignof(FSelector),
	RF_Public|RF_Transient|RF_MarkAsNative,
	EStructFlags(0x00000201),
	METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)
};
static FStructRegistrationInfo Z_Registration_Info_UScriptStruct_FSelector;
UScriptStruct* Z_Construct_UScriptStruct_FSelector(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Outer)
	{
		if (!Z_Registration_Info_UScriptStruct_FSelector.OuterSingleton)
		{
			Z_Registration_Info_UScriptStruct_FSelector.OuterSingleton = GetStaticStruct(Z_Construct_UScriptStruct_FSelector, (UObject*)Z_Construct_UPackage__Script_Selector(ETypeConstructPhase::Outer), TEXT("Selector"));
		}
		return Z_Registration_Info_UScriptStruct_FSelector.OuterSingleton;
	}
	if (!Z_Registration_Info_UScriptStruct_FSelector.InnerSingleton)
	{
		UECodeGen_Private::ConstructUScriptStruct(Z_Registration_Info_UScriptStruct_FSelector.InnerSingleton, UHT_STATICS::StructParams);
	}
	return CastChecked<UScriptStruct>(Z_Registration_Info_UScriptStruct_FSelector.InnerSingleton);
}
#undef UHT_STATICS
// ********** End ScriptStruct FSelector ***********************************************************

// ********** Begin Registration *******************************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_CompiledInDeferFile_FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_Selector_Public_Selector_h__Script_Selector_Statics
struct UHT_STATICS
{
	static constexpr FStructRegisterCompiledInInfo ScriptStructInfo[] = {
		{ Z_Construct_UScriptStruct_FSelector, Z_Construct_UScriptStruct_FSelector_Statics::NewStructOps, TEXT("Selector"),&Z_Registration_Info_UScriptStruct_FSelector, CONSTRUCT_RELOAD_VERSION_INFO(FStructReloadVersionInfo, sizeof(FSelector), 1890728379U) },
	};
}; // UHT_STATICS 
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_Selector_Public_Selector_h__Script_Selector_398671c13ef0a3cb8e1704e2388350c4d3c65dfd{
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
