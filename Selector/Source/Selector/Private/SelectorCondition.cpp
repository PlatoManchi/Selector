#include "SelectorCondition.h"

#include "SelectorContext.h"

bool USelectorCondition::IsSatisfied_Implementation(USelectorContext* Context) const
{
	// Base condition never passes; subclasses define the actual check.
	return false;
}
