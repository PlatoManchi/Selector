#pragma once

#include "CoreMinimal.h"
#include "AIGraphSchema.h"

#include "SelectorGraphSchema.generated.h"

/**
 * Schema of USelectorGraph. Built on UAIGraphSchema for the Behavior Tree style connections and
 * node actions (delete, copy, sub-node menus).
 */
UCLASS()
class USelectorGraphSchema : public UAIGraphSchema
{
	GENERATED_BODY()

public:
	/** Pin category used by root and entry pins. */
	static const FName PC_Entry;

	USelectorGraphSchema(const FObjectInitializer& ObjectInitializer);

	// ~ UEdGraphSchema Begin
	virtual void CreateDefaultNodesForGraph(UEdGraph& Graph) const override;
	virtual void GetGraphContextActions(FGraphContextMenuBuilder& ContextMenuBuilder) const override;
	virtual const FPinConnectionResponse CanCreateConnection(const UEdGraphPin* A, const UEdGraphPin* B) const override;
	virtual const FPinConnectionResponse CanMergeNodes(const UEdGraphNode* A, const UEdGraphNode* B) const override;
	// ~ UEdGraphSchema End

	// ~ UAIGraphSchema Begin
	/** For a composite condition node, offers actions that add sub-conditions instead of sub-nodes. */
	virtual void GetGraphNodeContextActions(FGraphContextMenuBuilder& ContextMenuBuilder, int32 SubNodeFlags) const override;
	virtual void GetSubNodeClasses(int32 SubNodeFlags, TArray<FGraphNodeClassData>& ClassData, UClass*& GraphNodeClass) const override;
	// ~ UAIGraphSchema End
};
