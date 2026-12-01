// Copyright Epic Games, Inc. All Rights Reserved.

#include "SelectorEditorModule.h"
#include "SelectorAssetAction.h"
#include "IAssetTools.h"
#include "AssetToolsModule.h"
#include "PropertyEditorModule.h"
#include "AIGraphTypes.h"
#include "EdGraphUtilities.h"
#include "BlueprintEditorContext.h"
#include "Editor.h"
#include "Engine/Blueprint.h"
#include "Framework/Application/SlateApplication.h"
#include "Subsystems/AssetEditorSubsystem.h"
#include "ToolMenus.h"

#include "Selector.h"
#include "SelectorDataAsset.h"
#include "SelectorEntry.h"
#include "SelectorCondition.h"
#include "SelectorContext.h"
#include "Details/SelectorCustomization.h"
#include "Details/SelectorDetails.h"
#include "Details/SelectorEntryDetails.h"
#include "Nodes/SelectorGraphNode.h"
#include "SelectorLostMouseReleaseProcessor.h"
#include "Widgets/SGraphNode_Selector.h"

#define LOCTEXT_NAMESPACE "FSelectorEditorModule"

namespace UE::SelectorEditor::Private
{
	class FSelectorGraphNodeFactory : public FGraphPanelNodeFactory
	{
	public:
		virtual TSharedPtr<SGraphNode> CreateNode(UEdGraphNode* Node) const override
		{
			if (USelectorGraphNode* SelectorNode = Cast<USelectorGraphNode>(Node))
			{
				return SNew(SGraphNode_Selector, SelectorNode);
			}
			return nullptr;
		}
	};
}

void FSelectorEditorModule::StartupModule()
{
	// This code will execute after your module is loaded into memory; the exact timing is specified in the .uplugin file per-module
#if PLATFORM_LINUX
	// Linux drops the mouse release when a graph action menu closes during the press. See the class comment.
	if (FSlateApplication::IsInitialized())
	{
		LostMouseReleaseProcessor = MakeShared<FSelectorLostMouseReleaseProcessor>();
		FSlateApplication::Get().RegisterInputPreProcessor(LostMouseReleaseProcessor);
	}
#endif

	IAssetTools& AssetToolsModule = IAssetTools::Get();
	EAssetTypeCategories::Type AssetType = AssetToolsModule.RegisterAdvancedAssetCategory(FName(TEXT("Selector")), FText::FromString("Selector"));
	TSharedPtr<FSelectorAssetAction> SelectorAssetAction = MakeShareable(new FSelectorAssetAction(AssetType));
	AssetToolsModule.RegisterAssetTypeActions(SelectorAssetAction.ToSharedRef());

	FPropertyEditorModule& PropertyEditorModule = FModuleManager::LoadModuleChecked<FPropertyEditorModule>("PropertyEditor");
	PropertyEditorModule.RegisterCustomClassLayout(USelectorDataAsset::StaticClass()->GetFName(),
		FOnGetDetailCustomizationInstance::CreateStatic(&FSelectorDetails::MakeInstance));
	PropertyEditorModule.RegisterCustomClassLayout(USelectorEntry::StaticClass()->GetFName(),
		FOnGetDetailCustomizationInstance::CreateStatic(&FSelectorEntryDetails::MakeInstance));
	PropertyEditorModule.RegisterCustomPropertyTypeLayout(FSelector::StaticStruct()->GetFName(),
		FOnGetPropertyTypeCustomizationInstance::CreateStatic(&FSelectorCustomization::MakeInstance));
	PropertyEditorModule.NotifyCustomizationModuleChanged();

	GraphNodeFactory = MakeShared<UE::SelectorEditor::Private::FSelectorGraphNodeFactory>();
	FEdGraphUtilities::RegisterVisualNodeFactory(GraphNodeFactory);

	UToolMenus::RegisterStartupCallback(FSimpleMulticastDelegate::FDelegate::CreateRaw(this, &FSelectorEditorModule::RegisterBlueprintEditorToolbarExtension));
}

void FSelectorEditorModule::RegisterBlueprintEditorToolbarExtension()
{
	FToolMenuOwnerScoped OwnerScoped(this);

	// FBlueprintEditor::GetToolkitFName() is "BlueprintEditor"; see FAssetEditorToolkit::GetToolMenuToolbarName.
	UToolMenu* Toolbar = UToolMenus::Get()->ExtendMenu("AssetEditor.BlueprintEditor.ToolBar");
	FToolMenuSection& Section = Toolbar->AddSection("SelectorContext");
	Section.InsertPosition = FToolMenuInsert("Compile", EToolMenuInsertType::After);
	Section.AddDynamicEntry("ReturnToSelector", FNewToolMenuSectionDelegate::CreateLambda([this](FToolMenuSection& InSection)
	{
		const UBlueprintEditorToolMenuContext* Context = InSection.FindContext<UBlueprintEditorToolMenuContext>();
		UBlueprint* Blueprint = Context ? Context->GetBlueprintObj() : nullptr;
		if (!Blueprint || !Blueprint->GeneratedClass || !Blueprint->GeneratedClass->IsChildOf(USelectorContext::StaticClass()))
		{
			return;
		}

		// Only offered when this context was opened from a selector, since many selectors can share it.
		if (!FindContextReturnTarget(Blueprint))
		{
			return;
		}

		TWeakObjectPtr<UBlueprint> WeakBlueprint = Blueprint;
		InSection.AddEntry(FToolMenuEntry::InitToolBarButton(
			"ReturnToSelector",
			FUIAction(FExecuteAction::CreateLambda([this, WeakBlueprint]()
			{
				if (USelectorDataAsset* Selector = FindContextReturnTarget(WeakBlueprint.Get()))
				{
					GEditor->GetEditorSubsystem<UAssetEditorSubsystem>()->OpenEditorForAsset(Selector);
				}
			})),
			LOCTEXT("ReturnToSelector_Label", "Selector"),
			LOCTEXT("ReturnToSelector_ToolTip", "Return to the selector this context was opened from"),
			FSlateIcon(FAppStyle::GetAppStyleSetName(), "BTEditor.SwitchToBehaviorTreeMode")));
	}));
}

void FSelectorEditorModule::SetContextReturnTarget(UBlueprint* ContextBlueprint, USelectorDataAsset* Selector)
{
	if (ContextBlueprint && Selector)
	{
		ContextReturnTargets.Add(ContextBlueprint, Selector);
	}
}

USelectorDataAsset* FSelectorEditorModule::FindContextReturnTarget(const UBlueprint* ContextBlueprint) const
{
	const TWeakObjectPtr<USelectorDataAsset>* Selector = ContextBlueprint
		? ContextReturnTargets.Find(TWeakObjectPtr<UBlueprint>(const_cast<UBlueprint*>(ContextBlueprint)))
		: nullptr;
	return Selector ? Selector->Get() : nullptr;
}

void FSelectorEditorModule::ShutdownModule()
{
	UToolMenus::UnRegisterStartupCallback(this);
	UToolMenus::UnregisterOwner(this);
	ContextReturnTargets.Reset();

	if (LostMouseReleaseProcessor.IsValid())
	{
		if (FSlateApplication::IsInitialized())
		{
			FSlateApplication::Get().UnregisterInputPreProcessor(LostMouseReleaseProcessor);
		}
		LostMouseReleaseProcessor.Reset();
	}

	if (GraphNodeFactory.IsValid())
	{
		FEdGraphUtilities::UnregisterVisualNodeFactory(GraphNodeFactory);
		GraphNodeFactory.Reset();
	}

	ConditionClassCache.Reset();

	if (FPropertyEditorModule* PropertyEditorModule = FModuleManager::GetModulePtr<FPropertyEditorModule>("PropertyEditor"))
	{
		// Classes may already be destroyed at shutdown, so use the literal type names (no U prefix).
		PropertyEditorModule->UnregisterCustomClassLayout(TEXT("SelectorDataAsset"));
		PropertyEditorModule->UnregisterCustomClassLayout(TEXT("SelectorEntry"));
		PropertyEditorModule->UnregisterCustomPropertyTypeLayout(TEXT("Selector"));
		PropertyEditorModule->NotifyCustomizationModuleChanged();
	}
}

FGraphNodeClassHelper& FSelectorEditorModule::GetConditionClassCache()
{
	if (!ConditionClassCache.IsValid())
	{
		ConditionClassCache = MakeShared<FGraphNodeClassHelper>(USelectorCondition::StaticClass());
		FGraphNodeClassHelper::AddObservedBlueprintClasses(USelectorCondition::StaticClass());
		ConditionClassCache->UpdateAvailableBlueprintClasses();
	}
	return *ConditionClassCache;
}

#undef LOCTEXT_NAMESPACE
	
IMPLEMENT_MODULE(FSelectorEditorModule, SelectorEditor)
