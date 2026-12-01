#pragma once

#include "CoreMinimal.h"
#include "Nodes/SelectorGraphNode.h"

#include "SelectorGraphNode_Entry.generated.h"

class UEdGraph;
class UToolMenu;
class USelectorEntry;
struct FGraphNodeClassData;

/**
 * Graph node for a USelectorEntry (NodeInstance). Entries linked to its output become the entry's
 * child Entries, ordered left to right; its condition sub-nodes become the entry's Conditions.
 */
UCLASS()
class USelectorGraphNode_Entry : public USelectorGraphNode
{
	GENERATED_BODY()

public:
	USelectorGraphNode_Entry(const FObjectInitializer& ObjectInitializer);

	USelectorEntry* GetEntry() const;

	/** Adds a condition sub-node of ConditionClass, like the Add Condition context menu. Transacted. */
	void AddCondition(const FGraphNodeClassData& ConditionClass);

	/** Deletes ConditionNode, one of this entry's sub-nodes, like deleting it in the graph. Transacted. */
	void RemoveCondition(UAIGraphNode* ConditionNode);

	/** Deletes every condition sub-node in one transaction. */
	void RemoveAllConditions();

	// ~ UEdGraphNode Begin
	virtual void AllocateDefaultPins() override;
	virtual FText GetNodeTitle(ENodeTitleType::Type TitleType) const override;
	virtual void GetNodeContextMenuActions(UToolMenu* Menu, UGraphNodeContextMenuContext* Context) const override;
	// ~ UEdGraphNode End

	// ~ UAIGraphNode Begin
	virtual FText GetDescription() const override;
	virtual void InitializeInstance() override;
	virtual void InsertSubNodeAt(UAIGraphNode* SubNode, int32 DropIndex) override;
	// ~ UAIGraphNode End

	// ~ USelectorGraphNode Begin
	virtual FLinearColor GetBackgroundColor() const override;
	virtual FName GetNameIcon() const override;
	// ~ USelectorGraphNode End

private:
	void CreateAddConditionSubMenu(UToolMenu* Menu, UEdGraph* Graph) const;
};
