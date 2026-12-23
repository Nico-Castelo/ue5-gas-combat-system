#pragma once

#include "CoreMinimal.h"
#include "GameplayAbilitySpecHandle.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BladeBTTask_PerformAttack.generated.h"

class UAbilitySystemComponent;
struct FAbilityEndedData;

UCLASS()
class BLADE_API UBladeBTTask_PerformAttack : public UBTTaskNode
{
	GENERATED_BODY()
	
public:
	
	UBladeBTTask_PerformAttack();
	
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	
	virtual EBTNodeResult::Type AbortTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	
private:
	
	void OnAttackEnded(const FAbilityEndedData& EndedData);
	
	FGameplayAbilitySpecHandle AttackHandle;
	
	TWeakObjectPtr<UAbilitySystemComponent> AttackerASC;
};
