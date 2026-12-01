#include "SelectorBlueprintLibrary.h"

#include "Blueprint/BlueprintExceptionInfo.h"
#include "StructUtils/PropertyBag.h"
#include "UObject/Script.h"

#include "SelectorDataAsset.h"
#include "SelectorEntry.h"
#include "SelectorLog.h"
#include "SelectorContext.h"
#include "SelectorReturnType.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(SelectorBlueprintLibrary)

#define LOCTEXT_NAMESPACE "SelectorBlueprintLibrary"

bool USelectorBlueprintLibrary::SelectValue(FSelector& Instance, UObject* Owner, bool bShouldGatherContextData, int32& Value)
{
	// Never called: execSelectValue is used instead.
	checkNoEntry();
	return false;
}

namespace UE::Selector::Private
{
	// Copies Result's "Value" property into the wildcard output. Clears the output and returns false when
	// Result is null or its type doesn't match. NodeName is only used in the mismatch warning.
	static bool CopyResultValue(const FInstancedPropertyBag* Result, const USelectorDataAsset* Selector, const TCHAR* NodeName, const FProperty* ValueProperty, void* ValuePtr)
	{
		check(ValueProperty && ValuePtr);

		const FPropertyBagPropertyDesc* Desc = Result ? Result->FindPropertyDescByName(UE::Selector::ResultValuePropertyName) : nullptr;
		const FProperty* SourceProperty = Desc ? Desc->CachedProperty : nullptr;

		if (SourceProperty && SourceProperty->SameType(ValueProperty))
		{
			const void* SourcePtr = SourceProperty->ContainerPtrToValuePtr<void>(Result->GetValue().GetMemory());
			ValueProperty->CopyCompleteValue(ValuePtr, SourcePtr);
			return true;
		}

		if (SourceProperty)
		{
			UE_LOG(LogSelector, Warning, TEXT("Selector '%s': result type '%s' does not match the node's output type '%s'. Refresh the %s node."),
				*GetPathNameSafe(Selector), *SourceProperty->GetCPPType(), *ValueProperty->GetCPPType(), NodeName);
		}

		// Don't leave a stale value from a previous call in the output.
		ValueProperty->ClearValue(ValuePtr);
		return false;
	}
}

bool USelectorBlueprintLibrary::Generic_SelectValue(FSelector& Instance, UObject* Owner, bool bShouldGatherContextData, const FProperty* ValueProperty, void* ValuePtr)
{
	const FInstancedPropertyBag* Result = Instance.Select(Owner, bShouldGatherContextData);
	return UE::Selector::Private::CopyResultValue(Result, Instance.Asset, TEXT("Select"), ValueProperty, ValuePtr);
}

int32 USelectorBlueprintLibrary::GetSelectorResultCount(FSelector& Instance)
{
	return Instance.Asset ? Instance.Asset->GetNumEntries() : 0;
}

bool USelectorBlueprintLibrary::GetSelectorResultAt(FSelector& Instance, int32 Index, ESelectorTraversalOrder Order, int32& Value)
{
	// Never called: execGetSelectorResultAt is used instead.
	checkNoEntry();
	return false;
}

bool USelectorBlueprintLibrary::Generic_GetSelectorResultAt(const FSelector& Instance, int32 Index, ESelectorTraversalOrder Order, const FProperty* ValueProperty, void* ValuePtr)
{
	const USelectorEntry* Entry = Instance.Asset ? Instance.Asset->GetEntryAt(Index, Order) : nullptr;
	return UE::Selector::Private::CopyResultValue(Entry ? &Entry->Result : nullptr, Instance.Asset, TEXT("For Each Selector Result"), ValueProperty, ValuePtr);
}

DEFINE_FUNCTION(USelectorBlueprintLibrary::execGetSelectorResultAt)
{
	P_GET_STRUCT_REF(FSelector, Instance);
	P_GET_PROPERTY(FIntProperty, Index);
	P_GET_ENUM(ESelectorTraversalOrder, Order);

	// Read the wildcard Value output.
	Stack.MostRecentPropertyAddress = nullptr;
	Stack.MostRecentPropertyContainer = nullptr;
	Stack.StepCompiledIn<FProperty>(nullptr);

	const FProperty* ValueProperty = Stack.MostRecentProperty;
	void* ValuePtr = Stack.MostRecentPropertyAddress;

	P_FINISH;

	if (!ValueProperty || !ValuePtr)
	{
		const FBlueprintExceptionInfo ExceptionInfo(
			EBlueprintExceptionType::AbortExecution,
			LOCTEXT("GetSelectorResultAt_InvalidValue", "Failed to resolve the Result output for For Each Selector Result"));
		FBlueprintCoreDelegates::ThrowScriptException(P_THIS, Stack, ExceptionInfo);

		*static_cast<bool*>(RESULT_PARAM) = false;
		return;
	}

	P_NATIVE_BEGIN;
	*static_cast<bool*>(RESULT_PARAM) = Generic_GetSelectorResultAt(Instance, Index, Order, ValueProperty, ValuePtr);
	P_NATIVE_END;
}

DEFINE_FUNCTION(USelectorBlueprintLibrary::execSelectValue)
{
	P_GET_STRUCT_REF(FSelector, Instance);
	P_GET_OBJECT(UObject, Owner);
	P_GET_UBOOL(bShouldGatherContextData);

	// Read the wildcard Value output.
	Stack.MostRecentPropertyAddress = nullptr;
	Stack.MostRecentPropertyContainer = nullptr;
	Stack.StepCompiledIn<FProperty>(nullptr);

	const FProperty* ValueProperty = Stack.MostRecentProperty;
	void* ValuePtr = Stack.MostRecentPropertyAddress;

	P_FINISH;

	if (!ValueProperty || !ValuePtr)
	{
		const FBlueprintExceptionInfo ExceptionInfo(
			EBlueprintExceptionType::AbortExecution,
			LOCTEXT("SelectValue_InvalidValue", "Failed to resolve the Value output for Select"));
		FBlueprintCoreDelegates::ThrowScriptException(P_THIS, Stack, ExceptionInfo);

		*static_cast<bool*>(RESULT_PARAM) = false;
		return;
	}

	P_NATIVE_BEGIN;
	*static_cast<bool*>(RESULT_PARAM) = Generic_SelectValue(Instance, Owner, bShouldGatherContextData, ValueProperty, ValuePtr);
	P_NATIVE_END;
}

USelectorContext* USelectorBlueprintLibrary::GetSelectorContext(FSelector& Instance, UObject* Owner)
{
	return Instance.GetContext(Owner);
}

void USelectorBlueprintLibrary::ResetSelector(FSelector& Instance)
{
	Instance.Reset();
}

void USelectorBlueprintLibrary::SetSelectorOwningObject(FSelector& Instance, UObject* Owner, UObject* OwningObject)
{
	Instance.SetOwningObject(Owner, OwningObject);
}

#undef LOCTEXT_NAMESPACE
