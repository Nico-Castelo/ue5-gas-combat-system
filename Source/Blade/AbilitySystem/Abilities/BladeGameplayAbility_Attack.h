#pragma once

#include "CoreMinimal.h"
#include "BladeGameplayAbility.h"
#include "BladeGameplayAbility_Attack.generated.h"

class UBladeAttackData;
class UBladeWeaponTraceComponent;
class UMotionWarpingComponent;
enum class EBladeHitResult : uint8;

UCLASS()
class BLADE_API UBladeGameplayAbility_Attack : public UBladeGameplayAbility
{
	GENERATED_BODY()
	
public:
	
	UBladeGameplayAbility_Attack();
	
protected:
	
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;
	
	bool IsAttackSetupValid() const;

	void ListenForAttackEvents();

	void AdvanceCombo();

	void UpdateWarpTarget() const;
	
	void ApplyHitEffects(EBladeHitResult HitResult, UAbilitySystemComponent& SourceASC, UAbilitySystemComponent& TargetASC) const;

	void PlayHitFeedback(EBladeHitResult HitResult, UAbilitySystemComponent& TargetASC, const FGameplayEffectContextHandle& Context) const;

	UFUNCTION()
	void OnRecoveryStarted(FGameplayEventData Payload);
	
	UFUNCTION()
	void OnHitWindowBegin(FGameplayEventData Payload);
	
	UFUNCTION()
	void OnComboWindowBegin(FGameplayEventData Payload);
	
	UFUNCTION()
	void OnComboWindowEnd(FGameplayEventData Payload);
	
	UFUNCTION()
	void OnHitWindowEnd(FGameplayEventData Payload);

	UFUNCTION()
	void OnWeaponHit(FGameplayEventData Payload);
	
	UFUNCTION()
	void OnComboQueued(FGameplayEventData Payload);
	
	UFUNCTION()
	void OnBlockPressed(FGameplayEventData Payload);
	
	UFUNCTION()
	void OnBlockCancelWindowEnd(FGameplayEventData Payload);
	
	UPROPERTY(EditDefaultsOnly, Category = "Attack")
	TObjectPtr<UBladeAttackData> AttackData;
	
	UPROPERTY(EditDefaultsOnly, Category = "Attack")
	TSubclassOf<UGameplayEffect> DamageEffect;
	
	UPROPERTY(EditDefaultsOnly, Category = "Attack")
	TSubclassOf<UGameplayEffect> PostureDamageEffect;
	
	UPROPERTY(EditDefaultsOnly, Category = "Attack")
	float CleanHitStopDuration = 0.06f;
	
	UPROPERTY(EditDefaultsOnly, Category = "Attack")
	float BlockedHitStopDuration  = 0.06f;
	
	UPROPERTY(EditDefaultsOnly, Category = "Attack")
	float DeflectHitStopDuration = 0.1f;
	
	UPROPERTY(EditDefaultsOnly, Category = "Attack")
	FName WarpTargetName = TEXT("CombatTarget");
	
	int32 ComboIndex = 0;
	
	bool bComboWindowOpen = false;
	
	bool bComboInputQueued = false;
	
	bool bBlockCancelWindowOpen = false;

private:
	
	UBladeWeaponTraceComponent* GetWeaponTraceComponent() const;
	
	UMotionWarpingComponent* GetMotionWarpingComponent() const;
};
