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
	TargetAbilitySystem = PlayerASC;
	PlayerASC->RegisterGameplayTagEvent(BladeGameplayTags::State_Dead).AddUObject(this, &ABladeAIController::OnCombatantDeath);
	
	ASC->RegisterGameplayTagEvent(BladeGameplayTags::State_Dead).AddUObject(this, &ABladeAIController::OnCombatantDeath);
	PlayerASC->RegisterGameplayTagEvent(BladeGameplayTags::State_Attacking_Swinging).AddUObject(this, &ABladeAIController::OnTargetSwingChanged);
	
	ASC->AddGameplayEventTagContainerDelegate(
		FGameplayTagContainer(BladeGameplayTags::Event_Combat_HitReceived_Deflected),
		FGameplayEventTagMulticastDelegate::FDelegate::CreateUObject(this, &ABladeAIController::OnDeflected));
	
	ASC->AddGameplayEventTagContainerDelegate(
		FGameplayTagContainer(BladeGameplayTags::Event_Combat_HitReceived_Clean),
		FGameplayEventTagMulticastDelegate::FDelegate::CreateUObject(this, &ABladeAIController::OnCleanHitReceived));
	
	ASC->RegisterGameplayTagEvent(BladeGameplayTags::State_Blocking).AddUObject(this, &ABladeAIController::OnGuardChanged);
}

void ABladeAIController::OnUnPossess()
{
	if (ABladeEnemyCharacter* Enemy = Cast<ABladeEnemyCharacter>(GetPawn()))
	{
		Enemy->GetAbilitySystemComponent()->RegisterGameplayTagEvent(BladeGameplayTags::State_Dead).RemoveAll(this);
	}

	if (UAbilitySystemComponent* PlayerASC = TargetAbilitySystem.Get())
	{
		PlayerASC->RegisterGameplayTagEvent(BladeGameplayTags::State_Dead).RemoveAll(this);
		PlayerASC->RegisterGameplayTagEvent(BladeGameplayTags::State_Attacking_Swinging).RemoveAll(this);
	}
	TargetAbilitySystem.Reset();

	Super::OnUnPossess();
}

void ABladeAIController::OnCombatantDeath(const FGameplayTag Tag, int32 NewCount)
{
	if (NewCount <= 0) return;
	
	if (BrainComponent)
	{
		BrainComponent->StopLogic(TEXT("Duel ended"));
	}
	
	ClearFocus(EAIFocusPriority::Gameplay);
}

void ABladeAIController::OnTargetSwingChanged(const FGameplayTag Tag, int32 NewCount)
{
	if (NewCount <= 0) return;
	
	ABladeEnemyCharacter* Enemy = Cast<ABladeEnemyCharacter>(GetPawn());
	if (!Enemy) return;

	const double Now = GetWorld()->GetTimeSeconds();
	if (Now - LastTargetSwingTime > Enemy->GetDeflectChainResetTime())
	{
		ConsecutiveDeflects = 0;
	}
	LastTargetSwingTime = Now;

	if (ConsecutiveDeflects >= Enemy->GetMaxConsecutiveDeflects()) return;

	Enemy->PressBlock();
	Enemy->HoldBlock();
	Enemy->ReleaseBlock();
}

void ABladeAIController::OnDeflected(FGameplayTag EventTag, const FGameplayEventData* Payload)
{
	++ConsecutiveDeflects;
}

void ABladeAIController::OnCleanHitReceived(FGameplayTag EventTag, const FGameplayEventData* Payload)
{
	UBlackboardComponent* BlackboardComp = GetBlackboardComponent();
	if (!BlackboardComp) return;

	BlackboardComp->SetValueAsInt(NAME_CleanHitsInARow, BlackboardComp->GetValueAsInt(NAME_CleanHitsInARow) + 1);
}

void ABladeAIController::OnGuardChanged(const FGameplayTag Tag, int32 NewCount)
{
	if (NewCount > 0) return;

	UBlackboardComponent* BlackboardComp = GetBlackboardComponent();
	if (!BlackboardComp) return;

	BlackboardComp->SetValueAsInt(NAME_CleanHitsInARow, 0);
}

