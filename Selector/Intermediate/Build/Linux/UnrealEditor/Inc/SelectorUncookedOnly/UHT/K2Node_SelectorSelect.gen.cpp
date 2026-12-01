// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "K2Node_SelectorSelect.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
static_assert(!UE_WITH_CONSTINIT_UOBJECT, "This generated code can only be compiled with !UE_WITH_CONSTINIT_UOBJECT");
void EmptyLinkFunctionForGeneratedCodeK2Node_SelectorSelect() {}

// ********** Begin Cross Module References ********************************************************
BLUEPRINTGRAPH_API UClass* Z_Construct_UClass_UK2Node(ETypeConstructPhase);
// ********** End Cross Module References **********************************************************

// ********** Begin Same Module References *********************************************************
UPackage* Z_Construct_UPackage__Script_SelectorUncookedOnly(ETypeConstructPhase);
SELECTORUNCOOKEDONLY_API UClass* Z_Construct_UClass_UK2Node_SelectorSelect(ETypeConstructPhase);
SELECTORUNCOOKEDONLY_API UClass* Z_Construct_UClass_UK2Node_SelectorSelect(ETypeConstructPhase);
// ********** End Same Module References ***********************************************************
#define UHT_STRUCT_BASE(INIT) UE::CodeGen::ConstInit::TCompiledInObjectPtr<const FStructBaseChain>(UE::Private::AsStructBaseChain(INIT))

// ********** Begin Class UK2Node_SelectorSelect ***************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UClass_UK2Node_SelectorSelect_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * Runs a Selector (FSelector, passed by reference) and outputs the matched entry's\n * Result as a typed pin.\n *\n * The Result pin type is taken from the ReturnType of the asset set as the default value of the\n * connected Selector variable. When that can't be resolved, the type is inferred from what\n * the Result pin connects to, and a mismatch at runtime gives Found = false. Expands to a call to\n * USelectorBlueprintLibrary::SelectValue with its wildcard output typed to match.\n */" },
#endif
		{ "IncludePath", "K2Node_SelectorSelect.h" },
		{ "ModuleRelativePath", "Private/K2Node_SelectorSelect.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Runs a Selector (FSelector, passed by reference) and outputs the matched entry's\nResult as a typed pin.\n\nThe Result pin type is taken from the ReturnType of the asset set as the default value of the\nconnected Selector variable. When that can't be resolved, the type is inferred from what\nthe Result pin connects to, and a mismatch at runtime gives Found = false. Expands to a call to\nUSelectorBlueprintLibrary::SelectValue with its wildcard output typed to match." },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Class UK2Node_SelectorSelect constinit property declarations *******************
// ********** End Class UK2Node_SelectorSelect constinit property declarations *********************
	static FTypeConstructFunc* DependentSingletons[];
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<UK2Node_SelectorSelect>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
}; // struct UHT_STATICS
FTypeConstructFunc* UHT_STATICS::DependentSingletons[] = {
	(FTypeConstructFunc*)Z_Construct_UClass_UK2Node,
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_SelectorUncookedOnly,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams UHT_STATICS::ClassParams = {
	&Z_Construct_UClass_UK2Node_SelectorSelect,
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
FClassRegistrationInfo Z_Registration_Info_UClass_UK2Node_SelectorSelect;
UClass* Z_Construct_UClass_UK2Node_SelectorSelect(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Inner)
	{
		using TClass = UK2Node_SelectorSelect;
		if (!Z_Registration_Info_UClass_UK2Node_SelectorSelect.InnerSingleton)
		{
			GetPrivateStaticClassBody(
				TClass::StaticPackage(),
				TEXT("K2Node_SelectorSelect"),
				Z_Registration_Info_UClass_UK2Node_SelectorSelect.InnerSingleton,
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
		return Z_Registration_Info_UClass_UK2Node_SelectorSelect.InnerSingleton;
	}
	if (!Z_Registration_Info_UClass_UK2Node_SelectorSelect.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_UK2Node_SelectorSelect.OuterSingleton, UHT_STATICS::ClassParams);
	}
	return Z_Registration_Info_UClass_UK2Node_SelectorSelect.OuterSingleton;
}
#undef UHT_STATICS
UK2Node_SelectorSelect::UK2Node_SelectorSelect(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer) {}
DEFINE_VTABLE_PTR_HELPER_CTOR_NS(, UK2Node_SelectorSelect);
UK2Node_SelectorSelect::~UK2Node_SelectorSelect() {}
// ********** End Class UK2Node_SelectorSelect *****************************************************

// ********** Begin Registration *******************************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_CompiledInDeferFile_FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_SelectorUncookedOnly_Private_K2Node_SelectorSelect_h__Script_SelectorUncookedOnly_Statics
struct UHT_STATICS
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_UK2Node_SelectorSelect, TEXT("UK2Node_SelectorSelect"), &Z_Registration_Info_UClass_UK2Node_SelectorSelect, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(UK2Node_SelectorSelect), 413676675U) },
	};
}; // UHT_STATICS 
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_SelectorUncookedOnly_Private_K2Node_SelectorSelect_h__Script_SelectorUncookedOnly_7e5c26dbd9808db01d01c44ef993be8b9bd17976{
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
