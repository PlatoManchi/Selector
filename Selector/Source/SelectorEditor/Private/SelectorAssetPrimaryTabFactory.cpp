#include "SelectorAssetPrimaryTabFactory.h"

#include "GraphEditor.h"

#include "SelectorAssetEditorApp.h"

#define LOCTEXT_NAMESPACE "SelectorPlugin"

FName const FSelectorAssetPrimaryTabFactory::_TAB_NAME_(TEXT("SelectorAssetPrimaryTab"));

FSelectorAssetPrimaryTabFactory::FSelectorAssetPrimaryTabFactory(TSharedPtr<FSelectorAssetEditorApp> InApp)
	: FWorkflowTabFactory(FSelectorAssetPrimaryTabFactory::_TAB_NAME_, InApp)
	, App(InApp)
{
	TabLabel = NSLOCTEXT("SelectorPrimaryTabLabel","Primary","Primary");
	TabIcon = FSlateIcon(FAppStyle::GetAppStyleSetName(), "GraphEditor.EventGraph_16x");
	
	ViewMenuDescription = NSLOCTEXT("SelectorPrimaryTabDescription","PrimaryViewDescription","Displays a primary view for whatever you want to do.");
	ViewMenuTooltip = NSLOCTEXT("SelectorPrimaryTabTooltip","PrimaryViewTooltip","Show the primary view.");
}

TSharedRef<SWidget> FSelectorAssetPrimaryTabFactory::CreateTabBody(const FWorkflowTabSpawnInfo& Info) const
{
	TSharedPtr<FSelectorAssetEditorApp> CurrentApp = App.Pin();
	
	return SNew(SVerticalBox)
		+ SVerticalBox::Slot()
		.FillHeight(1.0f)
		.HAlign(HAlign_Fill)
		[
			CurrentApp->CreateGraphEditorWidget()
		];
}

FText FSelectorAssetPrimaryTabFactory::GetTabToolTipText(const FWorkflowTabSpawnInfo& Info) const
{
	return NSLOCTEXT("SelectorPrimaryTabTooltip","PrimaryViewTooltip","Show the primary view.");
}

#undef LOCTEXT_NAMESPACE