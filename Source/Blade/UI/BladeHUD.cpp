#include "BladeHUD.h"

#include "AbilitySystemGlobals.h"
#include "GameFramework/PlayerController.h"
#include "UI/BladeMainHUDWidget.h"

void ABladeHUD::BeginPlay()
{
	Super::BeginPlay();

	if (!ensureMsgf(MainWidgetClass, TEXT("%s: MainWidgetClass is not set"), *GetNameSafe(this))) return;

	APlayerController* PlayerController = GetOwningPlayerController();
	if (!PlayerController) return;

	MainWidget = CreateWidget<UBladeMainHUDWidget>(PlayerController, MainWidgetClass);
	MainWidget->AddToViewport();

	PlayerController->OnPossessedPawnChanged.AddDynamic(this, &ABladeHUD::OnPossessedPawnChanged);

	OnPossessedPawnChanged(nullptr, GetOwningPawn());
}

void ABladeHUD::OnPossessedPawnChanged(APawn* OldPawn, APawn* NewPawn)
{
	UAbilitySystemComponent* ASC = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(NewPawn);
	if (!ASC) return;

	MainWidget->SetPlayerAbilitySystemComponent(ASC);
}
