#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "GameplayTagContainer.h"
#include "GameFramework/Character.h"
#include "BladeCharacterBase.generated.h"

class UAbilitySystemComponent;
class UBladeAttributeSet;
class UBladeWeaponTraceComponent;
class UGameplayAbility;
class UGameplayEffect;
class UMotionWarpingComponent;
struct FOnAttributeChangeData;

UCLASS(Abstract)
class BLADE_API ABladeCharacterBase : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	
	ABladeCharacterBase();
	
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override { return ASC; }
	
	virtual void PossessedBy(AController* NewController) override;
	
	/** The lock-on target for the player, the AI focus for enemies. Null when there is none */
	virtual AActor* GetCombatTarget() const;
	
	void StartHitStop(float Duration);
	
	UStaticMeshComponent* GetWeaponMesh() const { return WeaponMesh; }

	UBladeWeaponTraceComponent* GetTraceComponent() const { return TraceComponent; }

	UMotionWarpingComponent* GetMotionWarpingComponent() const { return MotionWarpingComp; }

	void RequestAttack();

	void PressBlock();

	void HoldBlock();

	void ReleaseBlock();
	
protected:
	
	virtual void Death(const FGameplayTag Tag, int32 NewCount);
	
	UPROPERTY(VisibleAnywhere, Category = "Ability System")
	TObjectPtr<UAbilitySystemComponent> ASC;
	
	UPROPERTY(VisibleAnywhere, Category = "Ability System")
	TObjectPtr<UBladeAttributeSet> AttributeSet;
	
	UPROPERTY(VisibleAnywhere, Category = "Motion Warping")
	TObjectPtr<UMotionWarpingComponent> MotionWarpingComp;
	
	UPROPERTY(VisibleAnywhere, Category = "Combat")
	TObjectPtr<UStaticMeshComponent> WeaponMesh;
	
	UPROPERTY(VisibleAnywhere, Category = "Combat")
	TObjectPtr<UBladeWeaponTraceComponent> TraceComponent;
	
	UPROPERTY(EditDefaultsOnly, Category = "Ability System")
	TArray<TSubclassOf<UGameplayAbility>> DefaultAbilities;
	
	UPROPERTY(EditDefaultsOnly, Category = "Ability System")
	TArray<TSubclassOf<UGameplayEffect>> DefaultAttributeEffects;
	
	UPROPERTY(EditDefaultsOnly, Category = "Combat|Hit Stop", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float HitStopTimeDilation = 0.05f;
	
private:
	
	void EndHitStop();
	
	void OnMoveSpeedChanged(const FOnAttributeChangeData& Data);
	
	FTimerHandle HitStopTimerHandle;
};
