#pragma once

#include "StructUtils/PropertyBag.h"
#include "SelectorReturnType.generated.h"

namespace UE::Selector
{
	/** Name of the single property stored in every entry's Result bag. */
	inline const FName ResultValuePropertyName(TEXT("Value"));
}

USTRUCT()
struct FSelectorPropertyType
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category = "Type")
	EPropertyBagPropertyType PropertyType = EPropertyBagPropertyType::None;

	// UClass, UScriptStruct, UEnum, etc.
	UPROPERTY(EditAnywhere, Category = "Type")
	TObjectPtr<UObject> PropertyTypeObject = nullptr;
};

USTRUCT()
struct FSelectorReturnType
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category = "Return Type")
	EPropertyBagContainerType ContainerType = EPropertyBagContainerType::None;
	
	UPROPERTY(EditAnywhere, Category = "Return Type")
	FSelectorPropertyType ValueType;
	
	// Used only when ContainerType == Map. ValueType will store the key type of the map
	UPROPERTY(EditAnywhere, Category = "Return Type", meta = (EditCondition = "ContainerType == EPropertyBagContainerType::Map", EditConditionHides))
	FSelectorPropertyType MapValueType;
};