#include "BladeGameplayStatics.h"

#include "AbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"
#include "BladeGameplayTags.h"

namespace
{
	bool IsFacingAttacker(const AActor& Defender, const AActor& Attacker, float BlockMinDot)
	{
		const FVector Direction = (Attacker.GetActorLocation() - Defender.GetActorLocation()).GetSafeNormal2D();
		const FVector Forward = Defender.GetActorForwardVector().GetSafeNormal2D();

		const float Dot = FVector::DotProduct(Forward, Direction);
		return Dot >= BlockMinDot;
	}
}

EBladeHitResult UBladeGameplayStatics::DetermineHitResult(const UAbilitySystemComponent& DefenderASC, const AActor* Attacker, float BlockMinDot)
{
	const AActor* Defender = DefenderASC.GetAvatarActor();

	if (!IsValid(Defender) || !IsValid(Attacker)) return EBladeHitResult::Clean;

	if (DefenderASC.HasMatchingGameplayTag(BladeGameplayTags::State_Attacking_Swinging) && IsFacingAttacker(*Defender, *Attacker, BlockMinDot)) return EBladeHitResult::Clashed;

	if (!DefenderASC.HasMatchingGameplayTag(BladeGameplayTags::State_Blocking) || !IsFacingAttacker(*Defender, *Attacker, BlockMinDot)) return EBladeHitResult::Clean;

	if (DefenderASC.HasMatchingGameplayTag(BladeGameplayTags::State_DeflectWindow)) return EBladeHitResult::Deflected;

	return EBladeHitResult::Blocked;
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
