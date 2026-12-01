#pragma once

#include "CoreMinimal.h"
#include "K2Node.h"
#include "EdGraph/EdGraphPin.h"
#include "K2Node_SelectorSelect.generated.h"

class USelectorDataAsset;

/**
 * Runs a Selector (FSelector, passed by reference) and outputs the matched entry's
 * Result as a typed pin.
 *
 * The Result pin type is taken from the ReturnType of the asset set as the default value of the
 * connected Selector variable. When that can't be resolved, the type is inferred from what
 * the Result pin connects to, and a mismatch at runtime gives Found = false. Expands to a call to
 * USelectorBlueprintLibrary::SelectValue with its wildcard output typed to match.
 */
UCLASS()
class UK2Node_SelectorSelect : public UK2Node
{
	GENERATED_BODY()

public:
	// ~ UEdGraphNode Begin
	virtual void AllocateDefaultPins() override;
	virtual FText GetNodeTitle(ENodeTitleType::Type TitleType) const override;
	virtual FText GetTooltipText() const override;
	virtual FSlateIcon GetIconAndTint(FLinearColor& OutColor) const override;
	virtual void PinDefaultValueChanged(UEdGraphPin* Pin) override;
	virtual void GetPinHoverText(const UEdGraphPin& Pin, FString& HoverTextOut) const override;
	// ~ UEdGraphNode End

	// ~ UK2Node Begin
	virtual void ReallocatePinsDuringReconstruction(TArray<UEdGraphPin*>& OldPins) override;
	virtual void PostReconstructNode() override;
	virtual void NotifyPinConnectionListChanged(UEdGraphPin* Pin) override;
	virtual void PreloadRequiredAssets() override;
	virtual void EarlyValidation(FCompilerResultsLog& MessageLog) const override;
	virtual void ExpandNode(FKismetCompilerContext& CompilerContext, UEdGraph* SourceGraph) override;
	virtual void GetMenuActions(FBlueprintActionDatabaseRegistrar& ActionRegistrar) const override;
	virtual FText GetMenuCategory() const override;
	// ~ UK2Node End

	UEdGraphPin* GetSelectorPin(const TArray<UEdGraphPin*>* InPinsToSearch = nullptr) const;
	UEdGraphPin* GetGatherContextDataPin() const;
	UEdGraphPin* GetFoundPin() const;
	UEdGraphPin* GetResultPin() const;

	/**
	 * Re-reads the asset set as the Selector variable's default value and updates the Result pin type and
	 * title. Called when that default changes and before the Blueprint compiles, since neither rebuilds the
	 * node. Links that no longer fit are kept so the compiler reports them instead of them silently disappearing.
	 */
	void RefreshFromSelectorDefaults();

private:
	/** Sets the Result pin's type, optionally breaking links that no longer fit. */
	void RefreshResultPinType(bool bBreakIncompatibleLinks);

	FNodeTextCache CachedNodeTitle;
};
