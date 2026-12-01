#include "SelectorDetails.h"

#include "DetailLayoutBuilder.h"

#include "SelectorDataAsset.h"

TSharedRef<IDetailCustomization> FSelectorDetails::MakeInstance()
{
	return MakeShared<FSelectorDetails>();
}

void FSelectorDetails::CustomizeDetails(IDetailLayoutBuilder& DetailBuilder)
{
	// The entry tree (Root->Entries) is edited in the selector graph: select a node to edit it.
	DetailBuilder.HideProperty(USelectorDataAsset::GetRootPropertyName());

	// Set once when the asset is created and can't be changed afterwards.
	DetailBuilder.HideProperty(USelectorDataAsset::GetReturnTypePropertyName());
}
