#include "BladeEnemyCharacter.h"

#include "AbilitySystemComponent.h"
#include "AIController.h"
#include "BladeGameplayTags.h"
#include "Kismet/GameplayStatics.h"
#include "UI/BladeEnemyBarsWidget.h"
#include "UI/BladeFollowActorWidget.h"

ABladeEnemyCharacter::ABladeEnemyCharacter()
{

}

void ABladeEnemyCharacter::BeginPlay()
{
	Super::BeginPlay();

	// @todo: Show the bars when health or posture first changes instead
	FGameplayTagContainer BarsEventTags;
	BarsEventTags.AddTag(BladeGameplayTags::Event_Combat_HitReceived);
	BarsEventTags.AddTag(BladeGameplayTags::Event_Combat_AttackDeflected);

	ASC->AddGameplayEventTagContainerDelegate(
		BarsEventTags,
		FGameplayEventTagMulticastDelegate::FDelegate::CreateUObject(this, &ABladeEnemyCharacter::ShowBars));
	
	ASC->RegisterGameplayTagEvent(BladeGameplayTags::State_PostureBroken).AddUObject(this, &ABladeEnemyCharacter::OnPostureBrokenChanged);
}

AActor* ABladeEnemyCharacter::GetCombatTarget() const
{
	AAIController* AI = Cast<AAIController>(GetController());

	return AI ? AI->GetFocusActor() : nullptr;
}

void ABladeEnemyCharacter::Death(const FGameplayTag Tag, int32 NewCount)
{
	Super::Death(Tag, NewCount);
	
	if (NewCount == 0) return;
	
	if (BarsWidget)
	{
		BarsWidget->RemoveFromParent();
		BarsWidget = nullptr;
	}
	
	SetLifeSpan(5.0f);
}

void ABladeEnemyCharacter::ShowBars(FGameplayTag EventTag, const FGameplayEventData* Payload)
{
	if (BarsWidget) return;

	if (!ensureMsgf(BarsWidgetClass, TEXT("%s: BarsWidgetClass is not set"), *GetNameSafe(this))) return;

	APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0);
	if (!PC) return;

	BarsWidget = CreateWidget<UBladeEnemyBarsWidget>(PC, BarsWidgetClass);
	BarsWidget->SetTargetActor(this);
	BarsWidget->SetAbilitySystemComponent(ASC);
	BarsWidget->AddToMainCanvas();
}

void ABladeEnemyCharacter::OnPostureBrokenChanged(const FGameplayTag Tag, int32 NewCount)
{
	if (NewCount > 0)
	{
		if (!ensureMsgf(ExecutionMarkerClass, TEXT("%s: ExecutionMarkerClass is not set"), *GetNameSafe(this))) return;

		APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0);
		if (!PC) return;

		ExecutionMarker = CreateWidget<UBladeFollowActorWidget>(PC, ExecutionMarkerClass);
		ExecutionMarker->SetTargetActor(this);
		ExecutionMarker->AddToMainCanvas();
	}
	else if (ExecutionMarker)
	{
		ExecutionMarker->RemoveFromParent();
		ExecutionMarker = nullptr;
	}
}
