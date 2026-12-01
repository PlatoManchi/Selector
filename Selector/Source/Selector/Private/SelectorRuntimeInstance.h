#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "SelectorRuntimeInstance.generated.h"

class USelectorDataAsset;
class USelectorContext;
class USelectorEntry;
struct FInstancedPropertyBag;

/**
 * Runtime state of one user of a USelectorDataAsset: its own context (an object of the asset's context
 * class) and the entry picked by its last Select. The asset (entries, conditions) is shared and never modified.
 *
 * Created and owned by FSelector; outered to the object that runs the selector.
 */
UCLASS(Transient, NotBlueprintable, NotBlueprintType)
class USelectorRuntimeInstance : public UObject
{
	GENERATED_BODY()

public:
	/** Binds this instance to InAsset and creates its context. Owner becomes the context's owning object. */
	void Initialize(const USelectorDataAsset& InAsset, UObject* Owner);

	/**
	 * Optionally refreshes the context, then checks the direct children of the current entry (or of
	 * Root when nothing is selected yet) in array order and returns the Result of the first one whose
	 * conditions all pass. That entry becomes the current entry, so each call moves at most one level
	 * down. An entry with no conditions always passes.
	 * Returns nullptr if no direct child matches; the current entry is then kept.
	 * When the current entry is a leaf, the asset's LeafBehavior decides whether to restart from Root
	 * or return nullptr.
	 */
	const FInstancedPropertyBag* Select(bool bShouldGatherContextData = false);

	/** Clears the current entry so the next Select searches from Root again. */
	void ResetSelection() { CurrentEntry = nullptr; }

	/** Entry picked by the last successful Select, or nullptr when searching from Root. */
	const USelectorEntry* GetCurrentEntry() const { return CurrentEntry; }

	/** This instance's own context. Null only when the asset is invalid (no usable context class). */
	USelectorContext* GetContext() const { return Context; }

	const USelectorDataAsset* GetAsset() const { return Asset; }

	/** Forwards to the context. */
	void SetOwningObject(UObject* OwningObject);
	UObject* GetOwningObject() const;

private:
	UPROPERTY()
	TObjectPtr<const USelectorDataAsset> Asset;

	UPROPERTY()
	TObjectPtr<USelectorContext> Context;

	// Always an entry inside Asset's tree, or null to search from Root.
	UPROPERTY()
	TObjectPtr<const USelectorEntry> CurrentEntry;
};
