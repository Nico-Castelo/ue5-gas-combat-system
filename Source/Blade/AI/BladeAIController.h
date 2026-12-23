#pragma once

#include "CoreMinimal.h"
#include "Runtime/AIModule/Classes/AIController.h"
#include "BladeAIController.generated.h"

class UAbilitySystemComponent;
class UBehaviorTree;
struct FGameplayEventData;
struct FGameplayTag;

UCLASS()
class BLADE_API ABladeAIController : public AAIController
{
	GENERATED_BODY()

public:
	ABladeAIController();

protected:
	
	virtual void OnPossess(APawn* InPawn) override;
	
	virtual void OnUnPossess() override;

	void OnCombatantDeath(const FGameplayTag Tag, int32 NewCount);
	
	void OnTargetSwingChanged(const FGameplayTag Tag, int32 NewCount);
	
	void OnDeflected(FGameplayTag EventTag, const FGameplayEventData* Payload);
	
	void OnCleanHitReceived(FGameplayTag EventTag, const FGameplayEventData* Payload);
	
	void OnGuardChanged(const FGameplayTag Tag, int32 NewCount);
	
	UPROPERTY(EditDefaultsOnly, Category = "AI")
	TObjectPtr<UBehaviorTree> BehaviourTree;
	
	TWeakObjectPtr<UAbilitySystemComponent> TargetAbilitySystem;

	int32 ConsecutiveDeflects = 0;
	
	double LastTargetSwingTime = 0.0;
};
