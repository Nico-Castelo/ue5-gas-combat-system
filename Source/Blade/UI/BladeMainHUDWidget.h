#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "BladeMainHUDWidget.generated.h"


class UAbilitySystemComponent;
class UBladeAttributeBarWidget;
class UCanvasPanel;

UCLASS(Abstract)
class BLADE_API UBladeMainHUDWidget : public UUserWidget
{
	GENERATED_BODY()

public:

	void SetPlayerAbilitySystemComponent(UAbilitySystemComponent* InASC);

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCanvasPanel> MainCanvas;

protected:

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UBladeAttributeBarWidget> PlayerHealthBar;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UBladeAttributeBarWidget> PlayerPostureBar;
};
