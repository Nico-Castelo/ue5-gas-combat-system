#include "BladeGameplayStatics.h"

#include "AbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"
#include "BladeGameplayTags.h"

bool UBladeGameplayStatics::IsAlive(const AActor* Actor)
{
	const UAbilitySystemComponent* ASC = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(Actor);

	if (!ASC)
	{
		return false;
	}

	return !ASC->HasMatchingGameplayTag(BladeGameplayTags::State_Dead);
}
