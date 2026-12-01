#pragma once

#include "CoreMinimal.h"
#include "SelectorTraversalOrder.generated.h"

/** Order in which the entries of a Selector's tree are visited (see FSelector::ForEachResult). */
UENUM(BlueprintType)
enum class ESelectorTraversalOrder : uint8
{
	/** Level by level: all of Root's entries, then all of their children, and so on. Siblings in array order. The default. */
	BreadthFirst UMETA(DisplayName = "Breadth First"),

	/** An entry, then all of its descendants, before its next sibling. Same order Select checks entries. */
	DepthFirst UMETA(DisplayName = "Depth First"),
};
