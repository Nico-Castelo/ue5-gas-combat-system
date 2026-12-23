#include "BladeGameplayAbility.h"

#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"

UBladeGameplayAbility::UBladeGameplayAbility()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
}

void UBladeGameplayAbility::PlayMontageAndEndOnCompletion(UAnimMontage* Montage, FName StartSection)
{
	UAbilityTask_PlayMontageAndWait* MontageTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(
		this,
		NAME_None,
		Montage,
		Rate,
		StartSection,
		true,
		RootMotionScale
	);

	MontageTask->OnCompleted.AddDynamic(this, &UBladeGameplayAbility::OnMontageCompleted);
	MontageTask->OnBlendOut.AddDynamic(this, &UBladeGameplayAbility::OnMontageBlendOut);
	MontageTask->OnInterrupted.AddDynamic(this, &UBladeGameplayAbility::OnMontageCancelled);
	MontageTask->OnCancelled.AddDynamic(this, &UBladeGameplayAbility::OnMontageCancelled);

	MontageTask->ReadyForActivation();
}

UAbilityTask_WaitGameplayEvent* UBladeGameplayAbility::ListenForGameplayEvent(FGameplayTag EventTag, bool bOnlyTriggerOnce)
{
	UAbilityTask_WaitGameplayEvent* EventTask = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(
		this, EventTag, nullptr, bOnlyTriggerOnce);
	EventTask->ReadyForActivation();
	
	return EventTask;
}

void UBladeGameplayAbility::OnMontageCompleted()
{
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}

void UBladeGameplayAbility::OnMontageBlendOut()
{
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}

void UBladeGameplayAbility::OnMontageCancelled()
{
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
}
