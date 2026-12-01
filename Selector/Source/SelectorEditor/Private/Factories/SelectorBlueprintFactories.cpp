#include "SelectorBlueprintFactories.h"

#include "AssetToolsModule.h"
#include "ClassViewerFilter.h"
#include "ClassViewerModule.h"
#include "Editor.h"
#include "Kismet2/SClassPickerDialog.h"

#include "SelectorCompositeConditions.h"
#include "SelectorCondition.h"
#include "SelectorContext.h"

#define LOCTEXT_NAMESPACE "SelectorBlueprintFactories"

namespace
{
	/** Only allows non-deprecated children of the given base class. */
	class FSelectorBlueprintParentFilter : public IClassViewerFilter
	{
	public:
		TSet<const UClass*> AllowedChildrenOfClasses;

		virtual bool IsClassAllowed(const FClassViewerInitializationOptions& InInitOptions, const UClass* InClass, TSharedRef<FClassViewerFilterFuncs> InFilterFuncs) override
		{
			return InFilterFuncs->IfInChildOfClassesSet(AllowedChildrenOfClasses, InClass) != EFilterReturn::Failed
				&& !InClass->HasAnyClassFlags(CLASS_Deprecated);
		}

		virtual bool IsUnloadedClassAllowed(const FClassViewerInitializationOptions& InInitOptions, const TSharedRef<const IUnloadedBlueprintData> InUnloadedClassData, TSharedRef<FClassViewerFilterFuncs> InFilterFuncs) override
		{
			return InFilterFuncs->IfInChildOfClassesSet(AllowedChildrenOfClasses, InUnloadedClassData) != EFilterReturn::Failed
				&& !InUnloadedClassData->HasAnyClassFlags(CLASS_Deprecated);
		}
	};
}

// --- USelectorBlueprintFactoryBase ---

USelectorBlueprintFactoryBase::USelectorBlueprintFactoryBase(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	bCreateNew = true;
	bEditAfterNew = true;
	SupportedClass = UBlueprint::StaticClass();
}

bool USelectorBlueprintFactoryBase::ConfigureProperties()
{
	UClass* BaseClass = GetBaseClass();
	check(BaseClass);

	if (bSkipClassPicker)
	{
		ParentClass = BaseClass;
		return true;
	}

	TSharedRef<FSelectorBlueprintParentFilter> Filter = MakeShared<FSelectorBlueprintParentFilter>();
	Filter->AllowedChildrenOfClasses.Add(BaseClass);

	FClassViewerInitializationOptions Options;
	Options.Mode = EClassViewerMode::ClassPicker;
	Options.DisplayMode = EClassViewerDisplayMode::TreeView;
	Options.bIsBlueprintBaseOnly = true;
	Options.bShowUnloadedBlueprints = true;
	Options.bEnableClassDynamicLoading = true;
	Options.NameTypeToDisplay = EClassViewerNameTypeToDisplay::Dynamic;
	Options.InitiallySelectedClass = BaseClass;
	Options.ClassFilters.Add(Filter);

	const FText TitleText = FText::Format(LOCTEXT("PickParentClass", "Pick Parent Class for New {0}"), GetDisplayName());
	UClass* ChosenClass = nullptr;
	if (!SClassPickerDialog::PickClass(TitleText, Options, ChosenClass, UBlueprint::StaticClass()) || !ChosenClass)
	{
		return false;
	}

	ParentClass = ChosenClass;
	FEditorDelegates::OnFinishPickingBlueprintClass.Broadcast(ParentClass);
	return true;
}

uint32 USelectorBlueprintFactoryBase::GetMenuCategories() const
{
	// Same key FSelectorEditorModule registers, so these show next to the Selector asset.
	return IAssetTools::Get().FindAdvancedAssetCategory(TEXT("Selector"));
}

// --- USelectorContextBlueprintFactory ---

USelectorContextBlueprintFactory::USelectorContextBlueprintFactory(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	ParentClass = USelectorContext::StaticClass();
	bSkipClassPicker = true;
}

FText USelectorContextBlueprintFactory::GetDisplayName() const
{
	return LOCTEXT("SelectorContextDisplayName", "Selector Context");
}

FText USelectorContextBlueprintFactory::GetToolTip() const
{
	return LOCTEXT("SelectorContextToolTip", "Creates a Blueprint derived from SelectorContext.");
}

FString USelectorContextBlueprintFactory::GetDefaultNewAssetName() const
{
	return TEXT("NewSelectorContext");
}

UClass* USelectorContextBlueprintFactory::GetBaseClass() const
{
	return USelectorContext::StaticClass();
}

// --- USelectorConditionBlueprintFactory ---

USelectorConditionBlueprintFactory::USelectorConditionBlueprintFactory(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	ParentClass = USelectorCondition::StaticClass();
	bSkipClassPicker = true;
}

FText USelectorConditionBlueprintFactory::GetDisplayName() const
{
	return LOCTEXT("SelectorConditionDisplayName", "Selector Condition");
}

FText USelectorConditionBlueprintFactory::GetToolTip() const
{
	return LOCTEXT("SelectorConditionToolTip", "Creates a Blueprint derived from SelectorCondition.");
}

FString USelectorConditionBlueprintFactory::GetDefaultNewAssetName() const
{
	return TEXT("NewSelectorCondition");
}

UClass* USelectorConditionBlueprintFactory::GetBaseClass() const
{
	return USelectorCondition::StaticClass();
}

// --- USelectorCompositeConditionBlueprintFactory ---

USelectorCompositeConditionBlueprintFactory::USelectorCompositeConditionBlueprintFactory(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	ParentClass = USelectorCompositeCondition::StaticClass();
	bSkipClassPicker = true;
}

FText USelectorCompositeConditionBlueprintFactory::GetDisplayName() const
{
	return LOCTEXT("SelectorCompositeConditionDisplayName", "Selector Composite Condition");
}

FText USelectorCompositeConditionBlueprintFactory::GetToolTip() const
{
	return LOCTEXT("SelectorCompositeConditionToolTip", "Creates a Blueprint derived from SelectorCompositeCondition: a condition that combines a list of sub-conditions.");
}

FString USelectorCompositeConditionBlueprintFactory::GetDefaultNewAssetName() const
{
	return TEXT("NewSelectorCompositeCondition");
}

UClass* USelectorCompositeConditionBlueprintFactory::GetBaseClass() const
{
	return USelectorCompositeCondition::StaticClass();
}

#undef LOCTEXT_NAMESPACE
