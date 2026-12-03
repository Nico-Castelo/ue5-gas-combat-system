#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "BladeLockOnComponent.generated.h"


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent), HideCategories=(Tags, Cooking, Navigation, AssetUserData, Activation, "Components|Activation"))
class BLADE_API UBladeLockOnComponent : public UActorComponent
{
	GENERATED_BODY()

public:

	UBladeLockOnComponent();

	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;

	void ToggleLockOn();

	AActor* GetCurrentTarget() const { return CurrentTarget.Get(); }

protected:

	void RotateCameraTowardsTarget(float DeltaTime) const;

	void FindBestTarget();

	void ClearTarget();

	UPROPERTY(EditDefaultsOnly, Category= "Lock")
	float PitchOffset = -15.0f;

	UPROPERTY(EditDefaultsOnly, Category= "Lock")
	float RotationSpeed = 10.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Lock")
	float TargetRadius = 1000.0f;

	/** Targets less aligned than this with the camera can't be locked. 0.3 is about 72 degrees to each side */
	UPROPERTY(EditDefaultsOnly, Category = "Lock", meta = (ClampMin = "-1.0", ClampMax = "1.0"))
	float MinTargetDot = 0.3f;

	TWeakObjectPtr<AActor> CurrentTarget;
};
