// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "Widgets/SelectorReturnTypePickerData.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
static_assert(!UE_WITH_CONSTINIT_UOBJECT, "This generated code can only be compiled with !UE_WITH_CONSTINIT_UOBJECT");
void EmptyLinkFunctionForGeneratedCodeSelectorReturnTypePickerData() {}

// ********** Begin Cross Module References ********************************************************
COREUOBJECT_API UClass* Z_Construct_UClass_UClass(ETypeConstructPhase);
SELECTOR_API UClass* Z_Construct_UClass_USelectorContext(ETypeConstructPhase);
// ********** End Cross Module References **********************************************************

// ********** Begin Same Module References *********************************************************
UPackage* Z_Construct_UPackage__Script_SelectorEditor(ETypeConstructPhase);
SELECTOREDITOR_API UScriptStruct* Z_Construct_UScriptStruct_FSelectorReturnTypePickerData(ETypeConstructPhase);
// ********** End Same Module References ***********************************************************
#define UHT_STRUCT_BASE(INIT) UE::CodeGen::ConstInit::TCompiledInObjectPtr<const FStructBaseChain>(UE::Private::AsStructBaseChain(INIT))

// ********** Begin ScriptStruct FSelectorReturnTypePickerData *************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UScriptStruct_FSelectorReturnTypePickerData_Statics
struct UHT_STATICS
{
	static inline consteval int32 GetStructSize() { return DataSizeOf<FSelectorReturnTypePickerData>(); }
	static inline consteval int16 GetStructAlignment() { return alignof(FSelectorReturnTypePickerData); }
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * Backing data for SSelectorReturnTypePicker.\n *\n * Exists so the context class field can be drawn by the engine's property editor, which\n * supplies the same class picker and buttons (use selected, browse, create new Blueprint)\n * that the details panel shows for any TSubclassOf property.\n */" },
#endif
		{ "ModuleRelativePath", "Private/Widgets/SelectorReturnTypePickerData.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Backing data for SSelectorReturnTypePicker.\n\nExists so the context class field can be drawn by the engine's property editor, which\nsupplies the same class picker and buttons (use selected, browse, create new Blueprint)\nthat the details panel shows for any TSubclassOf property." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_ContextClass_MetaData[] = {
		{ "Category", "Selector" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Abstract classes are excluded by the class picker unless AllowAbstract is set.\n" },
#endif
		{ "ModuleRelativePath", "Private/Widgets/SelectorReturnTypePickerData.h" },
		{ "ShowDisplayNames", "" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Abstract classes are excluded by the class picker unless AllowAbstract is set." },
#endif
	};
#endif // WITH_METADATA

// ********** Begin ScriptStruct FSelectorReturnTypePickerData constinit property declarations *****
	static const UECodeGen_Private::FClassPropertyParams NewProp_ContextClass;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End ScriptStruct FSelectorReturnTypePickerData constinit property declarations *******
	static void* NewStructOps()
	{
		return (UScriptStruct::ICppStructOps*)new UScriptStruct::TCppStructOps<FSelectorReturnTypePickerData>();
	}
	static const UECodeGen_Private::FStructParams StructParams;
}; // struct UHT_STATICS

// ********** Begin ScriptStruct FSelectorReturnTypePickerData Property Definitions ****************
const UECodeGen_Private::FClassPropertyParams UHT_STATICS::NewProp_ContextClass = { "ContextClass", nullptr, (EPropertyFlags)0x0014000002000001, UECodeGen_Private::EPropertyGenFlags::Class, nullptr, nullptr, 1, STRUCT_OFFSET(FSelectorReturnTypePickerData, ContextClass), Z_Construct_UClass_UClass, Z_Construct_UClass_USelectorContext, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_ContextClass_MetaData), NewProp_ContextClass_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_ContextClass,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End ScriptStruct FSelectorReturnTypePickerData Property Definitions ******************
const UECodeGen_Private::FStructParams UHT_STATICS::StructParams = {
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_SelectorEditor,
	nullptr,
	&NewStructOps,
	"SelectorReturnTypePickerData",
	UHT_STATICS::PropPointers,
	UE_ARRAY_COUNT(UHT_STATICS::PropPointers),
	DataSizeOf<FSelectorReturnTypePickerData>(),
	alignof(FSelectorReturnTypePickerData),
	RF_Public|RF_Transient|RF_MarkAsNative,
	EStructFlags(0x00000001),
	METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)
};
static FStructRegistrationInfo Z_Registration_Info_UScriptStruct_FSelectorReturnTypePickerData;
UScriptStruct* Z_Construct_UScriptStruct_FSelectorReturnTypePickerData(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Outer)
	{
		if (!Z_Registration_Info_UScriptStruct_FSelectorReturnTypePickerData.OuterSingleton)
		{
			Z_Registration_Info_UScriptStruct_FSelectorReturnTypePickerData.OuterSingleton = GetStaticStruct(Z_Construct_UScriptStruct_FSelectorReturnTypePickerData, (UObject*)Z_Construct_UPackage__Script_SelectorEditor(ETypeConstructPhase::Outer), TEXT("SelectorReturnTypePickerData"));
		}
		return Z_Registration_Info_UScriptStruct_FSelectorReturnTypePickerData.OuterSingleton;
	}
	if (!Z_Registration_Info_UScriptStruct_FSelectorReturnTypePickerData.InnerSingleton)
	{
		UECodeGen_Private::ConstructUScriptStruct(Z_Registration_Info_UScriptStruct_FSelectorReturnTypePickerData.InnerSingleton, UHT_STATICS::StructParams);
	}
	return CastChecked<UScriptStruct>(Z_Registration_Info_UScriptStruct_FSelectorReturnTypePickerData.InnerSingleton);
}
#undef UHT_STATICS
// ********** End ScriptStruct FSelectorReturnTypePickerData ***************************************

// ********** Begin Registration *******************************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_CompiledInDeferFile_FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_SelectorEditor_Private_Widgets_SelectorReturnTypePickerData_h__Script_SelectorEditor_Statics
struct UHT_STATICS
{
	static constexpr FStructRegisterCompiledInInfo ScriptStructInfo[] = {
		{ Z_Construct_UScriptStruct_FSelectorReturnTypePickerData, Z_Construct_UScriptStruct_FSelectorReturnTypePickerData_Statics::NewStructOps, TEXT("SelectorReturnTypePickerData"),&Z_Registration_Info_UScriptStruct_FSelectorReturnTypePickerData, CONSTRUCT_RELOAD_VERSION_INFO(FStructReloadVersionInfo, sizeof(FSelectorReturnTypePickerData), 1567782342U) },
	};
}; // UHT_STATICS 
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_SelectorEditor_Private_Widgets_SelectorReturnTypePickerData_h__Script_SelectorEditor_e30a10bc359eb573fcf0bdaee0f2e7859c021f1c{
	TEXT("/Script/SelectorEditor"),
	nullptr, 0,
	UHT_STATICS::ScriptStructInfo, UE_ARRAY_COUNT(UHT_STATICS::ScriptStructInfo),
	nullptr, 0,
	nullptr, 0,
};
#undef UHT_STATICS
// ********** End Registration *********************************************************************
#undef UHT_STRUCT_BASE

PRAGMA_ENABLE_DEPRECATION_WARNINGS
