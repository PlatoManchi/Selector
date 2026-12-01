#pragma once

#include "CoreMinimal.h"
#include "WorkflowOrientedApp/WorkflowTabFactory.h"

/**
 * "Context" tab of the selector asset editor, like the Behavior Tree editor's Blackboard tab: shows
 * the variables of the selector's context class, and during play the debugged instance's live values.
 */
class FSelectorAssetContextTabFactory : public FWorkflowTabFactory
{
public:
	FSelectorAssetContextTabFactory(TSharedPtr<class FSelectorAssetEditorApp> InApp);

	// ~ FWorkflowTabFactory Begin
	virtual TSharedRef<SWidget> CreateTabBody(const FWorkflowTabSpawnInfo& Info) const override;
	virtual FText GetTabToolTipText(const FWorkflowTabSpawnInfo& Info) const override;
	// ~ FWorkflowTabFactory End

	static FName const _TAB_NAME_;

private:
	TWeakPtr<class FSelectorAssetEditorApp> App;
};
