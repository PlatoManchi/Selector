#include "Nodes/SelectorGraphNode_Root.h"

#include "SelectorGraphColors.h"
#include "SelectorGraphSchema.h"

#define LOCTEXT_NAMESPACE "SelectorGraphNode_Root"

USelectorGraphNode_Root::USelectorGraphNode_Root(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	bIsReadOnly = true;
}

void USelectorGraphNode_Root::AllocateDefaultPins()
{
	CreatePin(EGPD_Output, USelectorGraphSchema::PC_Entry, TEXT("Out"));
}

FText USelectorGraphNode_Root::GetNodeTitle(ENodeTitleType::Type TitleType) const
{
	return LOCTEXT("RootTitle", "ROOT");
}

FText USelectorGraphNode_Root::GetTooltipText() const
{
	return LOCTEXT("RootTooltip", "Root of the selector. Entries connected here are evaluated first, from left to right.");
}

FText USelectorGraphNode_Root::GetDescription() const
{
	return FText::GetEmpty();
}

FLinearColor USelectorGraphNode_Root::GetBackgroundColor() const
{
	return SelectorGraphColors::NodeBody::Root;
}

FName USelectorGraphNode_Root::GetNameIcon() const
{
	return TEXT("BTEditor.Graph.BTNode.Root.Icon");
}

#undef LOCTEXT_NAMESPACE
