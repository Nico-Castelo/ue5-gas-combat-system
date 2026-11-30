#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "BladeLockOnComponent.generated.h"


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class BLADE_API UBladeLockOnComponent : public UActorComponent
{
	GENERATED_BODY()

public:

	UBladeLockOnComponent();

	void ToggleLockOn();

	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;

protected:

	void FindBestTarget();
	
	void ClearTarget();

	void RotateCameraTowardsTarget(float DeltaTime) const;
	
	UPROPERTY(EditDefaultsOnly, Category= "Lock")
	float PitchOffset = -15.0f;
	
	UPROPERTY(EditDefaultsOnly, Category= "Lock")
	float RotationSpeed = 10.0f;

	UPROPERTY(Transient)
	TObjectPtr<AActor> CurrentTarget = nullptr;

	UPROPERTY(EditDefaultsOnly, Category = "Lock")
	float TargetRadius = 1000.0f;

	/** Targets less aligned than this with the camera can't be locked. 0.3 is about 72 degrees to each side */
	UPROPERTY(EditDefaultsOnly, Category = "Lock", meta = (ClampMin = "-1.0", ClampMax = "1.0"))
	float MinTargetDot = 0.3f;
	
public:
	
	AActor* GetCurrentTarget() const { return CurrentTarget; }
};
