#include "BladeAIController.h"

#include "AbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"
#include "BladeBlackboardKeys.h"
#include "BladeGameplayTags.h"
#include "BrainComponent.h"
#include "GameplayTagContainer.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Kismet/GameplayStatics.h"


ABladeAIController::ABladeAIController()
{
	
}

void ABladeAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	
	if (!ensureMsgf(BehaviourTree, TEXT("%s: BehaviourTree is not set"), *GetNameSafe(this))) return;
		
	RunBehaviorTree(BehaviourTree);
	
	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);
	check(PlayerPawn);
	
	GetBlackboardComponent()->SetValueAsObject(NAME_TargetActor, PlayerPawn);
	
	SetFocus(PlayerPawn);
	
	UAbilitySystemComponent* ASC = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(InPawn);
	check(ASC);
	
	ASC->RegisterGameplayTagEvent(BladeGameplayTags::State_Dead).AddUObject(this, &ABladeAIController::OnPawnDeath);
}

void ABladeAIController::OnPawnDeath(const FGameplayTag Tag, int32 NewCount)
{
	if (NewCount <= 0) return;
	
	if (BrainComponent)
	{
		BrainComponent->StopLogic(TEXT("Dead"));
	}
	
	ClearFocus(EAIFocusPriority::Gameplay);
}

