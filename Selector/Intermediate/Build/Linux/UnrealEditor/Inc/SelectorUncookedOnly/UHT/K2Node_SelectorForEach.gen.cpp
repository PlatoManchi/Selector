// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "K2Node_SelectorForEach.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
static_assert(!UE_WITH_CONSTINIT_UOBJECT, "This generated code can only be compiled with !UE_WITH_CONSTINIT_UOBJECT");
void EmptyLinkFunctionForGeneratedCodeK2Node_SelectorForEach() {}

// ********** Begin Cross Module References ********************************************************
BLUEPRINTGRAPH_API UClass* Z_Construct_UClass_UK2Node(ETypeConstructPhase);
// ********** End Cross Module References **********************************************************

// ********** Begin Same Module References *********************************************************
UPackage* Z_Construct_UPackage__Script_SelectorUncookedOnly(ETypeConstructPhase);
SELECTORUNCOOKEDONLY_API UClass* Z_Construct_UClass_UK2Node_SelectorForEach(ETypeConstructPhase);
SELECTORUNCOOKEDONLY_API UClass* Z_Construct_UClass_UK2Node_SelectorForEach(ETypeConstructPhase);
// ********** End Same Module References ***********************************************************
#define UHT_STRUCT_BASE(INIT) UE::CodeGen::ConstInit::TCompiledInObjectPtr<const FStructBaseChain>(UE::Private::AsStructBaseChain(INIT))

// ********** Begin Class UK2Node_SelectorForEach **************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UClass_UK2Node_SelectorForEach_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * Loops over every entry of a Selector's asset, each once, and outputs each entry's Result as a typed pin.\n * The Order pin picks breadth first (the default) or depth first; siblings are always in array order.\n * Only reads the asset: conditions aren't evaluated and the selection isn't changed.\n *\n * The Result pin is typed like UK2Node_SelectorSelect's: from the ReturnType of the asset set as the\n * default value of the connected Selector variable, otherwise inferred from what the Result pin connects\n * to. Entries whose value doesn't match that type at runtime are skipped.\n *\n * Expands to a loop over USelectorBlueprintLibrary::GetSelectorResultCount / GetSelectorResultAt.\n */" },
#endif
		{ "IncludePath", "K2Node_SelectorForEach.h" },
		{ "ModuleRelativePath", "Private/K2Node_SelectorForEach.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Loops over every entry of a Selector's asset, each once, and outputs each entry's Result as a typed pin.\nThe Order pin picks breadth first (the default) or depth first; siblings are always in array order.\nOnly reads the asset: conditions aren't evaluated and the selection isn't changed.\n\nThe Result pin is typed like UK2Node_SelectorSelect's: from the ReturnType of the asset set as the\ndefault value of the connected Selector variable, otherwise inferred from what the Result pin connects\nto. Entries whose value doesn't match that type at runtime are skipped.\n\nExpands to a loop over USelectorBlueprintLibrary::GetSelectorResultCount / GetSelectorResultAt." },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Class UK2Node_SelectorForEach constinit property declarations ******************
// ********** End Class UK2Node_SelectorForEach constinit property declarations ********************
	static FTypeConstructFunc* DependentSingletons[];
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<UK2Node_SelectorForEach>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
}; // struct UHT_STATICS
FTypeConstructFunc* UHT_STATICS::DependentSingletons[] = {
	(FTypeConstructFunc*)Z_Construct_UClass_UK2Node,
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_SelectorUncookedOnly,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams UHT_STATICS::ClassParams = {
	&Z_Construct_UClass_UK2Node_SelectorForEach,
	nullptr,
	&StaticCppClassTypeInfo,
	DependentSingletons,
	nullptr,
	nullptr,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	0,
	0,
	0,
	0x000000A0u,
	METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)
};
FClassRegistrationInfo Z_Registration_Info_UClass_UK2Node_SelectorForEach;
UClass* Z_Construct_UClass_UK2Node_SelectorForEach(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Inner)
	{
		using TClass = UK2Node_SelectorForEach;
		if (!Z_Registration_Info_UClass_UK2Node_SelectorForEach.InnerSingleton)
		{
			GetPrivateStaticClassBody(
				TClass::StaticPackage(),
				TEXT("K2Node_SelectorForEach"),
				Z_Registration_Info_UClass_UK2Node_SelectorForEach.InnerSingleton,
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
		return Z_Registration_Info_UClass_UK2Node_SelectorForEach.InnerSingleton;
	}
	if (!Z_Registration_Info_UClass_UK2Node_SelectorForEach.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_UK2Node_SelectorForEach.OuterSingleton, UHT_STATICS::ClassParams);
	}
	return Z_Registration_Info_UClass_UK2Node_SelectorForEach.OuterSingleton;
}
#undef UHT_STATICS
UK2Node_SelectorForEach::UK2Node_SelectorForEach(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer) {}
DEFINE_VTABLE_PTR_HELPER_CTOR_NS(, UK2Node_SelectorForEach);
UK2Node_SelectorForEach::~UK2Node_SelectorForEach() {}
// ********** End Class UK2Node_SelectorForEach ****************************************************

// ********** Begin Registration *******************************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_CompiledInDeferFile_FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_SelectorUncookedOnly_Private_K2Node_SelectorForEach_h__Script_SelectorUncookedOnly_Statics
struct UHT_STATICS
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_UK2Node_SelectorForEach, TEXT("UK2Node_SelectorForEach"), &Z_Registration_Info_UClass_UK2Node_SelectorForEach, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(UK2Node_SelectorForEach), 4220794576U) },
	};
}; // UHT_STATICS 
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_SelectorUncookedOnly_Private_K2Node_SelectorForEach_h__Script_SelectorUncookedOnly_501983bfe71b3b853b8fa7245eb21b18254cdd52{
	TEXT("/Script/SelectorUncookedOnly"),
	UHT_STATICS::ClassInfo, UE_ARRAY_COUNT(UHT_STATICS::ClassInfo),
	nullptr, 0,
	nullptr, 0,
	nullptr, 0,
};
#undef UHT_STATICS
// ********** End Registration *********************************************************************
#undef UHT_STRUCT_BASE

PRAGMA_ENABLE_DEPRECATION_WARNINGS
