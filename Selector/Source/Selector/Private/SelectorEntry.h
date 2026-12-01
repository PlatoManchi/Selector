#pragma once
#include "CoreMinimal.h"
#include "StructUtils/PropertyBag.h"

#include "SelectorReturnType.h"

#include "SelectorEntry.generated.h"

class USelectorEntry;
class USelectorCondition;

UCLASS(NotBlueprintType, EditInlineNew, DefaultToInstanced)
class USelectorEntry : public UObject
{
	GENERATED_BODY()

public:
	// Fixed layout: the bag always holds exactly one "Value" property of the selector's ReturnType
	// (see Initialize). Its value is editable, but adding, renaming, deleting or retyping is not.
	// NoResetToDefault: the default is an empty bag, so resetting would delete the Value property.
	UPROPERTY(EditAnywhere, Category = "Selector", meta = (ChildRowFeatures = "Fixed", NoResetToDefault))
	FInstancedPropertyBag Result;
	
	UPROPERTY(EditAnywhere, Instanced, NoClear, Category = "Selector")
	TArray<TObjectPtr<USelectorCondition>> Conditions;
	
	UPROPERTY(EditAnywhere, Instanced, NoClear, Category = "Selector", meta = (NoResetToDefault))
	TArray<TObjectPtr<USelectorEntry>> Entries;
	
#if WITH_EDITOR
private:
	friend class USelectorDataAsset;
	void Initialize(const FSelectorReturnType& InResultType);
#endif
	
};
