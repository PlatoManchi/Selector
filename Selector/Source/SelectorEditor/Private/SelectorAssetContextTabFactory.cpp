#include "SelectorAssetContextTabFactory.h"

#include "Styling/AppStyle.h"

#include "SelectorAssetEditorApp.h"

#define LOCTEXT_NAMESPACE "SelectorAssetContextTabFactory"

FName const FSelectorAssetContextTabFactory::_TAB_NAME_(TEXT("SelectorAssetContextTab"));

FSelectorAssetContextTabFactory::FSelectorAssetContextTabFactory(TSharedPtr<FSelectorAssetEditorApp> InApp)
	: FWorkflowTabFactory(FSelectorAssetContextTabFactory::_TAB_NAME_, InApp)
	, App(InApp)
{
	TabLabel = LOCTEXT("TabLabel", "Context");
	// Same icon as the Behavior Tree editor's Blackboard tab.
	TabIcon = FSlateIcon(FAppStyle::GetAppStyleSetName(), "BTEditor.Blackboard");

	ViewMenuDescription = LOCTEXT("ViewMenuDescription", "Context");
	ViewMenuTooltip = LOCTEXT("ViewMenuTooltip", "Show the selector's context variables.");
}

TSharedRef<SWidget> FSelectorAssetContextTabFactory::CreateTabBody(const FWorkflowTabSpawnInfo& Info) const
{
	TSharedPtr<FSelectorAssetEditorApp> PinnedApp = App.Pin();
	check(PinnedApp.IsValid());
	return PinnedApp->CreateContextWidget();
}

FText FSelectorAssetContextTabFactory::GetTabToolTipText(const FWorkflowTabSpawnInfo& Info) const
{
	return LOCTEXT("TabTooltip", "The selector's context variables: the context class's defaults, or during play the debugged Selector's live values.");
}

#undef LOCTEXT_NAMESPACE
