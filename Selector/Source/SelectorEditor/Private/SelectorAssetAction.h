#pragma once

#include "CoreMinimal.h"
#include "AssetTypeActions_Base.h"

class FSelectorAssetAction : public FAssetTypeActions_Base
{
public:
	FSelectorAssetAction(EAssetTypeCategories::Type category);
	
	// ~ FAssetTypeActions_Base
	virtual FText GetName() const override;
	virtual FColor GetTypeColor() const override;
	virtual UClass* GetSupportedClass() const override;
	virtual void OpenAssetEditor(const TArray<UObject*>& InObjects, TSharedPtr<IToolkitHost> EditWithinLevelEditor = TSharedPtr<IToolkitHost>()) override;
	virtual uint32 GetCategories() override;
	
private:
	EAssetTypeCategories::Type AssetCategory;
};
