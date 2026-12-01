#pragma once

#include "CoreMinimal.h"
#include "WorkflowOrientedApp/WorkflowTabFactory.h"

class FSelectorAssetPrimaryTabFactory : public FWorkflowTabFactory
{
public:
	FSelectorAssetPrimaryTabFactory(TSharedPtr<class FSelectorAssetEditorApp> InApp);
	
	// ~ FWorkflowTabFactory Begin
	virtual TSharedRef<SWidget> CreateTabBody(const FWorkflowTabSpawnInfo& Info) const override;
	virtual FText GetTabToolTipText(const FWorkflowTabSpawnInfo& Info) const override;
	// ~ FWorkflowTabFactory End
	
	static FName const _TAB_NAME_;
private:
	TWeakPtr<class FSelectorAssetEditorApp> App;
};
