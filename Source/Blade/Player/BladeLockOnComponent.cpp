#include "BladeLockOnComponent.h"

#include "AbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"
#include "BladeCollisionChannels.h"
#include "BladeGameplayTags.h"
#include "BladePlayerCharacter.h"
#include "Core/BladeGameplayStatics.h"
#include "BladePlayerController.h"
#include "Engine/OverlapResult.h"


UBladeLockOnComponent::UBladeLockOnComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;
}

void UBladeLockOnComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                          FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	
	if (!UBladeGameplayStatics::IsAlive(CurrentTarget.Get()) ||!UBladeGameplayStatics::IsAlive(GetOwner()))
	{
		ClearTarget();
		return;
	}

	RotateCameraTowardsTarget(DeltaTime);
}

void UBladeLockOnComponent::ToggleLockOn()
{
	if (CurrentTarget.IsValid())
	{
		ClearTarget();
		return;
	}

	if (!UBladeGameplayStatics::IsAlive(GetOwner())) return;

	FindBestTarget();
}

void UBladeLockOnComponent::RotateCameraTowardsTarget(float DeltaTime) const
{
	const APawn* OwnerPawn = Cast<APawn>(GetOwner());
	AController* Controller = OwnerPawn ? OwnerPawn->GetController() : nullptr;
	if (!Controller) return;

	const FVector Direction = CurrentTarget->GetActorLocation() - GetOwner()->GetActorLocation();

	FRotator LookRotation = Direction.Rotation();
	LookRotation.Pitch += PitchOffset;

	const FRotator SmoothedRotation = FMath::RInterpTo(Controller->GetControlRotation(), LookRotation, DeltaTime, RotationSpeed);
	Controller->SetControlRotation(SmoothedRotation);
}

void UBladeLockOnComponent::FindBestTarget()
{
	ABladePlayerCharacter* PlayerCharacter = Cast<ABladePlayerCharacter>(GetOwner());
	check(PlayerCharacter);
	
	ABladePlayerController* PC = Cast<ABladePlayerController>(PlayerCharacter->GetController());
	if (!PC) return;
	
	FVector Center = GetOwner()->GetActorLocation();
	
	FVector CameraLocation = PC->PlayerCameraManager->GetCameraLocation();
	FVector CameraForward = PC->PlayerCameraManager->GetCameraRotation().Vector();
	
	FCollisionShape Shape;
	Shape.SetSphere(TargetRadius);
	
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(GetOwner());
	
	TArray<FOverlapResult> OverlapResults;
	GetWorld()->OverlapMultiByChannel(OverlapResults, Center, FQuat::Identity, ECC_LockOnTarget, Shape, QueryParams);
	
	AActor* BestTargetActor = nullptr;
	
	float BestDot = MinTargetDot;
	
	for (FOverlapResult& Overlap : OverlapResults)
	{
		AActor* Target = Overlap.GetActor();
		if (!UBladeGameplayStatics::IsAlive(Target)) continue;
		
		FVector ToTarget = (Target->GetActorLocation() - CameraLocation).GetSafeNormal();
		
		float Dot = FVector::DotProduct(CameraForward, ToTarget);

		if (Dot > BestDot)
		{
			BestDot = Dot;
			BestTargetActor = Target;
		}
	}
	
	CurrentTarget = BestTargetActor;
	
	if (CurrentTarget.IsValid())
	{
		UAbilitySystemComponent* ASC = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(GetOwner());
		ASC->AddLooseGameplayTag(BladeGameplayTags::State_LockedOn);
		SetComponentTickEnabled(true);
	}
}

void UBladeLockOnComponent::ClearTarget()
{
	UAbilitySystemComponent* ASC = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(GetOwner());
	ASC->RemoveLooseGameplayTag(BladeGameplayTags::State_LockedOn);
	CurrentTarget.Reset();
	SetComponentTickEnabled(false);
}
