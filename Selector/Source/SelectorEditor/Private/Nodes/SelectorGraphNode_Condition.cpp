#include "Nodes/SelectorGraphNode_Condition.h"

#include "AIGraphTypes.h"
#include "EdGraph/EdGraph.h"
#include "ScopedTransaction.h"
#include "SGraphEditorActionMenuAI.h"
#include "ToolMenu.h"

#include "SelectorCompositeConditions.h"
#include "SelectorGraphColors.h"

#define LOCTEXT_NAMESPACE "SelectorGraphNode_Condition"

USelectorGraphNode_Condition::USelectorGraphNode_Condition(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	bIsSubNode = true;
}

USelectorCompositeCondition* USelectorGraphNode_Condition::GetCompositeCondition() const
{
	return Cast<USelectorCompositeCondition>(NodeInstance);
}

bool USelectorGraphNode_Condition::IsOwnOrNestedComposite(const USelectorCompositeCondition* Composite) const
{
	// Sub-conditions are outered to the composite that holds them, so nested ones are inside the node's instance.
	const USelectorCompositeCondition* OwnComposite = GetCompositeCondition();
	return Composite && OwnComposite && (Composite == OwnComposite || Composite->IsIn(OwnComposite));
}

USelectorCompositeCondition* USelectorGraphNode_Condition::GetContextMenuComposite() const
{
	USelectorCompositeCondition* NestedComposite = ContextMenuComposite.Get();
	return IsOwnOrNestedComposite(NestedComposite) ? NestedComposite : GetCompositeCondition();
}

void USelectorGraphNode_Condition::SetContextMenuComposite(USelectorCompositeCondition* InComposite)
{
	if (!ContextMenuComposite.IsValid())
	{
		ContextMenuComposite = InComposite;
	}
}

void USelectorGraphNode_Condition::AddSubCondition(const FGraphNodeClassData& ConditionClass, USelectorCompositeCondition* TargetComposite)
{
	if (!IsOwnOrNestedComposite(TargetComposite))
	{
		return;
	}
	USelectorCompositeCondition* Composite = TargetComposite;

	// GetClass loads the class if needed (Blueprint conditions that aren't loaded yet), so it isn't const.
	FGraphNodeClassData ClassData = ConditionClass;
	UClass* Class = ClassData.GetClass(/*bSilent*/ true);
	if (!Class || !Class->IsChildOf(USelectorCondition::StaticClass()) || Class->HasAnyClassFlags(CLASS_Abstract))
	{
		return;
	}

	FProperty* ConditionsProperty = FindFProperty<FProperty>(USelectorCompositeCondition::StaticClass(), GET_MEMBER_NAME_CHECKED(USelectorCompositeCondition, Conditions));
	check(ConditionsProperty);

	const FScopedTransaction Transaction(LOCTEXT("AddSubCondition", "Add Condition"));

	// PreEditChange calls Modify, so the array is recorded for undo.
	Composite->PreEditChange(ConditionsProperty);

	// Outered to the composite, like an instanced element added in the Details panel. Nested
	// objects stay with their condition when the graph updates instance ownership.
	USelectorCondition* NewCondition = NewObject<USelectorCondition>(Composite, Class, NAME_None, RF_Transactional);
	Composite->Conditions.Add(NewCondition);

	// Lets open Details panels refresh their view of the array.
	FPropertyChangedEvent ChangedEvent(ConditionsProperty, EPropertyChangeType::ArrayAdd);
	Composite->PostEditChangeProperty(ChangedEvent);

	// Rebuilds the node widgets, so the new sub-condition appears in the node.
	if (UEdGraph* OwningGraph = GetGraph())
	{
		OwningGraph->NotifyGraphChanged();
	}
}

FText USelectorGraphNode_Condition::GetNodeTitle(ENodeTitleType::Type TitleType) const
{
	if (NodeInstance)
	{
		return NodeInstance->GetClass()->GetDisplayNameText();
	}

	FString StoredClassName = ClassData.GetClassName();
	StoredClassName.RemoveFromEnd(TEXT("_C"));
	return FText::FromString(FName::NameToDisplayString(StoredClassName, false));
}

void USelectorGraphNode_Condition::GetNodeContextMenuActions(UToolMenu* Menu, UGraphNodeContextMenuContext* Context) const
{
	const USelectorCompositeCondition* TargetComposite = GetContextMenuComposite();
	if (!TargetComposite || !Context)
	{
		return;
	}

	// Name the composite, so it's clear which level of a nested composite the condition goes into.
	const FText TargetName = TargetComposite->GetClass()->GetDisplayNameText();
	const bool bIsNested = TargetComposite != GetCompositeCondition();

	FToolMenuSection& Section = Menu->AddSection(TEXT("SelectorGraphNode_Condition"), LOCTEXT("CompositeConditionSection", "Composite Condition"));
	Section.AddSubMenu(
		TEXT("AddSubCondition"),
		bIsNested
			? FText::Format(LOCTEXT("AddNestedSubCondition", "Add Condition to Nested {0}..."), TargetName)
			: FText::Format(LOCTEXT("AddSubCondition", "Add Condition to {0}..."), TargetName),
		bIsNested
			? FText::Format(LOCTEXT("AddNestedSubConditionTooltip", "Adds a sub-condition to the nested {0} that was right-clicked."), TargetName)
			: FText::Format(LOCTEXT("AddSubConditionTooltip", "Adds a sub-condition to this {0}."), TargetName),
		FNewToolMenuDelegate::CreateUObject(this, &USelectorGraphNode_Condition::CreateAddSubConditionSubMenu, const_cast<UEdGraph*>(Context->Graph.Get()))
	);
}

void USelectorGraphNode_Condition::CreateAddSubConditionSubMenu(UToolMenu* Menu, UEdGraph* Graph) const
{
	// Same searchable menu as an entry's Add Condition. USelectorGraphSchema::GetGraphNodeContextActions
	// sees this composite condition node as the selected node and offers actions that add sub-conditions
	// to GetContextMenuComposite().
	TSharedRef<SGraphEditorActionMenuAI> Widget =
		SNew(SGraphEditorActionMenuAI)
		.GraphObj(Graph)
		.GraphNode(const_cast<USelectorGraphNode_Condition*>(this))
		.AutoExpandActionMenu(true);

	Menu->AddMenuEntry(TEXT("Section"), FToolMenuEntry::InitWidget(TEXT("Widget"), Widget, FText(), true));
}

FText USelectorGraphNode_Condition::GetDescription() const
{
	// Conditions have no description of their own; only report a missing class.
	return NodeInstance ? FText::GetEmpty() : Super::GetDescription();
}

FLinearColor USelectorGraphNode_Condition::GetBackgroundColor() const
{
	return SelectorGraphColors::NodeBody::Condition;
}

FName USelectorGraphNode_Condition::GetNameIcon() const
{
	return TEXT("BTEditor.Graph.BTNode.Decorator.Conditional.Icon");
}

#undef LOCTEXT_NAMESPACE
