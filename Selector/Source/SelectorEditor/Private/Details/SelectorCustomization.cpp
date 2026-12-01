#include "SelectorCustomization.h"

#include "DetailWidgetRow.h"
#include "IDetailChildrenBuilder.h"
#include "IDetailPropertyRow.h"
#include "PropertyHandle.h"

#include "Selector.h"

TSharedRef<IPropertyTypeCustomization> FSelectorCustomization::MakeInstance()
{
	return MakeShared<FSelectorCustomization>();
}

bool FSelectorCustomization::IsContainerElement(const TSharedRef<IPropertyHandle>& PropertyHandle)
{
	if (PropertyHandle->GetIndexInArray() != INDEX_NONE)
	{
		return true;
	}
	const TSharedPtr<IPropertyHandle> ParentHandle = PropertyHandle->GetParentHandle();
	return ParentHandle.IsValid() && (ParentHandle->AsArray().IsValid() || ParentHandle->AsSet().IsValid() || ParentHandle->AsMap().IsValid());
}

void FSelectorCustomization::CustomizeHeader(TSharedRef<IPropertyHandle> PropertyHandle, FDetailWidgetRow& HeaderRow, IPropertyTypeCustomizationUtils& CustomizationUtils)
{
	// Outside containers the header is left empty, which makes the details panel show the children in
	// its place (the same layout as the ShowOnlyInnerProperties metadata, without needing it on every variable).
	if (!IsContainerElement(PropertyHandle))
	{
		return;
	}

	const TSharedPtr<IPropertyHandle> AssetHandle = PropertyHandle->GetChildHandle(GET_MEMBER_NAME_CHECKED(FSelector, Asset));
	HeaderRow
		.NameContent()
		[
			PropertyHandle->CreatePropertyNameWidget()
		]
		.ValueContent()
		[
			AssetHandle.IsValid() ? AssetHandle->CreatePropertyValueWidget() : PropertyHandle->CreatePropertyValueWidget()
		];
}

void FSelectorCustomization::CustomizeChildren(TSharedRef<IPropertyHandle> PropertyHandle, IDetailChildrenBuilder& ChildBuilder, IPropertyTypeCustomizationUtils& CustomizationUtils)
{
	const bool bAssetInHeader = IsContainerElement(PropertyHandle);

	uint32 NumChildren = 0;
	PropertyHandle->GetNumChildren(NumChildren);
	for (uint32 ChildIndex = 0; ChildIndex < NumChildren; ++ChildIndex)
	{
		const TSharedPtr<IPropertyHandle> ChildHandle = PropertyHandle->GetChildHandle(ChildIndex);
		if (!ChildHandle.IsValid())
		{
			continue;
		}

		const bool bIsAsset = ChildHandle->GetProperty() && ChildHandle->GetProperty()->GetFName() == GET_MEMBER_NAME_CHECKED(FSelector, Asset);
		if (!bIsAsset)
		{
			ChildBuilder.AddProperty(ChildHandle.ToSharedRef());
		}
		else if (!bAssetInHeader)
		{
			// Stands in for the hidden struct row, so it carries the variable's name and tooltip.
			ChildBuilder.AddProperty(ChildHandle.ToSharedRef())
				.DisplayName(PropertyHandle->GetPropertyDisplayName())
				.ToolTip(PropertyHandle->GetToolTipText());
		}
	}
}
