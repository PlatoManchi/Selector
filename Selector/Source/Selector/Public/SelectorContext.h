#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "SelectorContext.generated.h"

/**
 * Holds all the data a selector needs to evaluate its conditions.
 *
 * Subclass in C++ or Blueprint, add the properties your conditions need, and fill them
 * in GatherContextData. Conditions receive this object and cast to the concrete type.
 */
UCLASS(Abstract, Blueprintable, BlueprintType)
class SELECTOR_API USelectorContext : public UObject
{
	GENERATED_BODY()

public:
	/**
	 * Gathers the context data from the owning object (e.g. the actor or component that is
	 * running the selector). Called before every selection, so it may run many times.
	 * Implement in C++ (GatherContextData_Implementation) or Blueprint.
	 */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Selector")
	void GatherContextData();

	/** The object set via SetOwningObject. */
	UFUNCTION(BlueprintPure, Category = "Selector")
	UObject* GetOwningObject() const { return OwningObject.Get(); }

	/**
	 * Sets the object this context gathers data from, then calls OnOwningObjectSet if it changed.
	 * The selector calls this when it creates the context, with the object that holds the FSelector.
	 */
	UFUNCTION(BlueprintCallable, Category = "Selector")
	void SetOwningObject(UObject* InOwningObject);

	// Lets Blueprint subclasses use world-context nodes (timers, traces, etc.).
	virtual UWorld* GetWorld() const override;

protected:
	virtual void GatherContextData_Implementation();

	/**
	 * Called after the owning object is set: when the selector creates this context (OwningObject is the
	 * object holding the FSelector), and again whenever SetOwningObject changes it. Initialize the context
	 * here, e.g. cache components of the owner or fill values that don't change between selections.
	 * The owning object is already stored, so GetOwningObject and world-context nodes work. Does nothing by default.
	 * Implement in C++ (OnOwningObjectSet_Implementation) or Blueprint.
	 */
	UFUNCTION(BlueprintNativeEvent, Category = "Selector", meta = (DisplayName = "On Owning Object Set"))
	void OnOwningObjectSet(UObject* NewOwningObject);
	virtual void OnOwningObjectSet_Implementation(UObject* NewOwningObject);

private:
	// Weak so a context kept around doesn't keep its owning object alive.
	UPROPERTY(Transient, BlueprintReadOnly, Category = "Selector", meta = (AllowPrivateAccess = "true"))
	TWeakObjectPtr<UObject> OwningObject;
};
