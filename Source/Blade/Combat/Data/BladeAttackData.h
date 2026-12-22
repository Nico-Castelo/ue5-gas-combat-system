#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "BladeAttackData.generated.h"

class UAnimMontage;

UCLASS(BlueprintType)
class BLADE_API UBladeAttackData : public UDataAsset
{
	GENERATED_BODY()

public:
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Animation)
	TObjectPtr<UAnimMontage> AttackMontage;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Animation)
	TArray<FName> ComboSections;
	
	/* Distance from the target where the attack stops */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Motion Warping", meta = (ClampMin = "0.0"))
	float AttackStopDistance = 100.0f;
	
	/* Targets farther than this are not chased */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Motion Warping", meta = (ClampMin = "0.0"))
	float MaxWarpDistance = 400.0f;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Damage", meta = (ClampMin = "0.0"))
	float Damage = 20.0f;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Damage", meta = (ClampMin = "0.0"))
	float PostureDamage = 10.0f;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Damage", meta = (ClampMin = "0.0"))
	float DeflectPostureDamage = 20.0f;
};
