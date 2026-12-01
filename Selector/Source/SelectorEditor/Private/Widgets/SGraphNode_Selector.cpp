#include "SGraphNode_Selector.h"

#include "GraphEditorSettings.h"
#include "IDetailTreeNode.h"
#include "IPropertyRowGenerator.h"
#include "Modules/ModuleManager.h"
#include "PropertyEditorModule.h"
#include "PropertyHandle.h"
#include "NodeFactory.h"
#include "SCommentBubble.h"
#include "SGraphPanel.h"
#include "SLevelOfDetailBranchNode.h"
#include "UObject/Script.h"
#include "Widgets/Images/SImage.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SSeparator.h"
#include "Widgets/Notifications/SErrorText.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Text/SInlineEditableTextBlock.h"
#include "Widgets/Text/STextBlock.h"

#include "SelectorCompositeConditions.h"
#include "SelectorEntry.h"
#include "SelectorGraph.h"
#include "SelectorGraphColors.h"
#include "SelectorReturnType.h"
#include "Nodes/SelectorGraphNode.h"
#include "Nodes/SelectorGraphNode_Condition.h"
#include "Nodes/SelectorGraphNode_Entry.h"
#include "Nodes/SelectorGraphNode_Root.h"

#define LOCTEXT_NAMESPACE "SGraphNode_Selector"

namespace UE::SelectorEditor::Private
{
	/** Pin bar along the top or bottom edge of a node, as in Behavior Trees. */
	class SSelectorGraphPin : public SGraphPinAI
	{
	public:
		SLATE_BEGIN_ARGS(SSelectorGraphPin) {}
		SLATE_END_ARGS()

		void Construct(const FArguments& InArgs, UEdGraphPin* InPin)
		{
			SGraphPinAI::Construct(SGraphPinAI::FArguments(), InPin);
		}

	protected:
		virtual FSlateColor GetPinColor() const override
		{
			return bIsDiffHighlighted ? SelectorGraphColors::Pin::Diff
				: IsHovered() ? SelectorGraphColors::Pin::Hover
				: SelectorGraphColors::Pin::Default;
		}
	};

	/** Round bubble with the node's position among its siblings (copied from SBehaviorTreeIndex). */
	class SSelectorGraphIndex : public SCompoundWidget
	{
	public:
		DECLARE_DELEGATE_OneParam(FOnHoverStateChanged, bool /*bHovered*/);
		DECLARE_DELEGATE_RetVal_OneParam(FSlateColor, FOnGetIndexColor, bool /*bHovered*/);

		SLATE_BEGIN_ARGS(SSelectorGraphIndex) {}
			SLATE_ATTRIBUTE(FText, Text)
			SLATE_EVENT(FOnHoverStateChanged, OnHoverStateChanged)
			SLATE_EVENT(FOnGetIndexColor, OnGetIndexColor)
		SLATE_END_ARGS()

		void Construct(const FArguments& InArgs)
		{
			OnHoverStateChangedEvent = InArgs._OnHoverStateChanged;
			OnGetIndexColorEvent = InArgs._OnGetIndexColor;

			const FSlateBrush* IndexBrush = FAppStyle::GetBrush(TEXT("BTEditor.Graph.BTNode.Index"));

			ChildSlot
			[
				SNew(SOverlay)
				+ SOverlay::Slot()
				.HAlign(HAlign_Fill)
				.VAlign(VAlign_Fill)
				[
					// Keeps the widget at least as large as the brush.
					SNew(SBox)
					.WidthOverride(IndexBrush->ImageSize.X)
					.HeightOverride(IndexBrush->ImageSize.Y)
				]
				+ SOverlay::Slot()
				.HAlign(HAlign_Fill)
				.VAlign(VAlign_Fill)
				[
					SNew(SBorder)
					.BorderImage(IndexBrush)
					.BorderBackgroundColor(this, &SSelectorGraphIndex::GetColor)
					.Padding(FMargin(4.0f, 0.0f, 4.0f, 1.0f))
					.VAlign(VAlign_Center)
					.HAlign(HAlign_Center)
					[
						SNew(STextBlock)
						.Text(InArgs._Text)
						.Font(FAppStyle::GetFontStyle(TEXT("BTEditor.Graph.BTNode.IndexText")))
					]
				]
			];
		}

		virtual void OnMouseEnter(const FGeometry& MyGeometry, const FPointerEvent& MouseEvent) override
		{
			OnHoverStateChangedEvent.ExecuteIfBound(true);
			SCompoundWidget::OnMouseEnter(MyGeometry, MouseEvent);
		}

		virtual void OnMouseLeave(const FPointerEvent& MouseEvent) override
		{
			OnHoverStateChangedEvent.ExecuteIfBound(false);
			SCompoundWidget::OnMouseLeave(MouseEvent);
		}

	private:
		FSlateColor GetColor() const
		{
			return OnGetIndexColorEvent.IsBound() ? OnGetIndexColorEvent.Execute(IsHovered()) : FSlateColor::UseForeground();
		}

		FOnHoverStateChanged OnHoverStateChangedEvent;
		FOnGetIndexColor OnGetIndexColorEvent;
	};

	/** Returns the composite condition that owns Node, if Node is the row of its Conditions array (not one of its elements). */
	static const USelectorCompositeCondition* FindCompositeForConditionsRow(const IDetailTreeNode& Node)
	{
		const TSharedPtr<IPropertyHandle> Handle = Node.CreatePropertyHandle();
		// The array's elements share its name, so match on the array property itself.
		const FArrayProperty* ArrayProperty = Handle.IsValid() ? CastField<FArrayProperty>(Handle->GetProperty()) : nullptr;
		if (!ArrayProperty
			|| ArrayProperty->GetFName() != GET_MEMBER_NAME_CHECKED(USelectorCompositeCondition, Conditions)
			|| ArrayProperty->GetOwnerClass() != USelectorCompositeCondition::StaticClass())
		{
			return nullptr;
		}

		TArray<UObject*> OuterObjects;
		Handle->GetOuterObjects(OuterObjects);
		return OuterObjects.Num() == 1 ? Cast<USelectorCompositeCondition>(OuterObjects[0]) : nullptr;
	}

	/** "──── OR ────" row placed between two sub-conditions. */
	static TSharedRef<SWidget> MakeOperatorSeparator(const FText& OperatorText)
	{
		return SNew(SHorizontalBox)
			+ SHorizontalBox::Slot()
			.FillWidth(1.0f)
			.VAlign(VAlign_Center)
			[
				SNew(SSeparator)
				.Orientation(Orient_Horizontal)
			]
			+ SHorizontalBox::Slot()
			.AutoWidth()
			.VAlign(VAlign_Center)
			.Padding(6.0f, 0.0f)
			[
				SNew(STextBlock)
				.Text(OperatorText)
				.Font(FCoreStyle::GetDefaultFontStyle("Bold", 9))
			]
			+ SHorizontalBox::Slot()
			.FillWidth(1.0f)
			.VAlign(VAlign_Center)
			[
				SNew(SSeparator)
				.Orientation(Orient_Horizontal)
			];
	}
}

void SGraphNode_Selector::Construct(const FArguments& InArgs, USelectorGraphNode* InNode)
{
	SGraphNodeAI::Construct(SGraphNodeAI::FArguments(), InNode);
}

void SGraphNode_Selector::AddCondition(TSharedPtr<SGraphNode> ConditionWidget)
{
	ConditionsBox->AddSlot().AutoHeight()
	[
		ConditionWidget.ToSharedRef()
	];
	ConditionWidgets.Add(ConditionWidget);
	AddSubNode(ConditionWidget);
}

bool SGraphNode_Selector::IsHighDetail() const
{
	const TSharedPtr<SGraphPanel> OwnerPanel = GetOwnerPanel();
	return !OwnerPanel.IsValid() || OwnerPanel->GetCurrentLOD() > EGraphRenderingLOD::LowDetail;
}

FSlateColor SGraphNode_Selector::GetBorderBackgroundColor() const
{
	const USelectorGraphNode* SelectorNode = Cast<USelectorGraphNode>(GraphNode);
	if (!SelectorNode)
	{
		return SelectorGraphColors::NodeBorder::Inactive;
	}

	const TSharedPtr<SGraphPanel> OwnerPanel = GetOwnerPanel();
	const bool bSelectedSubNode = SelectorNode->ParentNode && OwnerPanel.IsValid() && OwnerPanel->SelectionManager.SelectedNodes.Contains(GraphNode);
	if (bSelectedSubNode)
	{
		return SelectorGraphColors::NodeBorder::Selected;
	}

	// PIE debugging, like the Behavior Tree debugger: current entry in yellow, the path to it dimmer.
	if (const USelectorGraph* Graph = SelectorNode->GetSelectorGraph())
	{
		if (SelectorNode->IsA<USelectorGraphNode_Root>())
		{
			if (Graph->IsRootDebugActive())
			{
				return SelectorGraphColors::NodeBorder::ActiveDebugging;
			}
			if (Graph->IsRootOnDebugPath())
			{
				return SelectorGraphColors::NodeBorder::InactiveDebugging;
			}
		}
		else if (Graph->IsDebugActive(SelectorNode->NodeInstance))
		{
			return SelectorGraphColors::NodeBorder::ActiveDebugging;
		}
		if (Graph->IsOnDebugPath(SelectorNode->NodeInstance))
		{
			return SelectorGraphColors::NodeBorder::InactiveDebugging;
		}
	}

	if (SelectorNode->IsA<USelectorGraphNode_Root>())
	{
		const UEdGraphPin* OutputPin = SelectorNode->GetOutputPin();
		return (OutputPin && OutputPin->LinkedTo.Num() > 0) ? SelectorGraphColors::NodeBorder::Root : SelectorGraphColors::NodeBorder::Inactive;
	}

	// Entries outside the root's tree are never evaluated.
	return SelectorNode->IsConnectedToRoot() ? SelectorGraphColors::NodeBorder::Inactive : SelectorGraphColors::NodeBorder::Disconnected;
}

FSlateColor SGraphNode_Selector::GetBackgroundColor() const
{
	const USelectorGraphNode* SelectorNode = Cast<USelectorGraphNode>(GraphNode);
	if (!SelectorNode || SelectorNode->HasErrors())
	{
		return SelectorGraphColors::NodeBody::Error;
	}
	return SelectorNode->GetBackgroundColor();
}

void SGraphNode_Selector::UpdateGraphNode()
{
	bDragMarkerVisible = false;
	InputPins.Empty();
	OutputPins.Empty();

	if (ConditionsBox.IsValid())
	{
		ConditionsBox->ClearChildren();
	}
	else
	{
		SAssignNew(ConditionsBox, SVerticalBox);
	}

	// Reset variables that are going to be exposed, in case we are refreshing an already setup node.
	RightNodeBox.Reset();
	LeftNodeBox.Reset();
	ConditionWidgets.Reset();
	SubNodes.Reset();
	OutputPinBox.Reset();

	if (!PropertyBox.IsValid())
	{
		SAssignNew(PropertyBox, SVerticalBox);
	}
	UpdatePropertyRowGenerator();

	if (const USelectorGraphNode_Entry* EntryNode = Cast<USelectorGraphNode_Entry>(GraphNode))
	{
		for (UAIGraphNode* SubNode : EntryNode->SubNodes)
		{
			if (!SubNode)
			{
				continue;
			}

			TSharedPtr<SGraphNode> NewNode = FNodeFactory::CreateNodeWidget(SubNode);
			if (OwnerGraphPanelPtr.IsValid())
			{
				NewNode->SetOwner(OwnerGraphPanelPtr.Pin().ToSharedRef());
				OwnerGraphPanelPtr.Pin()->AttachGraphEvents(NewNode);
			}
			AddCondition(NewNode);
			NewNode->UpdateGraphNode();
		}
	}

	TSharedPtr<SErrorText> ErrorText;
	TSharedPtr<SNodeTitle> NodeTitle = SNew(SNodeTitle, GraphNode);

	TWeakPtr<SNodeTitle> WeakNodeTitle = NodeTitle;
	auto GetNodeTitlePlaceholderWidth = [WeakNodeTitle]() -> FOptionalSize
	{
		TSharedPtr<SNodeTitle> NodeTitlePin = WeakNodeTitle.Pin();
		const float DesiredWidth = NodeTitlePin.IsValid() ? NodeTitlePin->GetTitleSize().X : 0.0f;
		return FMath::Max(75.0f, DesiredWidth);
	};
	auto GetNodeTitlePlaceholderHeight = [WeakNodeTitle]() -> FOptionalSize
	{
		TSharedPtr<SNodeTitle> NodeTitlePin = WeakNodeTitle.Pin();
		const float DesiredHeight = NodeTitlePin.IsValid() ? NodeTitlePin->GetTitleSize().Y : 0.0f;
		return FMath::Max(22.0f, DesiredHeight);
	};

	// Sub-nodes are drawn tight inside their parent.
	const FMargin NodePadding = GraphNode->IsA<USelectorGraphNode_Condition>() ? FMargin(2.0f) : FMargin(8.0f);

	IndexOverlay = SNew(UE::SelectorEditor::Private::SSelectorGraphIndex)
		.ToolTipText(LOCTEXT("IndexTooltip", "Evaluation order among sibling entries. Siblings are evaluated from left to right."))
		.Visibility(this, &SGraphNode_Selector::GetIndexVisibility)
		.Text(this, &SGraphNode_Selector::GetIndexText)
		.OnHoverStateChanged(this, &SGraphNode_Selector::OnIndexHoverStateChanged)
		.OnGetIndexColor(this, &SGraphNode_Selector::GetIndexColor);

	GetOrAddSlot(ENodeZone::Center)
	.HAlign(HAlign_Fill)
	.VAlign(VAlign_Center)
	[
		SNew(SBorder)
		.BorderImage(FAppStyle::GetBrush(TEXT("Graph.StateNode.Body")))
		.Padding(0.0f)
		.BorderBackgroundColor(this, &SGraphNode_Selector::GetBorderBackgroundColor)
		.OnMouseButtonDown(this, &SGraphNode_Selector::OnMouseDown)
		[
			SNew(SOverlay)

			// Pins and node details
			+ SOverlay::Slot()
			.HAlign(HAlign_Fill)
			.VAlign(VAlign_Fill)
			[
				SNew(SVerticalBox)

				// INPUT PIN AREA
				+ SVerticalBox::Slot()
				.AutoHeight()
				[
					SNew(SBox)
					.MinDesiredHeight(NodePadding.Top)
					[
						SAssignNew(LeftNodeBox, SVerticalBox)
					]
				]

				// CONDITIONS AND BODY
				+ SVerticalBox::Slot()
				.Padding(FMargin(NodePadding.Left, 0.0f, NodePadding.Right, 0.0f))
				[
					SNew(SVerticalBox)

					+ SVerticalBox::Slot()
					.AutoHeight()
					[
						ConditionsBox.ToSharedRef()
					]

					+ SVerticalBox::Slot()
					.AutoHeight()
					[
						SAssignNew(NodeBody, SBorder)
						.BorderImage(FAppStyle::GetBrush(TEXT("BTEditor.Graph.BTNode.Body")))
						.BorderBackgroundColor(this, &SGraphNode_Selector::GetBackgroundColor)
						.HAlign(HAlign_Fill)
						.VAlign(VAlign_Center)
						.Visibility(EVisibility::SelfHitTestInvisible)
						[
							SNew(SVerticalBox)

							+ SVerticalBox::Slot()
							.AutoHeight()
							[
								SNew(SHorizontalBox)

								+ SHorizontalBox::Slot()
								.AutoWidth()
								[
									// POPUP ERROR MESSAGE
									SAssignNew(ErrorText, SErrorText)
									.BackgroundColor(this, &SGraphNode_Selector::GetErrorColor)
									.ToolTipText(this, &SGraphNode_Selector::GetErrorMsgToolTip)
								]

								+ SHorizontalBox::Slot()
								.AutoWidth()
								[
									SNew(SLevelOfDetailBranchNode)
									.UseLowDetailSlot(this, &SGraphNode_Selector::UseLowDetailNodeTitles)
									.LowDetail()
									[
										SNew(SBox)
										.WidthOverride_Lambda(GetNodeTitlePlaceholderWidth)
										.HeightOverride_Lambda(GetNodeTitlePlaceholderHeight)
									]
									.HighDetail()
									[
										SNew(SHorizontalBox)

										+ SHorizontalBox::Slot()
										.AutoWidth()
										.VAlign(VAlign_Center)
										[
											SNew(SImage)
											.Image(this, &SGraphNode_Selector::GetNameIcon)
										]

										+ SHorizontalBox::Slot()
										.Padding(FMargin(4.0f, 0.0f, 4.0f, 0.0f))
										[
											SNew(SVerticalBox)

											+ SVerticalBox::Slot()
											.AutoHeight()
											[
												SAssignNew(InlineEditableText, SInlineEditableTextBlock)
												.Style(FAppStyle::Get(), "Graph.StateNode.NodeTitleInlineEditableText")
												.Text(NodeTitle.Get(), &SNodeTitle::GetHeadTitle)
												.OnVerifyTextChanged(this, &SGraphNode_Selector::OnVerifyNameTextChanged)
												.OnTextCommitted(this, &SGraphNode_Selector::OnNameTextCommited)
												.IsReadOnly(this, &SGraphNode_Selector::IsNameReadOnly)
												.IsSelected(this, &SGraphNode_Selector::IsSelectedExclusively)
											]

											+ SVerticalBox::Slot()
											.AutoHeight()
											[
												NodeTitle.ToSharedRef()
											]
										]
									]
								]
							]

							+ SVerticalBox::Slot()
							.AutoHeight()
							[
								// DESCRIPTION MESSAGE
								SNew(STextBlock)
								.Visibility(this, &SGraphNode_Selector::GetDescriptionVisibility)
								.Text(this, &SGraphNode_Selector::GetDescription)
							]

							+ SVerticalBox::Slot()
							.AutoHeight()
							.Padding(0.0f, 4.0f, 0.0f, 0.0f)
							[
								// PROPERTY EDITOR (entry Result, condition properties)
								SNew(SBox)
								.Visibility(this, &SGraphNode_Selector::GetPropertyVisibility)
								// The row generator's value widgets don't follow the graph's editability on their own.
								.IsEnabled(this, &SGraphNode_Selector::IsPropertyEditingEnabled)
								// The node uses the move cursor (CardinalCross). Value widgets that set their own
								// cursor (text beam, spin box arrows) still win because Slate asks the widget
								// under the mouse first; everything else in this area shows the normal arrow.
								.Cursor(EMouseCursor::Default)
								.MinDesiredWidth(140.0f)
								.MaxDesiredWidth(320.0f)
								[
									PropertyBox.ToSharedRef()
								]
							]
						]
					]
				]

				// OUTPUT PIN AREA
				+ SVerticalBox::Slot()
				.AutoHeight()
				[
					SNew(SBox)
					.MinDesiredHeight(NodePadding.Bottom)
					[
						SAssignNew(RightNodeBox, SVerticalBox)
						+ SVerticalBox::Slot()
						.HAlign(HAlign_Fill)
						.VAlign(VAlign_Fill)
						.Padding(20.0f, 0.0f)
						.FillHeight(1.0f)
						[
							SAssignNew(OutputPinBox, SHorizontalBox)
						]
					]
				]
			]

			// Drag marker overlay
			+ SOverlay::Slot()
			.HAlign(HAlign_Fill)
			.VAlign(VAlign_Top)
			[
				SNew(SBorder)
				.BorderBackgroundColor(SelectorGraphColors::Action::DragMarker)
				.ColorAndOpacity(SelectorGraphColors::Action::DragMarker)
				.BorderImage(FAppStyle::GetBrush(TEXT("BTEditor.Graph.BTNode.Body")))
				.Visibility(this, &SGraphNode_Selector::GetDragOverMarkerVisibility)
				[
					SNew(SBox)
					.HeightOverride(4.0f)
				]
			]

			// Blueprint indicator overlay
			+ SOverlay::Slot()
			.HAlign(HAlign_Left)
			.VAlign(VAlign_Top)
			[
				SNew(SImage)
				.Image(FAppStyle::GetBrush(TEXT("BTEditor.Graph.BTNode.Blueprint")))
				.Visibility(this, &SGraphNode_Selector::GetBlueprintIconVisibility)
			]
		]
	];

	// Create comment bubble
	TSharedPtr<SCommentBubble> CommentBubble;
	const FSlateColor CommentColor = GetDefault<UGraphEditorSettings>()->DefaultCommentNodeTitleColor;

	SAssignNew(CommentBubble, SCommentBubble)
	.GraphNode(GraphNode)
	.Text(this, &SGraphNode::GetNodeComment)
	.OnTextCommitted(this, &SGraphNode::OnCommentTextCommitted)
	.ColorAndOpacity(CommentColor)
	.AllowPinning(true)
	.EnableTitleBarBubble(true)
	.EnableBubbleCtrls(true)
	.GraphLOD(this, &SGraphNode::GetCurrentLOD)
	.IsGraphNodeHovered(this, &SGraphNode::IsHovered);

	GetOrAddSlot(ENodeZone::TopCenter)
	.SlotOffset2f(TAttribute<FVector2f>(CommentBubble.Get(), &SCommentBubble::GetOffset2f))
	.SlotSize2f(TAttribute<FVector2f>(CommentBubble.Get(), &SCommentBubble::GetSize2f))
	.AllowScaling(TAttribute<bool>(CommentBubble.Get(), &SCommentBubble::IsScalingAllowed))
	.VAlign(VAlign_Top)
	[
		CommentBubble.ToSharedRef()
	];

	ErrorReporting = ErrorText;
	ErrorReporting->SetError(ErrorMsg);
	CreatePinWidgets();
}

void SGraphNode_Selector::CreatePinWidgets()
{
	for (UEdGraphPin* Pin : GraphNode->Pins)
	{
		if (Pin && !Pin->bHidden)
		{
			TSharedPtr<SGraphPin> NewPin = SNew(UE::SelectorEditor::Private::SSelectorGraphPin, Pin)
				.ToolTipText(this, &SGraphNode_Selector::GetPinTooltip, Pin);
			AddPin(NewPin.ToSharedRef());
		}
	}
}

void SGraphNode_Selector::AddPin(const TSharedRef<SGraphPin>& PinToAdd)
{
	PinToAdd->SetOwner(SharedThis(this));

	if (PinToAdd->GetDirection() == EEdGraphPinDirection::EGPD_Input)
	{
		LeftNodeBox->AddSlot()
			.HAlign(HAlign_Fill)
			.VAlign(VAlign_Fill)
			.FillHeight(1.0f)
			.Padding(20.0f, 0.0f)
			[
				PinToAdd
			];
		InputPins.Add(PinToAdd);
	}
	else
	{
		OutputPinBox->AddSlot()
			.HAlign(HAlign_Fill)
			.VAlign(VAlign_Fill)
			.FillWidth(1.0f)
			[
				PinToAdd
			];
		OutputPins.Add(PinToAdd);
	}
}

FText SGraphNode_Selector::GetPinTooltip(UEdGraphPin* GraphPinObj) const
{
	FString HoverText;
	if (GraphPinObj && GraphPinObj->GetOwningNode())
	{
		GraphPinObj->GetOwningNode()->GetPinHoverText(*GraphPinObj, HoverText);
	}
	return FText::FromString(HoverText);
}

void SGraphNode_Selector::UpdatePropertyRowGenerator()
{
	// Entries show their Result; conditions show all their properties. The root has no instance.
	const UAIGraphNode* AINode = Cast<UAIGraphNode>(GraphNode);
	const bool bHasInlineProperties = GraphNode && (GraphNode->IsA<USelectorGraphNode_Entry>() || GraphNode->IsA<USelectorGraphNode_Condition>());
	UObject* Instance = (AINode && bHasInlineProperties) ? AINode->NodeInstance.Get() : nullptr;
	if (!Instance)
	{
		PropertyRowGenerator.Reset();
		RebuildPropertyWidgets();
		return;
	}

	if (!PropertyRowGenerator.IsValid())
	{
		FPropertyEditorModule& PropertyEditorModule = FModuleManager::LoadModuleChecked<FPropertyEditorModule>(TEXT("PropertyEditor"));
		PropertyRowGenerator = PropertyEditorModule.CreatePropertyRowGenerator(FPropertyRowGeneratorArgs());
		// Rows are regenerated when the value's layout changes, for example when an array element is added.
		PropertyRowGenerator->OnRowsRefreshed().AddSP(this, &SGraphNode_Selector::RebuildPropertyWidgets);
	}

	// Undo and paste can replace the instance, so always re-point the generator. SetObjects
	// regenerates the rows, which calls RebuildPropertyWidgets.
	PropertyRowGenerator->SetObjects({ Instance });
	RebuildPropertyWidgets();
}

void SGraphNode_Selector::RebuildPropertyWidgets()
{
	if (!PropertyBox.IsValid())
	{
		return;
	}
	PropertyBox->ClearChildren();

	if (!PropertyRowGenerator.IsValid())
	{
		return;
	}

	if (GraphNode && GraphNode->IsA<USelectorGraphNode_Condition>())
	{
		AddPropertyRowsFlattened(PropertyRowGenerator->GetRootTreeNodes());
		return;
	}

	const USelectorGraphNode_Entry* EntryNode = Cast<USelectorGraphNode_Entry>(GraphNode);
	const USelectorEntry* Entry = EntryNode ? EntryNode->GetEntry() : nullptr;
	const UStruct* ResultStruct = Entry ? Entry->Result.GetPropertyBagStruct() : nullptr;
	if (!ResultStruct)
	{
		return;
	}

	// The Value row is the bag property itself. Matching on the owning bag struct skips
	// FInstancedPropertyBag's own member that is also named Value.
	TFunction<TSharedPtr<IDetailTreeNode>(const TArray<TSharedRef<IDetailTreeNode>>&)> FindValueRow;
	FindValueRow = [&FindValueRow, ResultStruct](const TArray<TSharedRef<IDetailTreeNode>>& Nodes) -> TSharedPtr<IDetailTreeNode>
	{
		for (const TSharedRef<IDetailTreeNode>& Node : Nodes)
		{
			const TSharedPtr<IPropertyHandle> Handle = Node->CreatePropertyHandle();
			const FProperty* Property = Handle.IsValid() ? Handle->GetProperty() : nullptr;
			if (Property
				&& Property->GetFName() == UE::Selector::ResultValuePropertyName
				&& Property->GetOwnerStruct() == ResultStruct)
			{
				return Node;
			}

			TArray<TSharedRef<IDetailTreeNode>> Children;
			Node->GetChildren(Children);
			if (TSharedPtr<IDetailTreeNode> Found = FindValueRow(Children))
			{
				return Found;
			}
		}
		return nullptr;
	};

	if (const TSharedPtr<IDetailTreeNode> ValueRow = FindValueRow(PropertyRowGenerator->GetRootTreeNodes()))
	{
		// The bag property's own name is an implementation detail.
		AddPropertyRow(ValueRow.ToSharedRef(), /*Depth*/ 0, PropertyBox.ToSharedRef(), LOCTEXT("ResultLabel", "Result"));
	}
}

void SGraphNode_Selector::AddPropertyRowsFlattened(const TArray<TSharedRef<IDetailTreeNode>>& Nodes)
{
	for (const TSharedRef<IDetailTreeNode>& Node : Nodes)
	{
		if (Node->GetNodeType() == EDetailNodeType::Item)
		{
			AddPropertyRow(Node, /*Depth*/ 0, PropertyBox.ToSharedRef());
			continue;
		}

		// Category, advanced and object groups only add headers; a node has no room for them.
		TArray<TSharedRef<IDetailTreeNode>> Children;
		Node->GetChildren(Children);
		AddPropertyRowsFlattened(Children);
	}
}

void SGraphNode_Selector::AddPropertyRow(const TSharedRef<IDetailTreeNode>& Node, int32 Depth, const TSharedRef<SVerticalBox>& TargetBox, const FText& LabelOverride)
{
	// Deep values (nested structs in arrays, ...) belong in the Details panel. Each sub-condition of a
	// composite condition starts again at depth 0 inside its own box, so nesting composites is not cut off.
	constexpr int32 MaxDepth = 3;
	constexpr float IndentPerDepth = 12.0f;

	const FNodeWidgets Widgets = Node->CreateNodeWidgets();
	TSharedPtr<SWidget> RowWidget;
	if (Widgets.WholeRowWidget.IsValid())
	{
		RowWidget = Widgets.WholeRowWidget;
	}
	else
	{
		const TSharedRef<SWidget> NameWidget = !LabelOverride.IsEmpty()
			? StaticCastSharedRef<SWidget>(SNew(STextBlock).Text(LabelOverride))
			: Widgets.NameWidget.IsValid() ? Widgets.NameWidget.ToSharedRef() : SNullWidget::NullWidget;

		RowWidget = SNew(SHorizontalBox)
			+ SHorizontalBox::Slot()
			.AutoWidth()
			.VAlign(VAlign_Center)
			.Padding(0.0f, 0.0f, 6.0f, 0.0f)
			[
				NameWidget
			]
			+ SHorizontalBox::Slot()
			.FillWidth(1.0f)
			.VAlign(VAlign_Center)
			[
				Widgets.ValueWidget.IsValid() ? Widgets.ValueWidget.ToSharedRef() : SNullWidget::NullWidget
			];
	}

	TargetBox->AddSlot()
	.AutoHeight()
	.Padding(Depth * IndentPerDepth, 1.0f, 0.0f, 1.0f)
	[
		RowWidget.ToSharedRef()
	];

	if (const USelectorCompositeCondition* Composite = UE::SelectorEditor::Private::FindCompositeForConditionsRow(*Node))
	{
		AddCompositeConditionRows(Node, *Composite, Depth, TargetBox);
		return;
	}

	if (Depth >= MaxDepth)
	{
		return;
	}

	TArray<TSharedRef<IDetailTreeNode>> Children;
	Node->GetChildren(Children);
	for (const TSharedRef<IDetailTreeNode>& Child : Children)
	{
		AddPropertyRow(Child, Depth + 1, TargetBox);
	}
}

void SGraphNode_Selector::AddCompositeConditionRows(const TSharedRef<IDetailTreeNode>& ArrayNode, const USelectorCompositeCondition& Composite, int32 Depth, const TSharedRef<SVerticalBox>& TargetBox)
{
	constexpr float IndentPerDepth = 12.0f;

	FText OperatorText;
	{
		// GetOperatorText may be a Blueprint override; allow it to run outside a play session.
		FEditorScriptExecutionGuard ScriptGuard;
		OperatorText = Composite.GetOperatorText();
	}

	TArray<TSharedRef<IDetailTreeNode>> Elements;
	ArrayNode->GetChildren(Elements);
	for (int32 Index = 0; Index < Elements.Num(); ++Index)
	{
		if (Index > 0 && !OperatorText.IsEmpty())
		{
			TargetBox->AddSlot()
			.AutoHeight()
			.Padding((Depth + 1) * IndentPerDepth, 2.0f, 0.0f, 2.0f)
			[
				UE::SelectorEditor::Private::MakeOperatorSeparator(OperatorText)
			];
		}

		// The element row (class picker) and the sub-condition's properties, which may be another composite.
		const TSharedRef<SVerticalBox> ElementBox = SNew(SVerticalBox);
		AddPropertyRow(Elements[Index], /*Depth*/ 0, ElementBox);

		// A right-click on a nested composite's box makes the node's Add Condition menu target it.
		UObject* ElementObject = nullptr;
		const TSharedPtr<IPropertyHandle> ElementHandle = Elements[Index]->CreatePropertyHandle();
		if (ElementHandle.IsValid())
		{
			ElementHandle->GetValue(ElementObject);
		}
		const TWeakObjectPtr<USelectorCompositeCondition> WeakNestedComposite = Cast<USelectorCompositeCondition>(ElementObject);
		const TWeakObjectPtr<USelectorGraphNode_Condition> WeakConditionNode = Cast<USelectorGraphNode_Condition>(GraphNode);

		TargetBox->AddSlot()
		.AutoHeight()
		.Padding((Depth + 1) * IndentPerDepth, 1.0f, 0.0f, 1.0f)
		[
			SNew(SBorder)
			.BorderImage(FAppStyle::GetBrush(TEXT("BTEditor.Graph.BTNode.Body")))
			.BorderBackgroundColor(SelectorGraphColors::NodeBody::NestedConditionTint)
			.Padding(4.0f)
			.OnMouseButtonDown_Lambda([WeakNestedComposite, WeakConditionNode](const FGeometry&, const FPointerEvent& MouseEvent)
			{
				USelectorGraphNode_Condition* ConditionNode = WeakConditionNode.Get();
				if (ConditionNode && WeakNestedComposite.IsValid() && MouseEvent.GetEffectingButton() == EKeys::RightMouseButton)
				{
					ConditionNode->SetContextMenuComposite(WeakNestedComposite.Get());
				}
				// Unhandled, so the graph panel still pans on right-drag and opens the node's context menu.
				return FReply::Unhandled();
			})
			[
				ElementBox
			]
		];
	}
}

bool SGraphNode_Selector::IsPropertyEditingEnabled() const
{
	// The play-session check doesn't rely on the owner panel: condition widgets built during the
	// node's first UpdateGraphNode have no owner yet, and IsNodeEditable then reports true.
	return !USelectorGraph::IsPlaySessionRunning() && IsNodeEditable();
}

EVisibility SGraphNode_Selector::GetPropertyVisibility() const
{
	return (PropertyBox.IsValid() && PropertyBox->NumSlots() > 0 && IsHighDetail()) ? EVisibility::Visible : EVisibility::Collapsed;
}

EVisibility SGraphNode_Selector::GetDescriptionVisibility() const
{
	// The in-node property editor replaces the "Result: ..." summary.
	if (PropertyBox.IsValid() && PropertyBox->NumSlots() > 0)
	{
		return EVisibility::Collapsed;
	}

	// Conditions usually have no description; don't reserve an empty line for it.
	const UAIGraphNode* AINode = Cast<UAIGraphNode>(GraphNode);
	if (!AINode || AINode->GetDescription().IsEmpty())
	{
		return EVisibility::Collapsed;
	}
	return SGraphNodeAI::GetDescriptionVisibility();
}

const FSlateBrush* SGraphNode_Selector::GetNameIcon() const
{
	const USelectorGraphNode* SelectorNode = Cast<USelectorGraphNode>(GraphNode);
	return FAppStyle::GetBrush(SelectorNode ? SelectorNode->GetNameIcon() : FName(TEXT("BTEditor.Graph.BTNode.Icon")));
}

EVisibility SGraphNode_Selector::GetBlueprintIconVisibility() const
{
	const UAIGraphNode* AINode = Cast<UAIGraphNode>(GraphNode);
	return (AINode && AINode->UsesBlueprint() && IsHighDetail()) ? EVisibility::Visible : EVisibility::Collapsed;
}

EVisibility SGraphNode_Selector::GetIndexVisibility() const
{
	// Only entries have a place in the evaluation order.
	const USelectorGraphNode_Entry* EntryNode = Cast<USelectorGraphNode_Entry>(GraphNode);
	return (EntryNode && EntryNode->GetParentEntryNode() && IsHighDetail()) ? EVisibility::Visible : EVisibility::Collapsed;
}

FText SGraphNode_Selector::GetIndexText() const
{
	const USelectorGraphNode* SelectorNode = CastChecked<USelectorGraphNode>(GraphNode);
	const UEdGraphPin* InputPin = SelectorNode->GetInputPin();
	const UEdGraphPin* ParentOutputPin = (InputPin && InputPin->LinkedTo.Num() > 0) ? InputPin->LinkedTo[0] : nullptr;

	const int32 Index = ParentOutputPin ? ParentOutputPin->LinkedTo.IndexOfByKey(InputPin) : INDEX_NONE;
	return FText::AsNumber(Index);
}

FSlateColor SGraphNode_Selector::GetIndexColor(bool bHovered) const
{
	const USelectorGraphNode* SelectorNode = CastChecked<USelectorGraphNode>(GraphNode);
	const USelectorGraphNode* ParentEntryNode = SelectorNode->GetParentEntryNode();
	const bool bHighlightHover = bHovered || (ParentEntryNode && ParentEntryNode->bHighlightChildNodeIndices);

	static const FName HoveredColor(TEXT("BTEditor.Graph.BTNode.Index.HoveredColor"));
	static const FName DefaultColor(TEXT("BTEditor.Graph.BTNode.Index.Color"));
	return FAppStyle::Get().GetSlateColor(bHighlightHover ? HoveredColor : DefaultColor);
}

void SGraphNode_Selector::OnIndexHoverStateChanged(bool bHovered)
{
	const USelectorGraphNode* SelectorNode = CastChecked<USelectorGraphNode>(GraphNode);
	if (USelectorGraphNode* ParentEntryNode = SelectorNode->GetParentEntryNode())
	{
		ParentEntryNode->bHighlightChildNodeIndices = bHovered;
	}
}

TArray<FOverlayWidgetInfo> SGraphNode_Selector::GetOverlayWidgets(bool bSelected, const FVector2f& WidgetSize) const
{
	TArray<FOverlayWidgetInfo> Widgets;

	check(NodeBody.IsValid());
	check(IndexOverlay.IsValid());

	FVector2f Origin(0.0f, 0.0f);

	// Overlays of condition sub-nodes, stacked above the body.
	for (const TSharedPtr<SGraphNode>& ConditionWidget : ConditionWidgets)
	{
		TArray<FOverlayWidgetInfo> OverlayWidgets = ConditionWidget->GetOverlayWidgets(bSelected, WidgetSize);
		for (FOverlayWidgetInfo& OverlayWidget : OverlayWidgets)
		{
			OverlayWidget.OverlayOffset.Y += Origin.Y;
		}
		Widgets.Append(OverlayWidgets);
		Origin.Y += ConditionWidget->GetDesiredSize().Y;
	}

	FOverlayWidgetInfo Overlay(IndexOverlay);
	Overlay.OverlayOffset = FVector2f(WidgetSize.X - (IndexOverlay->GetDesiredSize().X * 0.5f), Origin.Y);
	Widgets.Add(Overlay);

	return Widgets;
}

FReply SGraphNode_Selector::OnPreviewMouseButtonDown(const FGeometry& MyGeometry, const FPointerEvent& MouseEvent)
{
	// Runs before the nested composite boxes (tunneling), so a right-click outside them targets the node's own composite.
	if (MouseEvent.GetEffectingButton() == EKeys::RightMouseButton)
	{
		if (USelectorGraphNode_Condition* ConditionNode = Cast<USelectorGraphNode_Condition>(GraphNode))
		{
			ConditionNode->ResetContextMenuComposite();
		}
	}
	return SGraphNodeAI::OnPreviewMouseButtonDown(MyGeometry, MouseEvent);
}

TSharedRef<SGraphNode> SGraphNode_Selector::GetNodeUnderMouse(const FGeometry& MyGeometry, const FPointerEvent& MouseEvent)
{
	TSharedPtr<SGraphNode> SubNode = GetSubNodeUnderCursor(MyGeometry, MouseEvent);
	return SubNode.IsValid() ? SubNode.ToSharedRef() : StaticCastSharedRef<SGraphNode>(AsShared());
}

void SGraphNode_Selector::MoveTo(const FVector2f& NewPosition, FNodeSet& NodeFilter, bool bMarkDirty)
{
	SGraphNodeAI::MoveTo(NewPosition, NodeFilter, bMarkDirty);

	// Sibling order follows X position. Keep the index bubbles and the asset in sync while dragging.
	const USelectorGraphNode* SelectorNode = Cast<USelectorGraphNode>(GraphNode);
	if (!SelectorNode || SelectorNode->IsSubNode())
	{
		return;
	}

	const UEdGraphPin* InputPin = SelectorNode->GetInputPin();
	UEdGraphPin* ParentOutputPin = (InputPin && InputPin->LinkedTo.Num() == 1) ? InputPin->LinkedTo[0] : nullptr;
	if (USelectorGraph::SortChildLinks(ParentOutputPin))
	{
		if (USelectorGraph* SelectorGraph = SelectorNode->GetSelectorGraph())
		{
			SelectorGraph->UpdateAsset();
		}
	}
}

#undef LOCTEXT_NAMESPACE
