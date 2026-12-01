#include "Nodes/SelectorGraphNode.h"

#include "EdGraph/EdGraphPin.h"

#include "SelectorGraph.h"
#include "SelectorGraphColors.h"
#include "SelectorGraphSchema.h"
#include "Nodes/SelectorGraphNode_Root.h"

USelectorGraphNode::USelectorGraphNode(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

USelectorGraph* USelectorGraphNode::GetSelectorGraph() const
{
	return Cast<USelectorGraph>(GetGraph());
}

FLinearColor USelectorGraphNode::GetBackgroundColor() const
{
	return SelectorGraphColors::NodeBody::Default;
}

FName USelectorGraphNode::GetNameIcon() const
{
	return TEXT("BTEditor.Graph.BTNode.Icon");
}

USelectorGraphNode* USelectorGraphNode::GetParentEntryNode() const
{
	const UEdGraphPin* InputPin = GetInputPin();
	if (InputPin && InputPin->LinkedTo.Num() > 0 && InputPin->LinkedTo[0])
	{
		return Cast<USelectorGraphNode>(InputPin->LinkedTo[0]->GetOwningNode());
	}
	return nullptr;
}

bool USelectorGraphNode::IsConnectedToRoot() const
{
	// Sub-nodes are as connected as the node they live in.
	const USelectorGraphNode* Node = ParentNode ? Cast<USelectorGraphNode>(ParentNode) : this;

	// The schema prevents cycles; the visited set only guards against corrupted data.
	TSet<const USelectorGraphNode*> Visited;
	while (Node && !Visited.Contains(Node))
	{
		if (Node->IsA<USelectorGraphNode_Root>())
		{
			return true;
		}
		Visited.Add(Node);
		Node = Node->GetParentEntryNode();
	}
	return false;
}

bool USelectorGraphNode::CanCreateUnderSpecifiedSchema(const UEdGraphSchema* DesiredSchema) const
{
	return DesiredSchema->GetClass()->IsChildOf(USelectorGraphSchema::StaticClass());
}

void USelectorGraphNode::DestroyNode()
{
	UAIGraph* OwningGraph = Cast<UAIGraph>(GetGraph());

	Super::DestroyNode();

	// Deleting an unconnected node or a sub-node changes no links, so nothing else refreshes the asset.
	if (OwningGraph)
	{
		OwningGraph->UpdateAsset();
	}
}
