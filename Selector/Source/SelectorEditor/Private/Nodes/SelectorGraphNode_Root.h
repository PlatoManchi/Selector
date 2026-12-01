#pragma once

#include "CoreMinimal.h"
#include "Nodes/SelectorGraphNode.h"

#include "SelectorGraphNode_Root.generated.h"

/**
 * Entry point of every selector graph. Entries linked to its output become USelectorDataAsset::Root->Entries.
 * Created automatically by USelectorGraphSchema::CreateDefaultNodesForGraph; it cannot be deleted,
 * copied or duplicated (bIsReadOnly). It has no NodeInstance.
 */
UCLASS()
class USelectorGraphNode_Root : public USelectorGraphNode
{
	GENERATED_BODY()

public:
	USelectorGraphNode_Root(const FObjectInitializer& ObjectInitializer);

	// ~ UEdGraphNode Begin
	virtual void AllocateDefaultPins() override;
	virtual FText GetNodeTitle(ENodeTitleType::Type TitleType) const override;
	virtual FText GetTooltipText() const override;
	// ~ UEdGraphNode End

	// ~ UAIGraphNode Begin
	virtual FText GetDescription() const override;
	virtual bool HasErrors() const override { return false; }
	// ~ UAIGraphNode End

	// ~ USelectorGraphNode Begin
	virtual FLinearColor GetBackgroundColor() const override;
	virtual FName GetNameIcon() const override;
	// ~ USelectorGraphNode End
};
