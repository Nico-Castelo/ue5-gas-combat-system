#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "BladeGameplayStatics.generated.h"

class UAbilitySystemComponent;

enum class EBladeHitResult : uint8
{
	Clean,
	Clashed,
	Blocked,
	Deflected
};

UCLASS()
class BLADE_API UBladeGameplayStatics : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	
	static EBladeHitResult DetermineHitResult(const UAbilitySystemComponent& DefenderASC, const AActor* Attacker, float BlockMinDot);

	/** False for actors without an ability system, like walls */
	UFUNCTION(BlueprintPure, Category = "Blade|Combat")
	static bool IsAlive(const AActor* Actor);
};
