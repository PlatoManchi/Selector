#include "SelectorAssetAction.h"
#include "SelectorDataAsset.h"
#include "SelectorAssetEditorApp.h"

FSelectorAssetAction::FSelectorAssetAction(EAssetTypeCategories::Type category)
	: AssetCategory(category)
{
	
}

FText FSelectorAssetAction::GetName() const
{
	return FText::FromString("Selector");
}

FColor FSelectorAssetAction::GetTypeColor() const
{
	return FColor::Magenta;
}

UClass* FSelectorAssetAction::GetSupportedClass() const
{
	return USelectorDataAsset::StaticClass();
}

void FSelectorAssetAction::OpenAssetEditor(const TArray<UObject*>& InObjects, TSharedPtr<IToolkitHost> EditWithinLevelEditor)
{
	EToolkitMode::Type Mode = EditWithinLevelEditor.IsValid() ? EToolkitMode::WorldCentric : EToolkitMode::Standalone;
	
	for (UObject* Obj : InObjects)
	{
		if (USelectorDataAsset* Selector = Cast<USelectorDataAsset>(Obj))
		{
			TSharedRef<FSelectorAssetEditorApp> Editor(new FSelectorAssetEditorApp());
			Editor->InitEditor(Mode, EditWithinLevelEditor, Selector);
		}
	}
}

uint32 FSelectorAssetAction::GetCategories()
{
	return AssetCategory;
}