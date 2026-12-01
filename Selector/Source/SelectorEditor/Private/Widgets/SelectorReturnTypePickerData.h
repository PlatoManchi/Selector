#pragma once

#include "CoreMinimal.h"
#include "Templates/SubclassOf.h"

#include "SelectorContext.h"

#include "SelectorReturnTypePickerData.generated.h"

/**
 * Backing data for SSelectorReturnTypePicker.
 *
 * Exists so the context class field can be drawn by the engine's property editor, which
 * supplies the same class picker and buttons (use selected, browse, create new Blueprint)
 * that the details panel shows for any TSubclassOf property.
 */
USTRUCT()
struct FSelectorReturnTypePickerData
{
	GENERATED_BODY()

	// Abstract classes are excluded by the class picker unless AllowAbstract is set.
	UPROPERTY(EditAnywhere, NoClear, Category = "Selector", meta = (ShowDisplayNames))
	TSubclassOf<USelectorContext> ContextClass;
};
