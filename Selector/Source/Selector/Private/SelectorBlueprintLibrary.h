#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"

#include "Selector.h"

#include "SelectorBlueprintLibrary.generated.h"

class USelectorContext;

UCLASS()
class USelectorBlueprintLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	/**
	 * Runs Instance's selector asset and copies the matched entry's Result value into Value.
	 * Value is a wildcard whose type is set by the "Select" K2 node (UK2Node_SelectorSelect)
	 * from the selector's ReturnType. Returns false (and resets Value to its default) when
	 * nothing matched or the types don't line up. Owner holds Instance (self by default).
	 */
	UFUNCTION(BlueprintCallable, CustomThunk, Category = "Selector", meta = (CustomStructureParam = "Value", BlueprintInternalUseOnly = "true", DefaultToSelf = "Owner"))
	static bool SelectValue(UPARAM(ref) FSelector& Instance, UObject* Owner, bool bShouldGatherContextData, int32& Value);

	/** Native implementation used by the thunk. ValueProperty/ValuePtr describe the wildcard output. */
	static bool Generic_SelectValue(FSelector& Instance, UObject* Owner, bool bShouldGatherContextData, const FProperty* ValueProperty, void* ValuePtr);

	/**
	 * Number of entries in Instance's asset, in the order FSelector::ForEachResult visits them.
	 * Used by the "For Each Selector Result" K2 node (UK2Node_SelectorForEach).
	 */
	UFUNCTION(BlueprintPure, Category = "Selector", meta = (BlueprintInternalUseOnly = "true"))
	static int32 GetSelectorResultCount(UPARAM(ref) FSelector& Instance);

	/**
	 * Copies the Result value of the entry at Index (in FSelector::ForEachResult order for Order) into Value.
	 * Value is a wildcard typed by UK2Node_SelectorForEach. Returns false (and resets Value) when
	 * Index is out of range or the types don't line up. Doesn't evaluate conditions or change the selection.
	 */
	UFUNCTION(BlueprintCallable, CustomThunk, Category = "Selector", meta = (CustomStructureParam = "Value", BlueprintInternalUseOnly = "true"))
	static bool GetSelectorResultAt(UPARAM(ref) FSelector& Instance, int32 Index, ESelectorTraversalOrder Order, int32& Value);

	/** Native implementation used by the thunk. ValueProperty/ValuePtr describe the wildcard output. */
	static bool Generic_GetSelectorResultAt(const FSelector& Instance, int32 Index, ESelectorTraversalOrder Order, const FProperty* ValueProperty, void* ValuePtr);

	/** The selector's own context, created if needed so it can be filled before the first Select. */
	UFUNCTION(BlueprintCallable, Category = "Selector", meta = (DefaultToSelf = "Owner", HidePin = "Owner"))
	static USelectorContext* GetSelectorContext(UPARAM(ref) FSelector& Instance, UObject* Owner);

	/** Clears the selector's selection so the next Select searches from Root again. */
	UFUNCTION(BlueprintCallable, Category = "Selector")
	static void ResetSelector(UPARAM(ref) FSelector& Instance);

	/** Sets the object the selector's context gathers data from (the object holding the selector by default). */
	UFUNCTION(BlueprintCallable, Category = "Selector", meta = (DefaultToSelf = "Owner", HidePin = "Owner"))
	static void SetSelectorOwningObject(UPARAM(ref) FSelector& Instance, UObject* Owner, UObject* OwningObject);

private:
	DECLARE_FUNCTION(execSelectValue);
	DECLARE_FUNCTION(execGetSelectorResultAt);
};
