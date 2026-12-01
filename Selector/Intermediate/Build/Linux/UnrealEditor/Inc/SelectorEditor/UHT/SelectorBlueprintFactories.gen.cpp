// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "Factories/SelectorBlueprintFactories.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
static_assert(!UE_WITH_CONSTINIT_UOBJECT, "This generated code can only be compiled with !UE_WITH_CONSTINIT_UOBJECT");
void EmptyLinkFunctionForGeneratedCodeSelectorBlueprintFactories() {}

// ********** Begin Cross Module References ********************************************************
UNREALED_API UClass* Z_Construct_UClass_UBlueprintFactory(ETypeConstructPhase);
// ********** End Cross Module References **********************************************************

// ********** Begin Same Module References *********************************************************
UPackage* Z_Construct_UPackage__Script_SelectorEditor(ETypeConstructPhase);
SELECTOREDITOR_API UClass* Z_Construct_UClass_USelectorBlueprintFactoryBase(ETypeConstructPhase);
SELECTOREDITOR_API UClass* Z_Construct_UClass_USelectorCompositeConditionBlueprintFactory(ETypeConstructPhase);
SELECTOREDITOR_API UClass* Z_Construct_UClass_USelectorConditionBlueprintFactory(ETypeConstructPhase);
SELECTOREDITOR_API UClass* Z_Construct_UClass_USelectorContextBlueprintFactory(ETypeConstructPhase);
SELECTOREDITOR_API UClass* Z_Construct_UClass_USelectorBlueprintFactoryBase(ETypeConstructPhase);
SELECTOREDITOR_API UClass* Z_Construct_UClass_USelectorCompositeConditionBlueprintFactory(ETypeConstructPhase);
SELECTOREDITOR_API UClass* Z_Construct_UClass_USelectorConditionBlueprintFactory(ETypeConstructPhase);
SELECTOREDITOR_API UClass* Z_Construct_UClass_USelectorContextBlueprintFactory(ETypeConstructPhase);
// ********** End Same Module References ***********************************************************
#define UHT_STRUCT_BASE(INIT) UE::CodeGen::ConstInit::TCompiledInObjectPtr<const FStructBaseChain>(UE::Private::AsStructBaseChain(INIT))

// ********** Begin Class USelectorBlueprintFactoryBase ********************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UClass_USelectorBlueprintFactoryBase_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * Base factory for creating Blueprint subclasses of Selector types from the content browser.\n * Shows a class picker restricted to children of GetBaseClass() and lists itself under the\n * \"Selector\" advanced asset category registered by FSelectorEditorModule.\n */" },
#endif
		{ "HideCategories", "Object" },
		{ "IncludePath", "Factories/SelectorBlueprintFactories.h" },
		{ "ModuleRelativePath", "Private/Factories/SelectorBlueprintFactories.h" },
		{ "ObjectInitializerConstructorDeclared", "" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Base factory for creating Blueprint subclasses of Selector types from the content browser.\nShows a class picker restricted to children of GetBaseClass() and lists itself under the\n\"Selector\" advanced asset category registered by FSelectorEditorModule." },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Class USelectorBlueprintFactoryBase constinit property declarations ************
// ********** End Class USelectorBlueprintFactoryBase constinit property declarations **************
	static FTypeConstructFunc* DependentSingletons[];
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<USelectorBlueprintFactoryBase>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
}; // struct UHT_STATICS
FTypeConstructFunc* UHT_STATICS::DependentSingletons[] = {
	(FTypeConstructFunc*)Z_Construct_UClass_UBlueprintFactory,
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_SelectorEditor,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams UHT_STATICS::ClassParams = {
	&Z_Construct_UClass_USelectorBlueprintFactoryBase,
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
	0x000020A1u,
	METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)
};
FClassRegistrationInfo Z_Registration_Info_UClass_USelectorBlueprintFactoryBase;
UClass* Z_Construct_UClass_USelectorBlueprintFactoryBase(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Inner)
	{
		using TClass = USelectorBlueprintFactoryBase;
		if (!Z_Registration_Info_UClass_USelectorBlueprintFactoryBase.InnerSingleton)
		{
			GetPrivateStaticClassBody(
				TClass::StaticPackage(),
				TEXT("SelectorBlueprintFactoryBase"),
				Z_Registration_Info_UClass_USelectorBlueprintFactoryBase.InnerSingleton,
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
		return Z_Registration_Info_UClass_USelectorBlueprintFactoryBase.InnerSingleton;
	}
	if (!Z_Registration_Info_UClass_USelectorBlueprintFactoryBase.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_USelectorBlueprintFactoryBase.OuterSingleton, UHT_STATICS::ClassParams);
	}
	return Z_Registration_Info_UClass_USelectorBlueprintFactoryBase.OuterSingleton;
}
#undef UHT_STATICS
DEFINE_VTABLE_PTR_HELPER_CTOR_NS(, USelectorBlueprintFactoryBase);
USelectorBlueprintFactoryBase::~USelectorBlueprintFactoryBase() {}
// ********** End Class USelectorBlueprintFactoryBase **********************************************

// ********** Begin Class USelectorContextBlueprintFactory *****************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UClass_USelectorContextBlueprintFactory_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Creates a Blueprint derived from USelectorContext. */" },
#endif
		{ "HideCategories", "Object" },
		{ "IncludePath", "Factories/SelectorBlueprintFactories.h" },
		{ "ModuleRelativePath", "Private/Factories/SelectorBlueprintFactories.h" },
		{ "ObjectInitializerConstructorDeclared", "" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Creates a Blueprint derived from USelectorContext." },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Class USelectorContextBlueprintFactory constinit property declarations *********
// ********** End Class USelectorContextBlueprintFactory constinit property declarations ***********
	static FTypeConstructFunc* DependentSingletons[];
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<USelectorContextBlueprintFactory>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
}; // struct UHT_STATICS
FTypeConstructFunc* UHT_STATICS::DependentSingletons[] = {
	(FTypeConstructFunc*)Z_Construct_UClass_USelectorBlueprintFactoryBase,
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_SelectorEditor,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams UHT_STATICS::ClassParams = {
	&Z_Construct_UClass_USelectorContextBlueprintFactory,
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
	0x000020A0u,
	METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)
};
FClassRegistrationInfo Z_Registration_Info_UClass_USelectorContextBlueprintFactory;
UClass* Z_Construct_UClass_USelectorContextBlueprintFactory(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Inner)
	{
		using TClass = USelectorContextBlueprintFactory;
		if (!Z_Registration_Info_UClass_USelectorContextBlueprintFactory.InnerSingleton)
		{
			GetPrivateStaticClassBody(
				TClass::StaticPackage(),
				TEXT("SelectorContextBlueprintFactory"),
				Z_Registration_Info_UClass_USelectorContextBlueprintFactory.InnerSingleton,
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
		return Z_Registration_Info_UClass_USelectorContextBlueprintFactory.InnerSingleton;
	}
	if (!Z_Registration_Info_UClass_USelectorContextBlueprintFactory.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_USelectorContextBlueprintFactory.OuterSingleton, UHT_STATICS::ClassParams);
	}
	return Z_Registration_Info_UClass_USelectorContextBlueprintFactory.OuterSingleton;
}
#undef UHT_STATICS
DEFINE_VTABLE_PTR_HELPER_CTOR_NS(, USelectorContextBlueprintFactory);
USelectorContextBlueprintFactory::~USelectorContextBlueprintFactory() {}
// ********** End Class USelectorContextBlueprintFactory *******************************************

// ********** Begin Class USelectorConditionBlueprintFactory ***************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UClass_USelectorConditionBlueprintFactory_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Creates a Blueprint derived from USelectorCondition. */" },
#endif
		{ "HideCategories", "Object" },
		{ "IncludePath", "Factories/SelectorBlueprintFactories.h" },
		{ "ModuleRelativePath", "Private/Factories/SelectorBlueprintFactories.h" },
		{ "ObjectInitializerConstructorDeclared", "" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Creates a Blueprint derived from USelectorCondition." },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Class USelectorConditionBlueprintFactory constinit property declarations *******
// ********** End Class USelectorConditionBlueprintFactory constinit property declarations *********
	static FTypeConstructFunc* DependentSingletons[];
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<USelectorConditionBlueprintFactory>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
}; // struct UHT_STATICS
FTypeConstructFunc* UHT_STATICS::DependentSingletons[] = {
	(FTypeConstructFunc*)Z_Construct_UClass_USelectorBlueprintFactoryBase,
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_SelectorEditor,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams UHT_STATICS::ClassParams = {
	&Z_Construct_UClass_USelectorConditionBlueprintFactory,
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
	0x000020A0u,
	METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)
};
FClassRegistrationInfo Z_Registration_Info_UClass_USelectorConditionBlueprintFactory;
UClass* Z_Construct_UClass_USelectorConditionBlueprintFactory(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Inner)
	{
		using TClass = USelectorConditionBlueprintFactory;
		if (!Z_Registration_Info_UClass_USelectorConditionBlueprintFactory.InnerSingleton)
		{
			GetPrivateStaticClassBody(
				TClass::StaticPackage(),
				TEXT("SelectorConditionBlueprintFactory"),
				Z_Registration_Info_UClass_USelectorConditionBlueprintFactory.InnerSingleton,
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
		return Z_Registration_Info_UClass_USelectorConditionBlueprintFactory.InnerSingleton;
	}
	if (!Z_Registration_Info_UClass_USelectorConditionBlueprintFactory.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_USelectorConditionBlueprintFactory.OuterSingleton, UHT_STATICS::ClassParams);
	}
	return Z_Registration_Info_UClass_USelectorConditionBlueprintFactory.OuterSingleton;
}
#undef UHT_STATICS
DEFINE_VTABLE_PTR_HELPER_CTOR_NS(, USelectorConditionBlueprintFactory);
USelectorConditionBlueprintFactory::~USelectorConditionBlueprintFactory() {}
// ********** End Class USelectorConditionBlueprintFactory *****************************************

// ********** Begin Class USelectorCompositeConditionBlueprintFactory ******************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UClass_USelectorCompositeConditionBlueprintFactory_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * Creates a Blueprint derived directly from USelectorCompositeCondition, without a class picker.\n * To derive from Any Of, All Of or another composite, use the asset editor's New Condition button.\n */" },
#endif
		{ "HideCategories", "Object" },
		{ "IncludePath", "Factories/SelectorBlueprintFactories.h" },
		{ "ModuleRelativePath", "Private/Factories/SelectorBlueprintFactories.h" },
		{ "ObjectInitializerConstructorDeclared", "" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Creates a Blueprint derived directly from USelectorCompositeCondition, without a class picker.\nTo derive from Any Of, All Of or another composite, use the asset editor's New Condition button." },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Class USelectorCompositeConditionBlueprintFactory constinit property declarations 
// ********** End Class USelectorCompositeConditionBlueprintFactory constinit property declarations 
	static FTypeConstructFunc* DependentSingletons[];
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<USelectorCompositeConditionBlueprintFactory>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
}; // struct UHT_STATICS
FTypeConstructFunc* UHT_STATICS::DependentSingletons[] = {
	(FTypeConstructFunc*)Z_Construct_UClass_USelectorBlueprintFactoryBase,
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_SelectorEditor,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams UHT_STATICS::ClassParams = {
	&Z_Construct_UClass_USelectorCompositeConditionBlueprintFactory,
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
	0x000020A0u,
	METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)
};
FClassRegistrationInfo Z_Registration_Info_UClass_USelectorCompositeConditionBlueprintFactory;
UClass* Z_Construct_UClass_USelectorCompositeConditionBlueprintFactory(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Inner)
	{
		using TClass = USelectorCompositeConditionBlueprintFactory;
		if (!Z_Registration_Info_UClass_USelectorCompositeConditionBlueprintFactory.InnerSingleton)
		{
			GetPrivateStaticClassBody(
				TClass::StaticPackage(),
				TEXT("SelectorCompositeConditionBlueprintFactory"),
				Z_Registration_Info_UClass_USelectorCompositeConditionBlueprintFactory.InnerSingleton,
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
		return Z_Registration_Info_UClass_USelectorCompositeConditionBlueprintFactory.InnerSingleton;
	}
	if (!Z_Registration_Info_UClass_USelectorCompositeConditionBlueprintFactory.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_USelectorCompositeConditionBlueprintFactory.OuterSingleton, UHT_STATICS::ClassParams);
	}
	return Z_Registration_Info_UClass_USelectorCompositeConditionBlueprintFactory.OuterSingleton;
}
#undef UHT_STATICS
DEFINE_VTABLE_PTR_HELPER_CTOR_NS(, USelectorCompositeConditionBlueprintFactory);
USelectorCompositeConditionBlueprintFactory::~USelectorCompositeConditionBlueprintFactory() {}
// ********** End Class USelectorCompositeConditionBlueprintFactory ********************************

// ********** Begin Registration *******************************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_CompiledInDeferFile_FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_SelectorEditor_Private_Factories_SelectorBlueprintFactories_h__Script_SelectorEditor_Statics
struct UHT_STATICS
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_USelectorBlueprintFactoryBase, TEXT("USelectorBlueprintFactoryBase"), &Z_Registration_Info_UClass_USelectorBlueprintFactoryBase, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(USelectorBlueprintFactoryBase), 3374105240U) },
		{ Z_Construct_UClass_USelectorContextBlueprintFactory, TEXT("USelectorContextBlueprintFactory"), &Z_Registration_Info_UClass_USelectorContextBlueprintFactory, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(USelectorContextBlueprintFactory), 875460776U) },
		{ Z_Construct_UClass_USelectorConditionBlueprintFactory, TEXT("USelectorConditionBlueprintFactory"), &Z_Registration_Info_UClass_USelectorConditionBlueprintFactory, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(USelectorConditionBlueprintFactory), 593176679U) },
		{ Z_Construct_UClass_USelectorCompositeConditionBlueprintFactory, TEXT("USelectorCompositeConditionBlueprintFactory"), &Z_Registration_Info_UClass_USelectorCompositeConditionBlueprintFactory, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(USelectorCompositeConditionBlueprintFactory), 2217938167U) },
	};
}; // UHT_STATICS 
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_SelectorEditor_Private_Factories_SelectorBlueprintFactories_h__Script_SelectorEditor_09b1f031f49b86000ebbea4c328c6c118247f6f8{
	TEXT("/Script/SelectorEditor"),
	UHT_STATICS::ClassInfo, UE_ARRAY_COUNT(UHT_STATICS::ClassInfo),
	nullptr, 0,
	nullptr, 0,
	nullptr, 0,
};
#undef UHT_STATICS
// ********** End Registration *********************************************************************
#undef UHT_STRUCT_BASE

PRAGMA_ENABLE_DEPRECATION_WARNINGS
