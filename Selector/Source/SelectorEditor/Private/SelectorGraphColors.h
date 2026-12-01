#pragma once

#include "CoreMinimal.h"

/**
 * Colors of the selector graph. Values are taken from BehaviorTreeColors (BehaviorTreeEditor module)
 * so selector graphs look like Behavior Trees without depending on BehaviorTreeEditor.
 */
namespace SelectorGraphColors
{
	namespace NodeBody
	{
		const FLinearColor Root(0.5f, 0.5f, 0.5f, 0.1f);
		// Entry node (Behavior Tree task color).
		const FLinearColor Entry(0.24f, 0.055f, 0.715f);
		// Condition sub-node (Behavior Tree decorator color).
		const FLinearColor Condition(0.0f, 0.07f, 0.4f);
		// Translucent, so each level of nested sub-conditions inside a composite condition is darker than its parent.
		const FLinearColor NestedConditionTint(0.0f, 0.0f, 0.0f, 0.3f);
		const FLinearColor Default(0.15f, 0.15f, 0.15f);
		const FLinearColor Error(1.0f, 0.0f, 0.0f);
	}

	namespace NodeBorder
	{
		const FLinearColor Inactive(0.08f, 0.08f, 0.08f);
		const FLinearColor Root(0.2f, 0.2f, 0.2f, 0.2f);
		const FLinearColor Selected(1.0f, 0.08f, 0.08f);
		const FLinearColor Disconnected(0.0f, 0.0f, 0.0f);
		// PIE debugging: the selector's current entry, and the entries above it.
		const FLinearColor ActiveDebugging(1.0f, 1.0f, 0.0f);
		const FLinearColor InactiveDebugging(0.4f, 0.4f, 0.0f);
	}

	namespace Pin
	{
		const FLinearColor Diff(0.9f, 0.2f, 0.15f);
		const FLinearColor Hover(1.0f, 0.7f, 0.0f);
		const FLinearColor Default(0.02f, 0.02f, 0.02f);
	}

	namespace Action
	{
		const FLinearColor DragMarker(1.0f, 1.0f, 0.2f);
	}
}
