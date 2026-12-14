#include "BladeGameplayAbility_Clash.h"

#include "BladeGameplayTags.h"

UBladeGameplayAbility_Clash::UBladeGameplayAbility_Clash()
{
	FGameplayTagContainer Tags;
	Tags.AddTag(BladeGameplayTags::Ability_Clash);
	SetAssetTags(Tags);
	
	ActivationBlockedTags.AddTag(BladeGameplayTags::State_Dead);
	
	CancelAbilitiesWithTag.AddTag(BladeGameplayTags::Ability_Attack);
	
	FAbilityTriggerData TriggerData;
	TriggerData.TriggerTag = BladeGameplayTags::Event_Combat_Clash;
	TriggerData.TriggerSource = EGameplayAbilityTriggerSource::GameplayEvent;
	bRetriggerInstancedAbility = true;
	AbilityTriggers.Add(TriggerData);
}

void UBladeGameplayAbility_Clash::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	
	if (!ensureMsgf(ClashMontage, TEXT("%s: ClashMontage is not set"), *GetNameSafe(this)) ||
		!CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}
	
	PlayMontageAndEndOnCompletion(ClashMontage, NAME_None);
}
