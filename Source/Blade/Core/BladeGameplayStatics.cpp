#include "BladeGameplayStatics.h"

#include "AbilitySystemComponent.h"

void UBladeGameplayStatics::SendGameplayEvent(UAbilitySystemComponent& ReceiverASC, FGameplayTag EventTag, const AActor* Instigator, const AActor* Target)
{
	FGameplayEventData EventData;
	EventData.Instigator = Instigator;
	EventData.Target = Target;

	ReceiverASC.HandleGameplayEvent(EventTag, &EventData);
}
