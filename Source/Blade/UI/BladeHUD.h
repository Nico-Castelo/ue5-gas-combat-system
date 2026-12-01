#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "BladeHUD.generated.h"

class UBladeMainHUDWidget;

UCLASS(Abstract)
class BLADE_API ABladeHUD : public AHUD
{
	GENERATED_BODY()

public:

	UBladeMainHUDWidget* GetMainWidget() const { return MainWidget; }

protected:

	virtual void BeginPlay() override;

	UFUNCTION()
	void OnPossessedPawnChanged(APawn* OldPawn, APawn* NewPawn);

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UBladeMainHUDWidget> MainWidgetClass;

	UPROPERTY(Transient)
	TObjectPtr<UBladeMainHUDWidget> MainWidget;
};
