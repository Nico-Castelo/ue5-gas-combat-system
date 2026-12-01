#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "BladeEnemyBarsWidget.generated.h"


class UAbilitySystemComponent;
class UBladeAttributeBarWidget;

UCLASS(Abstract)
class BLADE_API UBladeEnemyBarsWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	
	void SetAbilitySystemComponent(UAbilitySystemComponent* InASC);

	void SetTargetActor(AActor* InActor) { TargetActor = InActor; }
	
	void AddToMainCanvas();

protected:
	
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UBladeAttributeBarWidget> HealthBar;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UBladeAttributeBarWidget> PostureBar;

	UPROPERTY(EditAnywhere, Category = "World")
	FVector WorldOffset = FVector(0.0f, 0.0f, 120.0f);

	TWeakObjectPtr<AActor> TargetActor;
};
