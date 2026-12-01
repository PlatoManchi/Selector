#include "SelectorCompositeConditions.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(SelectorCompositeConditions)

#define LOCTEXT_NAMESPACE "SelectorCompositeConditions"

FText USelectorCompositeCondition::GetOperatorText_Implementation() const
{
	return FText::GetEmpty();
}

bool UAnyOfSelectorCondition::IsSatisfied_Implementation(USelectorContext* Context) const
{
	for (const TObjectPtr<USelectorCondition>& Condition : Conditions)
	{
		if (Condition && Condition->IsSatisfied(Context))
		{
			return true;
		}
	}
	return false;
}

FText UAnyOfSelectorCondition::GetOperatorText_Implementation() const
{
	return LOCTEXT("AnyOfOperator", "OR");
}

bool UAllOfSelectorCondition::IsSatisfied_Implementation(USelectorContext* Context) const
{
	for (const TObjectPtr<USelectorCondition>& Condition : Conditions)
	{
		if (Condition && !Condition->IsSatisfied(Context))
		{
			return false;
		}
	}
	return true;
}

FText UAllOfSelectorCondition::GetOperatorText_Implementation() const
{
	return LOCTEXT("AllOfOperator", "AND");
}

#undef LOCTEXT_NAMESPACE
