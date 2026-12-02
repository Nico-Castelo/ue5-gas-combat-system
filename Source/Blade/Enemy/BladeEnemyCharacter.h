#pragma once

#include "CoreMinimal.h"
#include "Core/BladeCharacterBase.h"
#include "BladeEnemyCharacter.generated.h"

class UBladeEnemyBarsWidget;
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

	void OnHitReceived(const FGameplayEventData* Payload);
	
	virtual void Death(const FGameplayTag Tag, int32 NewCount) override;

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UBladeEnemyBarsWidget> BarsWidgetClass;

	UPROPERTY(Transient)
	TObjectPtr<UBladeEnemyBarsWidget> BarsWidget;
};
