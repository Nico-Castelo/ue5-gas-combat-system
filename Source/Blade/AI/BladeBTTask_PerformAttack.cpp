#include "BladeBTTask_PerformAttack.h"

#include "AbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"
#include "AIController.h"
#include "BladeGameplayTags.h"
#include "Abilities/GameplayAbilityTypes.h"

UBladeBTTask_PerformAttack::UBladeBTTask_PerformAttack()
{
	NodeName = "Perform Attack";
	bCreateNodeInstance = true;
}

EBTNodeResult::Type UBladeBTTask_PerformAttack::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* AIController = OwnerComp.GetAIOwner();
	if (!AIController) return EBTNodeResult::Failed;
	
	APawn* AIPawn = AIController->GetPawn();
	if (!AIPawn) return EBTNodeResult::Failed;
	
	UAbilitySystemComponent* ASC = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(AIPawn);
	if (!ensure(ASC)) return EBTNodeResult::Failed;
	
	AttackerASC = ASC;
	
	TArray<FGameplayAbilitySpec*> MatchingGameplayAbilities;
	
	ASC->GetActivatableGameplayAbilitySpecsByAllMatchingTags(FGameplayTagContainer(BladeGameplayTags::Ability_Attack), MatchingGameplayAbilities);
	if (MatchingGameplayAbilities.IsEmpty())
	{
		return EBTNodeResult::Failed;
	}
	
	AttackHandle = MatchingGameplayAbilities[0]->Handle;
	
	ASC->OnAbilityEnded.AddUObject(this, &UBladeBTTask_PerformAttack::OnAttackEnded);
	
	if (!ASC->TryActivateAbility(AttackHandle))
	{
		ASC->OnAbilityEnded.RemoveAll(this);
		return EBTNodeResult::Failed;
	}
	
	return EBTNodeResult::InProgress;
}

EBTNodeResult::Type UBladeBTTask_PerformAttack::AbortTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	UAbilitySystemComponent* ASC = AttackerASC.Get();
	if (ASC)
	{
		ASC->OnAbilityEnded.RemoveAll(this);
	}
	
	return EBTNodeResult::Aborted;
}

void UBladeBTTask_PerformAttack::OnAttackEnded(const FAbilityEndedData& EndedData)
{
	if (EndedData.AbilitySpecHandle != AttackHandle) return;
	
	UAbilitySystemComponent* ASC = AttackerASC.Get();
	
	if (IsValid(ASC))
	{
		ASC->OnAbilityEnded.RemoveAll(this);
	}
	
	UBehaviorTreeComponent* OwnerComp = Cast<UBehaviorTreeComponent>(GetOuter());
	if (OwnerComp)
	{
		FinishLatentTask(*OwnerComp, EBTNodeResult::Succeeded);
	}
}
