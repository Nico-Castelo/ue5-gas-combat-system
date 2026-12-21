#include "BladeWeaponTraceComponent.h"

#include "AbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"
#include "BladeCharacterBase.h"
#include "BladeCollisionChannels.h"
#include "BladeGameplayTags.h"
#include "Abilities/GameplayAbilityTypes.h"
#include "HAL/IConsoleManager.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Components/StaticMeshComponent.h"

static TAutoConsoleVariable<bool> CVarWeaponTraceDebugDraw(
	TEXT("blade.combat.WeaponTraceDebugDraw"),
	false,
	TEXT("Draw weapon sphere traces during attack hit windows."),
	ECVF_Cheat);

UBladeWeaponTraceComponent::UBladeWeaponTraceComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;
}

void UBladeWeaponTraceComponent::BeginPlay()
{
	Super::BeginPlay();
	
	ABladeCharacterBase* Character = Cast<ABladeCharacterBase>(GetOwner());
	if (!ensureMsgf(Character, TEXT("%s: the owner is not a BladeCharacterBase"), *GetName())) return;
	
	// The trace only runs while an attack ability has it on, so the owner must have an ASC
	AbilitySystemComponent = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(Character);
	ensureMsgf(AbilitySystemComponent.IsValid(), TEXT("%s: owner %s has no AbilitySystemComponent"), *GetName(), *Character->GetName());

	WeaponMesh = Character->GetWeaponMesh();
	if (ensureMsgf(WeaponMesh, TEXT("%s: owner %s has no WeaponMesh"), *GetName(), *Character->GetName()))
	{
		ensureMsgf(WeaponMesh->DoesSocketExist(TraceStartSocketName),
			TEXT("%s: socket '%s' does not exist on WeaponMesh"), *GetName(), *TraceStartSocketName.ToString());
		ensureMsgf(WeaponMesh->DoesSocketExist(TraceEndSocketName),
			TEXT("%s: socket '%s' does not exist on WeaponMesh"), *GetName(), *TraceEndSocketName.ToString());
	}
}

void UBladeWeaponTraceComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                               FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	
	UAbilitySystemComponent* ASC = AbilitySystemComponent.Get();
	if (!ASC) return;
	
	SampleWeaponPositions(CurrentPositions);
	
	const bool bDebugDraw = CVarWeaponTraceDebugDraw.GetValueOnGameThread();
	const EDrawDebugTrace::Type DebugDrawType = bDebugDraw ? EDrawDebugTrace::ForDuration : EDrawDebugTrace::None;

	TArray<FHitResult> Hits;
	for (int i = 0; i < CurrentPositions.Num(); ++i)
	{
		const FVector Start = PreviousPositions[i];
		const FVector End = CurrentPositions[i];
		
		UKismetSystemLibrary::SphereTraceMulti(this, Start, End, TraceRadius,
	UEngineTypes::ConvertToTraceType(ECC_Weapon), false, { GetOwner() },
	DebugDrawType, Hits, true, FLinearColor::Red, FLinearColor::Green, 2.0f);
		
		for (const FHitResult& Hit: Hits)
		{
			ProcessHit(Hit, *ASC);
			
			if (!IsComponentTickEnabled())
			{
				return;
			}
		}
	}
	
	Swap(PreviousPositions, CurrentPositions);
}

void UBladeWeaponTraceComponent::StartTrace()
{
	if (!WeaponMesh || !AbilitySystemComponent.IsValid()) return;

	HitActors.Reset();
	SampleWeaponPositions(PreviousPositions);
	SetComponentTickEnabled(true);
}

void UBladeWeaponTraceComponent::StopTrace()
{
	HitActors.Reset();
	SetComponentTickEnabled(false);
}

FVector UBladeWeaponTraceComponent::GetBladeCenter() const
{
	if (!WeaponMesh) return GetOwner()->GetActorLocation();

	const FVector Start = WeaponMesh->GetSocketLocation(TraceStartSocketName);
	const FVector End = WeaponMesh->GetSocketLocation(TraceEndSocketName);
	
	return FMath::Lerp(Start, End, 0.5f);
}

void UBladeWeaponTraceComponent::ProcessHit(const FHitResult& Hit, UAbilitySystemComponent& ASC)
{
	AActor* HitActor = Hit.GetActor();
		
	if (!HitActor || HitActors.Contains(HitActor))
	{
		return;
	}
		
	HitActors.Add(HitActor);

	FGameplayEventData Payload;
	Payload.Instigator = GetOwner();
	Payload.Target = HitActor;
	Payload.ContextHandle = ASC.MakeEffectContext();
	Payload.ContextHandle.AddHitResult(Hit);
		
	ASC.HandleGameplayEvent(BladeGameplayTags::Event_Combat_HitDealt, &Payload);
}

void UBladeWeaponTraceComponent::SampleWeaponPositions(TArray<FVector>& OutPositions) const
{
	const FVector Start = WeaponMesh->GetSocketLocation(TraceStartSocketName);
	const FVector End = WeaponMesh->GetSocketLocation(TraceEndSocketName);
	
	const int32 Count = FMath::Max(2, SampleCount);
	
	OutPositions.SetNum(Count);

	for (int i = 0; i < Count; ++i)
	{
		const float Alpha = static_cast<float>(i) / (Count - 1);
		
		const FVector Position = FMath::Lerp(Start, End, Alpha);
		
		OutPositions[i] = Position;
	}
}
