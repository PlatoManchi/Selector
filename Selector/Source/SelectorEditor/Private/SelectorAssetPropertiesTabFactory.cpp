#include "SelectorAssetPropertiesTabFactory.h"

#include "IDetailsView.h"

#include "SelectorAssetEditorApp.h"

#define LOCTEXT_NAMESPACE "SelectorPlugin"

FName const FSelectorAssetPropertiesTabFactory::_TAB_NAME_(TEXT("SelectorAssetPropertiesTab"));

FSelectorAssetPropertiesTabFactory::FSelectorAssetPropertiesTabFactory(TSharedPtr<FSelectorAssetEditorApp> app)
	: FWorkflowTabFactory(FSelectorAssetPropertiesTabFactory::_TAB_NAME_, app)
	, m_app(app)
{
	TabLabel = NSLOCTEXT("SelectorProperties_TabLabel","Details","Details");
	TabIcon = FSlateIcon(FAppStyle::GetAppStyleSetName(), "Icons.Details");
	
	ViewMenuDescription = NSLOCTEXT("SelectorPropertiesTabDescription","PropertiesViewDescription","Displays a Properties view for current object.");
	ViewMenuTooltip = NSLOCTEXT("SelectorPropertiesTabTooltip","PropertiesViewTooltip","Show the Properties view.");
}

TSharedRef<SWidget> FSelectorAssetPropertiesTabFactory::CreateTabBody(const FWorkflowTabSpawnInfo& Info) const
{
	TSharedPtr<FSelectorAssetEditorApp> app = m_app.Pin();
	return SNew(SVerticalBox)
		+ SVerticalBox::Slot()
		.FillHeight(1.0f)
		.HAlign(HAlign_Fill)
		[
			app->CreateDetailsWidget()
		];
}

FText FSelectorAssetPropertiesTabFactory::GetTabToolTipText(const FWorkflowTabSpawnInfo& Info) const
{
	//return FWorkflowTabFactory::GetTabToolTipText(Info);
	return NSLOCTEXT("SelectorPropertiesTabTooltip","PropertiesViewTooltip","Show the Properties view.");
}

#undef LOCTEXT_NAMESPACE