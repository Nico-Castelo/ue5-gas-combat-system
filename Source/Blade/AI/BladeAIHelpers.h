#pragma once

class UAbilitySystemComponent;
class UBehaviorTreeComponent;

namespace BladeAI
{
	UAbilitySystemComponent* GetControlledPawnASC(const UBehaviorTreeComponent& OwnerComp);
}
