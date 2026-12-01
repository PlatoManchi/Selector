#include "SelectorReturnTypePicker.h"

#include "CoreTypes.h"
#include "EdGraphSchema_K2.h"
#include "EdGraph/EdGraphPin.h"
#include "SPinTypeSelector.h"
#include "ISinglePropertyView.h"
#include "IStructureDataProvider.h"
#include "Modules/ModuleManager.h"
#include "PropertyEditorModule.h"
#include "Styling/AppStyle.h"
#include "UObject/StructOnScope.h"

#include "SelectorContext.h"

#include "SelectorEditorUtils.h"

#define LOCTEXT_NAMESPACE "SelectorPlugin"

bool SSelectorReturnTypePicker::PickType(FEdGraphPinType& OutType, TSubclassOf<USelectorContext>& OutContextClass)
{
    if (!FSlateApplication::IsInitialized())
    {
        return false;
    }

    TSharedRef<SSelectorReturnTypePicker> Picker =
        SNew(SSelectorReturnTypePicker);

    TSharedRef<SWindow> Window =
        SNew(SWindow)
        .Title(
            LOCTEXT(
                "SelectorReturnTypePickerWindowTitle",
                "Choose Selector return type"
            )
        )
        .ClientSize(FVector2D(380.0f, 110.0f))
        .SupportsMinimize(false)
        .SupportsMaximize(false)
        .SizingRule(ESizingRule::UserSized)
        [
            Picker
        ];

    Picker->PickerWindow = Window;

    const TSharedPtr<SWindow> ParentWindow =
        FSlateApplication::Get().GetActiveTopLevelWindow();

    FSlateApplication::Get().AddModalWindow(
        Window,
        ParentWindow,
        false
    );

    if (!Picker->bConfirmed ||
        !Picker->CanCreate())
    {
        return false;
    }
    
    OutType = Picker->GetSelectedPinType();
    OutContextClass = const_cast<UClass*>(Picker->GetSelectedContextClass());
    // CanCreate() already checked this; the out param is documented as always valid on success.
    check(OutContextClass);
    
    return true;
}

void SSelectorReturnTypePicker::Construct(const FArguments& InArgs)
{
    const UEdGraphSchema_K2* K2Schema = GetDefault<UEdGraphSchema_K2>();

    check(K2Schema);
    
  
    FGetPinTypeTree TypeTreeDelegate =
        FGetPinTypeTree::CreateUObject(
            K2Schema,
            &UEdGraphSchema_K2::GetVariableTypeTree
        );
    
    
    SelectedPinType.PinCategory = UEdGraphSchema_K2::PC_Boolean;

    // Let the engine's property editor draw the context class field so it gets the same class
    // picker and buttons as the details panel. The struct scope doesn't own PickerData.
    {
        FPropertyEditorModule& PropertyEditorModule =
            FModuleManager::LoadModuleChecked<FPropertyEditorModule>("PropertyEditor");

        const TSharedPtr<FStructOnScope> StructScope = MakeShared<FStructOnScope>(
            FSelectorReturnTypePickerData::StaticStruct(),
            reinterpret_cast<uint8*>(&PickerData));

        FSinglePropertyParams Params;
        Params.NamePlacement = EPropertyNamePlacement::Hidden;
        Params.bHideResetToDefault = true;

        ContextPropertyView = PropertyEditorModule.CreateSingleProperty(
            MakeShared<FStructOnScopeStructureDataProvider>(StructScope),
            GET_MEMBER_NAME_CHECKED(FSelectorReturnTypePickerData, ContextClass),
            Params);
    }
    
    ChildSlot
    [
        SNew(SBorder)
        .Padding(10.0f)
        [
            SNew(SVerticalBox)
            + SVerticalBox::Slot()
            .AutoHeight()
            .HAlign(HAlign_Fill)
            .Padding(0.0f, 0.0f, 0.0f, 0.0f)
            [
                SNew(SHorizontalBox)
                + SHorizontalBox::Slot()
                .AutoWidth()
                .VAlign(VAlign_Center)
                .Padding(0.0f, 0.0f, 10.0f, 0.0f)
                [
                    SNew(STextBlock)
                    .Text(LOCTEXT("ReturnTypeLabel", "Return type"))
                ]
                + SHorizontalBox::Slot()
                .HAlign(HAlign_Left)
                .Padding(0.0f, 0.0f, 10.0f, 0.0f)
                [
                    SNew(SPinTypeSelector, TypeTreeDelegate)
                    .Schema(K2Schema)
                    .TargetPinType(this, &SSelectorReturnTypePicker::GetSelectedPinType)
                    .OnPinTypeChanged(this, &SSelectorReturnTypePicker::OnPinTypeChanged)
                ]
            ]
            // Selector Context
            + SVerticalBox::Slot()
            .AutoHeight()
            .HAlign(HAlign_Fill)
            .Padding(0.0f, 8.0f, 0.0f, 0.0f)
            [
                SNew(SHorizontalBox)
                + SHorizontalBox::Slot()
                .AutoWidth()
                .VAlign(VAlign_Center)
                .Padding(0.0f, 0.0f, 10.0f, 0.0f)
                [
                    SNew(STextBlock)
                    .Text(LOCTEXT("ContextLabel", "Context"))
                ]
                + SHorizontalBox::Slot()
                .FillWidth(1.0f)
                [
                    ContextPropertyView.IsValid()
                        ? StaticCastSharedRef<SWidget>(ContextPropertyView.ToSharedRef())
                        : SNullWidget::NullWidget
                ]
            ]
            // Buttons
            + SVerticalBox::Slot()
            .AutoHeight()
            .HAlign(HAlign_Right)
            .Padding(0.0f, 8.0f, 0.0f, 0.0f)
            [
                SNew(SHorizontalBox)

                + SHorizontalBox::Slot()
                .AutoWidth()
                .Padding(0.0f, 0.0f, 8.0f, 0.0f)
                [
                    SNew(SButton)
                    .Text(LOCTEXT("Cancel", "Cancel"))
                    .OnClicked(
                        this,
                        &SSelectorReturnTypePicker::OnCancelClicked
                    )
                ]

                + SHorizontalBox::Slot()
                .AutoWidth()
                [
                    SNew(SButton)
                    .ButtonStyle(&FAppStyle::Get().GetWidgetStyle<FButtonStyle>("PrimaryButton"))
                    .Text(LOCTEXT("Create", "Create"))
                    .IsEnabled(
                        this,
                        &SSelectorReturnTypePicker::CanCreate
                    )
                    .OnClicked(
                        this,
                        &SSelectorReturnTypePicker::OnCreateClicked
                    )
                ]
            ]
        ]
    ];
}

FEdGraphPinType SSelectorReturnTypePicker::GetSelectedPinType() const
{
    return SelectedPinType;
}

void SSelectorReturnTypePicker::OnPinTypeChanged(const FEdGraphPinType& NewPinType)
{
    SelectedPinType = NewPinType;
}

const UClass* SSelectorReturnTypePicker::GetSelectedContextClass() const
{
    return PickerData.ContextClass.Get();
}

void SSelectorReturnTypePicker::AddReferencedObjects(FReferenceCollector& Collector)
{
    Collector.AddPropertyReferencesWithStructARO(FSelectorReturnTypePickerData::StaticStruct(), &PickerData);
}

FString SSelectorReturnTypePicker::GetReferencerName() const
{
    return TEXT("SSelectorReturnTypePicker");
}

FReply SSelectorReturnTypePicker::OnCreateClicked()
{
    bConfirmed = true;

    if (TSharedPtr<SWindow> Window = PickerWindow.Pin())
    {
        Window->RequestDestroyWindow();
    }

    return FReply::Handled();
}

FReply SSelectorReturnTypePicker::OnCancelClicked()
{
    bConfirmed = false;

    if (TSharedPtr<SWindow> Window = PickerWindow.Pin())
    {
        Window->RequestDestroyWindow();
    }

    return FReply::Handled();
}

bool SSelectorReturnTypePicker::CanCreate() const
{
    // Run the same conversion the factory does, so Create is only enabled when an asset can
    // actually be made (this also catches unsupported map value types and missing type objects).
    FSelectorReturnType ReturnType;
    return SelectorPinTypeUtils::ConvertPinTypeToPropertyBagType(SelectedPinType, ReturnType)
        && IsContextClassValid(GetSelectedContextClass());
}

bool SSelectorReturnTypePicker::IsContextClassValid(const UClass* ContextClass)
{
    // Must be a USelectorContext subclass that NewObject can instantiate: not abstract, not
    // deprecated, and not a stale class left behind by a Blueprint recompile or hot reload.
    return ContextClass
        && ContextClass->IsChildOf(USelectorContext::StaticClass())
        && !ContextClass->HasAnyClassFlags(CLASS_Abstract | CLASS_Deprecated | CLASS_NewerVersionExists);
}

#undef LOCTEXT_NAMESPACE