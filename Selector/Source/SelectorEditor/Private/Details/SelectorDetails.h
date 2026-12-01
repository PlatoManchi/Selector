#pragma once

#include "CoreMinimal.h"
#include "IDetailCustomization.h"

/**
 * Details customization for USelectorDataAsset.
 * Hides Root (the entry tree is edited in the selector graph) and ReturnType (fixed at creation).
 */
class FSelectorDetails : public IDetailCustomization
{
public:
	static TSharedRef<IDetailCustomization> MakeInstance();

	virtual void CustomizeDetails(IDetailLayoutBuilder& DetailBuilder) override;
};
