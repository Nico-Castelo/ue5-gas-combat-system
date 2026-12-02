#pragma once

#include "CoreMinimal.h"
#include "BladeGameplayAbility.h"
#include "BladeGameplayAbility_PostureBreak.generated.h"

UCLASS()
class BLADE_API UBladeGameplayAbility_PostureBreak : public UBladeGameplayAbility
{
	GENERATED_BODY()
	
public:
	
	UBladeGameplayAbility_PostureBreak();
	
protected:
	
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;
	
	void ListenForEvents();
	
	UFUNCTION()
	void OnKnockdownLoopBegin(FGameplayEventData Payload);

	UFUNCTION()
	void OnKnockdownTimeElapsed();
	
	UPROPERTY(EditDefaultsOnly, Category = "Animation")
	TObjectPtr<UAnimMontage> PostureBreakMontage;
	
	UPROPERTY(EditDefaultsOnly, Category = "Ability")
	TSubclassOf<UGameplayEffect> ResetPostureEffect;
	
	UPROPERTY(EditDefaultsOnly, Category = "Ability", meta= (ClampMin = "0.0"))
	float KnockdownDuration = 5.0f;
};
