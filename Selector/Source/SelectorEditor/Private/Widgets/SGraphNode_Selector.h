#pragma once

#include "CoreMinimal.h"
#include "SGraphNodeAI.h"

class IDetailTreeNode;
class IPropertyRowGenerator;
class SBorder;
class SHorizontalBox;
class SVerticalBox;
class USelectorCompositeCondition;
class USelectorGraphNode;

/**
 * Behavior Tree style widget for selector graph nodes. The layout is adapted from
 * SGraphNode_BehaviorTree (private to BehaviorTreeEditor): conditions are listed above the body
 * like decorators, and an index bubble shows the evaluation order among siblings.
 */
class SGraphNode_Selector : public SGraphNodeAI
{
public:
	SLATE_BEGIN_ARGS(SGraphNode_Selector) {}
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs, USelectorGraphNode* InNode);

	// ~ SGraphNode Begin
	virtual void UpdateGraphNode() override;
	virtual void CreatePinWidgets() override;
	virtual void AddPin(const TSharedRef<SGraphPin>& PinToAdd) override;
	virtual TArray<FOverlayWidgetInfo> GetOverlayWidgets(bool bSelected, const FVector2f& WidgetSize) const override;
	virtual TSharedRef<SGraphNode> GetNodeUnderMouse(const FGeometry& MyGeometry, const FPointerEvent& MouseEvent) override;
	virtual void MoveTo(const FVector2f& NewPosition, FNodeSet& NodeFilter, bool bMarkDirty = true) override;
	// ~ SGraphNode End

	// ~ SWidget Begin
	/** Clears a condition node's context menu target before nested composite boxes see the right-click. */
	virtual FReply OnPreviewMouseButtonDown(const FGeometry& MyGeometry, const FPointerEvent& MouseEvent) override;
	// ~ SWidget End

protected:
	// ~ SGraphNodeAI Begin
	virtual EVisibility GetDescriptionVisibility() const override;
	virtual const FSlateBrush* GetNameIcon() const override;
	// ~ SGraphNodeAI End

private:
	void AddCondition(TSharedPtr<SGraphNode> ConditionWidget);

	FSlateColor GetBorderBackgroundColor() const;
	FSlateColor GetBackgroundColor() const;
	EVisibility GetBlueprintIconVisibility() const;
	FText GetPinTooltip(UEdGraphPin* GraphPinObj) const;

	EVisibility GetIndexVisibility() const;
	FText GetIndexText() const;
	FSlateColor GetIndexColor(bool bHovered) const;
	void OnIndexHoverStateChanged(bool bHovered);

	/** Visible only when the graph is zoomed in far enough. */
	bool IsHighDetail() const;

	/** Points the row generator at the node's instance. Entry and condition nodes only. */
	void UpdatePropertyRowGenerator();

	/**
	 * Rebuilds the in-node property editor from the row generator's current rows: the Result value
	 * for entry nodes, every editable property for condition nodes.
	 */
	void RebuildPropertyWidgets();

	/** Adds the property rows below Nodes, skipping category and advanced groups. */
	void AddPropertyRowsFlattened(const TArray<TSharedRef<IDetailTreeNode>>& Nodes);

	/**
	 * Adds Node's name and value widgets to TargetBox, then its children (array elements, struct members), indented.
	 * A non-empty LabelOverride replaces the property's own name widget.
	 */
	void AddPropertyRow(const TSharedRef<IDetailTreeNode>& Node, int32 Depth, const TSharedRef<SVerticalBox>& TargetBox, const FText& LabelOverride = FText::GetEmpty());

	/**
	 * Adds the elements of a composite condition's Conditions array (ArrayNode) to TargetBox, each in
	 * its own inset box, with the composite's operator text ("OR", "AND") between them.
	 */
	void AddCompositeConditionRows(const TSharedRef<IDetailTreeNode>& ArrayNode, const USelectorCompositeCondition& Composite, int32 Depth, const TSharedRef<SVerticalBox>& TargetBox);

	/** False while the graph is read-only (play session, or a non-editable graph): greys out the in-node property editor. */
	bool IsPropertyEditingEnabled() const;

	EVisibility GetPropertyVisibility() const;

	TArray<TSharedPtr<SGraphNode>> ConditionWidgets;
	TSharedPtr<SVerticalBox> ConditionsBox;
	TSharedPtr<SHorizontalBox> OutputPinBox;

	/** Index bubble, drawn as an overlay on the right edge of the body. */
	TSharedPtr<SWidget> IndexOverlay;

	/**
	 * Builds the same name and value widgets the Details panel uses for the entry's Result (or the
	 * condition's properties), so they can be edited in the node, like a Blueprint variable's Default Value. Edits go through
	 * property handles, so they are transacted and update the Details panel.
	 */
	TSharedPtr<IPropertyRowGenerator> PropertyRowGenerator;
	TSharedPtr<SVerticalBox> PropertyBox;

	/** Node body, kept so the index overlay can be placed next to it. */
	TSharedPtr<SBorder> NodeBody;
};
