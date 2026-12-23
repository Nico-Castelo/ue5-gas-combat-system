#include "BladeBTTask_CancelAbility.h"

#include "AbilitySystemComponent.h"
#include "BladeAIHelpers.h"

UBladeBTTask_CancelAbility::UBladeBTTask_CancelAbility()
{
	NodeName = "Cancel Ability By Tag";
}

EBTNodeResult::Type UBladeBTTask_CancelAbility::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	UAbilitySystemComponent* ASC = BladeAI::GetControlledPawnASC(OwnerComp);
	if (!ASC) return EBTNodeResult::Failed;
	
	FGameplayTagContainer CancelTags(AbilityTag);
	ASC->CancelAbilities(&CancelTags);
	return EBTNodeResult::Succeeded;
}
