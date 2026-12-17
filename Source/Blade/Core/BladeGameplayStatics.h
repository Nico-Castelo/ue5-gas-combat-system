#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "BladeGameplayStatics.generated.h"

class UAbilitySystemComponent;

UCLASS()
class BLADE_API UBladeGameplayStatics : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	
	static void SendGameplayEvent(UAbilitySystemComponent& ReceiverASC, FGameplayTag EventTag, const AActor* Instigator = nullptr, const AActor* Target = nullptr);
};
