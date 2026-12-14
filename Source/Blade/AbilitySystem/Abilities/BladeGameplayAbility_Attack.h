#pragma once

#include "CoreMinimal.h"
#include "BladeGameplayAbility.h"
#include "BladeGameplayAbility_Attack.generated.h"

class UBladeWeaponTraceComponent;
class UMotionWarpingComponent;

enum class EBladeHitResult : uint8
{
	Clean,
	Clashed,
	Blocked,
	Deflected
};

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

	EBladeHitResult DetermineHitResult(const UAbilitySystemComponent& TargetASC) const;
	
	bool IsFacingAttacker(const AActor& Defender, const AActor& Attacker) const;
	
	void ApplyHitEffects(EBladeHitResult HitResult, UAbilitySystemComponent& SourceASC, UAbilitySystemComponent& TargetASC) const;

	void PlayHitFeedback(EBladeHitResult HitResult, UAbilitySystemComponent& TargetASC, const FGameplayEffectContextHandle& Context) const;

	void NotifyHitReceived(EBladeHitResult HitResult, UAbilitySystemComponent& TargetASC, const AActor* Target) const;

	void NotifyAttackDeflected(UAbilitySystemComponent& SourceASC, const AActor* Deflector) const;
	
	void NotifyClash(UAbilitySystemComponent& SourceASC, const AActor* Opponent) const;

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
	TObjectPtr<UAnimMontage> AttackMontage;
	
	UPROPERTY(EditDefaultsOnly, Category = "Attack")
	TArray<FName> ComboSections;
	
	UPROPERTY(EditDefaultsOnly, Category = "Attack")
	TSubclassOf<UGameplayEffect> DamageEffect;
	
	UPROPERTY(EditDefaultsOnly, Category = "Attack")
	TSubclassOf<UGameplayEffect> PostureDamageEffect;
	
	UPROPERTY(EditDefaultsOnly, Category = "Attack")
	TSubclassOf<UGameplayEffect> DeflectPostureDamageEffect;
	
	UPROPERTY(EditDefaultsOnly, Category = "Attack")
	float BlockMinDot = 0.2f;
	
	UPROPERTY(EditDefaultsOnly, Category = "Attack")
	float CleanHitStopDuration = 0.06f;
	
	UPROPERTY(EditDefaultsOnly, Category = "Attack")
	float BlockedHitStopDuration  = 0.06f;
	
	UPROPERTY(EditDefaultsOnly, Category = "Attack")
	float DeflectHitStopDuration = 0.1f;
	
	UPROPERTY(EditDefaultsOnly, Category = "Attack")
	FName WarpTargetName = TEXT("CombatTarget");
	
	/* Distance from the target where the attack stops */
	UPROPERTY(EditDefaultsOnly, Category = "Attack|Warp", meta = (ClampMin = "0.0"))
	float AttackStopDistance = 100.0f;
	
	/* Targets farther than this are not chased */
	UPROPERTY(EditDefaultsOnly, Category = "Attack|Warp", meta = (ClampMin = "0.0"))
	float MaxWarpDistance = 400.0f;
	
	int32 ComboIndex = 0;
	
	bool bComboWindowOpen = false;
	
	bool bComboInputQueued = false;
	
	bool bBlockCancelWindowOpen = false;

private:
	
	UBladeWeaponTraceComponent* GetWeaponTraceComponent() const;
	
	UMotionWarpingComponent* GetMotionWarpingComponent() const;
};
