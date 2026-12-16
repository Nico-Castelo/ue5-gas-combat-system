#include "BladeAIController.h"

#include "AbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"
#include "BladeBlackboardKeys.h"
#include "BladeGameplayTags.h"
#include "BrainComponent.h"
#include "Enemy/BladeEnemyCharacter.h"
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
	
	UAbilitySystemComponent* PlayerASC = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(PlayerPawn);
	check(PlayerASC);
	
	ASC->RegisterGameplayTagEvent(BladeGameplayTags::State_Dead).AddUObject(this, &ABladeAIController::OnPawnDeath);
	PlayerASC->RegisterGameplayTagEvent(BladeGameplayTags::State_Attacking_Swinging).AddUObject(this, &ABladeAIController::OnTargetSwingChanged);
	
	ASC->AddGameplayEventTagContainerDelegate(
		FGameplayTagContainer(BladeGameplayTags::Event_Combat_HitReceived_Deflected),
		FGameplayEventTagMulticastDelegate::FDelegate::CreateUObject(this, &ABladeAIController::OnDeflected));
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

void ABladeAIController::OnTargetSwingChanged(const FGameplayTag Tag, int32 NewCount)
{
	if (NewCount <= 0) return;
	
	const ABladeEnemyCharacter* Enemy = Cast<ABladeEnemyCharacter>(GetPawn());
	if (!Enemy) return;

	UAbilitySystemComponent* ASC = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(Enemy);
	if (!ensure(ASC)) return;

	const double Now = GetWorld()->GetTimeSeconds();
	if (Now - LastTargetSwingTime > Enemy->GetDeflectChainResetTime())
	{
		ConsecutiveDeflects = 0;
	}
	LastTargetSwingTime = Now;

	if (ConsecutiveDeflects >= Enemy->GetMaxConsecutiveDeflects()) return;

	FGameplayEventData Payload;
	Payload.Instigator = Enemy;

	ASC->HandleGameplayEvent(BladeGameplayTags::Event_Input_BlockPressed, &Payload);
	ASC->TryActivateAbilitiesByTag(FGameplayTagContainer(BladeGameplayTags::Ability_Block));
	ASC->HandleGameplayEvent(BladeGameplayTags::Event_Input_BlockReleased, &Payload);
}

void ABladeAIController::OnDeflected(FGameplayTag EventTag, const FGameplayEventData* Payload)
{
	++ConsecutiveDeflects;
}

