// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "SelectorCondition.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
static_assert(!UE_WITH_CONSTINIT_UOBJECT, "This generated code can only be compiled with !UE_WITH_CONSTINIT_UOBJECT");
void EmptyLinkFunctionForGeneratedCodeSelectorCondition() {}

// ********** Begin Cross Module References ********************************************************
COREUOBJECT_API UClass* Z_Construct_UClass_UObject(ETypeConstructPhase);
// ********** End Cross Module References **********************************************************

// ********** Begin Same Module References *********************************************************
UPackage* Z_Construct_UPackage__Script_Selector(ETypeConstructPhase);
SELECTOR_API UClass* Z_Construct_UClass_USelectorCondition(ETypeConstructPhase);
SELECTOR_API UClass* Z_Construct_UClass_USelectorCondition(ETypeConstructPhase);
SELECTOR_API UClass* Z_Construct_UClass_USelectorContext(ETypeConstructPhase);
// ********** End Same Module References ***********************************************************
#define UHT_STRUCT_BASE(INIT) UE::CodeGen::ConstInit::TCompiledInObjectPtr<const FStructBaseChain>(UE::Private::AsStructBaseChain(INIT))

// ********** Begin Class USelectorCondition Function IsSatisfied **********************************
struct SelectorCondition_eventIsSatisfied_Parms
{
	USelectorContext* Context;
	bool ReturnValue;

	/** Constructor, initializes return property only **/
	SelectorCondition_eventIsSatisfied_Parms()
		: ReturnValue(false)
	{
	}
};
static FName NAME_USelectorCondition_IsSatisfied = FName(TEXT("IsSatisfied"));
bool USelectorCondition::IsSatisfied(USelectorContext* Context) const
{
	UFunction* Func = FindFunctionChecked(NAME_USelectorCondition_IsSatisfied);
	if (!Func->GetOwnerClass()->HasAnyClassFlags(CLASS_Native))
	{
		SelectorCondition_eventIsSatisfied_Parms Parms;
		Parms.Context=Context;
		const_cast<USelectorCondition*>(this)->ProcessEvent(Func,&Parms);
		return !!Parms.ReturnValue;
	}
	else
	{
		return const_cast<USelectorCondition*>(this)->IsSatisfied_Implementation(Context);
	}
}
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_USelectorCondition_IsSatisfied_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "Category", "Selector" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Returns true if this condition is satisfied for the given context. */" },
#endif
		{ "ModuleRelativePath", "Public/SelectorCondition.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Returns true if this condition is satisfied for the given context." },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Function IsSatisfied constinit property declarations ***************************
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Context;
	static void NewProp_ReturnValue_SetBit(void* Obj)
	{
		((SelectorCondition_eventIsSatisfied_Parms*)Obj)->ReturnValue = 1;
	}
	static const UECodeGen_Private::FBoolPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function IsSatisfied constinit property declarations *****************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function IsSatisfied Property Definitions **************************************
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_Context = { "Context", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(SelectorCondition_eventIsSatisfied_Parms, Context), Z_Construct_UClass_USelectorContext, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FBoolPropertyParams UHT_STATICS::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, nullptr, nullptr, 1, sizeof(bool), sizeof(SelectorCondition_eventIsSatisfied_Parms), &UHT_STATICS::NewProp_ReturnValue_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Context,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Function IsSatisfied Property Definitions ****************************************
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_USelectorCondition, nullptr, "IsSatisfied", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<SelectorCondition_eventIsSatisfied_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x5C020C00, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(SelectorCondition_eventIsSatisfied_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USelectorCondition_IsSatisfied(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(USelectorCondition::execIsSatisfied)
{
	P_GET_OBJECT(USelectorContext,Z_Param_Context);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(bool*)Z_Param__Result=P_THIS->IsSatisfied_Implementation(Z_Param_Context);
	P_NATIVE_END;
}
// ********** End Class USelectorCondition Function IsSatisfied ************************************

// ********** Begin Class USelectorCondition *******************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UClass_USelectorCondition_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "BlueprintType", "true" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * A condition evaluated against a USelectorContext.\n *\n * Subclass in C++ (override IsSatisfied_Implementation) or Blueprint (override IsSatisfied).\n * Instanced so each selector entry owns its own configured condition.\n */" },
#endif
		{ "IncludePath", "SelectorCondition.h" },
		{ "IsBlueprintBase", "true" },
		{ "ModuleRelativePath", "Public/SelectorCondition.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "A condition evaluated against a USelectorContext.\n\nSubclass in C++ (override IsSatisfied_Implementation) or Blueprint (override IsSatisfied).\nInstanced so each selector entry owns its own configured condition." },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Class USelectorCondition constinit property declarations ***********************
// ********** End Class USelectorCondition constinit property declarations *************************
	static constexpr UE::CodeGen::FClassNativeFunction Funcs[] = {
		{ .NameUTF8 = UTF8TEXT("IsSatisfied"), .Pointer = &USelectorCondition::execIsSatisfied },
	};
	static FTypeConstructFunc* DependentSingletons[];
	static constexpr FClassFunctionLinkInfo FuncInfo[] = {
		{ &Z_Construct_UFunction_USelectorCondition_IsSatisfied, "IsSatisfied" }, // 483f170a1ec2733dc9d8b06403e7dbc67cfe7215
	};
	static_assert(UE_ARRAY_COUNT(FuncInfo) < 2048);
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<USelectorCondition>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
}; // struct UHT_STATICS
FTypeConstructFunc* UHT_STATICS::DependentSingletons[] = {
	(FTypeConstructFunc*)Z_Construct_UClass_UObject,
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_Selector,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams UHT_STATICS::ClassParams = {
	&Z_Construct_UClass_USelectorCondition,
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
	0x003010A1u,
	METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)
};
static void USelectorCondition_StaticRegisterNativesUSelectorCondition()
{
	UClass* Class = USelectorCondition::StaticClass();
	FNativeFunctionRegistrar::RegisterFunctions(Class, 		MakeConstArrayView(UHT_STATICS::Funcs));
}
FClassRegistrationInfo Z_Registration_Info_UClass_USelectorCondition;
UClass* Z_Construct_UClass_USelectorCondition(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Inner)
	{
		using TClass = USelectorCondition;
		if (!Z_Registration_Info_UClass_USelectorCondition.InnerSingleton)
		{
			GetPrivateStaticClassBody(
				TClass::StaticPackage(),
				TEXT("SelectorCondition"),
				Z_Registration_Info_UClass_USelectorCondition.InnerSingleton,
				USelectorCondition_StaticRegisterNativesUSelectorCondition,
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
		return Z_Registration_Info_UClass_USelectorCondition.InnerSingleton;
	}
	if (!Z_Registration_Info_UClass_USelectorCondition.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_USelectorCondition.OuterSingleton, UHT_STATICS::ClassParams);
	}
	return Z_Registration_Info_UClass_USelectorCondition.OuterSingleton;
}
#undef UHT_STATICS
USelectorCondition::USelectorCondition(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer) {}
DEFINE_VTABLE_PTR_HELPER_CTOR_NS(, USelectorCondition);
USelectorCondition::~USelectorCondition() {}
// ********** End Class USelectorCondition *********************************************************

// ********** Begin Registration *******************************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_CompiledInDeferFile_FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_Selector_Public_SelectorCondition_h__Script_Selector_Statics
struct UHT_STATICS
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_USelectorCondition, TEXT("USelectorCondition"), &Z_Registration_Info_UClass_USelectorCondition, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(USelectorCondition), 1802797340U) },
	};
}; // UHT_STATICS 
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_Selector_Public_SelectorCondition_h__Script_Selector_050884e4d3e63fe267c0b596d36d1f962776c3e6{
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
