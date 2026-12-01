// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "SelectorBlueprintLibrary.h"
#include "Selector.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
static_assert(!UE_WITH_CONSTINIT_UOBJECT, "This generated code can only be compiled with !UE_WITH_CONSTINIT_UOBJECT");
void EmptyLinkFunctionForGeneratedCodeSelectorBlueprintLibrary() {}

// ********** Begin Cross Module References ********************************************************
ENGINE_API UClass* Z_Construct_UClass_UBlueprintFunctionLibrary(ETypeConstructPhase);
COREUOBJECT_API UClass* Z_Construct_UClass_UObject(ETypeConstructPhase);
// ********** End Cross Module References **********************************************************

// ********** Begin Same Module References *********************************************************
UPackage* Z_Construct_UPackage__Script_Selector(ETypeConstructPhase);
SELECTOR_API UEnum* Z_Construct_UEnum_Selector_ESelectorTraversalOrder(ETypeConstructPhase);
SELECTOR_API UScriptStruct* Z_Construct_UScriptStruct_FSelector(ETypeConstructPhase);
SELECTOR_API UClass* Z_Construct_UClass_USelectorBlueprintLibrary(ETypeConstructPhase);
SELECTOR_API UClass* Z_Construct_UClass_USelectorBlueprintLibrary(ETypeConstructPhase);
SELECTOR_API UClass* Z_Construct_UClass_USelectorContext(ETypeConstructPhase);
// ********** End Same Module References ***********************************************************
#define UHT_STRUCT_BASE(INIT) UE::CodeGen::ConstInit::TCompiledInObjectPtr<const FStructBaseChain>(UE::Private::AsStructBaseChain(INIT))

// ********** Begin Class USelectorBlueprintLibrary Function GetSelectorContext ********************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_USelectorBlueprintLibrary_GetSelectorContext_Statics
struct UHT_STATICS
{
	struct SelectorBlueprintLibrary_eventGetSelectorContext_Parms
	{
		FSelector Instance;
		UObject* Owner;
		USelectorContext* ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "Category", "Selector" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** The selector's own context, created if needed so it can be filled before the first Select. */" },
#endif
		{ "DefaultToSelf", "Owner" },
		{ "HidePin", "Owner" },
		{ "ModuleRelativePath", "Private/SelectorBlueprintLibrary.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "The selector's own context, created if needed so it can be filled before the first Select." },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Function GetSelectorContext constinit property declarations ********************
	static const UECodeGen_Private::FStructPropertyParams NewProp_Instance;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Owner;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function GetSelectorContext constinit property declarations **********************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function GetSelectorContext Property Definitions *******************************
const UECodeGen_Private::FStructPropertyParams UHT_STATICS::NewProp_Instance = { "Instance", nullptr, (EPropertyFlags)0x0010000008000180, UECodeGen_Private::EPropertyGenFlags::Struct, nullptr, nullptr, 1, STRUCT_OFFSET(SelectorBlueprintLibrary_eventGetSelectorContext_Parms, Instance), Z_Construct_UScriptStruct_FSelector, METADATA_PARAMS(0, nullptr) }; // 70b239bb5d42b143c94612647d59ad9dfafe9c12
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_Owner = { "Owner", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(SelectorBlueprintLibrary_eventGetSelectorContext_Parms, Owner), Z_Construct_UClass_UObject, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(SelectorBlueprintLibrary_eventGetSelectorContext_Parms, ReturnValue), Z_Construct_UClass_USelectorContext, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Instance,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Owner,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Function GetSelectorContext Property Definitions *********************************
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_USelectorBlueprintLibrary, nullptr, "GetSelectorContext", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::SelectorBlueprintLibrary_eventGetSelectorContext_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04422401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::SelectorBlueprintLibrary_eventGetSelectorContext_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USelectorBlueprintLibrary_GetSelectorContext(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(USelectorBlueprintLibrary::execGetSelectorContext)
{
	P_GET_STRUCT_REF(FSelector,Z_Param_Out_Instance);
	P_GET_OBJECT(UObject,Z_Param_Owner);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(USelectorContext**)Z_Param__Result=USelectorBlueprintLibrary::GetSelectorContext(Z_Param_Out_Instance,Z_Param_Owner);
	P_NATIVE_END;
}
// ********** End Class USelectorBlueprintLibrary Function GetSelectorContext **********************

// ********** Begin Class USelectorBlueprintLibrary Function GetSelectorResultAt *******************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_USelectorBlueprintLibrary_GetSelectorResultAt_Statics
struct UHT_STATICS
{
	struct SelectorBlueprintLibrary_eventGetSelectorResultAt_Parms
	{
		FSelector Instance;
		int32 Index;
		ESelectorTraversalOrder Order;
		int32 Value;
		bool ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "BlueprintInternalUseOnly", "true" },
		{ "Category", "Selector" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n\x09 * Copies the Result value of the entry at Index (in FSelector::ForEachResult order for Order) into Value.\n\x09 * Value is a wildcard typed by UK2Node_SelectorForEach. Returns false (and resets Value) when\n\x09 * Index is out of range or the types don't line up. Doesn't evaluate conditions or change the selection.\n\x09 */" },
#endif
		{ "CustomStructureParam", "Value" },
		{ "CustomThunk", "true" },
		{ "ModuleRelativePath", "Private/SelectorBlueprintLibrary.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Copies the Result value of the entry at Index (in FSelector::ForEachResult order for Order) into Value.\nValue is a wildcard typed by UK2Node_SelectorForEach. Returns false (and resets Value) when\nIndex is out of range or the types don't line up. Doesn't evaluate conditions or change the selection." },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Function GetSelectorResultAt constinit property declarations *******************
	static const UECodeGen_Private::FStructPropertyParams NewProp_Instance;
	static const UECodeGen_Private::FIntPropertyParams NewProp_Index;
	static const UECodeGen_Private::FBytePropertyParams NewProp_Order_Underlying;
	static const UECodeGen_Private::FEnumPropertyParams NewProp_Order;
	static const UECodeGen_Private::FIntPropertyParams NewProp_Value;
	static void NewProp_ReturnValue_SetBit(void* Obj)
	{
		((SelectorBlueprintLibrary_eventGetSelectorResultAt_Parms*)Obj)->ReturnValue = 1;
	}
	static const UECodeGen_Private::FBoolPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function GetSelectorResultAt constinit property declarations *********************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function GetSelectorResultAt Property Definitions ******************************
const UECodeGen_Private::FStructPropertyParams UHT_STATICS::NewProp_Instance = { "Instance", nullptr, (EPropertyFlags)0x0010000008000180, UECodeGen_Private::EPropertyGenFlags::Struct, nullptr, nullptr, 1, STRUCT_OFFSET(SelectorBlueprintLibrary_eventGetSelectorResultAt_Parms, Instance), Z_Construct_UScriptStruct_FSelector, METADATA_PARAMS(0, nullptr) }; // 70b239bb5d42b143c94612647d59ad9dfafe9c12
const UECodeGen_Private::FIntPropertyParams UHT_STATICS::NewProp_Index = { "Index", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Int, nullptr, nullptr, 1, STRUCT_OFFSET(SelectorBlueprintLibrary_eventGetSelectorResultAt_Parms, Index), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FBytePropertyParams UHT_STATICS::NewProp_Order_Underlying = { "UnderlyingType", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Byte, nullptr, nullptr, 1, 0, nullptr, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FEnumPropertyParams UHT_STATICS::NewProp_Order = { "Order", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Enum, nullptr, nullptr, 1, STRUCT_OFFSET(SelectorBlueprintLibrary_eventGetSelectorResultAt_Parms, Order), Z_Construct_UEnum_Selector_ESelectorTraversalOrder, METADATA_PARAMS(0, nullptr) }; // 9afdb01e70964e2cf897b9939f5eefc5f121cb6a
const UECodeGen_Private::FIntPropertyParams UHT_STATICS::NewProp_Value = { "Value", nullptr, (EPropertyFlags)0x0010000000000180, UECodeGen_Private::EPropertyGenFlags::Int, nullptr, nullptr, 1, STRUCT_OFFSET(SelectorBlueprintLibrary_eventGetSelectorResultAt_Parms, Value), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FBoolPropertyParams UHT_STATICS::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, nullptr, nullptr, 1, sizeof(bool), sizeof(SelectorBlueprintLibrary_eventGetSelectorResultAt_Parms), &UHT_STATICS::NewProp_ReturnValue_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Instance,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Index,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Order_Underlying,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Order,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Value,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Function GetSelectorResultAt Property Definitions ********************************
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_USelectorBlueprintLibrary, nullptr, "GetSelectorResultAt", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::SelectorBlueprintLibrary_eventGetSelectorResultAt_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04422401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::SelectorBlueprintLibrary_eventGetSelectorResultAt_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USelectorBlueprintLibrary_GetSelectorResultAt(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
// ********** End Class USelectorBlueprintLibrary Function GetSelectorResultAt *********************

// ********** Begin Class USelectorBlueprintLibrary Function GetSelectorResultCount ****************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_USelectorBlueprintLibrary_GetSelectorResultCount_Statics
struct UHT_STATICS
{
	struct SelectorBlueprintLibrary_eventGetSelectorResultCount_Parms
	{
		FSelector Instance;
		int32 ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "BlueprintInternalUseOnly", "true" },
		{ "Category", "Selector" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n\x09 * Number of entries in Instance's asset, in the order FSelector::ForEachResult visits them.\n\x09 * Used by the \"For Each Selector Result\" K2 node (UK2Node_SelectorForEach).\n\x09 */" },
#endif
		{ "ModuleRelativePath", "Private/SelectorBlueprintLibrary.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Number of entries in Instance's asset, in the order FSelector::ForEachResult visits them.\nUsed by the \"For Each Selector Result\" K2 node (UK2Node_SelectorForEach)." },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Function GetSelectorResultCount constinit property declarations ****************
	static const UECodeGen_Private::FStructPropertyParams NewProp_Instance;
	static const UECodeGen_Private::FIntPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function GetSelectorResultCount constinit property declarations ******************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function GetSelectorResultCount Property Definitions ***************************
const UECodeGen_Private::FStructPropertyParams UHT_STATICS::NewProp_Instance = { "Instance", nullptr, (EPropertyFlags)0x0010000008000180, UECodeGen_Private::EPropertyGenFlags::Struct, nullptr, nullptr, 1, STRUCT_OFFSET(SelectorBlueprintLibrary_eventGetSelectorResultCount_Parms, Instance), Z_Construct_UScriptStruct_FSelector, METADATA_PARAMS(0, nullptr) }; // 70b239bb5d42b143c94612647d59ad9dfafe9c12
const UECodeGen_Private::FIntPropertyParams UHT_STATICS::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Int, nullptr, nullptr, 1, STRUCT_OFFSET(SelectorBlueprintLibrary_eventGetSelectorResultCount_Parms, ReturnValue), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Instance,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Function GetSelectorResultCount Property Definitions *****************************
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_USelectorBlueprintLibrary, nullptr, "GetSelectorResultCount", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::SelectorBlueprintLibrary_eventGetSelectorResultCount_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x14422401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::SelectorBlueprintLibrary_eventGetSelectorResultCount_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USelectorBlueprintLibrary_GetSelectorResultCount(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(USelectorBlueprintLibrary::execGetSelectorResultCount)
{
	P_GET_STRUCT_REF(FSelector,Z_Param_Out_Instance);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(int32*)Z_Param__Result=USelectorBlueprintLibrary::GetSelectorResultCount(Z_Param_Out_Instance);
	P_NATIVE_END;
}
// ********** End Class USelectorBlueprintLibrary Function GetSelectorResultCount ******************

// ********** Begin Class USelectorBlueprintLibrary Function ResetSelector *************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_USelectorBlueprintLibrary_ResetSelector_Statics
struct UHT_STATICS
{
	struct SelectorBlueprintLibrary_eventResetSelector_Parms
	{
		FSelector Instance;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "Category", "Selector" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Clears the selector's selection so the next Select searches from Root again. */" },
#endif
		{ "ModuleRelativePath", "Private/SelectorBlueprintLibrary.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Clears the selector's selection so the next Select searches from Root again." },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Function ResetSelector constinit property declarations *************************
	static const UECodeGen_Private::FStructPropertyParams NewProp_Instance;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function ResetSelector constinit property declarations ***************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function ResetSelector Property Definitions ************************************
const UECodeGen_Private::FStructPropertyParams UHT_STATICS::NewProp_Instance = { "Instance", nullptr, (EPropertyFlags)0x0010000008000180, UECodeGen_Private::EPropertyGenFlags::Struct, nullptr, nullptr, 1, STRUCT_OFFSET(SelectorBlueprintLibrary_eventResetSelector_Parms, Instance), Z_Construct_UScriptStruct_FSelector, METADATA_PARAMS(0, nullptr) }; // 70b239bb5d42b143c94612647d59ad9dfafe9c12
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Instance,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Function ResetSelector Property Definitions **************************************
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_USelectorBlueprintLibrary, nullptr, "ResetSelector", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::SelectorBlueprintLibrary_eventResetSelector_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04422401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::SelectorBlueprintLibrary_eventResetSelector_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USelectorBlueprintLibrary_ResetSelector(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(USelectorBlueprintLibrary::execResetSelector)
{
	P_GET_STRUCT_REF(FSelector,Z_Param_Out_Instance);
	P_FINISH;
	P_NATIVE_BEGIN;
	USelectorBlueprintLibrary::ResetSelector(Z_Param_Out_Instance);
	P_NATIVE_END;
}
// ********** End Class USelectorBlueprintLibrary Function ResetSelector ***************************

// ********** Begin Class USelectorBlueprintLibrary Function SelectValue ***************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_USelectorBlueprintLibrary_SelectValue_Statics
struct UHT_STATICS
{
	struct SelectorBlueprintLibrary_eventSelectValue_Parms
	{
		FSelector Instance;
		UObject* Owner;
		bool bShouldGatherContextData;
		int32 Value;
		bool ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "BlueprintInternalUseOnly", "true" },
		{ "Category", "Selector" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n\x09 * Runs Instance's selector asset and copies the matched entry's Result value into Value.\n\x09 * Value is a wildcard whose type is set by the \"Select\" K2 node (UK2Node_SelectorSelect)\n\x09 * from the selector's ReturnType. Returns false (and resets Value to its default) when\n\x09 * nothing matched or the types don't line up. Owner holds Instance (self by default).\n\x09 */" },
#endif
		{ "CustomStructureParam", "Value" },
		{ "CustomThunk", "true" },
		{ "DefaultToSelf", "Owner" },
		{ "ModuleRelativePath", "Private/SelectorBlueprintLibrary.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Runs Instance's selector asset and copies the matched entry's Result value into Value.\nValue is a wildcard whose type is set by the \"Select\" K2 node (UK2Node_SelectorSelect)\nfrom the selector's ReturnType. Returns false (and resets Value to its default) when\nnothing matched or the types don't line up. Owner holds Instance (self by default)." },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Function SelectValue constinit property declarations ***************************
	static const UECodeGen_Private::FStructPropertyParams NewProp_Instance;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Owner;
	static void NewProp_bShouldGatherContextData_SetBit(void* Obj)
	{
		((SelectorBlueprintLibrary_eventSelectValue_Parms*)Obj)->bShouldGatherContextData = 1;
	}
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bShouldGatherContextData;
	static const UECodeGen_Private::FIntPropertyParams NewProp_Value;
	static void NewProp_ReturnValue_SetBit(void* Obj)
	{
		((SelectorBlueprintLibrary_eventSelectValue_Parms*)Obj)->ReturnValue = 1;
	}
	static const UECodeGen_Private::FBoolPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function SelectValue constinit property declarations *****************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function SelectValue Property Definitions **************************************
const UECodeGen_Private::FStructPropertyParams UHT_STATICS::NewProp_Instance = { "Instance", nullptr, (EPropertyFlags)0x0010000008000180, UECodeGen_Private::EPropertyGenFlags::Struct, nullptr, nullptr, 1, STRUCT_OFFSET(SelectorBlueprintLibrary_eventSelectValue_Parms, Instance), Z_Construct_UScriptStruct_FSelector, METADATA_PARAMS(0, nullptr) }; // 70b239bb5d42b143c94612647d59ad9dfafe9c12
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_Owner = { "Owner", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(SelectorBlueprintLibrary_eventSelectValue_Parms, Owner), Z_Construct_UClass_UObject, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FBoolPropertyParams UHT_STATICS::NewProp_bShouldGatherContextData = { "bShouldGatherContextData", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, nullptr, nullptr, 1, sizeof(bool), sizeof(SelectorBlueprintLibrary_eventSelectValue_Parms), &UHT_STATICS::NewProp_bShouldGatherContextData_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FIntPropertyParams UHT_STATICS::NewProp_Value = { "Value", nullptr, (EPropertyFlags)0x0010000000000180, UECodeGen_Private::EPropertyGenFlags::Int, nullptr, nullptr, 1, STRUCT_OFFSET(SelectorBlueprintLibrary_eventSelectValue_Parms, Value), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FBoolPropertyParams UHT_STATICS::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, nullptr, nullptr, 1, sizeof(bool), sizeof(SelectorBlueprintLibrary_eventSelectValue_Parms), &UHT_STATICS::NewProp_ReturnValue_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Instance,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Owner,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_bShouldGatherContextData,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Value,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Function SelectValue Property Definitions ****************************************
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_USelectorBlueprintLibrary, nullptr, "SelectValue", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::SelectorBlueprintLibrary_eventSelectValue_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04422401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::SelectorBlueprintLibrary_eventSelectValue_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USelectorBlueprintLibrary_SelectValue(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
// ********** End Class USelectorBlueprintLibrary Function SelectValue *****************************

// ********** Begin Class USelectorBlueprintLibrary Function SetSelectorOwningObject ***************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_USelectorBlueprintLibrary_SetSelectorOwningObject_Statics
struct UHT_STATICS
{
	struct SelectorBlueprintLibrary_eventSetSelectorOwningObject_Parms
	{
		FSelector Instance;
		UObject* Owner;
		UObject* OwningObject;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "Category", "Selector" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Sets the object the selector's context gathers data from (the object holding the selector by default). */" },
#endif
		{ "DefaultToSelf", "Owner" },
		{ "HidePin", "Owner" },
		{ "ModuleRelativePath", "Private/SelectorBlueprintLibrary.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Sets the object the selector's context gathers data from (the object holding the selector by default)." },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Function SetSelectorOwningObject constinit property declarations ***************
	static const UECodeGen_Private::FStructPropertyParams NewProp_Instance;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Owner;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_OwningObject;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function SetSelectorOwningObject constinit property declarations *****************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function SetSelectorOwningObject Property Definitions **************************
const UECodeGen_Private::FStructPropertyParams UHT_STATICS::NewProp_Instance = { "Instance", nullptr, (EPropertyFlags)0x0010000008000180, UECodeGen_Private::EPropertyGenFlags::Struct, nullptr, nullptr, 1, STRUCT_OFFSET(SelectorBlueprintLibrary_eventSetSelectorOwningObject_Parms, Instance), Z_Construct_UScriptStruct_FSelector, METADATA_PARAMS(0, nullptr) }; // 70b239bb5d42b143c94612647d59ad9dfafe9c12
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_Owner = { "Owner", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(SelectorBlueprintLibrary_eventSetSelectorOwningObject_Parms, Owner), Z_Construct_UClass_UObject, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_OwningObject = { "OwningObject", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(SelectorBlueprintLibrary_eventSetSelectorOwningObject_Parms, OwningObject), Z_Construct_UClass_UObject, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Instance,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Owner,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_OwningObject,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Function SetSelectorOwningObject Property Definitions ****************************
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_USelectorBlueprintLibrary, nullptr, "SetSelectorOwningObject", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::SelectorBlueprintLibrary_eventSetSelectorOwningObject_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04422401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::SelectorBlueprintLibrary_eventSetSelectorOwningObject_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USelectorBlueprintLibrary_SetSelectorOwningObject(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(USelectorBlueprintLibrary::execSetSelectorOwningObject)
{
	P_GET_STRUCT_REF(FSelector,Z_Param_Out_Instance);
	P_GET_OBJECT(UObject,Z_Param_Owner);
	P_GET_OBJECT(UObject,Z_Param_OwningObject);
	P_FINISH;
	P_NATIVE_BEGIN;
	USelectorBlueprintLibrary::SetSelectorOwningObject(Z_Param_Out_Instance,Z_Param_Owner,Z_Param_OwningObject);
	P_NATIVE_END;
}
// ********** End Class USelectorBlueprintLibrary Function SetSelectorOwningObject *****************

// ********** Begin Class USelectorBlueprintLibrary ************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UClass_USelectorBlueprintLibrary_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "IncludePath", "SelectorBlueprintLibrary.h" },
		{ "ModuleRelativePath", "Private/SelectorBlueprintLibrary.h" },
	};
#endif // WITH_METADATA

// ********** Begin Class USelectorBlueprintLibrary constinit property declarations ****************
// ********** End Class USelectorBlueprintLibrary constinit property declarations ******************
	static constexpr UE::CodeGen::FClassNativeFunction Funcs[] = {
		{ .NameUTF8 = UTF8TEXT("GetSelectorContext"), .Pointer = &USelectorBlueprintLibrary::execGetSelectorContext },
		{ .NameUTF8 = UTF8TEXT("GetSelectorResultAt"), .Pointer = &USelectorBlueprintLibrary::execGetSelectorResultAt },
		{ .NameUTF8 = UTF8TEXT("GetSelectorResultCount"), .Pointer = &USelectorBlueprintLibrary::execGetSelectorResultCount },
		{ .NameUTF8 = UTF8TEXT("ResetSelector"), .Pointer = &USelectorBlueprintLibrary::execResetSelector },
		{ .NameUTF8 = UTF8TEXT("SelectValue"), .Pointer = &USelectorBlueprintLibrary::execSelectValue },
		{ .NameUTF8 = UTF8TEXT("SetSelectorOwningObject"), .Pointer = &USelectorBlueprintLibrary::execSetSelectorOwningObject },
	};
	static FTypeConstructFunc* DependentSingletons[];
	static constexpr FClassFunctionLinkInfo FuncInfo[] = {
		{ &Z_Construct_UFunction_USelectorBlueprintLibrary_GetSelectorContext, "GetSelectorContext" }, // 14c3f4c3f527af971fe86fa4b4a24c25be538b41
		{ &Z_Construct_UFunction_USelectorBlueprintLibrary_GetSelectorResultAt, "GetSelectorResultAt" }, // c3be825c2cb74b347cb10ffe148418e316b33055
		{ &Z_Construct_UFunction_USelectorBlueprintLibrary_GetSelectorResultCount, "GetSelectorResultCount" }, // 5982c54b569278ddecce374f427662ddacc500c1
		{ &Z_Construct_UFunction_USelectorBlueprintLibrary_ResetSelector, "ResetSelector" }, // 2c22af9ce6e6b7f19a9f626b05e97b3761c37eb3
		{ &Z_Construct_UFunction_USelectorBlueprintLibrary_SelectValue, "SelectValue" }, // 24acfe1115abf5b1cb1d0f933f7b71dc0bcd7f38
		{ &Z_Construct_UFunction_USelectorBlueprintLibrary_SetSelectorOwningObject, "SetSelectorOwningObject" }, // d4649d0fe378a6cb03244d8900d415ef735cd89b
	};
	static_assert(UE_ARRAY_COUNT(FuncInfo) < 2048);
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<USelectorBlueprintLibrary>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
}; // struct UHT_STATICS
FTypeConstructFunc* UHT_STATICS::DependentSingletons[] = {
	(FTypeConstructFunc*)Z_Construct_UClass_UBlueprintFunctionLibrary,
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_Selector,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams UHT_STATICS::ClassParams = {
	&Z_Construct_UClass_USelectorBlueprintLibrary,
	nullptr,
	&StaticCppClassTypeInfo,
	DependentSingletons,
	FuncInfo,
	nullptr,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	UE_ARRAY_COUNT(FuncInfo),
	0,
	0,
	0x000000A0u,
	METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)
};
static void USelectorBlueprintLibrary_StaticRegisterNativesUSelectorBlueprintLibrary()
{
	UClass* Class = USelectorBlueprintLibrary::StaticClass();
	FNativeFunctionRegistrar::RegisterFunctions(Class, 		MakeConstArrayView(UHT_STATICS::Funcs));
}
FClassRegistrationInfo Z_Registration_Info_UClass_USelectorBlueprintLibrary;
UClass* Z_Construct_UClass_USelectorBlueprintLibrary(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Inner)
	{
		using TClass = USelectorBlueprintLibrary;
		if (!Z_Registration_Info_UClass_USelectorBlueprintLibrary.InnerSingleton)
		{
			GetPrivateStaticClassBody(
				TClass::StaticPackage(),
				TEXT("SelectorBlueprintLibrary"),
				Z_Registration_Info_UClass_USelectorBlueprintLibrary.InnerSingleton,
				USelectorBlueprintLibrary_StaticRegisterNativesUSelectorBlueprintLibrary,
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
		return Z_Registration_Info_UClass_USelectorBlueprintLibrary.InnerSingleton;
	}
	if (!Z_Registration_Info_UClass_USelectorBlueprintLibrary.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_USelectorBlueprintLibrary.OuterSingleton, UHT_STATICS::ClassParams);
	}
	return Z_Registration_Info_UClass_USelectorBlueprintLibrary.OuterSingleton;
}
#undef UHT_STATICS
USelectorBlueprintLibrary::USelectorBlueprintLibrary(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer) {}
DEFINE_VTABLE_PTR_HELPER_CTOR_NS(, USelectorBlueprintLibrary);
USelectorBlueprintLibrary::~USelectorBlueprintLibrary() {}
// ********** End Class USelectorBlueprintLibrary **************************************************

// ********** Begin Registration *******************************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_CompiledInDeferFile_FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_Selector_Private_SelectorBlueprintLibrary_h__Script_Selector_Statics
struct UHT_STATICS
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_USelectorBlueprintLibrary, TEXT("USelectorBlueprintLibrary"), &Z_Registration_Info_UClass_USelectorBlueprintLibrary, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(USelectorBlueprintLibrary), 1743215429U) },
	};
}; // UHT_STATICS 
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_Selector_Private_SelectorBlueprintLibrary_h__Script_Selector_0b7ef9ffe0872b379974bc374ab4e954510aa706{
	TEXT("/Script/Selector"),
	UHT_STATICS::ClassInfo, UE_ARRAY_COUNT(UHT_STATICS::ClassInfo),
	nullptr, 0,
	nullptr, 0,
	nullptr, 0,
};
#undef UHT_STATICS
// ********** End Registration *********************************************************************
#undef UHT_STRUCT_BASE

PRAGMA_ENABLE_DEPRECATION_WARNINGS
