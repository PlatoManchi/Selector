#include "SelectorGraph.h"

#include "EdGraph/EdGraphPin.h"
#include "Editor.h"
#include "UObject/Package.h"
#include "UObject/UObjectHash.h"

#include "SelectorDataAsset.h"
#include "Selector.h"
#include "SelectorRuntimeInstance.h"
#include "SelectorCondition.h"
#include "SelectorEntry.h"
#include "SelectorGraphSchema.h"
#include "SelectorRoot.h"
#include "Nodes/SelectorGraphNode_Condition.h"
#include "Nodes/SelectorGraphNode_Entry.h"
#include "Nodes/SelectorGraphNode_Root.h"

namespace UE::SelectorEditor::Private
{
	// Spacing used by SpawnNodesFromAsset.
	constexpr int32 ColumnWidth = 300;
	constexpr int32 RowHeight = 200;
}

USelectorGraph::USelectorGraph(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	Schema = USelectorGraphSchema::StaticClass();
}

USelectorDataAsset* USelectorGraph::GetSelector() const
{
	return Cast<USelectorDataAsset>(GetOuter());
}

bool USelectorGraph::IsPlaySessionRunning()
{
	return GEditor && (GEditor->PlayWorld != nullptr || GEditor->bIsSimulatingInEditor);
}

namespace UE::SelectorEditor::Private
{
	// Collects the entries from Entries down to Target (Target excluded). Returns false if Target isn't below Entries.
	static bool FindPathToEntry(const TArray<TObjectPtr<USelectorEntry>>& Entries, const USelectorEntry* Target, TArray<const USelectorEntry*>& OutPath)
	{
		for (const TObjectPtr<USelectorEntry>& Entry : Entries)
		{
			if (!Entry)
			{
				continue;
			}
			if (Entry == Target)
			{
				return true;
			}
			OutPath.Push(Entry.Get());
			if (FindPathToEntry(Entry->Entries, Target, OutPath))
			{
				return true;
			}
			OutPath.Pop(EAllowShrinking::No);
		}
		return false;
	}
}

const FSelector* FSelectorDebugTarget::ResolveInstance() const
{
	const UObject* OwnerObject = Owner.Get();
	const FStructProperty* Property = OwnerObject && !PropertyName.IsNone() ? FindFProperty<FStructProperty>(OwnerObject->GetClass(), PropertyName) : nullptr;
	if (!Property || Property->Struct != FSelector::StaticStruct())
	{
		return nullptr;
	}
	return Property->ContainerPtrToValuePtr<FSelector>(OwnerObject);
}

const USelectorRuntimeInstance* FSelectorDebugTarget::ResolveRuntime() const
{
	const FSelector* Instance = ResolveInstance();
	return Instance ? Instance->GetRuntime() : nullptr;
}

bool USelectorGraph::IsDebugTargetValid() const
{
	if (!IsPlaySessionRunning())
	{
		return false;
	}
	const FSelector* Instance = DebugTarget.ResolveInstance();
	return Instance && Instance->Asset == GetSelector();
}

USelectorContext* USelectorGraph::GetDebugContext() const
{
	if (!IsDebugTargetValid())
	{
		return nullptr;
	}

	// The runtime may be left over from another asset if the variable's Selector was changed during play.
	const USelectorRuntimeInstance* Runtime = DebugTarget.ResolveRuntime();
	return Runtime && Runtime->GetAsset() == GetSelector() ? Runtime->GetContext() : nullptr;
}

bool USelectorGraph::IsRootDebugActive() const
{
	return IsDebugTargetValid() && !GetDebugCurrentEntry();
}

bool USelectorGraph::IsRootOnDebugPath() const
{
	return GetDebugCurrentEntry() != nullptr;
}

const USelectorEntry* USelectorGraph::GetDebugCurrentEntry() const
{
	if (!IsDebugTargetValid())
	{
		return nullptr;
	}

	// The runtime may be left over from another asset if the variable's Selector was changed during play.
	const USelectorRuntimeInstance* Runtime = DebugTarget.ResolveRuntime();
	return Runtime && Runtime->GetAsset() == GetSelector() ? Runtime->GetCurrentEntry() : nullptr;
}

bool USelectorGraph::IsDebugActive(const UObject* NodeInstance) const
{
	return NodeInstance && GetDebugCurrentEntry() == NodeInstance;
}

bool USelectorGraph::IsOnDebugPath(const UObject* NodeInstance) const
{
	const USelectorDataAsset* Selector = GetSelector();
	if (!NodeInstance || !Selector || !Selector->GetRoot())
	{
		return false;
	}

	const USelectorEntry* CurrentEntry = GetDebugCurrentEntry();
	if (!CurrentEntry)
	{
		return false;
	}

	// Called per node per frame; trees are small, so a walk is cheaper than caching and invalidating.
	TArray<const USelectorEntry*> Path;
	return UE::SelectorEditor::Private::FindPathToEntry(Selector->GetRoot()->Entries, CurrentEntry, Path)
		&& Path.Contains(NodeInstance);
}

USelectorGraphNode_Root* USelectorGraph::FindRootNode() const
{
	for (UEdGraphNode* Node : Nodes)
	{
		if (USelectorGraphNode_Root* RootNode = Cast<USelectorGraphNode_Root>(Node))
		{
			return RootNode;
		}
	}
	return nullptr;
}

USelectorGraphNode_Entry* USelectorGraph::FindEntryNode(const USelectorEntry* Entry) const
{
	if (!Entry)
	{
		return nullptr;
	}

	for (UEdGraphNode* Node : Nodes)
	{
		USelectorGraphNode_Entry* EntryNode = Cast<USelectorGraphNode_Entry>(Node);
		if (EntryNode && EntryNode->NodeInstance == Entry)
		{
			return EntryNode;
		}
	}
	return nullptr;
}

bool USelectorGraph::SortChildLinks(UEdGraphPin* OutputPin)
{
	if (!OutputPin || OutputPin->LinkedTo.Num() < 2)
	{
		return false;
	}

	TArray<UEdGraphPin*> SortedLinks = OutputPin->LinkedTo;
	SortedLinks.StableSort([](const UEdGraphPin& A, const UEdGraphPin& B)
	{
		return A.GetOwningNode()->NodePosX < B.GetOwningNode()->NodePosX;
	});

	if (SortedLinks == OutputPin->LinkedTo)
	{
		return false;
	}

	OutputPin->LinkedTo = MoveTemp(SortedLinks);
	return true;
}

TArray<TObjectPtr<USelectorEntry>> USelectorGraph::GatherChildEntries(const UAIGraphNode& Node)
{
	TArray<TObjectPtr<USelectorEntry>> ChildEntries;

	UEdGraphPin* OutputPin = Node.GetOutputPin();
	if (!OutputPin)
	{
		return ChildEntries;
	}

	// Sibling order is evaluation order, and the user sees it as left to right.
	SortChildLinks(OutputPin);

	for (const UEdGraphPin* LinkedPin : OutputPin->LinkedTo)
	{
		const USelectorGraphNode_Entry* ChildNode = LinkedPin ? Cast<USelectorGraphNode_Entry>(LinkedPin->GetOwningNode()) : nullptr;
		if (USelectorEntry* ChildEntry = ChildNode ? ChildNode->GetEntry() : nullptr)
		{
			ChildEntries.Add(ChildEntry);
		}
	}
	return ChildEntries;
}

void USelectorGraph::UpdateAsset(int32 UpdateFlags)
{
	if (IsLocked())
	{
		return;
	}

	USelectorDataAsset* Selector = GetSelector();
	USelectorRoot* Root = Selector ? Selector->GetRoot() : nullptr;
	if (!Root)
	{
		return;
	}

	// Not recorded in transactions: PostUndo/PostRedo call UpdateAsset again, so the data is always
	// rebuilt from the restored graph.
	for (UEdGraphNode* Node : Nodes)
	{
		UAIGraphNode* AINode = Cast<UAIGraphNode>(Node);
		if (!AINode)
		{
			// Comment nodes.
			continue;
		}

		// ParentNode is transient; restore it after load, undo and paste.
		for (UAIGraphNode* SubNode : AINode->SubNodes)
		{
			if (SubNode)
			{
				SubNode->ParentNode = AINode;
			}
		}

		if (AINode->IsA<USelectorGraphNode_Root>())
		{
			Root->Entries = GatherChildEntries(*AINode);
		}
		else if (USelectorGraphNode_Entry* EntryNode = Cast<USelectorGraphNode_Entry>(AINode))
		{
			USelectorEntry* Entry = EntryNode->GetEntry();
			if (!Entry)
			{
				continue;
			}

			// Unconnected branches are kept up to date too, so reconnecting them needs no extra work.
			Entry->Entries = GatherChildEntries(*EntryNode);

			Entry->Conditions.Reset();
			for (const UAIGraphNode* SubNode : EntryNode->SubNodes)
			{
				if (USelectorCondition* Condition = SubNode ? Cast<USelectorCondition>(SubNode->NodeInstance) : nullptr)
				{
					Entry->Conditions.Add(Condition);
				}
			}
		}
	}

	UpdateInstanceOwnership(*Selector);

	OnAssetUpdated.Broadcast();
}

void USelectorGraph::UpdateInstanceOwnership(USelectorDataAsset& Selector)
{
	TSet<UObject*> NodeInstances;
	CollectAllNodeInstances(NodeInstances);
	NodeInstances.Remove(nullptr);

	// Entries created by older versions are outered to their parent entry or to Root. Flatten them so
	// that discarding an orphaned entry below can never take a still-used child along with it.
	for (UObject* Instance : NodeInstances)
	{
		if (Instance->GetOuter() != &Selector)
		{
			Instance->Rename(nullptr, &Selector, REN_DontCreateRedirectors | REN_DoNotDirty);
		}
	}

	// UAIGraph::RemoveOrphanedNodes is not used: it would also discard Root and Context, which no node
	// references. Only entries and conditions belong to nodes. Objects nested inside a condition are
	// not direct inners, so they stay with their condition.
	TArray<UObject*> DirectInners;
	GetObjectsWithOuter(&Selector, DirectInners, EGetObjectsFlags::None);
	for (UObject* Inner : DirectInners)
	{
		const bool bIsNodeInstanceType = Inner->IsA<USelectorEntry>() || Inner->IsA<USelectorCondition>();
		if (bIsNodeInstanceType && !NodeInstances.Contains(Inner))
		{
			// Same as UAIGraph::RemoveOrphanedNodes. Undo restores ownership through UAIGraphNode::PostEditUndo.
			Inner->SetFlags(RF_Transient);
			Inner->Rename(nullptr, GetTransientPackage(), REN_DontCreateRedirectors | REN_NonTransactional | REN_DoNotDirty);
		}
	}
}

void USelectorGraph::OnSubNodeDropped()
{
	Super::OnSubNodeDropped();
	UpdateAsset();
}

void USelectorGraph::SpawnNodesFromAsset()
{
	const USelectorDataAsset* Selector = GetSelector();
	const USelectorRoot* Root = Selector ? Selector->GetRoot() : nullptr;
	USelectorGraphNode_Root* RootNode = FindRootNode();
	if (!Root || !RootNode)
	{
		return;
	}

	LockUpdates();

	int32 NextLeafColumn = 0;
	SpawnEntryNodes(*RootNode, Root->Entries, /*Depth*/ 1, NextLeafColumn);

	if (NextLeafColumn > 0)
	{
		RootNode->NodePosX = FMath::RoundToInt((NextLeafColumn - 1) * 0.5f * UE::SelectorEditor::Private::ColumnWidth);
		RootNode->NodePosY = 0;
	}

	// Runs UpdateAsset.
	UnlockUpdates();
}

void USelectorGraph::SpawnEntryNodes(UAIGraphNode& ParentNode, const TArray<TObjectPtr<USelectorEntry>>& Entries, int32 Depth, int32& NextLeafColumn)
{
	UEdGraphPin* ParentOutputPin = ParentNode.GetOutputPin();
	check(ParentOutputPin);

	for (USelectorEntry* Entry : Entries)
	{
		if (!Entry)
		{
			continue;
		}

		FGraphNodeCreator<USelectorGraphNode_Entry> NodeCreator(*this);
		USelectorGraphNode_Entry* EntryNode = NodeCreator.CreateNode(/*bSelectNewNode*/ false);
		// Set before Finalize so PostPlacedNewNode keeps this instance instead of creating one.
		EntryNode->NodeInstance = Entry;
		NodeCreator.Finalize();
		EntryNode->UpdateNodeClassData();

		for (USelectorCondition* Condition : Entry->Conditions)
		{
			if (!Condition)
			{
				continue;
			}

			USelectorGraphNode_Condition* ConditionNode = NewObject<USelectorGraphNode_Condition>(this, NAME_None, RF_Transactional);
			ConditionNode->NodeInstance = Condition;
			ConditionNode->UpdateNodeClassData();
			ConditionNode->CreateNewGuid();
			ConditionNode->AllocateDefaultPins();
			ConditionNode->ParentNode = EntryNode;
			EntryNode->SubNodes.Add(ConditionNode);
		}

		const int32 FirstColumn = NextLeafColumn;
		SpawnEntryNodes(*EntryNode, Entry->Entries, Depth + 1, NextLeafColumn);
		if (NextLeafColumn == FirstColumn)
		{
			// Leaf entry.
			++NextLeafColumn;
		}

		const float CenterColumn = (FirstColumn + NextLeafColumn - 1) * 0.5f;
		EntryNode->NodePosX = FMath::RoundToInt(CenterColumn * UE::SelectorEditor::Private::ColumnWidth);
		EntryNode->NodePosY = Depth * UE::SelectorEditor::Private::RowHeight;

		// Siblings are placed left to right in array order, so sorting links by X keeps that order.
		ParentOutputPin->MakeLinkTo(EntryNode->GetInputPin());
	}
}
