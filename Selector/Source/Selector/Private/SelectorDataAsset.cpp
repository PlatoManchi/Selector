// Fill out your copyright notice in the Description page of Project Settings.


#include "SelectorDataAsset.h"

#include "SelectorContext.h"
#include "SelectorRoot.h"
#include "SelectorEntry.h"

#if WITH_EDITOR
#include "Misc/AssertionMacros.h"
#include "Misc/DataValidation.h"
#endif

#define LOCTEXT_NAMESPACE "Selector"

namespace UE::Selector::Private
{
	// Walks Root's entry tree in Order (pre-order for depth-first). Visitor returns false to stop early.
	static void VisitEntries(const USelectorRoot* Root, ESelectorTraversalOrder Order, TFunctionRef<bool(const USelectorEntry&)> Visitor)
	{
		if (!Root)
		{
			return;
		}

		// Depth-first uses Pending as a stack (take from the back), breadth-first as a queue (take from Head).
		const bool bDepthFirst = Order == ESelectorTraversalOrder::DepthFirst;
		TArray<const USelectorEntry*, TInlineAllocator<32>> Pending;
		int32 Head = 0;
		TSet<const USelectorEntry*> Visited;

		// A stack gets children in reverse so siblings still come out in array order.
		auto AddChildren = [&Pending, bDepthFirst](const TArray<TObjectPtr<USelectorEntry>>& Children)
		{
			const int32 Num = Children.Num();
			for (int32 Step = 0; Step < Num; ++Step)
			{
				if (const USelectorEntry* Child = Children[bDepthFirst ? Num - 1 - Step : Step])
				{
					Pending.Add(Child);
				}
			}
		};

		AddChildren(Root->Entries);
		while (bDepthFirst ? !Pending.IsEmpty() : Head < Pending.Num())
		{
			const USelectorEntry* Entry = bDepthFirst ? Pending.Pop(EAllowShrinking::No) : Pending[Head++];

			// Entries are instanced, so the tree shouldn't share nodes; this guards against it anyway.
			bool bAlreadyVisited = false;
			Visited.Add(Entry, &bAlreadyVisited);
			if (bAlreadyVisited)
			{
				continue;
			}

			if (!Visitor(*Entry))
			{
				return;
			}
			AddChildren(Entry->Entries);
		}
	}
}

USelectorDataAsset::USelectorDataAsset()
{
	Root = CreateDefaultSubobject<USelectorRoot>(TEXT("Root"));
}

void USelectorDataAsset::ForEachEntry(TFunctionRef<void(const USelectorEntry& Entry)> Visitor, ESelectorTraversalOrder Order) const
{
	UE::Selector::Private::VisitEntries(Root, Order, [&Visitor](const USelectorEntry& Entry)
	{
		Visitor(Entry);
		return true;
	});
}

int32 USelectorDataAsset::GetNumEntries() const
{
	int32 Count = 0;
	// Every order visits the same entries.
	UE::Selector::Private::VisitEntries(Root, ESelectorTraversalOrder::BreadthFirst, [&Count](const USelectorEntry&)
	{
		++Count;
		return true;
	});
	return Count;
}

const USelectorEntry* USelectorDataAsset::GetEntryAt(int32 Index, ESelectorTraversalOrder Order) const
{
	if (Index < 0)
	{
		return nullptr;
	}

	const USelectorEntry* Found = nullptr;
	int32 Current = 0;
	UE::Selector::Private::VisitEntries(Root, Order, [&](const USelectorEntry& Entry)
	{
		if (Current++ == Index)
		{
			Found = &Entry;
			return false;
		}
		return true;
	});
	return Found;
}

#if WITH_EDITOR

void USelectorDataAsset::SetContextClass(TSubclassOf<USelectorContext> InContextClass)
{
	check(InContextClass);
	ensureMsgf(!InContextClass->HasAnyClassFlags(CLASS_Abstract), TEXT("Selector context class must not be abstract."));

	Modify();
	ContextClass = InContextClass;
}

void USelectorDataAsset::PostLoad()
{
	Super::PostLoad();

#if WITH_EDITORONLY_DATA
	if (Context_DEPRECATED)
	{
		if (!ContextClass)
		{
			ContextClass = Context_DEPRECATED->GetClass();
		}

		// Nothing references the old instanced context any more; transient objects aren't saved.
		Context_DEPRECATED->SetFlags(RF_Transient);
		Context_DEPRECATED = nullptr;
	}
#endif
}

EDataValidationResult USelectorDataAsset::IsDataValid(FDataValidationContext& ValidationContext) const
{
	EDataValidationResult Result = Super::IsDataValid(ValidationContext);

	if (!ContextClass)
	{
		ValidationContext.AddError(LOCTEXT("MissingContext", "Selector has no Context Class. Every selector requires a USelectorContext class."));
		Result = EDataValidationResult::Invalid;
	}
	else if (ContextClass->HasAnyClassFlags(CLASS_Abstract))
	{
		ValidationContext.AddError(FText::Format(LOCTEXT("AbstractContext", "Selector's Context Class {0} is abstract and can't be created."), ContextClass->GetDisplayNameText()));
		Result = EDataValidationResult::Invalid;
	}

	return Result;
}

void USelectorDataAsset::InitializeEntryResult(USelectorEntry& Entry) const
{
	const FInstancedPropertyBag PreviousResult = Entry.Result;
	Entry.Initialize(ReturnType);

	const FPropertyBagPropertyDesc* PreviousDesc = PreviousResult.FindPropertyDescByName(UE::Selector::ResultValuePropertyName);
	const FPropertyBagPropertyDesc* NewDesc = Entry.Result.FindPropertyDescByName(UE::Selector::ResultValuePropertyName);
	if (PreviousDesc && NewDesc && PreviousDesc->CompatibleType(*NewDesc))
	{
		Entry.Result = PreviousResult;
	}
}
#endif

#undef LOCTEXT_NAMESPACE
