#include "Selector.h"

#include "UObject/Package.h"

#include "SelectorDataAsset.h"
#include "SelectorEntry.h"
#include "SelectorRuntimeInstance.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(Selector)

USelectorRuntimeInstance* FSelector::GetOrCreateRuntime(UObject* Owner)
{
	if (!Asset)
	{
		Runtime = nullptr;
		return nullptr;
	}

	UObject* Outer = Owner ? Owner : GetTransientPackage();
	if (!Runtime || Runtime->GetAsset() != Asset || Runtime->GetOuter() != Outer)
	{
		Runtime = NewObject<USelectorRuntimeInstance>(Outer);
		Runtime->Initialize(*Asset, Owner);
	}
	return Runtime;
}

const FInstancedPropertyBag* FSelector::Select(UObject* Owner, bool bShouldGatherContextData)
{
	USelectorRuntimeInstance* RuntimeInstance = GetOrCreateRuntime(Owner);
	return RuntimeInstance ? RuntimeInstance->Select(bShouldGatherContextData) : nullptr;
}

void FSelector::Reset()
{
	if (Runtime)
	{
		Runtime->ResetSelection();
	}
}

void FSelector::ForEachResult(TFunctionRef<void(const FInstancedPropertyBag& Result)> Visitor, ESelectorTraversalOrder Order) const
{
	if (Asset)
	{
		Asset->ForEachEntry([&Visitor](const USelectorEntry& Entry)
		{
			Visitor(Entry.Result);
		}, Order);
	}
}

USelectorContext* FSelector::GetContext(UObject* Owner)
{
	USelectorRuntimeInstance* RuntimeInstance = GetOrCreateRuntime(Owner);
	return RuntimeInstance ? RuntimeInstance->GetContext() : nullptr;
}

void FSelector::SetOwningObject(UObject* Owner, UObject* OwningObject)
{
	if (USelectorRuntimeInstance* RuntimeInstance = GetOrCreateRuntime(Owner))
	{
		RuntimeInstance->SetOwningObject(OwningObject);
	}
}
