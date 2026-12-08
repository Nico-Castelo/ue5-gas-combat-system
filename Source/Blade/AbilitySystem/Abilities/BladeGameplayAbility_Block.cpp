#include "BladeGameplayAbility_Block.h"

#include "AbilitySystemComponent.h"
#include "BladeGameplayTags.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitDelay.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"

UBladeGameplayAbility_Block::UBladeGameplayAbility_Block()
{
	FGameplayTagContainer Tags;
	Tags.AddTag(BladeGameplayTags::Ability_Block);
	SetAssetTags(Tags);
	
	ActivationOwnedTags.AddTag(BladeGameplayTags::State_Blocking);
	
	ActivationBlockedTags.AddTag(BladeGameplayTags::State_Attacking_Committed);
	ActivationBlockedTags.AddTag(BladeGameplayTags::State_Evading);
	ActivationBlockedTags.AddTag(BladeGameplayTags::State_HitReacting);
	ActivationBlockedTags.AddTag(BladeGameplayTags::State_Dead);
	ActivationBlockedTags.AddTag(BladeGameplayTags::State_PostureBroken);
	
	CancelAbilitiesWithTag.AddTag(BladeGameplayTags::Ability_Sprint);
	CancelAbilitiesWithTag.AddTag(BladeGameplayTags::Ability_Attack);
}

void UBladeGameplayAbility_Block::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	
	if (!CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}
	
	bBlockReleased = false;
	bGuardTimeElapsed = false;
	
	if (ensureMsgf(SlowEffect, TEXT("%s: SlowEffect is not set"), *GetNameSafe(this)))
	{
		const FGameplayEffectSpecHandle Spec = MakeOutgoingGameplayEffectSpec(SlowEffect);
		SlowEffectHandle = ApplyGameplayEffectSpecToOwner(Handle, ActorInfo, ActivationInfo, Spec);
	}
	
	ListenForBlockEvents();
}

void UBladeGameplayAbility_Block::EndAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	bool bReplicateEndAbility, bool bWasCancelled)
{
	if (SlowEffectHandle.IsValid())
	{
		if (UAbilitySystemComponent* OwnerASC = GetAbilitySystemComponentFromActorInfo())
		{
			OwnerASC->RemoveActiveGameplayEffect(SlowEffectHandle);
		}
		
		SlowEffectHandle = FActiveGameplayEffectHandle();
	}
	
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

void UBladeGameplayAbility_Block::ListenForBlockEvents()
{
	UAbilityTask_WaitGameplayEvent* BlockHitEvent = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(
		this, BladeGameplayTags::Event_Combat_HitReceived_Blocked, nullptr, false);
	BlockHitEvent->EventReceived.AddDynamic(this, &UBladeGameplayAbility_Block::OnBlockHit);
	BlockHitEvent->ReadyForActivation();
	
	UAbilityTask_WaitGameplayEvent* DeflectHitEvent = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(
		this, BladeGameplayTags::Event_Combat_HitReceived_Deflected, nullptr, false);
	DeflectHitEvent->EventReceived.AddDynamic(this, &UBladeGameplayAbility_Block::OnBlockHit);
	DeflectHitEvent->ReadyForActivation();
	
	UAbilityTask_WaitGameplayEvent* BlockPressed = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(
		this, BladeGameplayTags::Event_Input_BlockPressed, nullptr, false);
	BlockPressed->EventReceived.AddDynamic(this, &UBladeGameplayAbility_Block::OnBlockPressed);
	BlockPressed->ReadyForActivation();
	
	UAbilityTask_WaitGameplayEvent* BlockReleased = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(
		this, BladeGameplayTags::Event_Input_BlockReleased, nullptr, false);
	BlockReleased->EventReceived.AddDynamic(this, &UBladeGameplayAbility_Block::OnBlockReleased);
	BlockReleased->ReadyForActivation();
	
	UAbilityTask_WaitDelay* WaitMinGuardTime = UAbilityTask_WaitDelay::WaitDelay(this, MinGuardTime);
	WaitMinGuardTime->OnFinish.AddDynamic(this, &UBladeGameplayAbility_Block::OnMinGuardTimeElapsed);
	WaitMinGuardTime->ReadyForActivation();
}

void UBladeGameplayAbility_Block::OnBlockHit(FGameplayEventData Payload)
{
	if (!ensureMsgf(BlockHitMontage, TEXT("%s: BlockHitMontage is not set"), *GetNameSafe(this)))
	{
		return;
	}
	
	UAbilityTask_PlayMontageAndWait* MontageTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(
		this,
		NAME_None,
		BlockHitMontage,
		1.0f,
		NAME_None,
		false,
		1.0f
	);
	MontageTask->ReadyForActivation();
}

void UBladeGameplayAbility_Block::OnBlockPressed(FGameplayEventData Payload)
{
	bBlockReleased = false;
}

void UBladeGameplayAbility_Block::OnBlockReleased(FGameplayEventData Payload)
{
	bBlockReleased = true;
	
	if (bGuardTimeElapsed)
	{
		EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
	}
}

void UBladeGameplayAbility_Block::OnMinGuardTimeElapsed()
{
	bGuardTimeElapsed = true;
	
	if (bBlockReleased)
	{
		EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
	}
}
