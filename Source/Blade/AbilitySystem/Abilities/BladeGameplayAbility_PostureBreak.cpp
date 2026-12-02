#include "BladeGameplayAbility_PostureBreak.h"

#include "BladeGameplayTags.h"
#include "Abilities/Tasks/AbilityTask_WaitDelay.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"

namespace
{
	const FName KnockdownLoopSection(TEXT("KnockdownLoop"));
	const FName KnockdownEndSection(TEXT("KnockdownEnd"));
}

UBladeGameplayAbility_PostureBreak::UBladeGameplayAbility_PostureBreak()
{
	FGameplayTagContainer Tags;
	Tags.AddTag(BladeGameplayTags::Ability_PostureBreak);
	SetAssetTags(Tags);
	
	ActivationOwnedTags.AddTag(BladeGameplayTags::State_PostureBroken);
	
	ActivationBlockedTags.AddTag(BladeGameplayTags::State_PostureBroken);
	ActivationBlockedTags.AddTag(BladeGameplayTags::State_Dead);
	
	CancelAbilitiesWithTag.AddTag(BladeGameplayTags::Ability);
	
	FAbilityTriggerData TriggerData;
	TriggerData.TriggerTag = BladeGameplayTags::Event_Combat_PostureBroken;
	TriggerData.TriggerSource = EGameplayAbilityTriggerSource::GameplayEvent;
	AbilityTriggers.Add(TriggerData);
}

void UBladeGameplayAbility_PostureBreak::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
		
	if (!ensureMsgf(PostureBreakMontage, TEXT("%s: PostureBreakMontage is not set"), *GetNameSafe(this)))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}
	
	if (!CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}
	
	ListenForEvents();

	PlayMontageAndEndOnCompletion(PostureBreakMontage);
	
}

void UBladeGameplayAbility_PostureBreak::EndAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	bool bReplicateEndAbility, bool bWasCancelled)
{
	if (!IsEndAbilityValid(Handle, ActorInfo)) return;
	
	if (ensureMsgf(ResetPostureEffect, TEXT("%s: ResetPostureEffect is not set"), *GetNameSafe(this)))
	{
		const FGameplayEffectSpecHandle Spec = MakeOutgoingGameplayEffectSpec(ResetPostureEffect);
		if (Spec.IsValid())
		{
			ApplyGameplayEffectSpecToOwner(Handle, ActorInfo, ActivationInfo, Spec);
		}
	}
	
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

void UBladeGameplayAbility_PostureBreak::ListenForEvents()
{
	UAbilityTask_WaitGameplayEvent* WaitKnockdownLoop = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(
		this, BladeGameplayTags::Event_Montage_KnockdownLoop_Begin, nullptr, true);
	WaitKnockdownLoop->EventReceived.AddDynamic(this, &UBladeGameplayAbility_PostureBreak::OnKnockdownLoopBegin);
	WaitKnockdownLoop->ReadyForActivation();
}

void UBladeGameplayAbility_PostureBreak::OnKnockdownLoopBegin(FGameplayEventData Payload)
{
	UAbilityTask_WaitDelay* WaitKnockdown = UAbilityTask_WaitDelay::WaitDelay(this, KnockdownDuration);
	WaitKnockdown->OnFinish.AddDynamic(this, &UBladeGameplayAbility_PostureBreak::OnKnockdownTimeElapsed);
	WaitKnockdown->ReadyForActivation();
}

void UBladeGameplayAbility_PostureBreak::OnKnockdownTimeElapsed()
{
	MontageSetNextSectionName(KnockdownLoopSection, KnockdownEndSection);
}
