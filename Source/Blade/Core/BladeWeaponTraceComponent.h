#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "BladeWeaponTraceComponent.generated.h"

class UAbilitySystemComponent;
class UStaticMeshComponent;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent), HideCategories=(Tags, Cooking, Navigation, AssetUserData, Activation, "Components|Activation"))
class BLADE_API UBladeWeaponTraceComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	
	UBladeWeaponTraceComponent();

	virtual void BeginPlay() override;
	
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	void StartTrace();
	
	void StopTrace();

	FVector GetBladeCenter() const;

protected:
	
	UPROPERTY(EditDefaultsOnly, Category = "Trace")
	FName TraceStartSocketName = TEXT("TraceStart");

	UPROPERTY(EditDefaultsOnly, Category = "Trace")
	FName TraceEndSocketName = TEXT("TraceEnd");

	UPROPERTY(EditDefaultsOnly, Category = "Trace", meta = (ClampMin = "0.0"))
	float TraceRadius = 12.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Trace", meta = (ClampMin = "2"))
	int32 SampleCount = 5;

private:
	
	void ProcessHit(const FHitResult& Hit, UAbilitySystemComponent& ASC);
	
	void SampleWeaponPositions(TArray<FVector>& OutPositions) const;
	
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> WeaponMesh;

	TWeakObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;

	TArray<FVector> PreviousPositions;
	
	TArray<FVector> CurrentPositions;
	
	TSet<TWeakObjectPtr<AActor>> HitActors;
};
