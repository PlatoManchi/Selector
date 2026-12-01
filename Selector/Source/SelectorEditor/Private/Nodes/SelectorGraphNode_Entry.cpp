#include "Nodes/SelectorGraphNode_Entry.h"

#include "AIGraphTypes.h"
#include "ScopedTransaction.h"
#include "SGraphEditorActionMenuAI.h"
#include "ToolMenu.h"

#include "SelectorDataAsset.h"
#include "SelectorEntry.h"
#include "SelectorGraph.h"
#include "SelectorGraphColors.h"
#include "SelectorGraphSchema.h"
#include "Nodes/SelectorGraphNode_Condition.h"

#define LOCTEXT_NAMESPACE "SelectorGraphNode_Entry"

namespace UE::SelectorEditor::Private
{
	// Long values (containers, object paths) are cut so nodes keep a reasonable width.
	constexpr int32 MaxDescriptionLength = 48;
}

USelectorGraphNode_Entry::USelectorGraphNode_Entry(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	// PostPlacedNewNode creates NodeInstance from ClassData.
	ClassData = FGraphNodeClassData(USelectorEntry::StaticClass(), FString());
}

USelectorEntry* USelectorGraphNode_Entry::GetEntry() const
{
	return Cast<USelectorEntry>(NodeInstance);
}

void USelectorGraphNode_Entry::AllocateDefaultPins()
{
	CreatePin(EGPD_Input, USelectorGraphSchema::PC_Entry, TEXT("In"));
	CreatePin(EGPD_Output, USelectorGraphSchema::PC_Entry, TEXT("Out"));
}

FText USelectorGraphNode_Entry::GetNodeTitle(ENodeTitleType::Type TitleType) const
{
	return LOCTEXT("EntryTitle", "Entry");
}

FText USelectorGraphNode_Entry::GetDescription() const
{
	const USelectorEntry* Entry = GetEntry();
	if (!Entry)
	{
		// Base class explains the missing instance.
		return Super::GetDescription();
	}

	TValueOrError<FString, EPropertyBagResult> Value = Entry->Result.GetValueSerializedString(UE::Selector::ResultValuePropertyName);
	if (Value.HasError())
	{
		return LOCTEXT("NoResult", "Result: (not set)");
	}

	FString ValueString = Value.StealValue();
	if (ValueString.Len() > UE::SelectorEditor::Private::MaxDescriptionLength)
	{
		ValueString = ValueString.Left(UE::SelectorEditor::Private::MaxDescriptionLength) + TEXT("...");
	}
	return FText::Format(LOCTEXT("ResultDescription", "Result: {0}"), FText::FromString(ValueString));
}

void USelectorGraphNode_Entry::AddCondition(const FGraphNodeClassData& ConditionClass)
{
	UEdGraph* OwningGraph = GetGraph();
	if (!OwningGraph)
	{
		return;
	}

	// Same as FAISchemaAction_NewSubNode: AddSubNode opens the transaction, creates the condition
	// instance from ClassData (PostPlacedNewNode) and updates the asset.
	USelectorGraphNode_Condition* ConditionNode = NewObject<USelectorGraphNode_Condition>(OwningGraph);
	ConditionNode->ClassData = ConditionClass;
	AddSubNode(ConditionNode, OwningGraph);
}

void USelectorGraphNode_Entry::RemoveCondition(UAIGraphNode* ConditionNode)
{
	if (!ConditionNode || !SubNodes.Contains(ConditionNode))
	{
		return;
	}

	// Same as FAIGraphEditor::DeleteSelectedNodes. DestroyNode removes the sub-node and updates the asset.
	const FScopedTransaction Transaction(LOCTEXT("RemoveCondition", "Remove Condition"));
	UEdGraph* OwningGraph = GetGraph();
	if (OwningGraph)
	{
		OwningGraph->Modify();
	}
	ConditionNode->Modify();
	ConditionNode->DestroyNode();

	if (OwningGraph)
	{
		OwningGraph->NotifyGraphChanged();
	}
}

void USelectorGraphNode_Entry::RemoveAllConditions()
{
	if (SubNodes.IsEmpty())
	{
		return;
	}

	const FScopedTransaction Transaction(LOCTEXT("RemoveAllConditions", "Remove All Conditions"));
	// DestroyNode removes each sub-node from SubNodes, so iterate a copy.
	const TArray<TObjectPtr<UAIGraphNode>> ConditionNodes = SubNodes;
	for (UAIGraphNode* ConditionNode : ConditionNodes)
	{
		RemoveCondition(ConditionNode);
	}
}

void USelectorGraphNode_Entry::InitializeInstance()
{
	// Called for new nodes and pasted nodes. A pasted entry keeps its value when the type matches.
	USelectorEntry* Entry = GetEntry();
	const UEdGraph* OwningGraph = GetGraph();
	const USelectorDataAsset* Selector = OwningGraph ? Cast<USelectorDataAsset>(OwningGraph->GetOuter()) : nullptr;
	if (Entry && Selector)
	{
		Selector->InitializeEntryResult(*Entry);
	}
}

void USelectorGraphNode_Entry::InsertSubNodeAt(UAIGraphNode* SubNode, int32 DropIndex)
{
	Super::InsertSubNodeAt(SubNode, DropIndex);

	// Dragging a condition within or between entries changes Conditions order or ownership.
	if (UAIGraph* OwningGraph = Cast<UAIGraph>(GetGraph()))
	{
		OwningGraph->UpdateAsset();
	}
}

void USelectorGraphNode_Entry::GetNodeContextMenuActions(UToolMenu* Menu, UGraphNodeContextMenuContext* Context) const
{
	FToolMenuSection& Section = Menu->AddSection(TEXT("SelectorGraphNode_Entry"), LOCTEXT("EntrySection", "Entry"));
	Section.AddSubMenu(
		TEXT("AddCondition"),
		LOCTEXT("AddCondition", "Add Condition..."),
		LOCTEXT("AddConditionTooltip", "Adds a condition to this entry. All conditions must pass for the entry to be selected."),
		FNewToolMenuDelegate::CreateUObject(this, &USelectorGraphNode_Entry::CreateAddConditionSubMenu, const_cast<UEdGraph*>(Context->Graph.Get()))
	);
}

void USelectorGraphNode_Entry::CreateAddConditionSubMenu(UToolMenu* Menu, UEdGraph* Graph) const
{
	TSharedRef<SGraphEditorActionMenuAI> Widget =
		SNew(SGraphEditorActionMenuAI)
		.GraphObj(Graph)
		.GraphNode(const_cast<USelectorGraphNode_Entry*>(this))
		.AutoExpandActionMenu(true);

	Menu->AddMenuEntry(TEXT("Section"), FToolMenuEntry::InitWidget(TEXT("Widget"), Widget, FText(), true));
}

FLinearColor USelectorGraphNode_Entry::GetBackgroundColor() const
{
	// Same look with or without child entries.
	return SelectorGraphColors::NodeBody::Entry;
}

FName USelectorGraphNode_Entry::GetNameIcon() const
{
	return TEXT("BTEditor.Graph.BTNode.Task.Icon");
}

#undef LOCTEXT_NAMESPACE
