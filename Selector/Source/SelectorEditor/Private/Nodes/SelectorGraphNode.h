#pragma once

#include "CoreMinimal.h"
#include "AIGraphNode.h"

#include "SelectorGraphNode.generated.h"

class USelectorGraph;

/**
 * Base class of every node in a selector graph. Rendered by SGraphNode_Selector in the
 * Behavior Tree style. NodeInstance holds the runtime object the node edits.
 */
UCLASS(Abstract)
class USelectorGraphNode : public UAIGraphNode
{
	GENERATED_BODY()

public:
	USelectorGraphNode(const FObjectInitializer& ObjectInitializer);

	USelectorGraph* GetSelectorGraph() const;

	/** Body color of the node. */
	virtual FLinearColor GetBackgroundColor() const;

	/** FAppStyle brush name of the icon shown before the title. */
	virtual FName GetNameIcon() const;

	/** True for the root node and for nodes whose chain of parents reaches the root node. */
	bool IsConnectedToRoot() const;

	/** Node connected to this node's input pin, if any. */
	USelectorGraphNode* GetParentEntryNode() const;

	// ~ UEdGraphNode Begin
	virtual bool CanCreateUnderSpecifiedSchema(const UEdGraphSchema* DesiredSchema) const override;
	virtual void DestroyNode() override;
	// ~ UEdGraphNode End

	/** Set while the mouse hovers a child's index bubble, so all sibling indices highlight. Not saved. */
	bool bHighlightChildNodeIndices = false;
};
