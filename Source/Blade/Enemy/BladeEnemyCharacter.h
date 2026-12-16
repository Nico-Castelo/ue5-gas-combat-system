#pragma once

#include "CoreMinimal.h"
#include "Core/BladeCharacterBase.h"
#include "BladeEnemyCharacter.generated.h"

class UBladeEnemyBarsWidget;
class UBladeFollowActorWidget;
struct FGameplayEventData;

UCLASS()
class BLADE_API ABladeEnemyCharacter : public ABladeCharacterBase
{
	GENERATED_BODY()

public:

	ABladeEnemyCharacter();
	
	virtual void BeginPlay() override;
	
	virtual AActor* GetCombatTarget() const override;

	int32 GetMaxConsecutiveDeflects() const { return MaxConsecutiveDeflects; }

	float GetDeflectChainResetTime() const { return DeflectChainResetTime; }

protected:

	virtual void Death(const FGameplayTag Tag, int32 NewCount) override;
	
	void ShowBars(FGameplayTag EventTag, const FGameplayEventData* Payload);

	void OnPostureBrokenChanged(const FGameplayTag Tag, int32 NewCount);

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UBladeEnemyBarsWidget> BarsWidgetClass;

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UBladeFollowActorWidget> ExecutionMarkerClass;

	UPROPERTY(EditDefaultsOnly, Category = "Defense", meta = (ClampMin = "0"))
	int32 MaxConsecutiveDeflects = 3;

	UPROPERTY(EditDefaultsOnly, Category = "Defense", meta = (ClampMin = "0.0"))
	float DeflectChainResetTime = 2.0f;

	UPROPERTY(Transient)
	TObjectPtr<UBladeEnemyBarsWidget> BarsWidget;

	UPROPERTY(Transient)
	TObjectPtr<UBladeFollowActorWidget> ExecutionMarker;
};
