#pragma once

#include "CoreMinimal.h"
#include "UI/BladeFollowActorWidget.h"
#include "BladeEnemyBarsWidget.generated.h"

class UAbilitySystemComponent;
class UBladeAttributeBarWidget;

UCLASS(Abstract)
class BLADE_API UBladeEnemyBarsWidget : public UBladeFollowActorWidget
{
	GENERATED_BODY()

public:
	
	void SetAbilitySystemComponent(UAbilitySystemComponent* InASC);

protected:
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UBladeAttributeBarWidget> HealthBar;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UBladeAttributeBarWidget> PostureBar;
};
	