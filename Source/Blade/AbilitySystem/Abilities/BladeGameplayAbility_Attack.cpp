#include "BladeGameplayAbility_Attack.h"

#include "AbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"
#include "BladeGameplayTags.h"
#include "BladeLogChannels.h"
#include "MotionWarpingComponent.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "AbilitySystem/Attributes/BladeAttributeSet.h"
#include "Core/BladeCharacterBase.h"
#include "Core/BladeWeaponTraceComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

namespace
{
	const TCHAR* HitResultToString(EBladeHitResult HitResult)
	{
		switch (HitResult)
		{
		case EBladeHitResult::Clean:
			return TEXT("Clean");
		case EBladeHitResult::Clashed:
			return TEXT("Clash");
		case EBladeHitResult::Blocked:
			return TEXT("Block");
		case EBladeHitResult::Deflected:
			return TEXT("Deflect");
		}
		return TEXT("Unknown");
	}
}

UBladeGameplayAbility_Attack::UBladeGameplayAbility_Attack()
{
	FGameplayTagContainer Tags;
	Tags.AddTag(BladeGameplayTags::Ability_Attack);
	SetAssetTags(Tags);
	
	ActivationOwnedTags.AddTag(BladeGameplayTags::State_Attacking);
	
	ActivationBlockedTags.AddTag(BladeGameplayTags::State_Attacking);
	ActivationBlockedTags.AddTag(BladeGameplayTags::State_Evading);
	ActivationBlockedTags.AddTag(BladeGameplayTags::State_HitReacting);
	ActivationBlockedTags.AddTag(BladeGameplayTags::State_Dead);
	ActivationBlockedTags.AddTag(BladeGameplayTags::State_PostureBroken);
	
	CancelAbilitiesWithTag.AddTag(BladeGameplayTags::Ability_Block);
	CancelAbilitiesWithTag.AddTag(BladeGameplayTags::Ability_Sprint);
	CancelAbilitiesWithTag.AddTag(BladeGameplayTags::Ability_Clash);
}

void UBladeGameplayAbility_Attack::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	if (!IsAttackSetupValid() || !CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	UpdateWarpTarget();

	ComboIndex = 0;
	bComboInputQueued = false;
	bComboWindowOpen = false;
	bBlockCancelWindowOpen = true;

	GetAbilitySystemComponentFromActorInfo()->AddLooseGameplayTag(BladeGameplayTags::State_Attacking_Committed);

	ListenForAttackEvents();

	const FName StartSection = ComboSections.IsValidIndex(0) ? ComboSections[0] : NAME_None;
	PlayMontageAndEndOnCompletion(AttackMontage, StartSection);

	UE_LOG(LogBlade, Verbose, TEXT("Attack activated on %s"), *GetNameSafe(GetAvatarActorFromActorInfo()));
}

void UBladeGameplayAbility_Attack::EndAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	bool bReplicateEndAbility, bool bWasCancelled)
{
	if (UBladeWeaponTraceComponent* Trace = GetWeaponTraceComponent())
	{
		Trace->StopTrace();
	}

	UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo();
	check(ASC);
	
	ASC->SetLooseGameplayTagCount(BladeGameplayTags::State_Attacking_Committed, 0);
	ASC->SetLooseGameplayTagCount(BladeGameplayTags::State_Attacking_Swinging, 0);
	
	if (UMotionWarpingComponent* MotionWarpingComp = GetMotionWarpingComponent())
	{
		MotionWarpingComp->RemoveWarpTarget(WarpTargetName);
	}
	
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

bool UBladeGameplayAbility_Attack::IsAttackSetupValid() const
{
	if (!ensureMsgf(AttackMontage, TEXT("%s: AttackMontage is not set"), *GetNameSafe(this))) return false;

	for (const FName SectionName : ComboSections)
	{
		if (!ensureMsgf(AttackMontage->IsValidSectionName(SectionName), TEXT("%s: %s has no section named %s"), *GetNameSafe(this), *GetNameSafe(AttackMontage), *SectionName.ToString()))
		{
			return false;
		}
	}

	return true;
}

void UBladeGameplayAbility_Attack::ListenForAttackEvents()
{
	UAbilityTask_WaitGameplayEvent* WaitCombo = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(
	this, BladeGameplayTags::Event_Input_ComboQueued, nullptr, false);
	WaitCombo->EventReceived.AddDynamic(this, &UBladeGameplayAbility_Attack::OnComboQueued);
	WaitCombo->ReadyForActivation();
	
	UAbilityTask_WaitGameplayEvent* WaitBlockPressed = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(
		this, BladeGameplayTags::Event_Input_BlockPressed, nullptr, false);
	WaitBlockPressed->EventReceived.AddDynamic(this, &UBladeGameplayAbility_Attack::OnBlockPressed);
	WaitBlockPressed->ReadyForActivation();
	
	UAbilityTask_WaitGameplayEvent* BlockCancelEnd = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(
		this, BladeGameplayTags::Event_Montage_BlockCancel_End, nullptr, false);
	BlockCancelEnd->EventReceived.AddDynamic(this, &UBladeGameplayAbility_Attack::OnBlockCancelWindowEnd);
	BlockCancelEnd->ReadyForActivation();
	
	UAbilityTask_WaitGameplayEvent* ComboWindowBegin = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(
		this, BladeGameplayTags::Event_Montage_ComboWindow_Begin, nullptr, false);
	ComboWindowBegin->EventReceived.AddDynamic(this, &UBladeGameplayAbility_Attack::OnComboWindowBegin);
	ComboWindowBegin->ReadyForActivation();
	
	UAbilityTask_WaitGameplayEvent* ComboWindowEnd = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(
		this, BladeGameplayTags::Event_Montage_ComboWindow_End, nullptr, false);
	ComboWindowEnd->EventReceived.AddDynamic(this, &UBladeGameplayAbility_Attack::OnComboWindowEnd);
	ComboWindowEnd->ReadyForActivation();
	
	UAbilityTask_WaitGameplayEvent* HitWindowBegin = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(
		this, BladeGameplayTags::Event_Montage_HitWindow_Begin, nullptr, false);
	HitWindowBegin->EventReceived.AddDynamic(this, &UBladeGameplayAbility_Attack::OnHitWindowBegin);
	HitWindowBegin->ReadyForActivation();
	
	UAbilityTask_WaitGameplayEvent* HitWindowEnd = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(
		this, BladeGameplayTags::Event_Montage_HitWindow_End, nullptr, false);
	HitWindowEnd->EventReceived.AddDynamic(this, &UBladeGameplayAbility_Attack::OnHitWindowEnd);
	HitWindowEnd->ReadyForActivation();
	
	UAbilityTask_WaitGameplayEvent* WaitRecover = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(
		this, BladeGameplayTags::Event_Montage_Recover, nullptr, false);
	WaitRecover->EventReceived.AddDynamic(this, &UBladeGameplayAbility_Attack::OnRecoveryStarted);
	WaitRecover->ReadyForActivation();
	
	UAbilityTask_WaitGameplayEvent* WeaponHit = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(
		this, BladeGameplayTags::Event_Combat_HitDealt, nullptr, false);
	WeaponHit->EventReceived.AddDynamic(this, &UBladeGameplayAbility_Attack::OnWeaponHit);
	WeaponHit->ReadyForActivation();
}

void UBladeGameplayAbility_Attack::AdvanceCombo()
{
	const int32 NextSection = ComboIndex + 1 < ComboSections.Num() ? ComboIndex + 1 : 0;
	bComboInputQueued = false;

	if (!ComboSections.IsValidIndex(NextSection)) return;

	bBlockCancelWindowOpen = true;

	// Each combo hit tracks the target again from where we are now
	UpdateWarpTarget();

	MontageJumpToSection(ComboSections[NextSection]);

	ComboIndex = NextSection;
	bComboWindowOpen = false;

	UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo();
	check(ASC);
	
	ASC->AddLooseGameplayTag(BladeGameplayTags::State_Attacking_Committed);
}

void UBladeGameplayAbility_Attack::UpdateWarpTarget() const
{
	UMotionWarpingComponent* MotionWarpingComp = GetMotionWarpingComponent();
	if (!MotionWarpingComp) return;

	const ABladeCharacterBase* Character = Cast<ABladeCharacterBase>(GetAvatarActorFromActorInfo());
	
	const AActor* Target = Character ? Character->GetCombatTarget() : nullptr;

	const FVector OwnerLocation = Character ? Character->GetActorLocation() : FVector::ZeroVector;
	const float Distance = Target ? FVector::Dist2D(OwnerLocation, Target->GetActorLocation()) : 0.0f;
	
	const UCharacterMovementComponent* MovementComponent = Cast<UCharacterMovementComponent>(CurrentActorInfo->MovementComponent.Get());
	
	if (!Target)
	{
		FVector MoveInput = FVector::ZeroVector;
		if (MovementComponent)
		{
			MoveInput = MovementComponent->GetPendingInputVector();
			if (MoveInput.IsNearlyZero())
			{
				MoveInput = MovementComponent->GetLastInputVector();
			}
		}
		
		if (MoveInput.IsNearlyZero())
		{
			MotionWarpingComp->RemoveWarpTarget(WarpTargetName);
			return;
		}
		
		MotionWarpingComp->AddOrUpdateWarpTargetFromLocationAndRotation(WarpTargetName, OwnerLocation, MoveInput.Rotation());
		return;
	}

	if (Distance > MaxWarpDistance)
	{
		MotionWarpingComp->RemoveWarpTarget(WarpTargetName);
		return;
	}
	
	const FVector ToTarget = (Target->GetActorLocation() - OwnerLocation).GetSafeNormal2D();

	// If we're already closer than the stop distance, stay put instead of stepping back
	const FVector WarpLocation = Distance > AttackStopDistance
		? Target->GetActorLocation() - ToTarget * AttackStopDistance
		: OwnerLocation;

	MotionWarpingComp->AddOrUpdateWarpTargetFromLocationAndRotation(WarpTargetName,
		FVector(WarpLocation.X, WarpLocation.Y, OwnerLocation.Z), ToTarget.Rotation());
}

EBladeHitResult UBladeGameplayAbility_Attack::DetermineHitResult(const UAbilitySystemComponent& TargetASC) const
{
	const AActor* Defender = TargetASC.GetAvatarActor();
	const AActor* Attacker = GetAvatarActorFromActorInfo();
	
	if (!IsValid(Defender) || !IsValid(Attacker)) return EBladeHitResult::Clean;

	if (TargetASC.HasMatchingGameplayTag(BladeGameplayTags::State_Attacking_Swinging) && IsFacingAttacker(*Defender, *Attacker)) return EBladeHitResult::Clashed;

	if (!TargetASC.HasMatchingGameplayTag(BladeGameplayTags::State_Blocking) || !IsFacingAttacker(*Defender, *Attacker)) return EBladeHitResult::Clean;
	
	if (TargetASC.HasMatchingGameplayTag(BladeGameplayTags::State_DeflectWindow)) return EBladeHitResult::Deflected;
	
	return EBladeHitResult::Blocked;
}

bool UBladeGameplayAbility_Attack::IsFacingAttacker(const AActor& Defender, const AActor& Attacker) const
{
	const FVector Direction = (Attacker.GetActorLocation() - Defender.GetActorLocation()).GetSafeNormal2D();
	const FVector Forward = Defender.GetActorForwardVector().GetSafeNormal2D();
	
	const float Dot = FVector::DotProduct(Forward, Direction);
	return Dot >= BlockMinDot;
}

void UBladeGameplayAbility_Attack::ApplyHitEffects(EBladeHitResult HitResult, UAbilitySystemComponent& SourceASC,
	UAbilitySystemComponent& TargetASC) const
{
	switch (HitResult)
	{
	case EBladeHitResult::Deflected:
	{
		// The defender's deflect pushes posture damage back onto the attacker
		const FGameplayEffectSpecHandle DeflectPostureSpecHandle = TargetASC.MakeOutgoingSpec(DeflectPostureDamageEffect, GetAbilityLevel(), TargetASC.MakeEffectContext());
		if (DeflectPostureSpecHandle.IsValid())
		{
			TargetASC.ApplyGameplayEffectSpecToTarget(*DeflectPostureSpecHandle.Data.Get(), &SourceASC);
		}
		break;
	}
	case EBladeHitResult::Clean:
	{
		const FGameplayEffectSpecHandle DamageSpecHandle = MakeOutgoingGameplayEffectSpec(DamageEffect);
		if (DamageSpecHandle.IsValid())
		{
			SourceASC.ApplyGameplayEffectSpecToTarget(*DamageSpecHandle.Data.Get(), &TargetASC);
		}
		break;
	}
	case EBladeHitResult::Clashed:
		return;
	case EBladeHitResult::Blocked:
		break;
	}

	// Every hit wears down the defender's posture, even deflect
	const FGameplayEffectSpecHandle PostureSpecHandle = MakeOutgoingGameplayEffectSpec(PostureDamageEffect);
	if (PostureSpecHandle.IsValid())
	{
		SourceASC.ApplyGameplayEffectSpecToTarget(*PostureSpecHandle.Data.Get(), &TargetASC);
	}
}

void UBladeGameplayAbility_Attack::PlayHitFeedback(EBladeHitResult HitResult, UAbilitySystemComponent& TargetASC,
	const FGameplayEffectContextHandle& Context) const
{
	FGameplayTag CueTag;
	float HitStopDuration = 0.0f;
	FGameplayCueParameters CueParameters(Context);

	// Blocks and deflects are blade against blade: their spark goes on the defender's sword, not on the body
	ABladeCharacterBase* Defender = Cast<ABladeCharacterBase>(TargetASC.GetAvatarActor());
	const UBladeWeaponTraceComponent* DefenderWeapon = Defender ? Defender->GetTraceComponent() : nullptr;

	switch (HitResult)
	{
	case EBladeHitResult::Deflected:
	case EBladeHitResult::Clashed:
		CueTag = BladeGameplayTags::GameplayCue_Combat_Deflect;
		HitStopDuration = DeflectHitStopDuration;
		if (DefenderWeapon) CueParameters.Location = DefenderWeapon->GetBladeCenter();
		break;

	case EBladeHitResult::Clean:
		CueTag = BladeGameplayTags::GameplayCue_Combat_Hit;
		HitStopDuration = CleanHitStopDuration;

		// The weapon trace overlaps instead of blocking, so the cue ignores the hit result on its own:
		// pass the impact point explicitly
		if (const FHitResult* Hit = Context.GetHitResult())
		{
			CueParameters.Location = Hit->ImpactPoint;
			CueParameters.Normal = Hit->ImpactNormal;
		}
		break;
		
	case EBladeHitResult::Blocked:
		CueTag = BladeGameplayTags::GameplayCue_Combat_Block;
		HitStopDuration = BlockedHitStopDuration;
		if (DefenderWeapon) CueParameters.Location = DefenderWeapon->GetBladeCenter();
		break;
	}

	TargetASC.ExecuteGameplayCue(CueTag, CueParameters);
	
	if (ABladeCharacterBase* Attacker = Cast<ABladeCharacterBase>(GetAvatarActorFromActorInfo()))
	{
		Attacker->StartHitStop(HitStopDuration);
	}

	if (Defender)
	{
		Defender->StartHitStop(HitStopDuration);
	}
}

void UBladeGameplayAbility_Attack::NotifyHitReceived(EBladeHitResult HitResult, UAbilitySystemComponent& TargetASC, const AActor* Target) const
{
	FGameplayTag EventTag;
	switch (HitResult)
	{
	case EBladeHitResult::Clean:
		EventTag = BladeGameplayTags::Event_Combat_HitReceived_Clean;
		break;
	case EBladeHitResult::Clashed:
		EventTag = BladeGameplayTags::Event_Combat_Clash;
		break;
	case EBladeHitResult::Blocked:
		EventTag = BladeGameplayTags::Event_Combat_HitReceived_Blocked;
		break;
	case EBladeHitResult::Deflected:
		EventTag = BladeGameplayTags::Event_Combat_HitReceived_Deflected;
		break;
	}

	FGameplayEventData HitReceivedPayload;
	HitReceivedPayload.Instigator = GetAvatarActorFromActorInfo();
	HitReceivedPayload.Target = Target;
	TargetASC.HandleGameplayEvent(EventTag, &HitReceivedPayload);
}

void UBladeGameplayAbility_Attack::NotifyAttackDeflected(UAbilitySystemComponent& SourceASC, const AActor* Deflector) const
{
	FGameplayEventData AttackDeflectedPayload;
	AttackDeflectedPayload.Instigator = Deflector;
	AttackDeflectedPayload.Target = GetAvatarActorFromActorInfo();
	SourceASC.HandleGameplayEvent(BladeGameplayTags::Event_Combat_AttackDeflected, &AttackDeflectedPayload);
}

void UBladeGameplayAbility_Attack::NotifyClash(UAbilitySystemComponent& SourceASC, const AActor* Opponent) const
{
	FGameplayEventData ClashPayload;
	ClashPayload.Instigator = Opponent;
	ClashPayload.Target = GetAvatarActorFromActorInfo();
	SourceASC.HandleGameplayEvent(BladeGameplayTags::Event_Combat_Clash, &ClashPayload);
}

void UBladeGameplayAbility_Attack::OnRecoveryStarted(FGameplayEventData Payload)
{
	UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo();
	check(ASC);
	
	ASC->RemoveLooseGameplayTag(BladeGameplayTags::State_Attacking_Committed);
	
	if (bComboInputQueued)
	{
		AdvanceCombo();
	}
}

void UBladeGameplayAbility_Attack::OnHitWindowBegin(FGameplayEventData Payload)
{
	UBladeWeaponTraceComponent* TraceComp = GetWeaponTraceComponent();
	check(TraceComp);
	
	TraceComp->StartTrace();
	
	GetAbilitySystemComponentFromActorInfo()->AddLooseGameplayTag(BladeGameplayTags::State_Attacking_Swinging);
}

void UBladeGameplayAbility_Attack::OnComboWindowBegin(FGameplayEventData Payload)
{
	bComboWindowOpen = true;
}

void UBladeGameplayAbility_Attack::OnComboWindowEnd(FGameplayEventData Payload)
{
	bComboWindowOpen = false;
}

void UBladeGameplayAbility_Attack::OnHitWindowEnd(FGameplayEventData Payload)
{
	UBladeWeaponTraceComponent* TraceComp = GetWeaponTraceComponent();
	check(TraceComp);
	
	TraceComp->StopTrace();
	
	GetAbilitySystemComponentFromActorInfo()->RemoveLooseGameplayTag(BladeGameplayTags::State_Attacking_Swinging);
}

void UBladeGameplayAbility_Attack::OnWeaponHit(FGameplayEventData Payload)
{
	if (!ensureMsgf(DamageEffect, TEXT("%s: DamageEffect is not set"), *GetNameSafe(this))) return;
	if (!ensureMsgf(PostureDamageEffect, TEXT("%s: PostureDamageEffect is not set"), *GetNameSafe(this))) return;
	if (!ensureMsgf(DeflectPostureDamageEffect, TEXT("%s: DeflectPostureDamageEffect is not set"), *GetNameSafe(this))) return;

	UAbilitySystemComponent* SourceASC = GetAbilitySystemComponentFromActorInfo();

	const AActor* SourceActor = GetAvatarActorFromActorInfo();

	if (!SourceASC || !SourceActor) return;

	UAbilitySystemComponent* TargetASC = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(Payload.Target);
	if (!TargetASC) return;
	
	if (TargetASC->HasMatchingGameplayTag(BladeGameplayTags::State_Dead)) return;
	
	// @todo: Move ApplyHitEffects into a GameplayEffectExecutionCalculation once a second attack type needs it.

	const EBladeHitResult HitResult = DetermineHitResult(*TargetASC);
	NotifyHitReceived(HitResult, *TargetASC, Payload.Target);

	// The defender already knows through HitReceived; this tells the attacker their hit was deflected.
	// Used to show UI bars when attack is deflected but not damage has been dealt.
	if (HitResult == EBladeHitResult::Deflected)
	{
		NotifyAttackDeflected(*SourceASC, Payload.Target);
	}

	ApplyHitEffects(HitResult, *SourceASC, *TargetASC);
	PlayHitFeedback(HitResult, *TargetASC, Payload.ContextHandle);
	
	UE_LOG(LogBlade, Log, TEXT("Hit resolved [%s]: %s -> %s | Attacker Posture %.0f | Defender Health %.0f, Posture %.0f"),
		HitResultToString(HitResult),
		*GetNameSafe(GetAvatarActorFromActorInfo()), *GetNameSafe(Payload.Target),
		SourceASC->GetNumericAttribute(UBladeAttributeSet::GetPostureAttribute()),
		TargetASC->GetNumericAttribute(UBladeAttributeSet::GetHealthAttribute()),
		TargetASC->GetNumericAttribute(UBladeAttributeSet::GetPostureAttribute()));
	
	// Sent last: our own clash ability cancels this attack as soon as it activates
	if (HitResult == EBladeHitResult::Clashed)
	{
		NotifyClash(*SourceASC, Payload.Target);
	}
}

void UBladeGameplayAbility_Attack::OnComboQueued(FGameplayEventData Payload)
{
	if (!bComboWindowOpen) return;
	
	const bool bStillCommitted = GetAbilitySystemComponentFromActorInfo()->HasMatchingGameplayTag(BladeGameplayTags::State_Attacking_Committed);
	
	if (bStillCommitted)
	{
		bComboInputQueued = true;
	}
	else
	{
		AdvanceCombo();
	}
}

void UBladeGameplayAbility_Attack::OnBlockPressed(FGameplayEventData Payload)
{
	// @todo: Animations are too fast to react and deflect or early cancel attacks
	if (!bBlockCancelWindowOpen) return;
	
	CancelAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true);
}

void UBladeGameplayAbility_Attack::OnBlockCancelWindowEnd(FGameplayEventData Payload)
{
	bBlockCancelWindowOpen = false;
}

UBladeWeaponTraceComponent* UBladeGameplayAbility_Attack::GetWeaponTraceComponent() const
{
	const ABladeCharacterBase* Character = Cast<ABladeCharacterBase>(GetAvatarActorFromActorInfo());
	return Character ? Character->GetTraceComponent() : nullptr;
}

UMotionWarpingComponent* UBladeGameplayAbility_Attack::GetMotionWarpingComponent() const
{
	const AActor* Avatar = GetAvatarActorFromActorInfo();
	return Avatar ? Avatar->FindComponentByClass<UMotionWarpingComponent>() : nullptr;
}
