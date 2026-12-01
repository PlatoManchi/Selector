// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "SelectorContext.h"

#ifdef SELECTOR_SelectorContext_generated_h
#error "SelectorContext.generated.h already included, missing '#pragma once' in SelectorContext.h"
#endif
#define SELECTOR_SelectorContext_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ReflectedTypeAccessors.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
class UObject;

// ********** Begin Class USelectorContext *********************************************************
#define FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_Selector_Public_SelectorContext_h_16_RPC_WRAPPERS_NO_PURE_DECLS \
	DECLARE_FUNCTION(execSetOwningObject); \
	DECLARE_FUNCTION(execGetOwningObject); \
	DECLARE_FUNCTION(execGatherContextData);


#define FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_Selector_Public_SelectorContext_h_16_CALLBACK_WRAPPERS
struct Z_Construct_UClass_USelectorContext_Statics;
SELECTOR_API UClass* Z_Construct_UClass_USelectorContext(ETypeConstructPhase);

#define FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_Selector_Public_SelectorContext_h_16_INCLASS_NO_PURE_DECLS \
private: \
	friend struct ::Z_Construct_UClass_USelectorContext_Statics; \
	friend SELECTOR_API UClass* ::Z_Construct_UClass_USelectorContext(ETypeConstructPhase); \
public: \
	DECLARE_CLASS2(USelectorContext, UObject, COMPILED_IN_FLAGS(CLASS_Abstract), CASTCLASS_None, TEXT("/Script/Selector"), Z_Construct_UClass_USelectorContext) \
	DECLARE_SERIALIZER(USelectorContext)


#define FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_Selector_Public_SelectorContext_h_16_ENHANCED_CONSTRUCTORS \
	/** Standard constructor, called after all reflected properties have been initialized */ \
	NO_API USelectorContext(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get()); \
	/** Deleted move- and copy-constructors, should never be used */ \
	USelectorContext(USelectorContext&&) = delete; \
	USelectorContext(const USelectorContext&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, USelectorContext); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(USelectorContext); \
	DEFINE_ABSTRACT_DEFAULT_OBJECT_INITIALIZER_CONSTRUCTOR_CALL(USelectorContext) \
	NO_API virtual ~USelectorContext();


#define FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_Selector_Public_SelectorContext_h_13_PROLOG
#define FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_Selector_Public_SelectorContext_h_16_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_Selector_Public_SelectorContext_h_16_RPC_WRAPPERS_NO_PURE_DECLS \
	FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_Selector_Public_SelectorContext_h_16_CALLBACK_WRAPPERS \
	FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_Selector_Public_SelectorContext_h_16_INCLASS_NO_PURE_DECLS \
	FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_Selector_Public_SelectorContext_h_16_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class USelectorContext;

// ********** End Class USelectorContext ***********************************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_Selector_Public_SelectorContext_h

PRAGMA_ENABLE_DEPRECATION_WARNINGS
