#include "BladeGameplayAbility_HitReact.h"

#include "AbilitySystemComponent.h"
#include "BladeGameplayTags.h"
#include "BladeLogChannels.h"
#include "Animation/AnimMontage.h"

UBladeGameplayAbility_HitReact::UBladeGameplayAbility_HitReact()
{
	FGameplayTagContainer Tags;
	Tags.AddTag(BladeGameplayTags::Ability_HitReact);
	SetAssetTags(Tags);

	ActivationOwnedTags.AddTag(BladeGameplayTags::State_HitReacting);
	
	ActivationBlockedTags.AddTag(BladeGameplayTags::State_Dead);

	CancelAbilitiesWithTag.AddTag(BladeGameplayTags::Ability_Attack);
	CancelAbilitiesWithTag.AddTag(BladeGameplayTags::Ability_Block);
	CancelAbilitiesWithTag.AddTag(BladeGameplayTags::Ability_Evade);
	CancelAbilitiesWithTag.AddTag(BladeGameplayTags::Ability_PostureBreak);
	CancelAbilitiesWithTag.AddTag(BladeGameplayTags::Ability_Sprint);

	FAbilityTriggerData TriggerData;
	TriggerData.TriggerTag = BladeGameplayTags::Event_Combat_HitReceived_Clean;
	TriggerData.TriggerSource = EGameplayAbilityTriggerSource::GameplayEvent;
	bRetriggerInstancedAbility = true;
	AbilityTriggers.Add(TriggerData);
}

void UBladeGameplayAbility_HitReact::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	if (!TriggerEventData || !TriggerEventData->Instigator)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	const EBladeHitDirection Direction = CalculateHitDirection(TriggerEventData->Instigator);
	const FName Section = DirectionSectionName(Direction);

	if (!ensureMsgf(HitReactMontage, TEXT("%s: HitReactMontage is not set"), *GetNameSafe(this)) ||
		!ensureMsgf(HitReactMontage->IsValidSectionName(Section), TEXT("%s: %s has no section named %s"), *GetNameSafe(this), *GetNameSafe(HitReactMontage), *Section.ToString()))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	if (!CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	PlayMontageAndEndOnCompletion(HitReactMontage, Section);

	UE_LOG(LogBlade, Verbose, TEXT("HitReact: %s on %s from %s"),
		*Section.ToString(), *GetNameSafe(GetAvatarActorFromActorInfo()), *GetNameSafe(TriggerEventData->Instigator));
}

EBladeHitDirection UBladeGameplayAbility_HitReact::CalculateHitDirection(const AActor* Attacker) const
{
	const AActor* Avatar = GetAvatarActorFromActorInfo();
	const FVector ToAttacker = (Attacker->GetActorLocation() - Avatar->GetActorLocation()).GetSafeNormal2D();

	constexpr float FrontBackMinDot = 0.71f;

	const float ForwardDot = FVector::DotProduct(ToAttacker, Avatar->GetActorForwardVector());

	if (ForwardDot > FrontBackMinDot)  return EBladeHitDirection::Forward;
	if (ForwardDot < -FrontBackMinDot) return EBladeHitDirection::Backward;

	const float RightDot = FVector::DotProduct(ToAttacker, Avatar->GetActorRightVector());
	return RightDot > 0.0f ? EBladeHitDirection::Right : EBladeHitDirection::Left;
}

FName UBladeGameplayAbility_HitReact::DirectionSectionName(EBladeHitDirection Direction)
{
	static const FName Forward(TEXT("Forward"));
	static const FName Backward(TEXT("Backward"));
	static const FName Left(TEXT("Left"));
	static const FName Right(TEXT("Right"));

	switch (Direction)
	{
	case EBladeHitDirection::Forward:  return Forward;
	case EBladeHitDirection::Backward: return Backward;
	case EBladeHitDirection::Left:     return Left;
	case EBladeHitDirection::Right:    return Right;
	}

	return Forward;
}
