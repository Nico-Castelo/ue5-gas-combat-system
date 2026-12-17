#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "BladeCombatStatics.generated.h"

class UAbilitySystemComponent;

enum class EBladeHitResult : uint8
{
	Clean,
	Clashed,
	Blocked,
	Deflected
};

enum class EBladeHitDirection : uint8
{
	Forward,
	Backward,
	Left,
	Right
};

UCLASS()
class BLADE_API UBladeCombatStatics : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:

	static EBladeHitResult DetermineHitResult(const UAbilitySystemComponent& DefenderASC, const AActor* Attacker);

	static FGameplayTag GetHitReceivedEventTag(EBladeHitResult HitResult);
	
	static EBladeHitDirection CalculateHitDirection(const AActor* Attacker, const AActor* Victim);

	/** False for actors without an ability system, like walls */
	UFUNCTION(BlueprintPure, Category = "Blade|Combat")
	static bool IsAlive(const AActor* Actor);
};
