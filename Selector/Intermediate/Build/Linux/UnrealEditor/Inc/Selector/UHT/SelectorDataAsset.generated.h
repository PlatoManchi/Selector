// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "SelectorDataAsset.h"

#ifdef SELECTOR_SelectorDataAsset_generated_h
#error "SelectorDataAsset.generated.h already included, missing '#pragma once' in SelectorDataAsset.h"
#endif
#define SELECTOR_SelectorDataAsset_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ReflectedTypeAccessors.h"
#include "Templates/IsUEnumClass.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS

// ********** Begin Class USelectorDataAsset *******************************************************
struct Z_Construct_UClass_USelectorDataAsset_Statics;
SELECTOR_API UClass* Z_Construct_UClass_USelectorDataAsset(ETypeConstructPhase);

#define FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_Selector_Private_SelectorDataAsset_h_33_INCLASS_NO_PURE_DECLS \
private: \
	friend struct ::Z_Construct_UClass_USelectorDataAsset_Statics; \
	friend SELECTOR_API UClass* ::Z_Construct_UClass_USelectorDataAsset(ETypeConstructPhase); \
public: \
	DECLARE_CLASS2(USelectorDataAsset, UDataAsset, COMPILED_IN_FLAGS(0), CASTCLASS_None, TEXT("/Script/Selector"), Z_Construct_UClass_USelectorDataAsset) \
	DECLARE_SERIALIZER(USelectorDataAsset)


#define FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_Selector_Private_SelectorDataAsset_h_33_ENHANCED_CONSTRUCTORS \
	/** Deleted move- and copy-constructors, should never be used */ \
	USelectorDataAsset(USelectorDataAsset&&) = delete; \
	USelectorDataAsset(const USelectorDataAsset&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, USelectorDataAsset); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(USelectorDataAsset); \
	DEFINE_DEFAULT_CONSTRUCTOR_CALL(USelectorDataAsset) \
	NO_API virtual ~USelectorDataAsset();


#define FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_Selector_Private_SelectorDataAsset_h_30_PROLOG
#define FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_Selector_Private_SelectorDataAsset_h_33_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_Selector_Private_SelectorDataAsset_h_33_INCLASS_NO_PURE_DECLS \
	FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_Selector_Private_SelectorDataAsset_h_33_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class USelectorDataAsset;

// ********** End Class USelectorDataAsset *********************************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_Selector_Private_SelectorDataAsset_h

// ********** Begin Enum ESelectorLeafBehavior *****************************************************
#define FOREACH_ENUM_ESELECTORLEAFBEHAVIOR(op) \
	op(ESelectorLeafBehavior::RestartFromRoot) \
	op(ESelectorLeafBehavior::ReturnNothing) 

enum class ESelectorLeafBehavior : uint8;
template<> struct TIsUEnumClass<ESelectorLeafBehavior> { enum { Value = true }; };
template<> UE_NODEBUG SELECTOR_NON_ATTRIBUTED_API UEnum* StaticEnum<ESelectorLeafBehavior>();
// ********** End Enum ESelectorLeafBehavior *******************************************************

PRAGMA_ENABLE_DEPRECATION_WARNINGS
