#pragma once

#include "CoreMinimal.h"
#include "StructUtils/PropertyBag.h"

#include "SelectorResultValueType.h"
#include "SelectorReturnType.h"
#include "SelectorTraversalOrder.h"

#include "Selector.generated.h"

class USelectorDataAsset;
class USelectorContext;
class USelectorRuntimeInstance;

/**
 * One user of a Selector asset. Each variable of this type has its own selection state and its own
 * copy of the asset's context, so two variables (or two actors) using the same asset don't interfere.
 *
 * The runtime state is created on first use, outered to the object passed as Owner. The selector
 * editor's debugger lists these variables during play, before and after their first Select.
 */
USTRUCT(BlueprintType)
struct SELECTOR_API FSelector
{
	GENERATED_BODY()

	/** Selector data asset this selector runs. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Selector")
	TObjectPtr<USelectorDataAsset> Asset;
	
	/** See USelectorRuntimeInstance::Select. Owner is the object holding this selector. */
	const FInstancedPropertyBag* Select(UObject* Owner, bool bShouldGatherContextData = false);

	/** Clears the selection so the next Select searches from Root again. */
	void Reset();

	/**
	 * Calls Visitor with the Result of every entry in Asset, each entry once, in Order: BreadthFirst (level
	 * by level, the default) or DepthFirst (the order Select checks them: an entry before its children). Siblings
	 * are always visited in array order. Result is the same bag Select returns: its value is the "Value"
	 * property (UE::Selector::ResultValuePropertyName).
	 * Only reads the asset: conditions aren't evaluated and the selection isn't changed. Does nothing without an Asset.
	 */
	void ForEachResult(TFunctionRef<void(const FInstancedPropertyBag& Result)> Visitor, ESelectorTraversalOrder Order = ESelectorTraversalOrder::BreadthFirst) const;

	/**
	 * Typed ForEachResult: calls Visitor with each entry's value read as T, in Order.
	 * T must match the asset's Return Type (see UE::Selector::TResultValueType for the supported types),
	 * e.g. ForEachResult<float>, ForEachResult<TObjectPtr<UTexture2D>>, ForEachResult<TArray<FName>>.
	 * Entries whose value can't be read as T are skipped.
	 * Returns false if any entry was skipped, which normally means T doesn't match the Return Type.
	 *
	 *   MySelector.ForEachResult<float>([](const float& Value) { ... });
	 *   MySelector.ForEachResult<float>([](const float& Value) { ... }, ESelectorTraversalOrder::DepthFirst);
	 */
	template<typename T>
	bool ForEachResult(TFunctionRef<void(const T& Value)> Visitor, ESelectorTraversalOrder Order = ESelectorTraversalOrder::BreadthFirst) const
	{
		using FValueType = UE::Selector::TResultValueType<T>;

		bool bAllMatched = true;
		ForEachResult([&Visitor, &bAllMatched](const FInstancedPropertyBag& Result)
		{
			const FPropertyBagPropertyDesc* Desc = Result.FindPropertyDescByName(UE::Selector::ResultValuePropertyName);
			const FProperty* Property = Desc ? Desc->CachedProperty : nullptr;
			const void* Memory = Result.GetValue().GetMemory();
			if (!Property || !Memory || !FValueType::Matches(*Property))
			{
				bAllMatched = false;
				return;
			}
			Visitor(FValueType::Read(*Property, Property->ContainerPtrToValuePtr<void>(Memory)));
		}, Order);
		return bAllMatched;
	}

	/** This selector's context, created if needed so it can be filled before the first Select. */
	USelectorContext* GetContext(UObject* Owner);

	/** Replaces the context's owning object (Owner by default). */
	void SetOwningObject(UObject* Owner, UObject* OwningObject);

	/** Runtime state, or null before first use. */
	USelectorRuntimeInstance* GetRuntime() const { return Runtime; }

	/**
	 * Returns the runtime state for Owner, creating it when missing, when Asset changed, or when it
	 * belongs to another object (a copy of a struct from a template or another owner). Null without an Asset.
	 */
	USelectorRuntimeInstance* GetOrCreateRuntime(UObject* Owner);

private:
	UPROPERTY(Transient)
	TObjectPtr<USelectorRuntimeInstance> Runtime;
};
