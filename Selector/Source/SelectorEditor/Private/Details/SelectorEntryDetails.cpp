#include "SelectorEntryDetails.h"

#include "AIGraphTypes.h"
#include "DetailCategoryBuilder.h"
#include "DetailLayoutBuilder.h"
#include "DetailWidgetRow.h"
#include "Framework/MultiBox/MultiBoxBuilder.h"
#include "IDetailPropertyRow.h"
#include "Modules/ModuleManager.h"
#include "PropertyCustomizationHelpers.h"
#include "Widgets/Images/SImage.h"
#include "Widgets/Input/SComboButton.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Text/STextBlock.h"

#include "SelectorDataAsset.h"
#include "SelectorCondition.h"
#include "SelectorEditorModule.h"
#include "SelectorEntry.h"
#include "SelectorGraph.h"
#include "Nodes/SelectorGraphNode_Entry.h"

#define LOCTEXT_NAMESPACE "SelectorEntryDetails"

namespace UE::SelectorEditor::Private
{
	// USelectorEntry's own properties (Result) are in this category.
	static const FName EntryCategoryName(TEXT("Selector"));
	static const FName ConditionsCategoryName(TEXT("Conditions"));

	/** Graph node that owns Entry. Looked up on every use: undo can replace graph nodes. */
	static USelectorGraphNode_Entry* FindEntryNode(const USelectorEntry* Entry)
	{
		const USelectorDataAsset* Selector = Entry ? Cast<USelectorDataAsset>(Entry->GetOuter()) : nullptr;
		const USelectorGraph* Graph = Selector ? Cast<USelectorGraph>(Selector->GetEdGraph()) : nullptr;
		return Graph ? Graph->FindEntryNode(Entry) : nullptr;
	}

	static UAIGraphNode* FindConditionNode(const USelectorGraphNode_Entry& EntryNode, const USelectorCondition* Condition)
	{
		for (UAIGraphNode* SubNode : EntryNode.SubNodes)
		{
			if (SubNode && SubNode->NodeInstance == Condition)
			{
				return SubNode;
			}
		}
		return nullptr;
	}

	static FText GetConditionClassDisplayName(const FGraphNodeClassData& ClassData)
	{
		// Same label as the graph's Add Condition menu.
		return FText::FromString(FName::NameToDisplayString(ClassData.ToString(), false));
	}

	/** Lists the condition classes the graph's Add Condition menu offers, grouped by category. */
	static TSharedRef<SWidget> MakeAddConditionMenu(TWeakObjectPtr<USelectorEntry> WeakEntry)
	{
		TArray<FGraphNodeClassData> Classes;
		FSelectorEditorModule& EditorModule = FModuleManager::GetModuleChecked<FSelectorEditorModule>(TEXT("SelectorEditor"));
		EditorModule.GetConditionClassCache().GatherClasses(USelectorCondition::StaticClass(), Classes);
		Classes.RemoveAll([](const FGraphNodeClassData& ClassData) { return ClassData.IsAbstract(); });
		Classes.Sort([](const FGraphNodeClassData& A, const FGraphNodeClassData& B)
		{
			const int32 CategoryOrder = A.GetCategory().ToString().Compare(B.GetCategory().ToString());
			return CategoryOrder != 0 ? CategoryOrder < 0 : GetConditionClassDisplayName(A).CompareTo(GetConditionClassDisplayName(B)) < 0;
		});

		FMenuBuilder MenuBuilder(/*bInShouldCloseWindowAfterMenuSelection*/ true, nullptr);
		if (Classes.IsEmpty())
		{
			MenuBuilder.AddMenuEntry(
				LOCTEXT("NoConditionClasses", "No condition classes"),
				LOCTEXT("NoConditionClassesTooltip", "Create a C++ or Blueprint subclass of SelectorCondition first."),
				FSlateIcon(),
				FUIAction(FExecuteAction(), FCanExecuteAction::CreateLambda([] { return false; })));
			return MenuBuilder.MakeWidget();
		}

		FString CurrentCategory;
		bool bSectionOpen = false;
		for (const FGraphNodeClassData& ClassData : Classes)
		{
			const FText Category = ClassData.GetCategory();
			if (!bSectionOpen || Category.ToString() != CurrentCategory)
			{
				if (bSectionOpen)
				{
					MenuBuilder.EndSection();
				}
				MenuBuilder.BeginSection(NAME_None, Category);
				CurrentCategory = Category.ToString();
				bSectionOpen = true;
			}

			MenuBuilder.AddMenuEntry(
				GetConditionClassDisplayName(ClassData),
				ClassData.GetTooltip(),
				FSlateIcon(),
				FUIAction(FExecuteAction::CreateLambda([WeakEntry, ClassData]
				{
					if (USelectorGraphNode_Entry* EntryNode = FindEntryNode(WeakEntry.Get()))
					{
						EntryNode->AddCondition(ClassData);
					}
				})));
		}
		if (bSectionOpen)
		{
			MenuBuilder.EndSection();
		}
		return MenuBuilder.MakeWidget();
	}
}

TSharedRef<IDetailCustomization> FSelectorEntryDetails::MakeInstance()
{
	return MakeShared<FSelectorEntryDetails>();
}

void FSelectorEntryDetails::CustomizeDetails(IDetailLayoutBuilder& DetailBuilder)
{
	using namespace UE::SelectorEditor::Private;

	DetailBuilder.HideProperty(GET_MEMBER_NAME_CHECKED(USelectorEntry, Entries));
	DetailBuilder.HideProperty(GET_MEMBER_NAME_CHECKED(USelectorEntry, Conditions));

	// Result first, then Conditions, then anything a subclass adds.
	DetailBuilder.SortCategories([](const TMap<FName, IDetailCategoryBuilder*>& Categories)
	{
		for (const TPair<FName, IDetailCategoryBuilder*>& Pair : Categories)
		{
			const int32 SortOrder = Pair.Key == EntryCategoryName ? 0
				: Pair.Key == ConditionsCategoryName ? 1
				: Pair.Value->GetSortOrder() + 2;
			Pair.Value->SetSortOrder(SortOrder);
		}
	});

	// Multi-selection would mix unrelated condition lists, so only a single entry shows them.
	TArray<TWeakObjectPtr<UObject>> Objects;
	DetailBuilder.GetObjectsBeingCustomized(Objects);
	USelectorEntry* Entry = Objects.Num() == 1 ? Cast<USelectorEntry>(Objects[0].Get()) : nullptr;
	if (!Entry)
	{
		return;
	}

	// The graph decides which conditions an entry has, so adding and removing here goes through the
	// entry's graph node (as the context menu and Delete do). USelectorGraph::OnAssetUpdated then
	// makes the asset editor refresh this panel.
	const TWeakObjectPtr<USelectorEntry> WeakEntry = Entry;
	const bool bHasEntryNode = FindEntryNode(Entry) != nullptr;

	IDetailCategoryBuilder& ConditionsCategory = DetailBuilder.EditCategory(ConditionsCategoryName, LOCTEXT("ConditionsCategory", "Conditions"));

	// Header row, like an array property: element count, add and remove-all buttons.
	ConditionsCategory.AddCustomRow(LOCTEXT("ConditionsFilter", "Conditions"))
	.NameContent()
	[
		SNew(STextBlock)
		.Text(LOCTEXT("ConditionsLabel", "Conditions"))
		.ToolTipText(LOCTEXT("ConditionsLabelTooltip", "All conditions must pass for this entry to be selected. Reorder them by dragging in the graph."))
		.Font(IDetailLayoutBuilder::GetDetailFont())
	]
	.ValueContent()
	.MinDesiredWidth(200.0f)
	[
		SNew(SHorizontalBox)

		+ SHorizontalBox::Slot()
		.AutoWidth()
		.VAlign(VAlign_Center)
		.Padding(0.0f, 0.0f, 6.0f, 0.0f)
		[
			SNew(STextBlock)
			.Text(FText::Format(LOCTEXT("ConditionCount", "{0} {0}|plural(one=Condition,other=Conditions)"), Entry->Conditions.Num()))
			.Font(IDetailLayoutBuilder::GetDetailFont())
		]

		+ SHorizontalBox::Slot()
		.AutoWidth()
		.VAlign(VAlign_Center)
		[
			SNew(SComboButton)
			.ButtonStyle(FAppStyle::Get(), "SimpleButton")
			.HasDownArrow(false)
			.ContentPadding(0.0f)
			.IsEnabled(bHasEntryNode)
			.ToolTipText(LOCTEXT("AddConditionTooltip", "Add a condition"))
			.OnGetMenuContent_Lambda([WeakEntry] { return MakeAddConditionMenu(WeakEntry); })
			.ButtonContent()
			[
				SNew(SImage)
				.Image(FAppStyle::GetBrush(TEXT("Icons.PlusCircle")))
				.ColorAndOpacity(FSlateColor::UseForeground())
			]
		]

		+ SHorizontalBox::Slot()
		.AutoWidth()
		.VAlign(VAlign_Center)
		[
			PropertyCustomizationHelpers::MakeEmptyButton(
				FSimpleDelegate::CreateLambda([WeakEntry]
				{
					if (USelectorGraphNode_Entry* EntryNode = FindEntryNode(WeakEntry.Get()))
					{
						EntryNode->RemoveAllConditions();
					}
				}),
				LOCTEXT("RemoveAllConditionsTooltip", "Remove all conditions"),
				bHasEntryNode && !Entry->Conditions.IsEmpty())
		]
	];

	// One group per condition, named like its node in the graph, with its properties below.
	for (int32 Index = 0; Index < Entry->Conditions.Num(); ++Index)
	{
		USelectorCondition* Condition = Entry->Conditions[Index];
		if (!Condition)
		{
			continue;
		}

		IDetailPropertyRow* Row = ConditionsCategory.AddExternalObjects(
			{ Condition },
			EPropertyLocation::Default,
			FAddPropertyParams()
				.CreateCategoryNodes(false)
				.HideRootObjectNode(false)
				.UniqueId(*FString::Printf(TEXT("SelectorCondition_%d"), Index)));
		if (!Row)
		{
			continue;
		}

		const TWeakObjectPtr<USelectorCondition> WeakCondition = Condition;
		Row->ShouldAutoExpand(true);
		Row->CustomWidget(/*bShowChildren*/ true)
		.NameContent()
		[
			SNew(STextBlock)
			.Text(FText::Format(LOCTEXT("ConditionRowName", "[{0}] {1}"), Index, Condition->GetClass()->GetDisplayNameText()))
			.Font(IDetailLayoutBuilder::GetDetailFontBold())
		]
		.ValueContent()
		[
			PropertyCustomizationHelpers::MakeDeleteButton(
				FSimpleDelegate::CreateLambda([WeakEntry, WeakCondition]
				{
					USelectorGraphNode_Entry* EntryNode = FindEntryNode(WeakEntry.Get());
					if (UAIGraphNode* ConditionNode = EntryNode ? FindConditionNode(*EntryNode, WeakCondition.Get()) : nullptr)
					{
						EntryNode->RemoveCondition(ConditionNode);
					}
				}),
				LOCTEXT("RemoveConditionTooltip", "Remove this condition"),
				bHasEntryNode)
		];
	}
}

#undef LOCTEXT_NAMESPACE
