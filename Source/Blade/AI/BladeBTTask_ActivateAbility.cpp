#include "BladeBTTask_ActivateAbility.h"

#include "AbilitySystemComponent.h"
#include "BladeAIHelpers.h"

UBladeBTTask_ActivateAbility::UBladeBTTask_ActivateAbility()
{
	NodeName = "Activate Ability By Tag";
}

EBTNodeResult::Type UBladeBTTask_ActivateAbility::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	UAbilitySystemComponent* ASC = BladeAI::GetControlledPawnASC(OwnerComp);
	if (!ASC) return EBTNodeResult::Failed;
	
	return ASC->TryActivateAbilitiesByTag(FGameplayTagContainer(AbilityTag)) ? EBTNodeResult::Succeeded : EBTNodeResult::Failed;
}

FString UBladeBTTask_ActivateAbility::GetStaticDescription() const
{
	return FString::Printf(TEXT("Activate %s"), *AbilityTag.ToString());
}
