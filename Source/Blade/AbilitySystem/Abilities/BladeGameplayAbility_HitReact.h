#pragma once

#include "CoreMinimal.h"
#include "BladeGameplayAbility.h"
#include "BladeGameplayAbility_HitReact.generated.h"

enum class EBladeHitDirection : uint8
{
	Forward,
	Backward,
	Left,
	Right
};

UCLASS()
class BLADE_API UBladeGameplayAbility_HitReact : public UBladeGameplayAbility
{
	GENERATED_BODY()
	
public:
	
	UBladeGameplayAbility_HitReact();
	
protected:
	
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	
	EBladeHitDirection CalculateHitDirection(const AActor* Attacker) const;
	
	static FName DirectionSectionName(EBladeHitDirection Direction);
	
	UPROPERTY(EditDefaultsOnly, Category = "Animation")
	TObjectPtr<UAnimMontage> HitReactMontage;
};
