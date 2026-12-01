// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "Nodes/SelectorGraphNode_Root.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
static_assert(!UE_WITH_CONSTINIT_UOBJECT, "This generated code can only be compiled with !UE_WITH_CONSTINIT_UOBJECT");
void EmptyLinkFunctionForGeneratedCodeSelectorGraphNode_Root() {}

// ********** Begin Cross Module References ********************************************************
// ********** End Cross Module References **********************************************************

// ********** Begin Same Module References *********************************************************
UPackage* Z_Construct_UPackage__Script_SelectorEditor(ETypeConstructPhase);
SELECTOREDITOR_API UClass* Z_Construct_UClass_USelectorGraphNode(ETypeConstructPhase);
SELECTOREDITOR_API UClass* Z_Construct_UClass_USelectorGraphNode_Root(ETypeConstructPhase);
SELECTOREDITOR_API UClass* Z_Construct_UClass_USelectorGraphNode_Root(ETypeConstructPhase);
// ********** End Same Module References ***********************************************************
#define UHT_STRUCT_BASE(INIT) UE::CodeGen::ConstInit::TCompiledInObjectPtr<const FStructBaseChain>(UE::Private::AsStructBaseChain(INIT))

// ********** Begin Class USelectorGraphNode_Root **************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UClass_USelectorGraphNode_Root_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * Entry point of every selector graph. Entries linked to its output become USelectorDataAsset::Root->Entries.\n * Created automatically by USelectorGraphSchema::CreateDefaultNodesForGraph; it cannot be deleted,\n * copied or duplicated (bIsReadOnly). It has no NodeInstance.\n */" },
#endif
		{ "IncludePath", "Nodes/SelectorGraphNode_Root.h" },
		{ "ModuleRelativePath", "Private/Nodes/SelectorGraphNode_Root.h" },
		{ "ObjectInitializerConstructorDeclared", "" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Entry point of every selector graph. Entries linked to its output become USelectorDataAsset::Root->Entries.\nCreated automatically by USelectorGraphSchema::CreateDefaultNodesForGraph; it cannot be deleted,\ncopied or duplicated (bIsReadOnly). It has no NodeInstance." },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Class USelectorGraphNode_Root constinit property declarations ******************
// ********** End Class USelectorGraphNode_Root constinit property declarations ********************
	static FTypeConstructFunc* DependentSingletons[];
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<USelectorGraphNode_Root>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
}; // struct UHT_STATICS
FTypeConstructFunc* UHT_STATICS::DependentSingletons[] = {
	(FTypeConstructFunc*)Z_Construct_UClass_USelectorGraphNode,
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_SelectorEditor,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams UHT_STATICS::ClassParams = {
	&Z_Construct_UClass_USelectorGraphNode_Root,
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
FClassRegistrationInfo Z_Registration_Info_UClass_USelectorGraphNode_Root;
UClass* Z_Construct_UClass_USelectorGraphNode_Root(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Inner)
	{
		using TClass = USelectorGraphNode_Root;
		if (!Z_Registration_Info_UClass_USelectorGraphNode_Root.InnerSingleton)
		{
			GetPrivateStaticClassBody(
				TClass::StaticPackage(),
				TEXT("SelectorGraphNode_Root"),
				Z_Registration_Info_UClass_USelectorGraphNode_Root.InnerSingleton,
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
		return Z_Registration_Info_UClass_USelectorGraphNode_Root.InnerSingleton;
	}
	if (!Z_Registration_Info_UClass_USelectorGraphNode_Root.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_USelectorGraphNode_Root.OuterSingleton, UHT_STATICS::ClassParams);
	}
	return Z_Registration_Info_UClass_USelectorGraphNode_Root.OuterSingleton;
}
#undef UHT_STATICS
DEFINE_VTABLE_PTR_HELPER_CTOR_NS(, USelectorGraphNode_Root);
USelectorGraphNode_Root::~USelectorGraphNode_Root() {}
// ********** End Class USelectorGraphNode_Root ****************************************************

// ********** Begin Registration *******************************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_CompiledInDeferFile_FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_SelectorEditor_Private_Nodes_SelectorGraphNode_Root_h__Script_SelectorEditor_Statics
struct UHT_STATICS
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_USelectorGraphNode_Root, TEXT("USelectorGraphNode_Root"), &Z_Registration_Info_UClass_USelectorGraphNode_Root, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(USelectorGraphNode_Root), 3777948167U) },
	};
}; // UHT_STATICS 
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_SelectorEditor_Private_Nodes_SelectorGraphNode_Root_h__Script_SelectorEditor_a51f2ea70c013394c91df60166ed252a1285d3f8{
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
