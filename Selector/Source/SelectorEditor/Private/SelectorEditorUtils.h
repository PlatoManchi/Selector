#pragma once

#include "SelectorReturnType.h"

namespace SelectorPinTypeUtils
{
	bool IsPinCategorySupported(const FName& PinCategory);
	bool ConvertPinTypeToPropertyType(const FName& Category, const FName& SubCategory, TWeakObjectPtr<UObject> SubCategoryObject, FSelectorPropertyType& OutPropertyType);
	bool ConvertPinTypeToPropertyBagType(const FEdGraphPinType& PinType, FSelectorReturnType& OutReturnType);
}