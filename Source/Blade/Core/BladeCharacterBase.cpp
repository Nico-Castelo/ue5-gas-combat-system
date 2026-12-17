#include "BladeCharacterBase.h"

#include "AbilitySystemComponent.h"
#include "BladeGameplayTags.h"
#include "BladeWeaponTraceComponent.h"
#include "MotionWarpingComponent.h"
#include "AbilitySystem/Attributes/BladeAttributeSet.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"


ABladeCharacterBase::ABladeCharacterBase()
{
	ASC = CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("AbilitySystemComp"));
	
	MotionWarpingComp = CreateDefaultSubobject<UMotionWarpingComponent>(TEXT("MotionWarpComp"));
	
	AttributeSet = CreateDefaultSubobject<UBladeAttributeSet>(TEXT("AttributeSet"));
	
	WeaponMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("WeaponMesh"));
	WeaponMesh->SetupAttachment(GetMesh(), TEXT("weapon_r1Socket"));
	WeaponMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	
	TraceComponent = CreateDefaultSubobject<UBladeWeaponTraceComponent>(TEXT("TraceComp"));
}

void ABladeCharacterBase::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	
	ASC->InitAbilityActorInfo(this, this);
	
	ASC->GetGameplayAttributeValueChangeDelegate(UBladeAttributeSet::GetMoveSpeedAttribute())
	.AddUObject(this, &ABladeCharacterBase::OnMoveSpeedChanged);
	
	ASC->RegisterGameplayTagEvent(BladeGameplayTags::State_Dead).AddUObject(this, &ABladeCharacterBase::Death);

	for (const TSubclassOf<UGameplayEffect>& EffectClass : DefaultAttributeEffects)
	{
		FGameplayEffectSpecHandle SpecHandle = ASC->MakeOutgoingSpec(EffectClass, 1.0f, ASC->MakeEffectContext());
		if (ensureMsgf(SpecHandle.IsValid(), TEXT("%s: an entry in DefaultAttributeEffects is not set"), *GetNameSafe(this)))
		{
			ASC->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
		}
	}
	
	GetCharacterMovement()->MaxWalkSpeed = AttributeSet->GetMoveSpeed();
	
	for (const TSubclassOf<UGameplayAbility>& AbilityClass : DefaultAbilities)
	{
		if (ensureMsgf(AbilityClass, TEXT("%s: an entry in DefaultAbilities is not set"), *GetNameSafe(this)))
		{
			ASC->GiveAbility(FGameplayAbilitySpec(AbilityClass));
		}
	}
}

AActor* ABladeCharacterBase::GetCombatTarget() const
{
	return nullptr;
}

void ABladeCharacterBase::StartHitStop(float Duration)
{
	if (Duration <= 0.0f) return;
	
	CustomTimeDilation = HitStopTimeDilation;
	GetWorldTimerManager().SetTimer(HitStopTimerHandle, this, &ABladeCharacterBase::EndHitStop, Duration, false);
}

void ABladeCharacterBase::Death(const FGameplayTag Tag, int32 NewCount)
{
	if (NewCount == 0) return;
	
	AController* OwningController = GetController();
	
	if (!ensure(OwningController)) return;
	
	OwningController->SetIgnoreMoveInput(true);
	GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
}

void ABladeCharacterBase::EndHitStop()
{
	CustomTimeDilation = 1.0f;
}

void ABladeCharacterBase::OnMoveSpeedChanged(const FOnAttributeChangeData& Data)
{
	GetCharacterMovement()->MaxWalkSpeed = Data.NewValue;
}

void ABladeCharacterBase::RequestAttack()
{
	if (ASC->HasMatchingGameplayTag(BladeGameplayTags::State_Attacking))
	{
		FGameplayEventData Payload;
		Payload.Instigator = this;
		ASC->HandleGameplayEvent(BladeGameplayTags::Event_Input_ComboQueued, &Payload);
		return;
	}

	ASC->TryActivateAbilitiesByTag(FGameplayTagContainer(BladeGameplayTags::Ability_Attack));
}

void ABladeCharacterBase::PressBlock()
{
	FGameplayEventData Payload;
	Payload.Instigator = this;
	ASC->HandleGameplayEvent(BladeGameplayTags::Event_Input_BlockPressed, &Payload);
}

void ABladeCharacterBase::HoldBlock()
{
	ASC->TryActivateAbilitiesByTag(FGameplayTagContainer(BladeGameplayTags::Ability_Block));
}

void ABladeCharacterBase::ReleaseBlock()
{
	FGameplayEventData Payload;
	Payload.Instigator = this;
	ASC->HandleGameplayEvent(BladeGameplayTags::Event_Input_BlockReleased, &Payload);
}
