#pragma once

#include "CoreMinimal.h"
#include "AIGraphEditor.h"
#include "TickableEditorObject.h"
#include "WorkflowOrientedApp/WorkflowCentricApplication.h"

class IDetailsView;
class SGraphEditor;
class USelectorGraph;
struct FSelectorDebugTarget;

/**
 * Asset editor for USelectorDataAsset. FAIGraphEditor provides the graph commands (delete, copy, paste,
 * duplicate, comments) and undo handling used by Behavior Tree style editors.
 */
class FSelectorAssetEditorApp : public FWorkflowCentricApplication, public FAIGraphEditor, public FNotifyHook, public FTickableEditorObject
{
public:
	// ~ FTickableEditorObject Begin
	/** During play, picks a debug target if needed. Keeps the Context tab on the context it should show. */
	virtual void Tick(float DeltaTime) override;
	virtual TStatId GetStatId() const override;
	virtual ETickableTickType GetTickableTickType() const override { return ETickableTickType::Always; }
	// ~ FTickableEditorObject End

	void InitEditor(const EToolkitMode::Type Mode, const TSharedPtr<class IToolkitHost>& InitToolkithost, UObject* InObject);

	// ~ FWorkflowCentricApplication Begin
	virtual void RegisterTabSpawners(const TSharedRef<FTabManager>& TabManager) override;
	virtual FName GetToolkitFName() const override;
	virtual FText GetBaseToolkitName() const override;
	virtual FString GetWorldCentricTabPrefix() const override;
	virtual FLinearColor GetWorldCentricTabColorScale() const override;
	virtual FString GetDocumentationLink() const override;
	virtual void OnToolkitHostingStarted(const TSharedRef<IToolkit>& Toolkit) override;
	virtual void OnToolkitHostingFinished(const TSharedRef<IToolkit>& Toolkit) override;
	virtual void SaveAsset_Execute() override;
	// ~ FWorkflowCentricApplication End

	// ~ FAIGraphEditor Begin
	virtual void OnSelectedNodesChanged(const TSet<UObject*>& NewSelection) override;
	virtual void PostUndo(bool bSuccess) override;
	virtual void PostRedo(bool bSuccess) override;
	// ~ FAIGraphEditor End

	/** Graph editor for the primary tab. */
	TSharedRef<SGraphEditor> CreateGraphEditorWidget();

	/** Details view for the details tab. Shows the selected node's entry or condition, or the asset. */
	TSharedRef<IDetailsView> CreateDetailsWidget();

	/**
	 * View for the Context tab, like the Behavior Tree editor's Blackboard tab: the context class's
	 * defaults (read-only), or during play the debug target's live context once it has run Select (editable).
	 */
	TSharedRef<SWidget> CreateContextWidget();

	/** Adds the Selector section (New Condition) to the asset editor toolbar. */
	void FillToolbar(FToolBarBuilder& ToolbarBuilder);

	/** Adds the Selector / Selector Context mode buttons, like the Behavior Tree / Blackboard switcher. */
	void FillModesToolbar(FToolBarBuilder& ToolbarBuilder);

	/** Name the Selector Context button reports. Not a registered application mode: it opens the context Blueprint instead. */
	static const FName SelectorContextModeName;

	class USelectorDataAsset* GetWorkingAsset() const { return WorkingAsset; }
	class UEdGraph* GetWorkingGraph() const { return WorkingGraph; }

private:
	/** Returns the asset's USelectorGraph, creating it (or replacing a graph saved by an older version) if needed. */
	USelectorGraph* GetOrCreateSelectorGraph();

	/** Rebuilds the asset's entry tree from the graph. */
	void UpdateAssetFromGraph();

	/** Shows Object in the details view and remembers the conditions it lists (entries only). */
	void ShowInDetails(UObject* Object);

	/**
	 * Graph changes (adding, removing or moving a condition, undo) don't change the selection, so the
	 * Details panel of a selected entry would keep listing its old conditions. Refreshes it when they differ.
	 */
	void OnGraphAssetUpdated();

	/** Class viewer listing every class a new condition Blueprint can derive from. */
	TSharedRef<SWidget> HandleCreateNewConditionMenu() const;

	/** Asks where to save, then creates and opens a Blueprint derived from InClass. */
	void HandleNewConditionClassPicked(UClass* InClass) const;

	/** Blueprint that generated the Context's class, or null for a native context class. */
	class UBlueprint* GetContextBlueprint() const;

	/** The Context's class, or null if the selector has no context. */
	UClass* GetContextClass() const;

	/** True for a Blueprint context, or a native context whose source can be opened in the code editor. */
	bool CanOpenContext() const;
	FText GetContextModeToolTip() const;

	/**
	 * False while a play session (PIE or SIE) runs: the asset is shared by every running Selector
	 * Instance, so the graph and details are read-only, as in the Behavior Tree editor while debugging.
	 */
	bool IsEditingAllowed() const;

	/** Re-binds FAIGraphEditor's editing commands so they're also disabled while IsEditingAllowed is false. */
	void RestrictEditingCommands();

	/** Toolbar picker text while a play session runs: the Selector variable being debugged. */
	FText GetDebugObjectText() const;
	EVisibility GetDebugObjectVisibility() const;

	/** Picker menu: every Selector variable using this asset in the running play worlds. */
	TSharedRef<SWidget> HandleGetDebugTargetsMenu() const;
	void HandleDebugTargetSelected(FSelectorDebugTarget Target) const;

	/** Top-level FSelector properties of play-world actors and their components whose Asset is this asset. */
	void FindDebugTargets(TArray<FSelectorDebugTarget>& OutTargets) const;

	/** Picks the first available target when none is picked or the picked one is gone. Throttled: it scans the play worlds. */
	void AutoPickDebugTarget() const;

	/** "Actor › Component › Variable", plus a note when it hasn't run Select yet. */
	static FText DescribeDebugTarget(const FSelectorDebugTarget& Target);

	USelectorGraph* GetSelectorGraph() const;

	/** Last AutoPickDebugTarget scan, in FPlatformTime::Seconds. */
	mutable double LastAutoPickTime = 0.0;

	/** Mode switcher callback: opens the context Blueprint for SelectorContextModeName, otherwise switches mode. */
	void HandleModeRequested(FName InMode);

	/**
	 * Blueprint context: opens (or focuses) it in the Blueprint editor, remembering this selector to return to.
	 * Native context: opens the class's header in the configured source code editor.
	 */
	void OpenContext();

	UPROPERTY()
	class USelectorDataAsset* WorkingAsset = nullptr;

	UPROPERTY()
	class UEdGraph* WorkingGraph = nullptr;

	TSharedPtr<IDetailsView> DetailsView;

	/** Entry shown in the details view and the conditions FSelectorEntryDetails listed for it. */
	TWeakObjectPtr<class USelectorEntry> DetailsEntry;

	/** Context tab's view and the object it shows. */
	TSharedPtr<IDetailsView> ContextView;
	TWeakObjectPtr<UObject> ContextViewObject;

	/** The debug target's live context during play once it exists, otherwise the context class's defaults. */
	UObject* FindContextObjectToShow() const;

	/**
	 * The Context tab is editable only while it shows a live runtime context during play, so values
	 * can be tweaked for debugging. Class defaults are never edited here: that would change the class.
	 */
	bool IsContextEditingEnabled() const;

	/** Context tab header: whose context, or which class's defaults, the view shows. */
	FText GetContextHeaderText() const;
	TArray<TWeakObjectPtr<class USelectorCondition>> DetailsConditions;
};
