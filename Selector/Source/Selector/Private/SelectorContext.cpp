#include "SelectorContext.h"

#include "Engine/World.h"

void USelectorContext::GatherContextData_Implementation()
{
}

void USelectorContext::SetOwningObject(UObject* InOwningObject)
{
	// Setting the same object again doesn't re-initialize the context.
	if (OwningObject.Get() == InOwningObject)
	{
		return;
	}

	// Stored before the event so the implementation can use GetOwningObject and GetWorld.
	OwningObject = InOwningObject;
	OnOwningObjectSet(InOwningObject);
}

void USelectorContext::OnOwningObjectSet_Implementation(UObject* NewOwningObject)
{
}

UWorld* USelectorContext::GetWorld() const
{
	// The CDO has no world; returning nullptr here tells the Blueprint editor that
	// world-context functions are allowed in subclasses.
	if (HasAnyFlags(RF_ClassDefaultObject))
	{
		return nullptr;
	}

	if (const UObject* Owning = OwningObject.Get())
	{
		if (UWorld* World = Owning->GetWorld())
		{
			return World;
		}
	}

	const UObject* Outer = GetOuter();
	return Outer ? Outer->GetWorld() : nullptr;
}
