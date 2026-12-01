#pragma once

#include "CoreMinimal.h"
#include "SelectorCondition.h"
#include "SelectorCompositeConditions.generated.h"

/**
 * Base for conditions that combine an instanced list of sub-conditions.
 * Unset (null) slots are ignored, the same as on an entry. Composites can be nested.
 */
UCLASS(Abstract)
class SELECTOR_API USelectorCompositeCondition : public USelectorCondition
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Instanced, Category = "Selector")
	TArray<TObjectPtr<USelectorCondition>> Conditions;

	/** The word that joins the sub-conditions, such as "OR". The graph editor shows it between them. */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Selector")
	FText GetOperatorText() const;

protected:
	virtual FText GetOperatorText_Implementation() const;
};

/** Passes when at least one sub-condition passes. Fails when there are no sub-conditions. */
UCLASS(meta = (DisplayName = "Any Of"))
class SELECTOR_API UAnyOfSelectorCondition : public USelectorCompositeCondition
{
	GENERATED_BODY()

protected:
	virtual bool IsSatisfied_Implementation(USelectorContext* Context) const override;
	virtual FText GetOperatorText_Implementation() const override;
};

/** Passes when every sub-condition passes. Passes when there are no sub-conditions. */
UCLASS(meta = (DisplayName = "All Of"))
class SELECTOR_API UAllOfSelectorCondition : public USelectorCompositeCondition
{
	GENERATED_BODY()

protected:
	virtual bool IsSatisfied_Implementation(USelectorContext* Context) const override;
	virtual FText GetOperatorText_Implementation() const override;
};
