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

	const FVector Start = WeaponMesh->GetSocketLocation(TraceStartSocketName);
	const FVector End = WeaponMesh->GetSocketLocation(TraceEndSocketName);
	
	const bool bDebugDraw = CVarWeaponTraceDebugDraw.GetValueOnGameThread();
	const EDrawDebugTrace::Type DebugDrawType = bDebugDraw ? EDrawDebugTrace::ForDuration : EDrawDebugTrace::None;
	
	TArray<FHitResult> Hits;
	
	UKismetSystemLibrary::SphereTraceMulti(this, Start, End, TraceRadius,
		UEngineTypes::ConvertToTraceType(ECC_Weapon), false, { GetOwner() },
		DebugDrawType, Hits, true, FLinearColor::Red, FLinearColor::Green, 2.0f);

	for (const FHitResult& Hit: Hits)
	{
		AActor* HitActor = Hit.GetActor();
		
		if (!HitActor || HitActors.Contains(HitActor)) continue;
		
		HitActors.Add(HitActor);

		FGameplayEventData Payload;
		Payload.Instigator = GetOwner();
		Payload.Target = HitActor;
		Payload.ContextHandle = ASC->MakeEffectContext();
		Payload.ContextHandle.AddHitResult(Hit);
		
		ASC->HandleGameplayEvent(BladeGameplayTags::Event_Combat_HitDealt, &Payload);
	}
}

void UBladeWeaponTraceComponent::StartTrace()
{
	if (!WeaponMesh || !AbilitySystemComponent.IsValid()) return;

	HitActors.Reset();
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

