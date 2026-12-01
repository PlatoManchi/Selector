// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "SelectorTraversalOrder.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
static_assert(!UE_WITH_CONSTINIT_UOBJECT, "This generated code can only be compiled with !UE_WITH_CONSTINIT_UOBJECT");
void EmptyLinkFunctionForGeneratedCodeSelectorTraversalOrder() {}

// ********** Begin Cross Module References ********************************************************
// ********** End Cross Module References **********************************************************

// ********** Begin Same Module References *********************************************************
UPackage* Z_Construct_UPackage__Script_Selector(ETypeConstructPhase);
SELECTOR_API UEnum* Z_Construct_UEnum_Selector_ESelectorTraversalOrder(ETypeConstructPhase);
// ********** End Same Module References ***********************************************************
#define UHT_STRUCT_BASE(INIT) UE::CodeGen::ConstInit::TCompiledInObjectPtr<const FStructBaseChain>(UE::Private::AsStructBaseChain(INIT))

// ********** Begin Enum ESelectorTraversalOrder ***************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UEnum_Selector_ESelectorTraversalOrder_Statics
template<> SELECTOR_NON_ATTRIBUTED_API UEnum* StaticEnum<ESelectorTraversalOrder>()
{
	return Z_Construct_UEnum_Selector_ESelectorTraversalOrder(ETypeConstructPhase::Outer);
}
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "BlueprintType", "true" },
		{ "BreadthFirst.Comment", "/** Level by level: all of Root's entries, then all of their children, and so on. Siblings in array order. The default. */" },
		{ "BreadthFirst.DisplayName", "Breadth First" },
		{ "BreadthFirst.Name", "ESelectorTraversalOrder::BreadthFirst" },
		{ "BreadthFirst.ToolTip", "Level by level: all of Root's entries, then all of their children, and so on. Siblings in array order. The default." },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Order in which the entries of a Selector's tree are visited (see FSelector::ForEachResult). */" },
#endif
		{ "DepthFirst.Comment", "/** An entry, then all of its descendants, before its next sibling. Same order Select checks entries. */" },
		{ "DepthFirst.DisplayName", "Depth First" },
		{ "DepthFirst.Name", "ESelectorTraversalOrder::DepthFirst" },
		{ "DepthFirst.ToolTip", "An entry, then all of its descendants, before its next sibling. Same order Select checks entries." },
		{ "ModuleRelativePath", "Public/SelectorTraversalOrder.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Order in which the entries of a Selector's tree are visited (see FSelector::ForEachResult)." },
#endif
	};
#endif // WITH_METADATA
	static constexpr UECodeGen_Private::FEnumeratorParam Enumerators[] = {
		{ "ESelectorTraversalOrder::BreadthFirst", (int64)ESelectorTraversalOrder::BreadthFirst },
		{ "ESelectorTraversalOrder::DepthFirst", (int64)ESelectorTraversalOrder::DepthFirst },
	};
	static const UECodeGen_Private::FEnumParams EnumParams;
}; // struct UHT_STATICS 
const UECodeGen_Private::FEnumParams UHT_STATICS::EnumParams = {
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_Selector,
	nullptr,
	"ESelectorTraversalOrder",
	"ESelectorTraversalOrder",
	UHT_STATICS::Enumerators,
	RF_Public|RF_Transient|RF_MarkAsNative,
	UE_ARRAY_COUNT(UHT_STATICS::Enumerators),
	EEnumFlags::None,
	(uint8)UEnum::ECppForm::EnumClass,
	(uint8)UEnum::EUnderlyingType::uint8,
	METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)
};
static FEnumRegistrationInfo ZRIE_ESelectorTraversalOrder;
UEnum* Z_Construct_UEnum_Selector_ESelectorTraversalOrder(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Outer)
	{
		if (!ZRIE_ESelectorTraversalOrder.OuterSingleton)
		{
			ZRIE_ESelectorTraversalOrder.OuterSingleton = GetStaticEnum(Z_Construct_UEnum_Selector_ESelectorTraversalOrder, (UObject*)Z_Construct_UPackage__Script_Selector(ETypeConstructPhase::Outer), TEXT("ESelectorTraversalOrder"));
		}
		return ZRIE_ESelectorTraversalOrder.OuterSingleton;
	}
	if (!ZRIE_ESelectorTraversalOrder.InnerSingleton)
	{
		UECodeGen_Private::ConstructUEnum(ZRIE_ESelectorTraversalOrder.InnerSingleton, UHT_STATICS::EnumParams);
	}
	return ZRIE_ESelectorTraversalOrder.InnerSingleton;
}
#undef UHT_STATICS
// ********** End Enum ESelectorTraversalOrder *****************************************************

// ********** Begin Registration *******************************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_CompiledInDeferFile_FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_Selector_Public_SelectorTraversalOrder_h__Script_Selector_Statics
struct UHT_STATICS
{
	static constexpr FEnumRegisterCompiledInInfo EnumInfo[] = {
		{ Z_Construct_UEnum_Selector_ESelectorTraversalOrder, TEXT("ESelectorTraversalOrder"), &ZRIE_ESelectorTraversalOrder, CONSTRUCT_RELOAD_VERSION_INFO(FEnumReloadVersionInfo, 2600316958U) },
	};
}; // UHT_STATICS 
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_Selector_Public_SelectorTraversalOrder_h__Script_Selector_f936842fbb2c9711f6bb2c1001d7dec304cc6e6d{
	TEXT("/Script/Selector"),
	nullptr, 0,
	nullptr, 0,
	UHT_STATICS::EnumInfo, UE_ARRAY_COUNT(UHT_STATICS::EnumInfo),
	nullptr, 0,
};
#undef UHT_STATICS
// ********** End Registration *********************************************************************
#undef UHT_STRUCT_BASE

PRAGMA_ENABLE_DEPRECATION_WARNINGS
