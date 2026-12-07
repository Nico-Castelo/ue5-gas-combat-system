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

protected:

	virtual void Death(const FGameplayTag Tag, int32 NewCount) override;
	
	void OnHitReceived(FGameplayTag EventTag, const FGameplayEventData* Payload);

	void OnPostureBrokenChanged(const FGameplayTag Tag, int32 NewCount);

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UBladeEnemyBarsWidget> BarsWidgetClass;

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UBladeFollowActorWidget> ExecutionMarkerClass;

	UPROPERTY(Transient)
	TObjectPtr<UBladeEnemyBarsWidget> BarsWidget;

	UPROPERTY(Transient)
	TObjectPtr<UBladeFollowActorWidget> ExecutionMarker;
};
