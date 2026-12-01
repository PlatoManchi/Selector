// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "Modules/ModuleManager.h"

class UBlueprint;
class USelectorDataAsset;
struct FGraphNodeClassHelper;
struct FGraphPanelNodeFactory;

class FSelectorEditorModule : public IModuleInterface
{
public:

	/** IModuleInterface implementation */
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;

	/** Native and Blueprint USelectorCondition classes offered by an entry's "Add Condition" menu. Created on first use. */
	FGraphNodeClassHelper& GetConditionClassCache();

	/** Remembers which selector opened ContextBlueprint, for the Blueprint editor's "Selector" button. */
	void SetContextReturnTarget(UBlueprint* ContextBlueprint, USelectorDataAsset* Selector);

	/** Selector that last opened ContextBlueprint, if it still exists. */
	USelectorDataAsset* FindContextReturnTarget(const UBlueprint* ContextBlueprint) const;

private:
	/** Adds the "Selector" button to the toolbar of Blueprint editors editing a USelectorContext Blueprint. */
	void RegisterBlueprintEditorToolbarExtension();

	TSharedPtr<FGraphNodeClassHelper> ConditionClassCache;

	/** Context Blueprint -> selector it was opened from. Weak: neither side is kept alive. */
	TMap<TWeakObjectPtr<UBlueprint>, TWeakObjectPtr<USelectorDataAsset>> ContextReturnTargets;

	/** Creates SGraphNode_Selector widgets for selector graph nodes. */
	TSharedPtr<FGraphPanelNodeFactory> GraphNodeFactory;

	/** Linux only: restores the mouse release lost when a graph action menu closes during the press. */
	TSharedPtr<class FSelectorLostMouseReleaseProcessor> LostMouseReleaseProcessor;
};
