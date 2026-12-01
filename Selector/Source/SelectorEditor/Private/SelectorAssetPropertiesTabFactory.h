#pragma once

#include "CoreMinimal.h"
#include "WorkflowOrientedApp/WorkflowTabFactory.h"

class FSelectorAssetPropertiesTabFactory : public FWorkflowTabFactory
{
public:
	FSelectorAssetPropertiesTabFactory(TSharedPtr<class FSelectorAssetEditorApp> app);
	
	// ~ FWorkflowTabFactory Begin
	virtual TSharedRef<SWidget> CreateTabBody(const FWorkflowTabSpawnInfo& Info) const override;
	virtual FText GetTabToolTipText(const FWorkflowTabSpawnInfo& Info) const override;
	// ~ FWorkflowTabFactory End
	
	static FName const _TAB_NAME_;
private:
	TWeakPtr<class FSelectorAssetEditorApp> m_app;
};
