#pragma once

#include "CoreMinimal.h"
#include "Nodes/SelectorGraphNode.h"

#include "SelectorGraphNode_Condition.generated.h"

class UEdGraph;
class UToolMenu;
class USelectorCompositeCondition;
struct FGraphNodeClassData;

/**
 * Sub-node for a USelectorCondition (NodeInstance), shown inside its entry node like a
 * Behavior Tree decorator. Sub-nodes are not in UEdGraph::Nodes; the entry node owns them via SubNodes.
 */
UCLASS()
class USelectorGraphNode_Condition : public USelectorGraphNode
{
	GENERATED_BODY()

public:
	USelectorGraphNode_Condition(const FObjectInitializer& ObjectInitializer);

	/** The node's condition, if it is a composite condition (Any Of, All Of, ...). */
	USelectorCompositeCondition* GetCompositeCondition() const;

	/**
	 * The composite the context menu adds sub-conditions to: the nested composite that was
	 * right-clicked (see SetContextMenuComposite), or else the node's own composite. Null if the node's
	 * condition is not a composite.
	 */
	USelectorCompositeCondition* GetContextMenuComposite() const;

	/** Called by the node widget when a right-click starts on this node. Not saved. */
	void ResetContextMenuComposite() { ContextMenuComposite.Reset(); }

	/**
	 * Called by the node widget when a right-click lands on a nested composite's box. Keeps a composite
	 * that is already set: the innermost box under the mouse is notified first, so it wins.
	 */
	void SetContextMenuComposite(USelectorCompositeCondition* InComposite);

	/**
	 * Adds a new ConditionClass instance to the end of TargetComposite's Conditions array, like the Add
	 * Condition context menu. TargetComposite must be the node's composite or one nested inside it. Transacted.
	 */
	void AddSubCondition(const FGraphNodeClassData& ConditionClass, USelectorCompositeCondition* TargetComposite);

	// ~ UEdGraphNode Begin
	virtual FText GetNodeTitle(ENodeTitleType::Type TitleType) const override;
	virtual void GetNodeContextMenuActions(UToolMenu* Menu, UGraphNodeContextMenuContext* Context) const override;
	// ~ UEdGraphNode End

	// ~ UAIGraphNode Begin
	virtual FText GetDescription() const override;
	// ~ UAIGraphNode End

	// ~ USelectorGraphNode Begin
	virtual FLinearColor GetBackgroundColor() const override;
	virtual FName GetNameIcon() const override;
	// ~ USelectorGraphNode End

private:
	void CreateAddSubConditionSubMenu(UToolMenu* Menu, UEdGraph* Graph) const;

	/** True if Composite is the node's own composite or nested inside it. */
	bool IsOwnOrNestedComposite(const USelectorCompositeCondition* Composite) const;

	/** Nested composite that the last right-click on this node landed on. */
	TWeakObjectPtr<USelectorCompositeCondition> ContextMenuComposite;
};
