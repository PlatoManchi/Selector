#include "SelectorAssetFactory.h"

#include "Widgets/SelectorReturnTypePicker.h"

#include "SelectorEditorUtils.h"

#include "SelectorDataAsset.h"
#include "SelectorReturnType.h"
#include "SelectorContext.h"

USelectorAssetFactory::USelectorAssetFactory(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	SupportedClass = USelectorDataAsset::StaticClass();
}
	
UObject* USelectorAssetFactory::FactoryCreateNew(UClass* InClass, UObject* InParent, FName InName, EObjectFlags Flags, UObject* Context, FFeedbackContext* Warn)
{
	FEdGraphPinType ResultType;
	TSubclassOf<USelectorContext> ContextClass;
	
	if (!SSelectorReturnTypePicker::PickType(ResultType, ContextClass)
		|| !SSelectorReturnTypePicker::IsContextClassValid(ContextClass))
	{
		return nullptr;
	}
	
	FSelectorReturnType ReturnType;
	if (!SelectorPinTypeUtils::ConvertPinTypeToPropertyBagType(ResultType, ReturnType))
	{
		return nullptr;
	}
	
	USelectorDataAsset* Selector = NewObject<USelectorDataAsset>(InParent, InName, Flags);
	Selector->SetReturnType(ReturnType);
	Selector->SetContextClass(ContextClass);
	return Selector;
}

 bool USelectorAssetFactory::CanCreateNew() const
{
	return true;
}