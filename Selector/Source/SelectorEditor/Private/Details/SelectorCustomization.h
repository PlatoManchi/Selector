#pragma once

#include "CoreMinimal.h"
#include "IPropertyTypeCustomization.h"

/**
 * Property customization for FSelector. Shows the struct's fields directly instead of under a
 * collapsed struct row: the Asset row takes the variable's name and tooltip, other fields follow it.
 *
 * Array, set and map elements keep a header row (it carries the element's insert/delete/duplicate
 * menu), with the Asset picker inline on it and any other fields as its children.
 */
class FSelectorCustomization : public IPropertyTypeCustomization
{
public:
	static TSharedRef<IPropertyTypeCustomization> MakeInstance();

	virtual void CustomizeHeader(TSharedRef<IPropertyHandle> PropertyHandle, FDetailWidgetRow& HeaderRow, IPropertyTypeCustomizationUtils& CustomizationUtils) override;
	virtual void CustomizeChildren(TSharedRef<IPropertyHandle> PropertyHandle, IDetailChildrenBuilder& ChildBuilder, IPropertyTypeCustomizationUtils& CustomizationUtils) override;

private:
	/** True when PropertyHandle is an element of an array, set or map. */
	static bool IsContainerElement(const TSharedRef<IPropertyHandle>& PropertyHandle);
};
