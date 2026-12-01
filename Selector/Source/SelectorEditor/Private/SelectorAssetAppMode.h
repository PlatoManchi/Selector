#pragma once

#include "CoreMinimal.h"
#include "WorkflowOrientedApp/ApplicationMode.h"
#include "WorkflowOrientedApp/WorkflowTabManager.h"

class FWorkflowCentricApplication;

class FSelectorAssetAppMode : public FApplicationMode
{
public:
	FSelectorAssetAppMode(TSharedPtr<class FSelectorAssetEditorApp> InApp);
	
	static FName const _MODE_NAME_;
	
private:
	// ~ FApplicationMode Begin
	virtual void RegisterTabFactories(TSharedPtr<FTabManager> InTabManager) override;
	virtual void PreDeactivateMode() override;
	virtual void PostActivateMode() override;
	// ~ FApplicationMode End
	
	TWeakPtr<class FSelectorAssetEditorApp> App;
	FWorkflowAllowedTabSet Tabs;
};
