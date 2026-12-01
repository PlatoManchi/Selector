#pragma once

#include "CoreMinimal.h"
#include "SelectorAssetFactory.generated.h"

UCLASS()
class USelectorAssetFactory : public UFactory
{
	GENERATED_BODY()
public:
	USelectorAssetFactory(const FObjectInitializer& ObjectInitializer);
	
	virtual UObject* FactoryCreateNew(UClass* InClass, UObject* InParent, FName InName, EObjectFlags Flags, UObject* Context, FFeedbackContext* Warn) override;
	virtual bool CanCreateNew() const override;
};
