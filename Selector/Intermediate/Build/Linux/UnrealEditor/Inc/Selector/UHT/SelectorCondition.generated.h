// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "SelectorCondition.h"

#ifdef SELECTOR_SelectorCondition_generated_h
#error "SelectorCondition.generated.h already included, missing '#pragma once' in SelectorCondition.h"
#endif
#define SELECTOR_SelectorCondition_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ReflectedTypeAccessors.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
class USelectorContext;

// ********** Begin Class USelectorCondition *******************************************************
#define FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_Selector_Public_SelectorCondition_h_18_RPC_WRAPPERS_NO_PURE_DECLS \
	DECLARE_FUNCTION(execIsSatisfied);


#define FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_Selector_Public_SelectorCondition_h_18_CALLBACK_WRAPPERS
struct Z_Construct_UClass_USelectorCondition_Statics;
SELECTOR_API UClass* Z_Construct_UClass_USelectorCondition(ETypeConstructPhase);

#define FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_Selector_Public_SelectorCondition_h_18_INCLASS_NO_PURE_DECLS \
private: \
	friend struct ::Z_Construct_UClass_USelectorCondition_Statics; \
	friend SELECTOR_API UClass* ::Z_Construct_UClass_USelectorCondition(ETypeConstructPhase); \
public: \
	DECLARE_CLASS2(USelectorCondition, UObject, COMPILED_IN_FLAGS(CLASS_Abstract), CASTCLASS_None, TEXT("/Script/Selector"), Z_Construct_UClass_USelectorCondition) \
	DECLARE_SERIALIZER(USelectorCondition)


#define FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_Selector_Public_SelectorCondition_h_18_ENHANCED_CONSTRUCTORS \
	/** Standard constructor, called after all reflected properties have been initialized */ \
	NO_API USelectorCondition(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get()); \
	/** Deleted move- and copy-constructors, should never be used */ \
	USelectorCondition(USelectorCondition&&) = delete; \
	USelectorCondition(const USelectorCondition&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, USelectorCondition); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(USelectorCondition); \
	DEFINE_ABSTRACT_DEFAULT_OBJECT_INITIALIZER_CONSTRUCTOR_CALL(USelectorCondition) \
	NO_API virtual ~USelectorCondition();


#define FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_Selector_Public_SelectorCondition_h_15_PROLOG
#define FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_Selector_Public_SelectorCondition_h_18_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_Selector_Public_SelectorCondition_h_18_RPC_WRAPPERS_NO_PURE_DECLS \
	FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_Selector_Public_SelectorCondition_h_18_CALLBACK_WRAPPERS \
	FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_Selector_Public_SelectorCondition_h_18_INCLASS_NO_PURE_DECLS \
	FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_Selector_Public_SelectorCondition_h_18_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class USelectorCondition;

// ********** End Class USelectorCondition *********************************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_Selector_Public_SelectorCondition_h

PRAGMA_ENABLE_DEPRECATION_WARNINGS
