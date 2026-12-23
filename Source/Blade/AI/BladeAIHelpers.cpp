#include "BladeAIHelpers.h"

#include "AbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"
#include "AIController.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "GameFramework/Pawn.h"

UAbilitySystemComponent* BladeAI::GetControlledPawnASC(const UBehaviorTreeComponent& OwnerComp)
{
	const AAIController* AIController = OwnerComp.GetAIOwner();
	const APawn* AIPawn = AIController ? AIController->GetPawn() : nullptr;
	if (!AIPawn) return nullptr;

	UAbilitySystemComponent* ASC = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(AIPawn);
	ensure(ASC);

	return ASC;
}
