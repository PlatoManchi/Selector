#include "SelectorAssetEditorApp.h"

#include "AssetRegistry/AssetRegistryModule.h"
#include "ClassViewerFilter.h"
#include "ClassViewerModule.h"
#include "ContentBrowserModule.h"
#include "Editor.h"
#include "Engine/BlueprintGeneratedClass.h"
#include "Framework/Commands/GenericCommands.h"
#include "Framework/MultiBox/MultiBoxBuilder.h"
#include "GraphEditorActions.h"
#include "GraphEditor.h"
#include "IContentBrowserSingleton.h"
#include "IDetailsView.h"
#include "Kismet2/BlueprintEditorUtils.h"
#include "Kismet2/KismetEditorUtilities.h"
#include "Misc/PackageName.h"
#include "PropertyEditorModule.h"
#include "SourceCodeNavigation.h"
#include "Subsystems/AssetEditorSubsystem.h"
#include "UObject/Package.h"
#include "Components/ActorComponent.h"
#include "Engine/Engine.h"
#include "EngineUtils.h"
#include "GameFramework/Actor.h"
#include "HAL/PlatformTime.h"
#include "Widgets/Input/SComboButton.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SSpacer.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Text/STextBlock.h"
#include "WorkflowOrientedApp/SModeWidget.h"

#include "SelectorAssetAppMode.h"
#include "SelectorGraph.h"
#include "Nodes/SelectorGraphNode.h"
#include "SelectorDataAsset.h"
#include "SelectorCondition.h"
#include "SelectorContext.h"
#include "SelectorEntry.h"
#include "SelectorEditorModule.h"
#include "Selector.h"
#include "SelectorRuntimeInstance.h"

#define LOCTEXT_NAMESPACE "SelectorPlugin"

const FName FSelectorAssetEditorApp::SelectorContextModeName(TEXT("SelectorContextMode"));

namespace UE::SelectorEditor::Private
{
	/** Allows non-deprecated children of USelectorCondition, loaded or not (same as the Behavior Tree "New Decorator" filter). */
	class FNewConditionClassFilter : public IClassViewerFilter
	{
	public:
		virtual bool IsClassAllowed(const FClassViewerInitializationOptions& InInitOptions, const UClass* InClass, TSharedRef<FClassViewerFilterFuncs> InFilterFuncs) override
		{
			return InClass
				&& InClass->IsChildOf(USelectorCondition::StaticClass())
				&& !InClass->HasAnyClassFlags(CLASS_Deprecated);
		}

		virtual bool IsUnloadedClassAllowed(const FClassViewerInitializationOptions& InInitOptions, const TSharedRef<const IUnloadedBlueprintData> InUnloadedClassData, TSharedRef<FClassViewerFilterFuncs> InFilterFuncs) override
		{
			return InUnloadedClassData->IsChildOf(USelectorCondition::StaticClass())
				&& !InUnloadedClassData->HasAnyClassFlags(CLASS_Deprecated);
		}
	};
}

void FSelectorAssetEditorApp::InitEditor(const EToolkitMode::Type Mode,
	const TSharedPtr<class IToolkitHost>& InitToolkitHost, UObject* InObject)
{
	TArray<UObject*> ObjectsToEdit;
	ObjectsToEdit.Add(InObject);
	
	WorkingAsset = Cast<USelectorDataAsset>(InObject);
	check(WorkingAsset);

	WorkingGraph = GetOrCreateSelectorGraph();
	if (USelectorGraph* SelectorGraph = Cast<USelectorGraph>(WorkingGraph))
	{
		// Unbound automatically when this editor is destroyed.
		SelectorGraph->OnAssetUpdated.AddSP(this, &FSelectorAssetEditorApp::OnGraphAssetUpdated);
	}

	InitAssetEditor(
		Mode, 
		InitToolkitHost, 
		TEXT("SelectorAssetEditor"), 
		FTabManager::FLayout::NullLayout, 
		true, 
		true, 
		ObjectsToEdit);
	
	AddApplicationMode(FSelectorAssetAppMode::_MODE_NAME_, MakeShareable(new FSelectorAssetAppMode(SharedThis(this))));
	
	SetCurrentMode(FSelectorAssetAppMode::_MODE_NAME_);

	// Make the asset match the saved graph.
	UpdateAssetFromGraph();
}

USelectorGraph* FSelectorAssetEditorApp::GetOrCreateSelectorGraph()
{
	// The graph is owned and saved by the asset; only create it the first time the asset is opened.
	USelectorGraph* SelectorGraph = Cast<USelectorGraph>(WorkingAsset->GetEdGraph());
	if (SelectorGraph)
	{
		SelectorGraph->OnLoaded();
	}
	else
	{
		WorkingAsset->Modify();

		// Assets saved before the Behavior Tree style graph have a plain UEdGraph that only holds a
		// root node. Discard it; the new graph is generated from the asset's entries below.
		if (UEdGraph* LegacyGraph = WorkingAsset->GetEdGraph())
		{
			LegacyGraph->SetFlags(RF_Transient);
			LegacyGraph->Rename(nullptr, GetTransientPackage(), REN_DontCreateRedirectors | REN_NonTransactional);
		}

		SelectorGraph = NewObject<USelectorGraph>(WorkingAsset, TEXT("SelectorGraph"), RF_Transactional);
		WorkingAsset->SetEdGraph(SelectorGraph);

		SelectorGraph->GetSchema()->CreateDefaultNodesForGraph(*SelectorGraph);
		SelectorGraph->OnCreated();
		SelectorGraph->SpawnNodesFromAsset();
	}

	SelectorGraph->Initialize();

	if (!SelectorGraph->FindRootNode())
	{
		// Every graph must have a root node; restore it if it is missing.
		SelectorGraph->GetSchema()->CreateDefaultNodesForGraph(*SelectorGraph);
	}

	return SelectorGraph;
}

void FSelectorAssetEditorApp::UpdateAssetFromGraph()
{
	if (USelectorGraph* SelectorGraph = Cast<USelectorGraph>(WorkingGraph))
	{
		SelectorGraph->UpdateAsset();
	}
}

TSharedRef<SGraphEditor> FSelectorAssetEditorApp::CreateGraphEditorWidget()
{
	CreateCommandList();
	RestrictEditingCommands();

	SGraphEditor::FGraphEditorEvents GraphEvents;
	GraphEvents.OnSelectionChanged = SGraphEditor::FOnSelectionChanged::CreateSP(this, &FSelectorAssetEditorApp::OnSelectedNodesChanged);

	FGraphAppearanceInfo AppearanceInfo;
	AppearanceInfo.CornerText = LOCTEXT("GraphCornerText", "SELECTOR");

	TSharedRef<SGraphEditor> GraphEditor = SNew(SGraphEditor)
		.AdditionalCommands(GraphEditorCommands)
		.Appearance(AppearanceInfo)
		.GraphToEdit(WorkingGraph)
		.GraphEvents(GraphEvents)
		// Also shows the engine's play-session overlay on the graph while read-only.
		.IsEditable(this, &FSelectorAssetEditorApp::IsEditingAllowed);

	// FAIGraphEditor's commands act on this graph editor.
	UpdateGraphEdPtr = GraphEditor;
	return GraphEditor;
}

TSharedRef<IDetailsView> FSelectorAssetEditorApp::CreateDetailsWidget()
{
	FPropertyEditorModule& PropertyEditorModule = FModuleManager::LoadModuleChecked<FPropertyEditorModule>("PropertyEditor");

	FDetailsViewArgs DetailsViewArgs;
	DetailsViewArgs.bAllowSearch = true;
	DetailsViewArgs.bHideSelectionTip = true;
	DetailsViewArgs.bLockable = false;
	DetailsViewArgs.bSearchInitialKeyFocus = true;
	// Follows the graph selection (OnSelectedNodesChanged), not the level editor selection.
	DetailsViewArgs.bUpdatesFromSelection = false;
	DetailsViewArgs.NotifyHook = this;
	DetailsViewArgs.bShowOptions = true;
	DetailsViewArgs.bShowModifiedPropertiesOption = false;
	DetailsViewArgs.bShowScrollBar = true;

	DetailsView = PropertyEditorModule.CreateDetailView(DetailsViewArgs);
	// Also disables custom rows, such as the entry's add/remove condition buttons.
	DetailsView->SetIsPropertyEditingEnabledDelegate(FIsPropertyEditingEnabled::CreateSP(this, &FSelectorAssetEditorApp::IsEditingAllowed));

	DetailsView->SetObject(WorkingAsset);
	return DetailsView.ToSharedRef();
}

void FSelectorAssetEditorApp::OnSelectedNodesChanged(const TSet<UObject*>& NewSelection)
{
	if (!DetailsView.IsValid())
	{
		return;
	}

	// One entry or condition node shows its object; anything else (root, comments, nothing,
	// several nodes) shows the asset.
	UObject* ObjectToShow = WorkingAsset;
	if (NewSelection.Num() == 1)
	{
		const USelectorGraphNode* SelectorNode = Cast<USelectorGraphNode>(*NewSelection.CreateConstIterator());
		if (SelectorNode && SelectorNode->NodeInstance)
		{
			ObjectToShow = SelectorNode->NodeInstance;
		}
	}
	ShowInDetails(ObjectToShow);
}

namespace UE::SelectorEditor::Private
{
	static TArray<TWeakObjectPtr<USelectorCondition>> GetConditions(const USelectorEntry* Entry)
	{
		TArray<TWeakObjectPtr<USelectorCondition>> Conditions;
		if (Entry)
		{
			Conditions.Append(Entry->Conditions);
		}
		return Conditions;
	}
}

void FSelectorAssetEditorApp::ShowInDetails(UObject* Object)
{
	DetailsEntry = Cast<USelectorEntry>(Object);
	DetailsConditions = UE::SelectorEditor::Private::GetConditions(DetailsEntry.Get());
	DetailsView->SetObject(Object);
}

void FSelectorAssetEditorApp::Tick(float DeltaTime)
{
	if (!WorkingAsset)
	{
		return;
	}

	if (USelectorGraph::IsPlaySessionRunning())
	{
		AutoPickDebugTarget();
	}

	// Changes when a target is picked, on its first Select, when its owner is destroyed, when play
	// starts or ends, when the Context Class is changed, and when a Blueprint context is recompiled.
	UObject* ContextObject = FindContextObjectToShow();
	if (ContextView.IsValid() && ContextObject != ContextViewObject.Get())
	{
		ContextViewObject = ContextObject;
		ContextView->SetObject(ContextObject);
	}
}

UObject* FSelectorAssetEditorApp::FindContextObjectToShow() const
{
	if (const USelectorGraph* Graph = GetSelectorGraph())
	{
		if (USelectorContext* DebugContext = Graph->GetDebugContext())
		{
			return DebugContext;
		}
	}

	UClass* ContextClass = GetContextClass();
	return ContextClass ? ContextClass->GetDefaultObject() : nullptr;
}

bool FSelectorAssetEditorApp::IsContextEditingEnabled() const
{
	const UObject* Shown = ContextViewObject.Get();
	return Shown && !Shown->HasAnyFlags(RF_ClassDefaultObject) && USelectorGraph::IsPlaySessionRunning();
}

FText FSelectorAssetEditorApp::GetContextHeaderText() const
{
	const UClass* ContextClass = GetContextClass();
	if (!ContextClass)
	{
		return LOCTEXT("ContextHeader_NoClass", "This selector has no Context Class.");
	}

	const FText ClassName = ContextClass->GetDisplayNameText();
	if (!USelectorGraph::IsPlaySessionRunning())
	{
		return FText::Format(LOCTEXT("ContextHeader_Defaults", "{0} defaults"), ClassName);
	}

	const USelectorGraph* Graph = GetSelectorGraph();
	if (!Graph || !Graph->IsDebugTargetValid())
	{
		return FText::Format(LOCTEXT("ContextHeader_NoTarget", "No debug object selected. Showing {0} defaults."), ClassName);
	}

	const FText Target = DescribeDebugTarget(Graph->GetDebugTarget());
	if (!Graph->GetDebugContext())
	{
		return FText::Format(LOCTEXT("ContextHeader_NotStarted", "{0}: the context is created on the first Select. Showing {1} defaults."), Target, ClassName);
	}
	return FText::Format(LOCTEXT("ContextHeader_Live", "Live: {0}. Changes apply to this instance until play stops."), Target);
}

TSharedRef<SWidget> FSelectorAssetEditorApp::CreateContextWidget()
{
	FPropertyEditorModule& PropertyEditorModule = FModuleManager::LoadModuleChecked<FPropertyEditorModule>("PropertyEditor");

	FDetailsViewArgs DetailsViewArgs;
	DetailsViewArgs.bAllowSearch = true;
	DetailsViewArgs.bHideSelectionTip = true;
	DetailsViewArgs.bLockable = false;
	DetailsViewArgs.bUpdatesFromSelection = false;
	DetailsViewArgs.NameAreaSettings = FDetailsViewArgs::HideNameArea;
	DetailsViewArgs.bShowOptions = false;
	// Context data is usually runtime-only (Transient, not EditAnywhere), so show every property.
	DetailsViewArgs.bForceHiddenPropertyVisibility = true;

	ContextView = PropertyEditorModule.CreateDetailView(DetailsViewArgs);
	ContextView->SetIsPropertyEditingEnabledDelegate(FIsPropertyEditingEnabled::CreateSP(this, &FSelectorAssetEditorApp::IsContextEditingEnabled));

	ContextViewObject = FindContextObjectToShow();
	ContextView->SetObject(ContextViewObject.Get());

	return SNew(SVerticalBox)
		+ SVerticalBox::Slot()
		.AutoHeight()
		.Padding(FMargin(8.0f, 6.0f))
		[
			SNew(STextBlock)
			.Text(this, &FSelectorAssetEditorApp::GetContextHeaderText)
			.AutoWrapText(true)
		]
		+ SVerticalBox::Slot()
		.FillHeight(1.0f)
		[
			ContextView.ToSharedRef()
		];
}

TStatId FSelectorAssetEditorApp::GetStatId() const
{
	RETURN_QUICK_DECLARE_CYCLE_STAT(FSelectorAssetEditorApp, STATGROUP_Tickables);
}

void FSelectorAssetEditorApp::OnGraphAssetUpdated()
{
	USelectorEntry* Entry = DetailsEntry.Get();
	if (!DetailsView.IsValid() || !Entry)
	{
		return;
	}

	TArray<TWeakObjectPtr<USelectorCondition>> Conditions = UE::SelectorEditor::Private::GetConditions(Entry);
	if (Conditions != DetailsConditions)
	{
		DetailsConditions = MoveTemp(Conditions);
		DetailsView->ForceRefresh();
	}
}

void FSelectorAssetEditorApp::PostUndo(bool bSuccess)
{
	if (bSuccess)
	{
		// Data changes aren't recorded in transactions; rebuild them from the restored graph.
		UpdateAssetFromGraph();
	}
	FAIGraphEditor::PostUndo(bSuccess);
}

void FSelectorAssetEditorApp::PostRedo(bool bSuccess)
{
	if (bSuccess)
	{
		UpdateAssetFromGraph();
	}
	FAIGraphEditor::PostRedo(bSuccess);
}

void FSelectorAssetEditorApp::SaveAsset_Execute()
{
	UpdateAssetFromGraph();
	FWorkflowCentricApplication::SaveAsset_Execute();
}

void FSelectorAssetEditorApp::FillToolbar(FToolBarBuilder& ToolbarBuilder)
{
	ToolbarBuilder.BeginSection("Selector");
	{
		ToolbarBuilder.AddComboButton(
			FUIAction(),
			FOnGetContent::CreateSP(this, &FSelectorAssetEditorApp::HandleCreateNewConditionMenu),
			LOCTEXT("NewCondition_Label", "New Condition"),
			LOCTEXT("NewCondition_ToolTip", "Create a new selector condition Blueprint from a base class"),
			FSlateIcon(FAppStyle::GetAppStyleSetName(), "BTEditor.Graph.NewDecorator"));
	}
	ToolbarBuilder.EndSection();

	ToolbarBuilder.BeginSection("SelectorDebug");
	{
		ToolbarBuilder.AddWidget(
			// Same layout as the Behavior Tree editor's debug actor picker.
			SNew(SBox)
			.VAlign(VAlign_Center)
			.Padding(FMargin(8.0f, 0.0f))
			.Visibility(this, &FSelectorAssetEditorApp::GetDebugObjectVisibility)
			[
				SNew(SComboButton)
				.OnGetMenuContent(this, &FSelectorAssetEditorApp::HandleGetDebugTargetsMenu)
				.ToolTipText(LOCTEXT("DebugObject_ToolTip", "Selector variable to debug. The highlighted node is the entry picked by its last Select call."))
				.ButtonContent()
				[
					SNew(STextBlock)
					.Text(this, &FSelectorAssetEditorApp::GetDebugObjectText)
				]
			]);
	}
	ToolbarBuilder.EndSection();
}

USelectorGraph* FSelectorAssetEditorApp::GetSelectorGraph() const
{
	return Cast<USelectorGraph>(WorkingGraph);
}

void FSelectorAssetEditorApp::FindDebugTargets(TArray<FSelectorDebugTarget>& OutTargets) const
{
	if (!GEngine || !WorkingAsset)
	{
		return;
	}

	const auto AddTargetsFrom = [this, &OutTargets](UObject& Object)
	{
		for (TFieldIterator<FStructProperty> It(Object.GetClass()); It; ++It)
		{
			const FStructProperty* Property = *It;
			if (Property->Struct != FSelector::StaticStruct() || Property->ArrayDim != 1)
			{
				continue;
			}
			const FSelector* Instance = Property->ContainerPtrToValuePtr<FSelector>(&Object);
			if (Instance->Asset == WorkingAsset)
			{
				OutTargets.Add(FSelectorDebugTarget{ &Object, Property->GetFName() });
			}
		}
	};

	// Every PIE world, so each client of a multiplayer session can be debugged. SIE also uses a PIE world.
	for (const FWorldContext& WorldContext : GEngine->GetWorldContexts())
	{
		UWorld* World = WorldContext.World();
		if (WorldContext.WorldType != EWorldType::PIE || !World)
		{
			continue;
		}

		for (TActorIterator<AActor> ActorIt(World); ActorIt; ++ActorIt)
		{
			AActor* Actor = *ActorIt;
			AddTargetsFrom(*Actor);

			for (UActorComponent* Component : Actor->GetComponents())
			{
				if (Component)
				{
					AddTargetsFrom(*Component);
				}
			}
		}
	}
}

FText FSelectorAssetEditorApp::DescribeDebugTarget(const FSelectorDebugTarget& Target)
{
	const UObject* Owner = Target.Owner.Get();
	if (!Owner)
	{
		return LOCTEXT("DebugObject_Gone", "No debug object selected");
	}

	FString Description;
	const UActorComponent* Component = Cast<UActorComponent>(Owner);
	const AActor* Actor = Component ? Component->GetOwner() : Cast<AActor>(Owner);
	if (Actor)
	{
		Description = Actor->GetActorNameOrLabel();
		if (Component)
		{
			Description += TEXT(" \u203A ") + Component->GetName();
		}
	}
	else
	{
		Description = Owner->GetName();
	}

	// Blueprint variables keep their display name here; GetFName can differ after a rename.
	const FStructProperty* Property = FindFProperty<FStructProperty>(Owner->GetClass(), Target.PropertyName);
	Description += TEXT(" \u203A ") + (Property ? Property->GetAuthoredName() : Target.PropertyName.ToString());

	if (!Target.ResolveRuntime())
	{
		return FText::Format(LOCTEXT("DebugObject_NotStarted", "{0} (not selected yet)"), FText::FromString(Description));
	}
	return FText::FromString(Description);
}

void FSelectorAssetEditorApp::AutoPickDebugTarget() const
{
	USelectorGraph* Graph = GetSelectorGraph();
	if (!Graph || Graph->GetDebugTarget().ResolveInstance())
	{
		return;
	}

	constexpr double ScanInterval = 0.5;
	const double Now = FPlatformTime::Seconds();
	if (Now - LastAutoPickTime < ScanInterval)
	{
		return;
	}
	LastAutoPickTime = Now;

	TArray<FSelectorDebugTarget> Targets;
	FindDebugTargets(Targets);
	Graph->SetDebugTarget(Targets.IsEmpty() ? FSelectorDebugTarget() : Targets[0]);
}

FText FSelectorAssetEditorApp::GetDebugObjectText() const
{
	const USelectorGraph* Graph = GetSelectorGraph();
	if (!Graph || !Graph->GetDebugTarget().ResolveInstance())
	{
		return LOCTEXT("DebugObject_None", "No debug object selected");
	}
	return DescribeDebugTarget(Graph->GetDebugTarget());
}

TSharedRef<SWidget> FSelectorAssetEditorApp::HandleGetDebugTargetsMenu() const
{
	TArray<FSelectorDebugTarget> Targets;
	FindDebugTargets(Targets);

	FMenuBuilder MenuBuilder(/*bInShouldCloseWindowAfterMenuSelection*/ true, /*InCommandList*/ nullptr);
	if (Targets.IsEmpty())
	{
		MenuBuilder.AddMenuEntry(
			LOCTEXT("DebugObject_NoTargets", "No Selector variables use this selector"),
			FText::GetEmpty(), FSlateIcon(), FUIAction(FExecuteAction(), FCanExecuteAction::CreateLambda([] { return false; })));
	}

	const USelectorGraph* Graph = GetSelectorGraph();
	for (const FSelectorDebugTarget& Target : Targets)
	{
		const bool bIsCurrent = Graph && Graph->GetDebugTarget() == Target;
		MenuBuilder.AddMenuEntry(
			DescribeDebugTarget(Target),
			FText::GetEmpty(),
			FSlateIcon(),
			FUIAction(
				FExecuteAction::CreateSP(this, &FSelectorAssetEditorApp::HandleDebugTargetSelected, Target),
				FCanExecuteAction(),
				FIsActionChecked::CreateLambda([bIsCurrent] { return bIsCurrent; })),
			NAME_None,
			EUserInterfaceActionType::RadioButton);
	}
	return MenuBuilder.MakeWidget();
}

void FSelectorAssetEditorApp::HandleDebugTargetSelected(FSelectorDebugTarget Target) const
{
	if (USelectorGraph* Graph = GetSelectorGraph())
	{
		Graph->SetDebugTarget(Target);
	}
}

bool FSelectorAssetEditorApp::IsEditingAllowed() const
{
	return !USelectorGraph::IsPlaySessionRunning();
}

void FSelectorAssetEditorApp::RestrictEditingCommands()
{
	// SGraphEditor::IsEditable blocks mouse edits and the context menu, but not these keyboard
	// commands, which FAIGraphEditor::CreateCommandList binds without checking editability.
	// Select All and Copy don't change the asset, so they stay available.
	const auto Restrict = [this](const TSharedPtr<const FUICommandInfo>& Command, FExecuteAction Execute, TFunction<bool()> CanExecute)
	{
		GraphEditorCommands->UnmapAction(Command);
		GraphEditorCommands->MapAction(Command, MoveTemp(Execute),
			FCanExecuteAction::CreateSPLambda(this, [this, CanExecute = MoveTemp(CanExecute)] { return IsEditingAllowed() && CanExecute(); }));
	};

	Restrict(FGenericCommands::Get().Delete,
		FExecuteAction::CreateSP(this, &FSelectorAssetEditorApp::DeleteSelectedNodes), [this] { return CanDeleteNodes(); });
	Restrict(FGenericCommands::Get().Cut,
		FExecuteAction::CreateSP(this, &FSelectorAssetEditorApp::CutSelectedNodes), [this] { return CanCutNodes(); });
	Restrict(FGenericCommands::Get().Paste,
		FExecuteAction::CreateSP(this, &FSelectorAssetEditorApp::PasteNodes), [this] { return CanPasteNodes(); });
	Restrict(FGenericCommands::Get().Duplicate,
		FExecuteAction::CreateSP(this, &FSelectorAssetEditorApp::DuplicateNodes), [this] { return CanDuplicateNodes(); });
	Restrict(FGraphEditorCommands::Get().CreateComment,
		FExecuteAction::CreateSP(this, &FSelectorAssetEditorApp::OnCreateComment), [this] { return CanCreateComment(); });
}

EVisibility FSelectorAssetEditorApp::GetDebugObjectVisibility() const
{
	return IsEditingAllowed() ? EVisibility::Collapsed : EVisibility::Visible;
}

void FSelectorAssetEditorApp::FillModesToolbar(FToolBarBuilder& ToolbarBuilder)
{
	// Same layout as FBehaviorTreeEditorToolbar::FillModesToolbar.
	TAttribute<FName> GetActiveMode(SharedThis(this), &FSelectorAssetEditorApp::GetCurrentMode);
	FOnModeChangeRequested SetActiveMode = FOnModeChangeRequested::CreateSP(this, &FSelectorAssetEditorApp::HandleModeRequested);

	AddToolbarWidget(SNew(SSpacer).Size(FVector2D(4.0f, 1.0f)));

	AddToolbarWidget(
		SNew(SModeWidget, LOCTEXT("SelectorMode", "Selector"), FSelectorAssetAppMode::_MODE_NAME_)
		.OnGetActiveMode(GetActiveMode)
		.OnSetActiveMode(SetActiveMode)
		.ToolTipText(LOCTEXT("SelectorModeButtonTooltip", "Switch to Selector Mode"))
		.IconImage(FAppStyle::GetBrush("BTEditor.SwitchToBehaviorTreeMode")));

	AddToolbarWidget(SNew(SSpacer).Size(FVector2D(10.0f, 1.0f)));

	AddToolbarWidget(
		SNew(SModeWidget, LOCTEXT("SelectorContextMode", "Selector Context"), SelectorContextModeName)
		.OnGetActiveMode(GetActiveMode)
		.OnSetActiveMode(SetActiveMode)
		.CanBeSelected(this, &FSelectorAssetEditorApp::CanOpenContext)
		.ToolTipText(this, &FSelectorAssetEditorApp::GetContextModeToolTip)
		.IconImage(FAppStyle::GetBrush("BTEditor.SwitchToBlackboardMode")));

	AddToolbarWidget(SNew(SSpacer).Size(FVector2D(10.0f, 1.0f)));
}

UClass* FSelectorAssetEditorApp::GetContextClass() const
{
	return WorkingAsset ? WorkingAsset->GetContextClass().Get() : nullptr;
}

UBlueprint* FSelectorAssetEditorApp::GetContextBlueprint() const
{
	const UClass* ContextClass = GetContextClass();
	return ContextClass ? UBlueprint::GetBlueprintFromClass(ContextClass) : nullptr;
}

bool FSelectorAssetEditorApp::CanOpenContext() const
{
	if (GetContextBlueprint())
	{
		return true;
	}
	const UClass* ContextClass = GetContextClass();
	return ContextClass && FSourceCodeNavigation::CanNavigateToClass(ContextClass);
}

FText FSelectorAssetEditorApp::GetContextModeToolTip() const
{
	if (GetContextBlueprint())
	{
		return LOCTEXT("SelectorContextModeTooltip", "Open the selector's context Blueprint");
	}

	const UClass* ContextClass = GetContextClass();
	if (!ContextClass)
	{
		return LOCTEXT("SelectorContextModeMissingTooltip", "The selector has no context");
	}
	if (FSourceCodeNavigation::CanNavigateToClass(ContextClass))
	{
		return FText::Format(LOCTEXT("SelectorContextModeNativeTooltip", "Open {0} in your code editor"), ContextClass->GetDisplayNameText());
	}
	return FText::Format(LOCTEXT("SelectorContextModeNoSourceTooltip", "{0} is a native class, but its source or a code editor isn't available"), ContextClass->GetDisplayNameText());
}

void FSelectorAssetEditorApp::HandleModeRequested(FName InMode)
{
	if (InMode == SelectorContextModeName)
	{
		OpenContext();
	}
	else
	{
		SetCurrentMode(InMode);
	}
}

void FSelectorAssetEditorApp::OpenContext()
{
	if (UBlueprint* ContextBlueprint = GetContextBlueprint())
	{
		// Lets the Blueprint editor's "Selector" button come back to this selector.
		FModuleManager::GetModuleChecked<FSelectorEditorModule>("SelectorEditor").SetContextReturnTarget(ContextBlueprint, WorkingAsset);

		// Opens it, or focuses it if it is already open.
		GEditor->GetEditorSubsystem<UAssetEditorSubsystem>()->OpenEditorForAsset(ContextBlueprint);
	}
	else if (const UClass* ContextClass = GetContextClass())
	{
		// Same as the Content Browser's "Browse to C++": opens the class header in the configured IDE.
		if (FSourceCodeNavigation::CanNavigateToClass(ContextClass))
		{
			FSourceCodeNavigation::NavigateToClass(ContextClass);
		}
	}
}

TSharedRef<SWidget> FSelectorAssetEditorApp::HandleCreateNewConditionMenu() const
{
	FClassViewerInitializationOptions Options;
	Options.bShowUnloadedBlueprints = true;
	// Only classes a Blueprint can derive from (Blueprintable, not NotBlueprintable).
	Options.bIsBlueprintBaseOnly = true;
	Options.NameTypeToDisplay = EClassViewerNameTypeToDisplay::Dynamic;
	Options.ClassFilters.Add(MakeShared<UE::SelectorEditor::Private::FNewConditionClassFilter>());

	FOnClassPicked OnPicked(FOnClassPicked::CreateSP(this, &FSelectorAssetEditorApp::HandleNewConditionClassPicked));

	return FModuleManager::LoadModuleChecked<FClassViewerModule>("ClassViewer").CreateClassViewer(Options, OnPicked);
}

void FSelectorAssetEditorApp::HandleNewConditionClassPicked(UClass* InClass) const
{
	// Close the class viewer before the modal save dialog opens.
	FSlateApplication::Get().DismissAllMenus();

	if (!InClass || !WorkingAsset)
	{
		return;
	}

	// Default to the folder holding this selector, like the Behavior Tree editor does.
	FSaveAssetDialogConfig SaveAssetDialogConfig;
	SaveAssetDialogConfig.DialogTitleOverride = LOCTEXT("SaveConditionDialogTitle", "Save Condition As");
	SaveAssetDialogConfig.DefaultPath = FPaths::GetPath(WorkingAsset->GetOutermost()->GetPathName());
	SaveAssetDialogConfig.DefaultAssetName = FBlueprintEditorUtils::GetClassNameWithoutSuffix(InClass) + TEXT("_New");
	SaveAssetDialogConfig.ExistingAssetPolicy = ESaveAssetDialogExistingAssetPolicy::Disallow;

	const FContentBrowserModule& ContentBrowserModule = FModuleManager::LoadModuleChecked<FContentBrowserModule>("ContentBrowser");
	const FString SaveObjectPath = ContentBrowserModule.Get().CreateModalSaveAssetDialog(SaveAssetDialogConfig);
	if (SaveObjectPath.IsEmpty())
	{
		return;
	}

	const FString SavePackageName = FPackageName::ObjectPathToPackageName(SaveObjectPath);
	const FString SaveAssetName = FPaths::GetBaseFilename(SavePackageName);

	UPackage* Package = CreatePackage(*SavePackageName);
	if (!ensure(Package))
	{
		return;
	}

	if (UBlueprint* NewBP = FKismetEditorUtilities::CreateBlueprint(InClass, Package, FName(*SaveAssetName),
		BPTYPE_Normal, UBlueprint::StaticClass(), UBlueprintGeneratedClass::StaticClass()))
	{
		FAssetRegistryModule::AssetCreated(NewBP);
		Package->MarkPackageDirty();

		GEditor->GetEditorSubsystem<UAssetEditorSubsystem>()->OpenEditorForAsset(NewBP);
	}
}

void FSelectorAssetEditorApp::RegisterTabSpawners(const TSharedRef<FTabManager>& TabManager)
{
	FWorkflowCentricApplication::RegisterTabSpawners(TabManager);
}

FName FSelectorAssetEditorApp::GetToolkitFName() const
{
	return FName(TEXT("SelectorAssetEditorApp"));
}

FText FSelectorAssetEditorApp::GetBaseToolkitName() const
{
	return NSLOCTEXT("SelectorAssetEditorApp","SelectorEditorApp","Selector Editor App");
}

FString FSelectorAssetEditorApp::GetWorldCentricTabPrefix() const
{
	return TEXT("SelectorAssetEditorApp");
}

FLinearColor FSelectorAssetEditorApp::GetWorldCentricTabColorScale() const
{
	FLinearColor color = FColor::Magenta;
	return color;
}

FString FSelectorAssetEditorApp::GetDocumentationLink() const
{
	return TEXT("https://github.com/PlatoManchi");
}

void FSelectorAssetEditorApp::OnToolkitHostingStarted(const TSharedRef<IToolkit>& Toolkit)
{
	//FWorkflowCentricApplication::OnToolkitHostingStarted(Toolkit);
}

void FSelectorAssetEditorApp::OnToolkitHostingFinished(const TSharedRef<IToolkit>& Toolkit)
{
	//FWorkflowCentricApplication::OnToolkitHostingFinished(Toolkit);
}

#undef LOCTEXT_NAMESPACE