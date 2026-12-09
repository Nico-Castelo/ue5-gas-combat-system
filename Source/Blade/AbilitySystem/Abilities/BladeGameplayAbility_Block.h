#pragma once

#include "CoreMinimal.h"
#include "BladeGameplayAbility.h"
#include "BladeGameplayAbility_Block.generated.h"

class UAbilityTask_WaitDelay;

UCLASS()
class BLADE_API UBladeGameplayAbility_Block : public UBladeGameplayAbility
{
	GENERATED_BODY()
	
public:
	
	UBladeGameplayAbility_Block();
	
protected:

	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;
	
	void ListenForBlockEvents();
	
	void SetGuardLowering(bool bLowering) const;
	
	UFUNCTION()
	void OnBlockHit(FGameplayEventData Payload);
	
	UFUNCTION()
	void OnDeflectHit(FGameplayEventData Payload);
	
	UFUNCTION()
	void OnBlockPressed(FGameplayEventData Payload);
	
	UFUNCTION()
	void OnBlockReleased(FGameplayEventData Payload);
	
	UFUNCTION()
	void OnGuardReleaseDelayElapsed();
	
	UPROPERTY(EditDefaultsOnly, Category = "Block")
	TObjectPtr<UAnimMontage> BlockHitMontage;
	
	UPROPERTY(EditDefaultsOnly, Category = "Block")
	TObjectPtr<UAnimMontage> DeflectHitMontage;
	
	UPROPERTY(EditDefaultsOnly, Category = "Block")
	TSubclassOf<UGameplayEffect> SlowEffect;
	
	// @todo: Review. Matching the abp False Blend Time gives too much protection.
	UPROPERTY(EditDefaultsOnly, Category = "Block", meta= (ClampMin = "0.0"))
	float GuardReleaseDelay = 0.3f;
	
	FActiveGameplayEffectHandle SlowEffectHandle;
	
	UPROPERTY(Transient)
	TObjectPtr<UAbilityTask_WaitDelay> ReleaseDelayTask;
	
	bool bNextDeflectIsLeft = true;
};
