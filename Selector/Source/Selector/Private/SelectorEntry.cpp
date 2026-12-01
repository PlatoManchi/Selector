#include "SelectorEntry.h"

#include "SelectorLog.h"

#if WITH_EDITOR
void USelectorEntry::Initialize(const FSelectorReturnType& InResultType)
{
	Result.Reset();
	
	switch (InResultType.ContainerType)
	{
	case EPropertyBagContainerType::None:
		if (Result.AddProperty(
			UE::Selector::ResultValuePropertyName,
			InResultType.ValueType.PropertyType,
			InResultType.ValueType.PropertyTypeObject,
			false
		) != EPropertyBagAlterationResult::Success)
		{
			UE_LOG(LogSelector, Warning, TEXT("Failed to add property."));
		}
		break;
		
	case EPropertyBagContainerType::Array:
	case EPropertyBagContainerType::Set:
		if (Result.AddContainerProperty(
			UE::Selector::ResultValuePropertyName,
			InResultType.ContainerType,
			InResultType.ValueType.PropertyType,
			InResultType.ValueType.PropertyTypeObject,
			false,
			EPropertyBagPropertyType::None,
			nullptr
			)!= EPropertyBagAlterationResult::Success)
		{
			UE_LOG(LogSelector, Warning, TEXT("Failed to add property."));
		}
		break;
		
	case EPropertyBagContainerType::Map:
		if (Result.AddContainerProperty(
			UE::Selector::ResultValuePropertyName,
			EPropertyBagContainerType::Map,
			InResultType.MapValueType.PropertyType,
			InResultType.MapValueType.PropertyTypeObject,
			false,
			InResultType.ValueType.PropertyType,
			InResultType.ValueType.PropertyTypeObject
			)!= EPropertyBagAlterationResult::Success)
		{
			UE_LOG(LogSelector, Warning, TEXT("Failed to add property."));
		}
		break;
		
	default:
		break;
	}
}
#endif