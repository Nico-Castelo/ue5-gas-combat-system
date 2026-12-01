#include "BladeHUD.h"

#include "UI/BladeMainHUDWidget.h"

void ABladeHUD::BeginPlay()
{
	Super::BeginPlay();

	if (!ensureMsgf(MainWidgetClass, TEXT("%s: MainWidgetClass is not set"), *GetNameSafe(this))) return;

	MainWidget = CreateWidget<UBladeMainHUDWidget>(GetOwningPlayerController(), MainWidgetClass);
	MainWidget->AddToViewport();
}
