#pragma once

#include "CoreMinimal.h"
#include "IDetailCustomization.h"

/**
 * Details customization for a USelectorEntry selected in the selector graph.
 * Hides the Entries and Conditions arrays: the graph owns them (links and condition sub-nodes), and
 * USelectorGraph::UpdateAsset would overwrite edits made to them directly. Instead, a Conditions
 * category (shown after Result) lists each condition with its editable properties, and its add and
 * remove buttons create or delete condition sub-nodes in the graph.
 */
class FSelectorEntryDetails : public IDetailCustomization
{
public:
	static TSharedRef<IDetailCustomization> MakeInstance();

	virtual void CustomizeDetails(IDetailLayoutBuilder& DetailBuilder) override;
};
