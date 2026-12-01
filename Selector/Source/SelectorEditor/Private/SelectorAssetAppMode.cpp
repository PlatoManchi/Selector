#include "SelectorAssetAppMode.h"

#include "Framework/MultiBox/MultiBoxExtender.h"
#include "SelectorAssetEditorApp.h"
#include "SelectorAssetContextTabFactory.h"
#include "SelectorAssetPrimaryTabFactory.h"
#include "SelectorAssetPropertiesTabFactory.h"

FName const FSelectorAssetAppMode::_MODE_NAME_(TEXT("SelectorAssetAppMode"));

FSelectorAssetAppMode::FSelectorAssetAppMode(TSharedPtr<FSelectorAssetEditorApp> InApp)
	: FApplicationMode(FSelectorAssetAppMode::_MODE_NAME_)
	, App(InApp)
{
	Tabs.RegisterFactory(MakeShareable(new FSelectorAssetPrimaryTabFactory(InApp)));
	Tabs.RegisterFactory(MakeShareable(new FSelectorAssetPropertiesTabFactory(InApp)));
	Tabs.RegisterFactory(MakeShareable(new FSelectorAssetContextTabFactory(InApp)));

	// FWorkflowCentricApplication::SetCurrentMode adds this extender to the toolbar.
	ToolbarExtender = MakeShared<FExtender>();
	ToolbarExtender->AddToolBarExtension("Asset", EExtensionHook::After, InApp->GetToolkitCommands(),
		FToolBarExtensionDelegate::CreateSP(InApp.ToSharedRef(), &FSelectorAssetEditorApp::FillModesToolbar));
	ToolbarExtender->AddToolBarExtension("Asset", EExtensionHook::After, InApp->GetToolkitCommands(),
		FToolBarExtensionDelegate::CreateSP(InApp.ToSharedRef(), &FSelectorAssetEditorApp::FillToolbar));

	// Large graph on the left; Details above Context on the right. The layout name is versioned so
	// layouts saved by older versions (without the Context tab) are not restored.
	TabLayout = FTabManager::NewLayout(TEXT("SelectorAssetAppMode_Layout_v2"))
		->AddArea
		(
			FTabManager::NewPrimaryArea()->SetOrientation(Orient_Vertical)
			->Split
			(
				FTabManager::NewSplitter()
				->SetOrientation(Orient_Horizontal)
				->Split
				(
					FTabManager::NewStack()
						->SetSizeCoefficient(0.7f)
						->AddTab(FSelectorAssetPrimaryTabFactory::_TAB_NAME_, ETabState::OpenedTab)
				)
				->Split
				(
					FTabManager::NewSplitter()
					->SetOrientation(Orient_Vertical)
					->SetSizeCoefficient(0.3f)
					->Split
					(
						FTabManager::NewStack()
							->SetSizeCoefficient(0.6f)
							->AddTab(FSelectorAssetPropertiesTabFactory::_TAB_NAME_, ETabState::OpenedTab)
					)
					->Split
					(
						FTabManager::NewStack()
							->SetSizeCoefficient(0.4f)
							->AddTab(FSelectorAssetContextTabFactory::_TAB_NAME_, ETabState::OpenedTab)
					)
				)
			)
		);
}

void FSelectorAssetAppMode::RegisterTabFactories(TSharedPtr<FTabManager> InTabManager)
{
	TSharedPtr<FSelectorAssetEditorApp> CurrentApp = App.Pin();
	CurrentApp->PushTabFactories(Tabs);
	
	FApplicationMode::RegisterTabFactoriesWithAppAndManager(CurrentApp.Get(), InTabManager.ToSharedRef());
}

void FSelectorAssetAppMode::PreDeactivateMode()
{
	FApplicationMode::PreDeactivateMode();
}

void FSelectorAssetAppMode::PostActivateMode()
{
	FApplicationMode::PostActivateMode();
}
