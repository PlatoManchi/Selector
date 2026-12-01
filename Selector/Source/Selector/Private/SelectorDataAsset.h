// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Templates/SubclassOf.h"

#include "SelectorReturnType.h"
#include "SelectorTraversalOrder.h"

#include "SelectorDataAsset.generated.h"

class USelectorRoot;
class USelectorEntry;
class USelectorContext;
class UEdGraph;

/** What Select does when the current entry is a leaf (has no child entries). */
UENUM(BlueprintType)
enum class ESelectorLeafBehavior : uint8
{
	/** Clear the current entry and select from Root's children again. */
	RestartFromRoot,

	/** Keep the current entry and return no value. Reset the selector to start over. */
	ReturnNothing,
};

UCLASS(NotBlueprintType)
class USelectorDataAsset : public UDataAsset
{
	GENERATED_BODY()
	
public:
	USelectorDataAsset();

	/** Type of the value stored in every entry's Result bag. */
	const FSelectorReturnType& GetReturnType() const { return ReturnType; }

	/** What Select does when the current entry is a leaf. */
	ESelectorLeafBehavior GetLeafBehavior() const { return LeafBehavior; }

	/**
	 * Class of the context each FSelector creates for itself (see USelectorRuntimeInstance).
	 * Its class defaults are the context's initial values. Null only on invalid assets (see IsDataValid).
	 */
	TSubclassOf<USelectorContext> GetContextClass() const { return ContextClass; }

	/** Root of the entry tree. Always valid: created as a default subobject. */
	USelectorRoot* GetRoot() const { return Root; }

	/**
	 * Calls Visitor once for every entry in the tree, in Order (see ESelectorTraversalOrder). Siblings
	 * are always visited in array order. Root itself has no Result and isn't visited; null entry slots
	 * are skipped. An entry reachable twice is still visited only once.
	 */
	void ForEachEntry(TFunctionRef<void(const USelectorEntry& Entry)> Visitor, ESelectorTraversalOrder Order = ESelectorTraversalOrder::BreadthFirst) const;

	/** Number of entries ForEachEntry visits (the same for every order). */
	int32 GetNumEntries() const;

	/** Entry ForEachEntry visits at position Index in Order, or null when Index is out of range. */
	const USelectorEntry* GetEntryAt(int32 Index, ESelectorTraversalOrder Order = ESelectorTraversalOrder::BreadthFirst) const;

private:
	// What Select does when the current entry is a leaf (has no child entries).
	UPROPERTY(EditAnywhere, Category = "Selector")
	ESelectorLeafBehavior LeafBehavior = ESelectorLeafBehavior::RestartFromRoot;
	
	// Type shared by all entries.
	UPROPERTY(VisibleAnywhere, NoClear, Category = "Selector", meta = (NoResetToDefault))
	FSelectorReturnType ReturnType;
	
	// Required. A selector without a context class is invalid (see IsDataValid). NoClear removes the
	// None option in the details panel so it can only be swapped for another context class.
	UPROPERTY(EditAnywhere, NoClear, Category = "Selector", meta = (NoResetToDefault))
	TSubclassOf<USelectorContext> ContextClass;
	
	// Always created as a default subobject. The asset editor's details customization
	// (FSelectorDetails) hides this row; the entry tree is edited in the selector graph.
	UPROPERTY(EditAnywhere, Instanced, NoClear, Category = "Selector")
	TObjectPtr<USelectorRoot> Root;

#if WITH_EDITORONLY_DATA
	// Assets saved before ContextClass held an instanced context, serialized as "Context". Read in
	// PostLoad to set ContextClass, then discarded.
	UPROPERTY()
	TObjectPtr<USelectorContext> Context_DEPRECATED;

	// Graph shown in the selector asset editor. Created lazily by the editor on first open and
	// saved with the asset so node layout (and later node-based editing) persists. Stripped on cook.
	UPROPERTY()
	TObjectPtr<UEdGraph> EdGraph;
#endif

public:
#if WITH_EDITORONLY_DATA
	UEdGraph* GetEdGraph() const { return EdGraph; }

	// InGraph must be outered to this selector.
	void SetEdGraph(UEdGraph* InGraph) { EdGraph = InGraph; }
#endif

#if WITH_EDITOR
	static FName GetRootPropertyName() { return GET_MEMBER_NAME_CHECKED(USelectorDataAsset, Root); }
	static FName GetReturnTypePropertyName() { return GET_MEMBER_NAME_CHECKED(USelectorDataAsset, ReturnType); }

	// Should be called once during asset creation. Doesn't support changing return types after
	// asset is created
	void SetReturnType(const FSelectorReturnType& InReturnType) { ReturnType = InReturnType; }

	// Should be called once during asset creation. InContextClass must be a non-abstract context class.
	SELECTOR_API void SetContextClass(TSubclassOf<USelectorContext> InContextClass);

	virtual void PostLoad() override;
	virtual EDataValidationResult IsDataValid(FDataValidationContext& ValidationContext) const override;

	// Gives Entry a Result bag of this selector's ReturnType. An existing value is kept when its
	// type already matches, so entries pasted from a selector with the same return type keep it.
	SELECTOR_API void InitializeEntryResult(USelectorEntry& Entry) const;
#endif
	
};
