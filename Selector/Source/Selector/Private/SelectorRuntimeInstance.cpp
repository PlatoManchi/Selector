#include "SelectorRuntimeInstance.h"

#include "SelectorDataAsset.h"
#include "SelectorCondition.h"
#include "SelectorContext.h"
#include "SelectorEntry.h"
#include "SelectorRoot.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(SelectorRuntimeInstance)

namespace UE::Selector::Private
{
	static bool AreConditionsSatisfied(const USelectorEntry& Entry, USelectorContext* Context)
	{
		for (const TObjectPtr<USelectorCondition>& Condition : Entry.Conditions)
		{
			// Unset condition slots are ignored.
			if (Condition && !Condition->IsSatisfied(Context))
			{
				return false;
			}
		}
		return true;
	}

	// One level only: returns the first entry in array order whose conditions pass.
	static const USelectorEntry* FindFirstPassingEntry(const TArray<TObjectPtr<USelectorEntry>>& Entries, USelectorContext* Context)
	{
		for (const TObjectPtr<USelectorEntry>& Entry : Entries)
		{
			if (Entry && AreConditionsSatisfied(*Entry, Context))
			{
				return Entry.Get();
			}
		}
		return nullptr;
	}
}

void USelectorRuntimeInstance::Initialize(const USelectorDataAsset& InAsset, UObject* Owner)
{
	Asset = &InAsset;
	CurrentEntry = nullptr;
	Context = nullptr;

	// Each user gets its own context, so data written into it (and its owning object) isn't shared.
	// Its initial values are the class defaults.
	const UClass* ContextClass = InAsset.GetContextClass();
	if (ContextClass && !ContextClass->HasAnyClassFlags(CLASS_Abstract))
	{
		Context = NewObject<USelectorContext>(this, ContextClass);
		Context->SetOwningObject(Owner);
	}
}

const FInstancedPropertyBag* USelectorRuntimeInstance::Select(bool bShouldGatherContextData)
{
	const USelectorRoot* Root = Asset ? Asset->GetRoot() : nullptr;
	if (!Root)
	{
		return nullptr;
	}

	if (!ensureMsgf(Context, TEXT("Selector '%s' has no Context and is invalid."), *GetPathNameSafe(Asset)))
	{
		return nullptr;
	}

	if (bShouldGatherContextData)
	{
		Context->GatherContextData();
	}

	if (CurrentEntry && CurrentEntry->Entries.IsEmpty())
	{
		if (Asset->GetLeafBehavior() == ESelectorLeafBehavior::ReturnNothing)
		{
			return nullptr;
		}

		// RestartFromRoot: pick among Root's children again in this same call.
		CurrentEntry = nullptr;
	}

	// Only the direct children of the current entry are candidates.
	const TArray<TObjectPtr<USelectorEntry>>& Candidates = CurrentEntry ? CurrentEntry->Entries : Root->Entries;

	const USelectorEntry* Match = UE::Selector::Private::FindFirstPassingEntry(Candidates, Context);
	if (!Match)
	{
		// Keep the current entry so a later call can still move down once one of its children passes.
		return nullptr;
	}

	CurrentEntry = Match;
	return &Match->Result;
}

void USelectorRuntimeInstance::SetOwningObject(UObject* OwningObject)
{
	if (Context)
	{
		Context->SetOwningObject(OwningObject);
	}
}

UObject* USelectorRuntimeInstance::GetOwningObject() const
{
	return Context ? Context->GetOwningObject() : nullptr;
}
