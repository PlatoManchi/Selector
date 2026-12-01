#pragma once

#include "CoreMinimal.h"
#include "UObject/GCObject.h"
#include "Widgets/SCompoundWidget.h"

#include "SelectorReturnTypePickerData.h"

class ISinglePropertyView;
class SWindow;
class USelectorContext;

class SSelectorReturnTypePicker : public SCompoundWidget, public FGCObject
{
public:

	SLATE_BEGIN_ARGS(SSelectorReturnTypePicker)
	{}
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);
	
	/**
	 * Opens a modal type picker.
	 *
	 * @param OutType The selected property type.
	 * @param OutContextClass The selected USelectorContext subclass. Always valid and instantiable on success.
	 * @return True if a type and context class were selected, false if cancelled.
	 */
	static bool PickType(FEdGraphPinType& OutType, TSubclassOf<USelectorContext>& OutContextClass);
	
private:
	FEdGraphPinType GetSelectedPinType() const;
	void OnPinTypeChanged(const FEdGraphPinType& NewPinType);
	const UClass* GetSelectedContextClass() const;
	FReply OnCreateClicked();
	FReply OnCancelClicked();
	
	bool CanCreate() const;

	// FGCObject
	virtual void AddReferencedObjects(FReferenceCollector& Collector) override;
	virtual FString GetReferencerName() const override;

public:
	// True if ContextClass is a USelectorContext subclass that can be instantiated.
	static bool IsContextClassValid(const UClass* ContextClass);

private:
	
	TWeakPtr<SWindow> PickerWindow;
	FEdGraphPinType SelectedPinType;
	// Edited through ContextPropertyView. Not a UObject, so its references are reported via AddReferencedObjects.
	FSelectorReturnTypePickerData PickerData;
	// Owns the property node backing the engine-drawn context class widget.
	TSharedPtr<ISinglePropertyView> ContextPropertyView;
	bool bConfirmed = false;
};
