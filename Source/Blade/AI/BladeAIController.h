#pragma once

#include "CoreMinimal.h"
#include "Runtime/AIModule/Classes/AIController.h"
#include "BladeAIController.generated.h"

class UBehaviorTree;
struct FGameplayTag;

UCLASS()
class BLADE_API ABladeAIController : public AAIController
{
	GENERATED_BODY()

public:
	ABladeAIController();

protected:
	
	virtual void OnPossess(APawn* InPawn) override;
	
	void OnPawnDeath(const FGameplayTag Tag, int32 NewCount);
	
	UPROPERTY(EditDefaultsOnly, Category = "AI")
	TObjectPtr<UBehaviorTree> BehaviourTree;
};
