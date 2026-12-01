// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "SelectorTraversalOrder.h"

#ifdef SELECTOR_SelectorTraversalOrder_generated_h
#error "SelectorTraversalOrder.generated.h already included, missing '#pragma once' in SelectorTraversalOrder.h"
#endif
#define SELECTOR_SelectorTraversalOrder_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ReflectedTypeAccessors.h"
#include "Templates/IsUEnumClass.h"
#include "Templates/NoDestroy.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_mnt_dev_Dev_CustomPluginFinal_Plugins_Selector_Source_Selector_Public_SelectorTraversalOrder_h

// ********** Begin Enum ESelectorTraversalOrder ***************************************************
#define FOREACH_ENUM_ESELECTORTRAVERSALORDER(op) \
	op(ESelectorTraversalOrder::BreadthFirst) \
	op(ESelectorTraversalOrder::DepthFirst) 

enum class ESelectorTraversalOrder : uint8;
template<> struct TIsUEnumClass<ESelectorTraversalOrder> { enum { Value = true }; };
template<> UE_NODEBUG SELECTOR_NON_ATTRIBUTED_API UEnum* StaticEnum<ESelectorTraversalOrder>();
// ********** End Enum ESelectorTraversalOrder *****************************************************

PRAGMA_ENABLE_DEPRECATION_WARNINGS
