#include "BladeEnemyCharacter.h"

#include "AbilitySystemComponent.h"
#include "AIController.h"
#include "BladeGameplayTags.h"
#include "Kismet/GameplayStatics.h"
#include "UI/BladeEnemyBarsWidget.h"

ABladeEnemyCharacter::ABladeEnemyCharacter()
{

}

void ABladeEnemyCharacter::BeginPlay()
{
	Super::BeginPlay();

	ASC->GenericGameplayEventCallbacks.FindOrAdd(BladeGameplayTags::Event_Combat_HitReceived)
		.AddUObject(this, &ABladeEnemyCharacter::OnHitReceived);

	ASC->RegisterGameplayTagEvent(BladeGameplayTags::State_Dead).AddUObject(this, &ABladeEnemyCharacter::OnDeadTagChanged);
}

AActor* ABladeEnemyCharacter::GetCombatTarget() const
{
	AAIController* AI = Cast<AAIController>(GetController());

	return AI ? AI->GetFocusActor() : nullptr;
}

void ABladeEnemyCharacter::OnHitReceived(const FGameplayEventData* Payload)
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

void ABladeEnemyCharacter::OnDeadTagChanged(const FGameplayTag Tag, int32 NewCount)
{
	if (NewCount == 0 || !BarsWidget) return;

	BarsWidget->RemoveFromParent();
	BarsWidget = nullptr;
}
