// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "SelectorContext.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
static_assert(!UE_WITH_CONSTINIT_UOBJECT, "This generated code can only be compiled with !UE_WITH_CONSTINIT_UOBJECT");
void EmptyLinkFunctionForGeneratedCodeSelectorContext() {}

// ********** Begin Cross Module References ********************************************************
COREUOBJECT_API UClass* Z_Construct_UClass_UObject(ETypeConstructPhase);
COREUOBJECT_API UClass* Z_Construct_UClass_UObject(ETypeConstructPhase);
// ********** End Cross Module References **********************************************************

// ********** Begin Same Module References *********************************************************
UPackage* Z_Construct_UPackage__Script_Selector(ETypeConstructPhase);
SELECTOR_API UClass* Z_Construct_UClass_USelectorContext(ETypeConstructPhase);
SELECTOR_API UClass* Z_Construct_UClass_USelectorContext(ETypeConstructPhase);
// ********** End Same Module References ***********************************************************
#define UHT_STRUCT_BASE(INIT) UE::CodeGen::ConstInit::TCompiledInObjectPtr<const FStructBaseChain>(UE::Private::AsStructBaseChain(INIT))

// ********** Begin Class USelectorContext Function GatherContextData ******************************
static FName NAME_USelectorContext_GatherContextData = FName(TEXT("GatherContextData"));
void USelectorContext::GatherContextData()
{
	UFunction* Func = FindFunctionChecked(NAME_USelectorContext_GatherContextData);
	if (!Func->GetOwnerClass()->HasAnyClassFlags(CLASS_Native))
	{
	ProcessEvent(Func,NULL);
	}
	else
	{
		GatherContextData_Implementation();
	}
}
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_USelectorContext_GatherContextData_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "Category", "Selector" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n\x09 * Gathers the context data from the owning object (e.g. the actor or component that is\n\x09 * running the selector). Called before every selection, so it may run many times.\n\x09 * Implement in C++ (GatherContextData_Implementation) or Blueprint.\n\x09 */" },
#endif
		{ "ModuleRelativePath", "Public/SelectorContext.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Gathers the context data from the owning object (e.g. the actor or component that is\nrunning the selector). Called before every selection, so it may run many times.\nImplement in C++ (GatherContextData_Implementation) or Blueprint." },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Function GatherContextData constinit property declarations *********************
// ********** End Function GatherContextData constinit property declarations ***********************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_USelectorContext, nullptr, "GatherContextData", nullptr, 0, 0, RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x0C020C00, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
UFunction* Z_Construct_UFunction_USelectorContext_GatherContextData(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(USelectorContext::execGatherContextData)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->GatherContextData_Implementation();
	P_NATIVE_END;
}
// ********** End Class USelectorContext Function GatherContextData ********************************

// ********** Begin Class USelectorContext Function GetOwningObject ********************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_USelectorContext_GetOwningObject_Statics
struct UHT_STATICS
{
	struct SelectorContext_eventGetOwningObject_Parms
	{
		UObject* ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "Category", "Selector" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** The object set via SetOwningObject. */" },
#endif
		{ "ModuleRelativePath", "Public/SelectorContext.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "The object set via SetOwningObject." },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Function GetOwningObject constinit property declarations ***********************
	static const UECodeGen_Private::FObjectPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function GetOwningObject constinit property declarations *************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function GetOwningObject Property Definitions **********************************
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(SelectorContext_eventGetOwningObject_Parms, ReturnValue), Z_Construct_UClass_UObject, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Function GetOwningObject Property Definitions ************************************
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_USelectorContext, nullptr, "GetOwningObject", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::SelectorContext_eventGetOwningObject_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x54020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::SelectorContext_eventGetOwningObject_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USelectorContext_GetOwningObject(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(USelectorContext::execGetOwningObject)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	*(UObject**)Z_Param__Result=P_THIS->GetOwningObject();
	P_NATIVE_END;
}
// ********** End Class USelectorContext Function GetOwningObject **********************************

// ********** Begin Class USelectorContext Function SetOwningObject ********************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_USelectorContext_SetOwningObject_Statics
struct UHT_STATICS
{
	struct SelectorContext_eventSetOwningObject_Parms
	{
		UObject* InOwningObject;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "Category", "Selector" },
		{ "ModuleRelativePath", "Public/SelectorContext.h" },
	};
#endif // WITH_METADATA

// ********** Begin Function SetOwningObject constinit property declarations ***********************
	static const UECodeGen_Private::FObjectPropertyParams NewProp_InOwningObject;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function SetOwningObject constinit property declarations *************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function SetOwningObject Property Definitions **********************************
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_InOwningObject = { "InOwningObject", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(SelectorContext_eventSetOwningObject_Parms, InOwningObject), Z_Construct_UClass_UObject, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_InOwningObject,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Function SetOwningObject Property Definitions ************************************
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_USelectorContext, nullptr, "SetOwningObject", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::SelectorContext_eventSetOwningObject_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::SelectorContext_eventSetOwningObject_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USelectorContext_SetOwningObject(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(USelectorContext::execSetOwningObject)
{
	P_GET_OBJECT(UObject,Z_Param_InOwningObject);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->SetOwningObject(Z_Param_InOwningObject);
	P_NATIVE_END;
}
// ********** End Class USelectorContext Function SetOwningObject **********************************

// ********** Begin Class USelectorContext *********************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UClass_USelectorContext_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "BlueprintType", "true" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * Holds all the data a selector needs to evaluate its conditions.\n *\n * Subclass in C++ or Blueprint, add the properties your conditions need, and fill them\n * in GatherContextData. Conditions receive this object and cast to the concrete type.\n */" },
#endif
		{ "IncludePath", "SelectorContext.h" },
		{ "IsBlueprintBase", "true" },
		{ "ModuleRelativePath", "Public/SelectorContext.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Holds all the data a selector needs to evaluate its conditions.\n\nSubclass in C++ or Blueprint, add the properties your conditions need, and fill them\nin GatherContextData. Conditions receive this object and cast to the concrete type." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_OwningObject_MetaData[] = {
		{ "AllowPrivateAccess", "true" },
		{ "Category", "Selector" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Weak so a context kept around doesn't keep its owning object alive.\n" },
#endif
		{ "ModuleRelativePath", "Public/SelectorContext.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Weak so a context kept around doesn't keep its owning object alive." },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Class USelectorContext constinit property declarations *************************
	static const UECodeGen_Private::FWeakObjectPropertyParams NewProp_OwningObject;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Class USelectorContext constinit property declarations ***************************
	static constexpr UE::CodeGen::FClassNativeFunction Funcs[] = {
		{ .NameUTF8 = UTF8TEXT("GatherContextData"), .Pointer = &USelectorContext::execGatherContextData },
		{ .NameUTF8 = UTF8TEXT("GetOwningObject"), .Pointer = &USelectorContext::execGetOwningObject },
		{ .NameUTF8 = UTF8TEXT("SetOwningObject"), .Pointer = &USelectorContext::execSetOwningObject },
	};
	static FTypeConstructFunc* DependentSingletons[];
	static constexpr FClassFunctionLinkInfo FuncInfo[] = {
		{ &Z_Construct_UFunction_USelectorContext_GatherContextData, "GatherContextData" }, // 6ea37299a7838b20299c6e2db7345eac2f61d381
		{ &Z_Construct_UFunction_USelectorContext_GetOwningObject, "GetOwningObject" }, // ab6dd9a023204e8327454550bedb0aa3cee21841
		{ &Z_Construct_UFunction_USelectorContext_SetOwningObject, "SetOwningObject" }, // 2500278bae4c37dc13eaf7395cbcde314b89bc00
	};
	static_assert(UE_ARRAY_COUNT(FuncInfo) < 2048);
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<USelectorContext>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
}; // struct UHT_STATICS

// ********** Begin Class USelectorContext Property Definitions ************************************
const UECodeGen_Private::FWeakObjectPropertyParams UHT_STATICS::NewProp_OwningObject = { "OwningObject", nullptr, (EPropertyFlags)0x0044000000002014, UECodeGen_Private::EPropertyGenFlags::WeakObject, nullptr, nullptr, 1, STRUCT_OFFSET(USelectorContext, OwningObject), Z_Construct_UClass_UObject, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_OwningObject_MetaData), NewProp_OwningObject_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_OwningObject,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Class USelectorContext Property Definitions **************************************
FTypeConstructFunc* UHT_STATICS::DependentSingletons[] = {
	(FTypeConstructFunc*)Z_Construct_UClass_UObject,
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_Selector,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams UHT_STATICS::ClassParams = {
	&Z_Construct_UClass_USelectorContext,
	nullptr,
	&StaticCppClassTypeInfo,
	DependentSingletons,
	FuncInfo,
	UHT_STATICS::PropPointers,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	UE_ARRAY_COUNT(FuncInfo),
	UE_ARRAY_COUNT(UHT_STATICS::PropPointers),
	0,
	0x001000A1u,
	METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)
};
static void USelectorContext_StaticRegisterNativesUSelectorContext()
{
	UClass* Class = USelectorContext::StaticClass();
	FNativeFunctionRegistrar::RegisterFunctions(Class, 		MakeConstArrayView(UHT_STATICS::Funcs));
}
FClassRegistrationInfo Z_Registration_Info_UClass_USelectorContext;
UClass* Z_Construct_UClass_USelectorContext(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Inner)
	{
		using TClass = USelectorContext;
		if (!Z_Registration_Info_UClass_USelectorContext.InnerSingleton)
		{
			GetPrivateStaticClassBody(
				TClass::StaticPackage(),
				TEXT("SelectorContext"),
				Z_Registration_Info_UClass_USelectorContext.InnerSingleton,
				USelectorContext_StaticRegisterNativesUSelectorContext,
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
		return Z_Registration_Info_UClass_USelectorContext.InnerSingleton;
	}
	if (!Z_Registration_Info_UClass_USelectorContext.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_USelectorContext.OuterSingleton, UHT_STATICS::ClassParams);
	}
	return Z_Registration_Info_UClass_USelectorContext.OuterSingleton;
}
#undef UHT_STATICS
USelectorContext::USelectorContext(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer) {}
DEFINE_VTABLE_PTR_HELPER_CTOR_NS(, USelectorContext);
USelectorContext::~USelectorContext() {}
// ********** End Class USelectorContext ***********************************************************

// ********** Begin Registration *******************************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_CompiledInDeferFile_FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_Selector_Public_SelectorContext_h__Script_Selector_Statics
struct UHT_STATICS
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_USelectorContext, TEXT("USelectorContext"), &Z_Registration_Info_UClass_USelectorContext, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(USelectorContext), 2124062676U) },
	};
}; // UHT_STATICS 
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_Selector_Public_SelectorContext_h__Script_Selector_21f05963ca42c68ad79662522386c3f3a4ad2c3e{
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
