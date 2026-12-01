#pragma once

#include "CoreMinimal.h"
#include "EdGraph/EdGraphPin.h"

class USelectorDataAsset;

/**
 * Result pin typing shared by the Selector K2 nodes (UK2Node_SelectorSelect, UK2Node_SelectorForEach).
 * Both output an entry's Result value through a pin typed from the selector asset's ReturnType.
 */
namespace UE::SelectorUncookedOnly
{
	/** First pin in Pins named Name, or null. */
	UEdGraphPin* FindPinIn(const TArray<UEdGraphPin*>& Pins, FName Name);

	/**
	 * Selector asset stored in the default value of the Selector variable that SelectorPin is
	 * connected to, or null if the pin isn't connected to a variable getter or no asset is set.
	 */
	USelectorDataAsset* GetSelectorAsset(const UEdGraphPin* SelectorPin);

	/** Name of the variable whose getter SelectorPin is connected to, or None. */
	FName GetSelectorVariableName(const UEdGraphPin* SelectorPin);

	/** Pin type for the selector's ReturnType, or a wildcard if it can't be resolved. */
	FEdGraphPinType GetResultPinType(const USelectorDataAsset* Selector);

	/**
	 * Result type from the current state: the variable's asset's ReturnType when it resolves,
	 * otherwise the type of the first pin ResultPin is connected to (or a wildcard).
	 */
	FEdGraphPinType ComputeResultPinType(const UEdGraphPin* SelectorPin, const UEdGraphPin& ResultPin);

	/** Sets ResultPin's type, optionally breaking links that no longer fit. Returns true if the type changed. */
	bool SetResultPinType(UEdGraphPin& ResultPin, const FEdGraphPinType& NewType, bool bBreakIncompatibleLinks);
}
