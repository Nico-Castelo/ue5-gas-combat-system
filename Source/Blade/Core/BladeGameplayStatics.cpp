#include "BladeGameplayStatics.h"

#include "AbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"
#include "BladeGameplayTags.h"

namespace
{
	constexpr float BlockMinDot = 0.2f;
	
	bool IsFacingAttacker(const AActor& Defender, const AActor& Attacker)
	{
		const FVector Direction = (Attacker.GetActorLocation() - Defender.GetActorLocation()).GetSafeNormal2D();
		const FVector Forward = Defender.GetActorForwardVector().GetSafeNormal2D();

		const float Dot = FVector::DotProduct(Forward, Direction);
		return Dot >= BlockMinDot;
	}
}

EBladeHitResult UBladeGameplayStatics::DetermineHitResult(const UAbilitySystemComponent& DefenderASC, const AActor* Attacker)
{
	const AActor* Defender = DefenderASC.GetAvatarActor();

	if (!IsValid(Defender) || !IsValid(Attacker)) return EBladeHitResult::Clean;

	if (DefenderASC.HasMatchingGameplayTag(BladeGameplayTags::State_Attacking_Swinging) && IsFacingAttacker(*Defender, *Attacker)) return EBladeHitResult::Clashed;

	if (!DefenderASC.HasMatchingGameplayTag(BladeGameplayTags::State_Blocking) || !IsFacingAttacker(*Defender, *Attacker)) return EBladeHitResult::Clean;

	if (DefenderASC.HasMatchingGameplayTag(BladeGameplayTags::State_DeflectWindow)) return EBladeHitResult::Deflected;

	return EBladeHitResult::Blocked;
}

void UBladeGameplayStatics::SendGameplayEvent(UAbilitySystemComponent& ReceiverASC, FGameplayTag EventTag, const AActor* Instigator, const AActor* Target)
{
	FGameplayEventData EventData;
	EventData.Instigator = Instigator;
	EventData.Target = Target;

	ReceiverASC.HandleGameplayEvent(EventTag, &EventData);
}

FGameplayTag UBladeGameplayStatics::GetHitReceivedEventTag(EBladeHitResult HitResult)
{
	switch (HitResult)
	{
	case EBladeHitResult::Clean:
		return BladeGameplayTags::Event_Combat_HitReceived_Clean;
	case EBladeHitResult::Clashed:
		return BladeGameplayTags::Event_Combat_Clash;
	case EBladeHitResult::Blocked:
		return BladeGameplayTags::Event_Combat_HitReceived_Blocked;
	case EBladeHitResult::Deflected:
		return BladeGameplayTags::Event_Combat_HitReceived_Deflected;
	}

	return FGameplayTag();
}

bool UBladeGameplayStatics::IsAlive(const AActor* Actor)
{
	const UAbilitySystemComponent* ASC = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(Actor);

	if (!ASC)
	{
		return false;
	}

	return !ASC->HasMatchingGameplayTag(BladeGameplayTags::State_Dead);
}
