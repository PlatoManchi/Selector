// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "Nodes/SelectorGraphNode_Condition.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
static_assert(!UE_WITH_CONSTINIT_UOBJECT, "This generated code can only be compiled with !UE_WITH_CONSTINIT_UOBJECT");
void EmptyLinkFunctionForGeneratedCodeSelectorGraphNode_Condition() {}

// ********** Begin Cross Module References ********************************************************
// ********** End Cross Module References **********************************************************

// ********** Begin Same Module References *********************************************************
UPackage* Z_Construct_UPackage__Script_SelectorEditor(ETypeConstructPhase);
SELECTOREDITOR_API UClass* Z_Construct_UClass_USelectorGraphNode(ETypeConstructPhase);
SELECTOREDITOR_API UClass* Z_Construct_UClass_USelectorGraphNode_Condition(ETypeConstructPhase);
SELECTOREDITOR_API UClass* Z_Construct_UClass_USelectorGraphNode_Condition(ETypeConstructPhase);
// ********** End Same Module References ***********************************************************
#define UHT_STRUCT_BASE(INIT) UE::CodeGen::ConstInit::TCompiledInObjectPtr<const FStructBaseChain>(UE::Private::AsStructBaseChain(INIT))

// ********** Begin Class USelectorGraphNode_Condition *********************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UClass_USelectorGraphNode_Condition_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * Sub-node for a USelectorCondition (NodeInstance), shown inside its entry node like a\n * Behavior Tree decorator. Sub-nodes are not in UEdGraph::Nodes; the entry node owns them via SubNodes.\n */" },
#endif
		{ "IncludePath", "Nodes/SelectorGraphNode_Condition.h" },
		{ "ModuleRelativePath", "Private/Nodes/SelectorGraphNode_Condition.h" },
		{ "ObjectInitializerConstructorDeclared", "" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Sub-node for a USelectorCondition (NodeInstance), shown inside its entry node like a\nBehavior Tree decorator. Sub-nodes are not in UEdGraph::Nodes; the entry node owns them via SubNodes." },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Class USelectorGraphNode_Condition constinit property declarations *************
// ********** End Class USelectorGraphNode_Condition constinit property declarations ***************
	static FTypeConstructFunc* DependentSingletons[];
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<USelectorGraphNode_Condition>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
}; // struct UHT_STATICS
FTypeConstructFunc* UHT_STATICS::DependentSingletons[] = {
	(FTypeConstructFunc*)Z_Construct_UClass_USelectorGraphNode,
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_SelectorEditor,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams UHT_STATICS::ClassParams = {
	&Z_Construct_UClass_USelectorGraphNode_Condition,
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
FClassRegistrationInfo Z_Registration_Info_UClass_USelectorGraphNode_Condition;
UClass* Z_Construct_UClass_USelectorGraphNode_Condition(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Inner)
	{
		using TClass = USelectorGraphNode_Condition;
		if (!Z_Registration_Info_UClass_USelectorGraphNode_Condition.InnerSingleton)
		{
			GetPrivateStaticClassBody(
				TClass::StaticPackage(),
				TEXT("SelectorGraphNode_Condition"),
				Z_Registration_Info_UClass_USelectorGraphNode_Condition.InnerSingleton,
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
		return Z_Registration_Info_UClass_USelectorGraphNode_Condition.InnerSingleton;
	}
	if (!Z_Registration_Info_UClass_USelectorGraphNode_Condition.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_USelectorGraphNode_Condition.OuterSingleton, UHT_STATICS::ClassParams);
	}
	return Z_Registration_Info_UClass_USelectorGraphNode_Condition.OuterSingleton;
}
#undef UHT_STATICS
DEFINE_VTABLE_PTR_HELPER_CTOR_NS(, USelectorGraphNode_Condition);
USelectorGraphNode_Condition::~USelectorGraphNode_Condition() {}
// ********** End Class USelectorGraphNode_Condition ***********************************************

// ********** Begin Registration *******************************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_CompiledInDeferFile_FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_SelectorEditor_Private_Nodes_SelectorGraphNode_Condition_h__Script_SelectorEditor_Statics
struct UHT_STATICS
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_USelectorGraphNode_Condition, TEXT("USelectorGraphNode_Condition"), &Z_Registration_Info_UClass_USelectorGraphNode_Condition, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(USelectorGraphNode_Condition), 3618848561U) },
	};
}; // UHT_STATICS 
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_SelectorEditor_Private_Nodes_SelectorGraphNode_Condition_h__Script_SelectorEditor_2f1a9c67583ed442ad3f46a2e6c6e6cc2d05af78{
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
