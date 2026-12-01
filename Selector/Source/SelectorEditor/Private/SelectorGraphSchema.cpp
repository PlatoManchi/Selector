#include "SelectorGraphSchema.h"

#include "EdGraph/EdGraph.h"
#include "EdGraph/EdGraphPin.h"
#include "Modules/ModuleManager.h"

#include "SelectorCompositeConditions.h"
#include "SelectorCondition.h"
#include "SelectorEditorModule.h"
#include "Nodes/SelectorGraphNode_Condition.h"
#include "Nodes/SelectorGraphNode_Entry.h"
#include "Nodes/SelectorGraphNode_Root.h"

#define LOCTEXT_NAMESPACE "SelectorGraphSchema"

const FName USelectorGraphSchema::PC_Entry(TEXT("SelectorEntry"));

namespace UE::SelectorEditor::Private
{
	/** Adds a sub-condition of ClassData to TargetComposite: a composite condition node's composite or one nested in it. */
	struct FSelectorSchemaAction_AddSubCondition : public FEdGraphSchemaAction
	{
		TWeakObjectPtr<USelectorGraphNode_Condition> ConditionNode;
		TWeakObjectPtr<USelectorCompositeCondition> TargetComposite;
		FGraphNodeClassData ClassData;

		using FEdGraphSchemaAction::FEdGraphSchemaAction;

		virtual UEdGraphNode* PerformAction(UEdGraph* ParentGraph, UEdGraphPin* FromPin, const FVector2f& Location, bool bSelectNewNode = true) override
		{
			if (USelectorGraphNode_Condition* Node = ConditionNode.Get())
			{
				Node->AddSubCondition(ClassData, TargetComposite.Get());
			}
			// No graph node is created; the sub-condition lives inside the composite condition.
			return nullptr;
		}
	};

	/** True if Candidate is Node or one of Node's parents. */
	static bool IsSelfOrAncestor(const UEdGraphNode* Candidate, const UEdGraphNode* Node)
	{
		TSet<const UEdGraphNode*> Visited;
		while (Node && !Visited.Contains(Node))
		{
			if (Node == Candidate)
			{
				return true;
			}
			Visited.Add(Node);

			const USelectorGraphNode* SelectorNode = Cast<USelectorGraphNode>(Node);
			Node = SelectorNode ? SelectorNode->GetParentEntryNode() : nullptr;
		}
		return false;
	}
}

USelectorGraphSchema::USelectorGraphSchema(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

void USelectorGraphSchema::CreateDefaultNodesForGraph(UEdGraph& Graph) const
{
	FGraphNodeCreator<USelectorGraphNode_Root> NodeCreator(Graph);
	USelectorGraphNode_Root* RootNode = NodeCreator.CreateNode(false);
	NodeCreator.Finalize();
	SetNodeMetaData(RootNode, FNodeMetadata::DefaultGraphNode);
}

void USelectorGraphSchema::GetGraphContextActions(FGraphContextMenuBuilder& ContextMenuBuilder) const
{
	USelectorGraphNode_Entry* NodeTemplate = NewObject<USelectorGraphNode_Entry>(ContextMenuBuilder.OwnerOfTemporaries);

	TSharedPtr<FAISchemaAction_NewNode> AddEntryAction = AddNewNodeAction(
		ContextMenuBuilder,
		LOCTEXT("EntriesCategory", "Entries"),
		LOCTEXT("NewEntry", "Entry"),
		LOCTEXT("NewEntryTooltip", "Adds an entry. An entry is selected when all its conditions pass; a passing child entry overrides its parent.")
	);
	AddEntryAction->NodeTemplate = NodeTemplate;
}

const FPinConnectionResponse USelectorGraphSchema::CanCreateConnection(const UEdGraphPin* A, const UEdGraphPin* B) const
{
	if (A == nullptr || B == nullptr)
	{
		return FPinConnectionResponse(CONNECT_RESPONSE_DISALLOW, LOCTEXT("NeedTwoPins", "Need 2 pins."));
	}

	if (A->GetOwningNode() == B->GetOwningNode())
	{
		return FPinConnectionResponse(CONNECT_RESPONSE_DISALLOW, LOCTEXT("SameNode", "Both are on the same node."));
	}

	if (A->Direction == B->Direction)
	{
		return FPinConnectionResponse(CONNECT_RESPONSE_DISALLOW, LOCTEXT("SameDirection", "Inputs can only connect to outputs."));
	}

	const UEdGraphPin* OutputPin = (A->Direction == EGPD_Output) ? A : B;
	const UEdGraphPin* InputPin = (A->Direction == EGPD_Output) ? B : A;

	// The runtime walks the tree recursively, so a loop would never end.
	if (UE::SelectorEditor::Private::IsSelfOrAncestor(InputPin->GetOwningNode(), OutputPin->GetOwningNode()))
	{
		return FPinConnectionResponse(CONNECT_RESPONSE_DISALLOW, LOCTEXT("Cycle", "An entry can't be a child of its own descendant."));
	}

	// An entry has exactly one parent: connecting a new one replaces the old link.
	if (InputPin->LinkedTo.Num() > 0)
	{
		return FPinConnectionResponse(InputPin == A ? CONNECT_RESPONSE_BREAK_OTHERS_A : CONNECT_RESPONSE_BREAK_OTHERS_B,
			LOCTEXT("ReplaceParent", "Replace the current parent."));
	}

	return FPinConnectionResponse(CONNECT_RESPONSE_MAKE, FText::GetEmpty());
}

const FPinConnectionResponse USelectorGraphSchema::CanMergeNodes(const UEdGraphNode* A, const UEdGraphNode* B) const
{
	if (A == B)
	{
		return FPinConnectionResponse(CONNECT_RESPONSE_DISALLOW, LOCTEXT("SameNodeMerge", "Both are the same node."));
	}

	// A dragged condition can be dropped onto an entry or onto another condition (to reorder).
	const bool bIsConditionDropped = A->IsA<USelectorGraphNode_Condition>();
	const bool bIsValidTarget = B->IsA<USelectorGraphNode_Entry>() || B->IsA<USelectorGraphNode_Condition>();
	if (bIsConditionDropped && bIsValidTarget)
	{
		return FPinConnectionResponse(CONNECT_RESPONSE_MAKE, FText::GetEmpty());
	}

	return FPinConnectionResponse(CONNECT_RESPONSE_DISALLOW, FText::GetEmpty());
}

void USelectorGraphSchema::GetGraphNodeContextActions(FGraphContextMenuBuilder& ContextMenuBuilder, int32 SubNodeFlags) const
{
	USelectorGraphNode_Condition* ConditionNode = ContextMenuBuilder.SelectedObjects.Num() > 0
		? Cast<USelectorGraphNode_Condition>(ContextMenuBuilder.SelectedObjects[0])
		: nullptr;
	USelectorCompositeCondition* TargetComposite = ConditionNode ? ConditionNode->GetContextMenuComposite() : nullptr;
	if (!TargetComposite)
	{
		// Entry nodes: actions that create condition sub-nodes.
		Super::GetGraphNodeContextActions(ContextMenuBuilder, SubNodeFlags);
		return;
	}

	// Same classes, names, categories and tooltips as an entry's Add Condition menu.
	TArray<FGraphNodeClassData> ConditionClasses;
	UClass* GraphNodeClass = nullptr;
	GetSubNodeClasses(SubNodeFlags, ConditionClasses, GraphNodeClass);

	for (const FGraphNodeClassData& ConditionClass : ConditionClasses)
	{
		const FText NodeTypeName = FText::FromString(FName::NameToDisplayString(ConditionClass.ToString(), false));
		TSharedPtr<UE::SelectorEditor::Private::FSelectorSchemaAction_AddSubCondition> Action =
			MakeShared<UE::SelectorEditor::Private::FSelectorSchemaAction_AddSubCondition>(ConditionClass.GetCategory(), NodeTypeName, ConditionClass.GetTooltip(), /*Grouping*/ 0);
		Action->ConditionNode = ConditionNode;
		Action->TargetComposite = TargetComposite;
		Action->ClassData = ConditionClass;
		ContextMenuBuilder.AddAction(Action);
	}
}

void USelectorGraphSchema::GetSubNodeClasses(int32 SubNodeFlags, TArray<FGraphNodeClassData>& ClassData, UClass*& GraphNodeClass) const
{
	FSelectorEditorModule& EditorModule = FModuleManager::GetModuleChecked<FSelectorEditorModule>(TEXT("SelectorEditor"));
	EditorModule.GetConditionClassCache().GatherClasses(USelectorCondition::StaticClass(), ClassData);
	GraphNodeClass = USelectorGraphNode_Condition::StaticClass();
}

#undef LOCTEXT_NAMESPACE
