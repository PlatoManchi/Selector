// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "SelectorBlueprintLibrary.h"

#ifdef SELECTOR_SelectorBlueprintLibrary_generated_h
#error "SelectorBlueprintLibrary.generated.h already included, missing '#pragma once' in SelectorBlueprintLibrary.h"
#endif
#define SELECTOR_SelectorBlueprintLibrary_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ReflectedTypeAccessors.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
class UObject;
class USelectorContext;
enum class ESelectorTraversalOrder : uint8;
struct FSelector;

// ********** Begin Class USelectorBlueprintLibrary ************************************************
#define FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_Selector_Private_SelectorBlueprintLibrary_h_15_RPC_WRAPPERS_NO_PURE_DECLS \
	DECLARE_FUNCTION(execSetSelectorOwningObject); \
	DECLARE_FUNCTION(execResetSelector); \
	DECLARE_FUNCTION(execGetSelectorContext); \
	DECLARE_FUNCTION(execGetSelectorResultCount);


struct Z_Construct_UClass_USelectorBlueprintLibrary_Statics;
	struct Z_Construct_UFunction_USelectorBlueprintLibrary_SelectValue_Statics; \
	struct Z_Construct_UFunction_USelectorBlueprintLibrary_GetSelectorResultAt_Statics; \
SELECTOR_API UClass* Z_Construct_UClass_USelectorBlueprintLibrary(ETypeConstructPhase);

#define FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_Selector_Private_SelectorBlueprintLibrary_h_15_INCLASS_NO_PURE_DECLS \
private: \
	friend struct ::Z_Construct_UClass_USelectorBlueprintLibrary_Statics; \
	friend struct ::Z_Construct_UFunction_USelectorBlueprintLibrary_SelectValue_Statics; \
	friend struct ::Z_Construct_UFunction_USelectorBlueprintLibrary_GetSelectorResultAt_Statics; \
	friend SELECTOR_API UClass* ::Z_Construct_UClass_USelectorBlueprintLibrary(ETypeConstructPhase); \
public: \
	DECLARE_CLASS2(USelectorBlueprintLibrary, UBlueprintFunctionLibrary, COMPILED_IN_FLAGS(0), CASTCLASS_None, TEXT("/Script/Selector"), Z_Construct_UClass_USelectorBlueprintLibrary) \
	DECLARE_SERIALIZER(USelectorBlueprintLibrary)


#define FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_Selector_Private_SelectorBlueprintLibrary_h_15_ENHANCED_CONSTRUCTORS \
	/** Standard constructor, called after all reflected properties have been initialized */ \
	NO_API USelectorBlueprintLibrary(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get()); \
	/** Deleted move- and copy-constructors, should never be used */ \
	USelectorBlueprintLibrary(USelectorBlueprintLibrary&&) = delete; \
	USelectorBlueprintLibrary(const USelectorBlueprintLibrary&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, USelectorBlueprintLibrary); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(USelectorBlueprintLibrary); \
	DEFINE_DEFAULT_OBJECT_INITIALIZER_CONSTRUCTOR_CALL(USelectorBlueprintLibrary) \
	NO_API virtual ~USelectorBlueprintLibrary();


#define FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_Selector_Private_SelectorBlueprintLibrary_h_12_PROLOG
#define FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_Selector_Private_SelectorBlueprintLibrary_h_15_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_Selector_Private_SelectorBlueprintLibrary_h_15_RPC_WRAPPERS_NO_PURE_DECLS \
	FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_Selector_Private_SelectorBlueprintLibrary_h_15_INCLASS_NO_PURE_DECLS \
	FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_Selector_Private_SelectorBlueprintLibrary_h_15_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class USelectorBlueprintLibrary;

// ********** End Class USelectorBlueprintLibrary **************************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_Selector_Private_SelectorBlueprintLibrary_h

PRAGMA_ENABLE_DEPRECATION_WARNINGS
