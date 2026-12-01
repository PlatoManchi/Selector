#pragma once

#include "CoreMinimal.h"
#include "AIGraph.h"

#include "SelectorGraph.generated.h"

class UAIGraphNode;
class UEdGraphPin;
class USelectorDataAsset;
class USelectorEntry;
class USelectorGraphNode_Entry;
class USelectorGraphNode_Root;
class USelectorContext;
class USelectorRuntimeInstance;
struct FSelector;

/**
 * A Selector variable chosen for PIE debugging: an object and the name of one of its
 * FSelector properties. Refers to the variable rather than its runtime state, so it can be
 * picked before the first Select creates that state.
 */
struct FSelectorDebugTarget
{
	TWeakObjectPtr<UObject> Owner;
	FName PropertyName;

	bool IsSet() const { return !PropertyName.IsNone(); }

	/** The variable, or null if the owner is gone or no longer has it. */
	const FSelector* ResolveInstance() const;

	/** The variable's runtime state, or null if the owner is gone or it hasn't run Select yet. */
	const USelectorRuntimeInstance* ResolveRuntime() const;

	bool operator==(const FSelectorDebugTarget& Other) const { return Owner == Other.Owner && PropertyName == Other.PropertyName; }
};

/**
 * Editor graph of a USelectorDataAsset, saved in USelectorDataAsset::EdGraph.
 *
 * The graph is the source of truth for the entry tree: UpdateAsset rebuilds Root->Entries and every
 * entry's Entries and Conditions from the nodes, links and sub-nodes. Node instances (entries and
 * conditions) are kept directly outered to the USelectorDataAsset, as AIGraph expects.
 */
UCLASS()
class USelectorGraph : public UAIGraph
{
	GENERATED_BODY()

public:
	USelectorGraph(const FObjectInitializer& ObjectInitializer);

	// ~ UAIGraph Begin
	virtual void UpdateAsset(int32 UpdateFlags = 0) override;
	virtual void OnSubNodeDropped() override;
	// ~ UAIGraph End

	/**
	 * Creates entry and condition nodes for the entries already stored in Root->Entries and lays them
	 * out as a tree under the root node. Used when a graph is created for an asset that has data.
	 */
	void SpawnNodesFromAsset();

	USelectorDataAsset* GetSelector() const;
	USelectorGraphNode_Root* FindRootNode() const;

	/** Node whose NodeInstance is Entry, or null. */
	USelectorGraphNode_Entry* FindEntryNode(const USelectorEntry* Entry) const;

	/** True while a PIE/SIE session runs and NodeInstance is the debug target's current entry. */
	bool IsDebugActive(const UObject* NodeInstance) const;

	/** True while a PIE/SIE session runs and NodeInstance is an ancestor of the debug target's current entry. */
	bool IsOnDebugPath(const UObject* NodeInstance) const;

	/**
	 * Root has no NodeInstance, so it has its own checks. Active while the debug target has no current
	 * entry (before its first Select, or after a reset): its next Select starts at Root.
	 */
	bool IsRootDebugActive() const;

	/** True while the debug target has a current entry: Root is then the start of the path to it. */
	bool IsRootOnDebugPath() const;

	/** True during a play session when the debug target still exists and uses this graph's selector. */
	bool IsDebugTargetValid() const;

	/**
	 * The debug target's own context, or null outside a play session, without a valid debug target,
	 * or before the target's first Select (which creates it).
	 */
	USelectorContext* GetDebugContext() const;

	/** Selector variable whose selection is highlighted during PIE. Set by the asset editor's debug picker. */
	const FSelectorDebugTarget& GetDebugTarget() const { return DebugTarget; }
	void SetDebugTarget(const FSelectorDebugTarget& InTarget) { DebugTarget = InTarget; }

	/**
	 * True while a PIE/SIE session runs. Selector assets are read-only then (every running Selector
	 * Instance shares them) and the graph shows the debug target's selection instead.
	 */
	static bool IsPlaySessionRunning();

	/** Orders an output pin's links by the X position of the linked nodes. Returns true if the order changed. */
	static bool SortChildLinks(UEdGraphPin* OutputPin);

	/**
	 * Broadcast at the end of every UpdateAsset that rebuilt the asset, for example after a condition
	 * was added, removed, moved, pasted or restored by undo. Not saved.
	 */
	FSimpleMulticastDelegate OnAssetUpdated;

private:
	/** Not saved: refers to objects of the current play session. */
	FSelectorDebugTarget DebugTarget;

	/** Current entry of the debug target's runtime state, or null when nothing should be highlighted. */
	const USelectorEntry* GetDebugCurrentEntry() const;

	/** Entry instances linked to Node's output pin, in pin order. */
	static TArray<TObjectPtr<USelectorEntry>> GatherChildEntries(const UAIGraphNode& Node);

	/** Creates nodes for Entries below ParentNode. Leaves take one column each; parents center over their children. */
	void SpawnEntryNodes(UAIGraphNode& ParentNode, const TArray<TObjectPtr<USelectorEntry>>& Entries, int32 Depth, int32& NextLeafColumn);

	/** Moves node instances directly under the USelectorDataAsset and discards entries and conditions no node uses. */
	void UpdateInstanceOwnership(USelectorDataAsset& Selector);
};
