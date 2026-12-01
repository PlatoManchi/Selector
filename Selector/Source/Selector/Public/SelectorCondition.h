#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "SelectorCondition.generated.h"

class USelectorContext;

/**
 * A condition evaluated against a USelectorContext.
 *
 * Subclass in C++ (override IsSatisfied_Implementation) or Blueprint (override IsSatisfied).
 * Instanced so each selector entry owns its own configured condition.
 */
UCLASS(Abstract, Blueprintable, BlueprintType, EditInlineNew, DefaultToInstanced)
class SELECTOR_API USelectorCondition : public UObject
{
	GENERATED_BODY()

public:
	/** Returns true if this condition is satisfied for the given context. */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Selector")
	bool IsSatisfied(USelectorContext* Context) const;

protected:
	virtual bool IsSatisfied_Implementation(USelectorContext* Context) const;
};
