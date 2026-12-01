#pragma once

#include "CoreMinimal.h"
#include "Factories/BlueprintFactory.h"
#include "SelectorBlueprintFactories.generated.h"

/**
 * Base factory for creating Blueprint subclasses of Selector types from the content browser.
 * Shows a class picker restricted to children of GetBaseClass() and lists itself under the
 * "Selector" advanced asset category registered by FSelectorEditorModule.
 */
UCLASS(Abstract)
class USelectorBlueprintFactoryBase : public UBlueprintFactory
{
	GENERATED_BODY()

public:
	USelectorBlueprintFactoryBase(const FObjectInitializer& ObjectInitializer);

	// ~ UFactory
	virtual bool ConfigureProperties() override;
	virtual uint32 GetMenuCategories() const override;

protected:
	/** The class every Blueprint created by this factory must derive from. */
	virtual UClass* GetBaseClass() const PURE_VIRTUAL(USelectorBlueprintFactoryBase::GetBaseClass, return nullptr;);
};

/** Creates a Blueprint derived from USelectorContext. */
UCLASS()
class USelectorContextBlueprintFactory : public USelectorBlueprintFactoryBase
{
	GENERATED_BODY()

public:
	USelectorContextBlueprintFactory(const FObjectInitializer& ObjectInitializer);

	virtual FText GetDisplayName() const override;
	virtual FText GetToolTip() const override;
	virtual FString GetDefaultNewAssetName() const override;

protected:
	virtual UClass* GetBaseClass() const override;
};

/** Creates a Blueprint derived from USelectorCondition. */
UCLASS()
class USelectorConditionBlueprintFactory : public USelectorBlueprintFactoryBase
{
	GENERATED_BODY()

public:
	USelectorConditionBlueprintFactory(const FObjectInitializer& ObjectInitializer);

	virtual FText GetDisplayName() const override;
	virtual FText GetToolTip() const override;
	virtual FString GetDefaultNewAssetName() const override;

protected:
	virtual UClass* GetBaseClass() const override;
};

/**
 * Creates a Blueprint derived directly from USelectorCompositeCondition, without a class picker.
 * To derive from Any Of, All Of or another composite, use the asset editor's New Condition button.
 */
UCLASS()
class USelectorCompositeConditionBlueprintFactory : public USelectorBlueprintFactoryBase
{
	GENERATED_BODY()

public:
	USelectorCompositeConditionBlueprintFactory(const FObjectInitializer& ObjectInitializer);

	virtual FText GetDisplayName() const override;
	virtual FText GetToolTip() const override;
	virtual FString GetDefaultNewAssetName() const override;

protected:
	virtual UClass* GetBaseClass() const override;
};
