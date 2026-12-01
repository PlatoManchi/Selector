// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "SelectorDataAsset.h"
#include "SelectorReturnType.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
static_assert(!UE_WITH_CONSTINIT_UOBJECT, "This generated code can only be compiled with !UE_WITH_CONSTINIT_UOBJECT");
void EmptyLinkFunctionForGeneratedCodeSelectorDataAsset() {}

// ********** Begin Cross Module References ********************************************************
ENGINE_API UClass* Z_Construct_UClass_UDataAsset(ETypeConstructPhase);
COREUOBJECT_API UClass* Z_Construct_UClass_UClass(ETypeConstructPhase);
ENGINE_API UClass* Z_Construct_UClass_UEdGraph(ETypeConstructPhase);
// ********** End Cross Module References **********************************************************

// ********** Begin Same Module References *********************************************************
UPackage* Z_Construct_UPackage__Script_Selector(ETypeConstructPhase);
SELECTOR_API UEnum* Z_Construct_UEnum_Selector_ESelectorLeafBehavior(ETypeConstructPhase);
SELECTOR_API UClass* Z_Construct_UClass_USelectorDataAsset(ETypeConstructPhase);
SELECTOR_API UScriptStruct* Z_Construct_UScriptStruct_FSelectorReturnType(ETypeConstructPhase);
SELECTOR_API UClass* Z_Construct_UClass_USelectorContext(ETypeConstructPhase);
SELECTOR_API UClass* Z_Construct_UClass_USelectorDataAsset(ETypeConstructPhase);
SELECTOR_API UClass* Z_Construct_UClass_USelectorRoot(ETypeConstructPhase);
// ********** End Same Module References ***********************************************************
#define UHT_STRUCT_BASE(INIT) UE::CodeGen::ConstInit::TCompiledInObjectPtr<const FStructBaseChain>(UE::Private::AsStructBaseChain(INIT))

// ********** Begin Enum ESelectorLeafBehavior *****************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UEnum_Selector_ESelectorLeafBehavior_Statics
template<> SELECTOR_NON_ATTRIBUTED_API UEnum* StaticEnum<ESelectorLeafBehavior>()
{
	return Z_Construct_UEnum_Selector_ESelectorLeafBehavior(ETypeConstructPhase::Outer);
}
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "BlueprintType", "true" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** What Select does when the current entry is a leaf (has no child entries). */" },
#endif
		{ "ModuleRelativePath", "Private/SelectorDataAsset.h" },
		{ "RestartFromRoot.Comment", "/** Clear the current entry and select from Root's children again. */" },
		{ "RestartFromRoot.Name", "ESelectorLeafBehavior::RestartFromRoot" },
		{ "RestartFromRoot.ToolTip", "Clear the current entry and select from Root's children again." },
		{ "ReturnNothing.Comment", "/** Keep the current entry and return no value. Reset the selector to start over. */" },
		{ "ReturnNothing.Name", "ESelectorLeafBehavior::ReturnNothing" },
		{ "ReturnNothing.ToolTip", "Keep the current entry and return no value. Reset the selector to start over." },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "What Select does when the current entry is a leaf (has no child entries)." },
#endif
	};
#endif // WITH_METADATA
	static constexpr UECodeGen_Private::FEnumeratorParam Enumerators[] = {
		{ "ESelectorLeafBehavior::RestartFromRoot", (int64)ESelectorLeafBehavior::RestartFromRoot },
		{ "ESelectorLeafBehavior::ReturnNothing", (int64)ESelectorLeafBehavior::ReturnNothing },
	};
	static const UECodeGen_Private::FEnumParams EnumParams;
}; // struct UHT_STATICS 
const UECodeGen_Private::FEnumParams UHT_STATICS::EnumParams = {
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_Selector,
	nullptr,
	"ESelectorLeafBehavior",
	"ESelectorLeafBehavior",
	UHT_STATICS::Enumerators,
	RF_Public|RF_Transient|RF_MarkAsNative,
	UE_ARRAY_COUNT(UHT_STATICS::Enumerators),
	EEnumFlags::None,
	(uint8)UEnum::ECppForm::EnumClass,
	(uint8)UEnum::EUnderlyingType::uint8,
	METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)
};
static FEnumRegistrationInfo ZRIE_ESelectorLeafBehavior;
UEnum* Z_Construct_UEnum_Selector_ESelectorLeafBehavior(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Outer)
	{
		if (!ZRIE_ESelectorLeafBehavior.OuterSingleton)
		{
			ZRIE_ESelectorLeafBehavior.OuterSingleton = GetStaticEnum(Z_Construct_UEnum_Selector_ESelectorLeafBehavior, (UObject*)Z_Construct_UPackage__Script_Selector(ETypeConstructPhase::Outer), TEXT("ESelectorLeafBehavior"));
		}
		return ZRIE_ESelectorLeafBehavior.OuterSingleton;
	}
	if (!ZRIE_ESelectorLeafBehavior.InnerSingleton)
	{
		UECodeGen_Private::ConstructUEnum(ZRIE_ESelectorLeafBehavior.InnerSingleton, UHT_STATICS::EnumParams);
	}
	return ZRIE_ESelectorLeafBehavior.InnerSingleton;
}
#undef UHT_STATICS
// ********** End Enum ESelectorLeafBehavior *******************************************************

// ********** Begin Class USelectorDataAsset *******************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UClass_USelectorDataAsset_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "IncludePath", "SelectorDataAsset.h" },
		{ "ModuleRelativePath", "Private/SelectorDataAsset.h" },
		{ "NotBlueprintType", "true" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_LeafBehavior_MetaData[] = {
		{ "Category", "Selector" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// What Select does when the current entry is a leaf (has no child entries).\n" },
#endif
		{ "ModuleRelativePath", "Private/SelectorDataAsset.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "What Select does when the current entry is a leaf (has no child entries)." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_ReturnType_MetaData[] = {
		{ "Category", "Selector" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Type shared by all entries.\n" },
#endif
		{ "ModuleRelativePath", "Private/SelectorDataAsset.h" },
		{ "NoResetToDefault", "" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Type shared by all entries." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_ContextClass_MetaData[] = {
		{ "Category", "Selector" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Required. A selector without a context class is invalid (see IsDataValid). NoClear removes the\n// None option in the details panel so it can only be swapped for another context class.\n" },
#endif
		{ "ModuleRelativePath", "Private/SelectorDataAsset.h" },
		{ "NoResetToDefault", "" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Required. A selector without a context class is invalid (see IsDataValid). NoClear removes the\nNone option in the details panel so it can only be swapped for another context class." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Root_MetaData[] = {
		{ "Category", "Selector" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Always created as a default subobject. The asset editor's details customization\n// (FSelectorDetails) hides this row; the entry tree is edited in the selector graph.\n" },
#endif
		{ "EditInline", "true" },
		{ "ModuleRelativePath", "Private/SelectorDataAsset.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Always created as a default subobject. The asset editor's details customization\n(FSelectorDetails) hides this row; the entry tree is edited in the selector graph." },
#endif
	};
#if WITH_EDITORONLY_DATA
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Context_MetaData[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Assets saved before ContextClass held an instanced context, serialized as \"Context\". Read in\n// PostLoad to set ContextClass, then discarded.\n" },
#endif
		{ "ModuleRelativePath", "Private/SelectorDataAsset.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Assets saved before ContextClass held an instanced context, serialized as \"Context\". Read in\nPostLoad to set ContextClass, then discarded." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_EdGraph_MetaData[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Graph shown in the selector asset editor. Created lazily by the editor on first open and\n// saved with the asset so node layout (and later node-based editing) persists. Stripped on cook.\n" },
#endif
		{ "ModuleRelativePath", "Private/SelectorDataAsset.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Graph shown in the selector asset editor. Created lazily by the editor on first open and\nsaved with the asset so node layout (and later node-based editing) persists. Stripped on cook." },
#endif
	};
#endif // WITH_EDITORONLY_DATA
#endif // WITH_METADATA

// ********** Begin Class USelectorDataAsset constinit property declarations ***********************
	static const UECodeGen_Private::FBytePropertyParams NewProp_LeafBehavior_Underlying;
	static const UECodeGen_Private::FEnumPropertyParams NewProp_LeafBehavior;
	static const UECodeGen_Private::FStructPropertyParams NewProp_ReturnType;
	static const UECodeGen_Private::FClassPropertyParams NewProp_ContextClass;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Root;
#if WITH_EDITORONLY_DATA
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Context;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_EdGraph;
#endif // WITH_EDITORONLY_DATA
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Class USelectorDataAsset constinit property declarations *************************
	static FTypeConstructFunc* DependentSingletons[];
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<USelectorDataAsset>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
}; // struct UHT_STATICS

// ********** Begin Class USelectorDataAsset Property Definitions **********************************
const UECodeGen_Private::FBytePropertyParams UHT_STATICS::NewProp_LeafBehavior_Underlying = { "UnderlyingType", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Byte, nullptr, nullptr, 1, 0, nullptr, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FEnumPropertyParams UHT_STATICS::NewProp_LeafBehavior = { "LeafBehavior", nullptr, (EPropertyFlags)0x0040000000000001, UECodeGen_Private::EPropertyGenFlags::Enum, nullptr, nullptr, 1, STRUCT_OFFSET(USelectorDataAsset, LeafBehavior), Z_Construct_UEnum_Selector_ESelectorLeafBehavior, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_LeafBehavior_MetaData), NewProp_LeafBehavior_MetaData) }; // 90a8710792704192c8c0aa348acd4856a29e192d
const UECodeGen_Private::FStructPropertyParams UHT_STATICS::NewProp_ReturnType = { "ReturnType", nullptr, (EPropertyFlags)0x0040000002020001, UECodeGen_Private::EPropertyGenFlags::Struct, nullptr, nullptr, 1, STRUCT_OFFSET(USelectorDataAsset, ReturnType), Z_Construct_UScriptStruct_FSelectorReturnType, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_ReturnType_MetaData), NewProp_ReturnType_MetaData) }; // b98fffd3333577bf31563e79bac121087ca30f53
const UECodeGen_Private::FClassPropertyParams UHT_STATICS::NewProp_ContextClass = { "ContextClass", nullptr, (EPropertyFlags)0x0044000002000001, UECodeGen_Private::EPropertyGenFlags::Class, nullptr, nullptr, 1, STRUCT_OFFSET(USelectorDataAsset, ContextClass), Z_Construct_UClass_UClass, Z_Construct_UClass_USelectorContext, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_ContextClass_MetaData), NewProp_ContextClass_MetaData) };
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_Root = { "Root", nullptr, (EPropertyFlags)0x0146000002080009, UECodeGen_Private::EPropertyGenFlags::Object | UECodeGen_Private::EPropertyGenFlags::ObjectPtr, nullptr, nullptr, 1, STRUCT_OFFSET(USelectorDataAsset, Root), Z_Construct_UClass_USelectorRoot, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Root_MetaData), NewProp_Root_MetaData) };
#if WITH_EDITORONLY_DATA
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_Context = { "Context", nullptr, (EPropertyFlags)0x0144000820000000, UECodeGen_Private::EPropertyGenFlags::Object | UECodeGen_Private::EPropertyGenFlags::ObjectPtr, nullptr, nullptr, 1, STRUCT_OFFSET(USelectorDataAsset, Context_DEPRECATED), Z_Construct_UClass_USelectorContext, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Context_MetaData), NewProp_Context_MetaData) };
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_EdGraph = { "EdGraph", nullptr, (EPropertyFlags)0x0144000800000000, UECodeGen_Private::EPropertyGenFlags::Object | UECodeGen_Private::EPropertyGenFlags::ObjectPtr, nullptr, nullptr, 1, STRUCT_OFFSET(USelectorDataAsset, EdGraph), Z_Construct_UClass_UEdGraph, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_EdGraph_MetaData), NewProp_EdGraph_MetaData) };
#endif // WITH_EDITORONLY_DATA
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_LeafBehavior_Underlying,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_LeafBehavior,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_ReturnType,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_ContextClass,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Root,
#if WITH_EDITORONLY_DATA
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Context,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_EdGraph,
#endif // WITH_EDITORONLY_DATA
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Class USelectorDataAsset Property Definitions ************************************
FTypeConstructFunc* UHT_STATICS::DependentSingletons[] = {
	(FTypeConstructFunc*)Z_Construct_UClass_UDataAsset,
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_Selector,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams UHT_STATICS::ClassParams = {
	&Z_Construct_UClass_USelectorDataAsset,
	nullptr,
	&StaticCppClassTypeInfo,
	DependentSingletons,
	nullptr,
	UHT_STATICS::PropPointers,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	0,
	UE_ARRAY_COUNT(UHT_STATICS::PropPointers),
	0,
	0x008000A0u,
	METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)
};
FClassRegistrationInfo Z_Registration_Info_UClass_USelectorDataAsset;
UClass* Z_Construct_UClass_USelectorDataAsset(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Inner)
	{
		using TClass = USelectorDataAsset;
		if (!Z_Registration_Info_UClass_USelectorDataAsset.InnerSingleton)
		{
			GetPrivateStaticClassBody(
				TClass::StaticPackage(),
				TEXT("SelectorDataAsset"),
				Z_Registration_Info_UClass_USelectorDataAsset.InnerSingleton,
				nullptr,
				DataSizeOf<TClass>(),
				alignof(TClass),
				TClass::StaticClassFlags,
				TClass::StaticClassCastFlags(),
				TClass::StaticConfigName(),
				(UClass::ClassConstructorType)InternalConstructor<TClass>,
				(UClass::ClassVTableHelperCtorCallerType)InternalVTableHelperCtorCaller<TClass>,
				UOBJECT_CPPCLASS_STATICFUNCTIONS_FORCLASS(TClass),
				&TClass::Super::StaticClass,
				&TClass::WithinClass::StaticClass
			);
		}
		return Z_Registration_Info_UClass_USelectorDataAsset.InnerSingleton;
	}
	if (!Z_Registration_Info_UClass_USelectorDataAsset.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_USelectorDataAsset.OuterSingleton, UHT_STATICS::ClassParams);
	}
	return Z_Registration_Info_UClass_USelectorDataAsset.OuterSingleton;
}
#undef UHT_STATICS
DEFINE_VTABLE_PTR_HELPER_CTOR_NS(, USelectorDataAsset);
USelectorDataAsset::~USelectorDataAsset() {}
// ********** End Class USelectorDataAsset *********************************************************

// ********** Begin Registration *******************************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_CompiledInDeferFile_FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_Selector_Private_SelectorDataAsset_h__Script_Selector_Statics
struct UHT_STATICS
{
	static constexpr FEnumRegisterCompiledInInfo EnumInfo[] = {
		{ Z_Construct_UEnum_Selector_ESelectorLeafBehavior, TEXT("ESelectorLeafBehavior"), &ZRIE_ESelectorLeafBehavior, CONSTRUCT_RELOAD_VERSION_INFO(FEnumReloadVersionInfo, 2426958087U) },
	};
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_USelectorDataAsset, TEXT("USelectorDataAsset"), &Z_Registration_Info_UClass_USelectorDataAsset, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(USelectorDataAsset), 995250004U) },
	};
}; // UHT_STATICS 
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_Selector_Private_SelectorDataAsset_h__Script_Selector_34304adf39365c5e49db64dc714e69d10696dda6{
	TEXT("/Script/Selector"),
	UHT_STATICS::ClassInfo, UE_ARRAY_COUNT(UHT_STATICS::ClassInfo),
	nullptr, 0,
	UHT_STATICS::EnumInfo, UE_ARRAY_COUNT(UHT_STATICS::EnumInfo),
	nullptr, 0,
};
#undef UHT_STATICS
// ********** End Registration *********************************************************************
#undef UHT_STRUCT_BASE

PRAGMA_ENABLE_DEPRECATION_WARNINGS
