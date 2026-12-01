#include "BladeEnemyBarsWidget.h"

#include "Blueprint/WidgetLayoutLibrary.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "UI/BladeAttributeBarWidget.h"
#include "UI/BladeHUD.h"
#include "UI/BladeMainHUDWidget.h"

void UBladeEnemyBarsWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	
	const AActor* Actor = TargetActor.Get();
	if (!Actor)
	{
		RemoveFromParent();
		return;
	}
	
	const FVector WorldLocation = Actor->GetActorLocation() + WorldOffset;

	FVector2D ScreenPosition;
	const bool bOnScreen = UGameplayStatics::ProjectWorldToScreen(GetOwningPlayer(), WorldLocation, ScreenPosition);
	
	SetVisibility(bOnScreen ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
	if (!bOnScreen) return;

	ScreenPosition /= UWidgetLayoutLibrary::GetViewportScale(this);

	if (UCanvasPanelSlot* CanvasSlot = Cast<UCanvasPanelSlot>(Slot))
	{
		CanvasSlot->SetPosition(ScreenPosition);
	}
}

void UBladeEnemyBarsWidget::SetAbilitySystemComponent(UAbilitySystemComponent* InASC)
{
	HealthBar->SetAbilitySystemComponent(InASC);
	PostureBar->SetAbilitySystemComponent(InASC);
}

void UBladeEnemyBarsWidget::AddToMainCanvas()
{
	APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0);
	if (!PC) return;

	ABladeHUD* HUD = PC->GetHUD<ABladeHUD>();
	if (!HUD) return;

	UBladeMainHUDWidget* MainWidget = HUD->GetMainWidget();
	if (!MainWidget) return;
	
	UCanvasPanelSlot* PanelSlot = MainWidget->MainCanvas->AddChildToCanvas(this);
	PanelSlot->SetAutoSize(true);
	PanelSlot->SetAlignment(FVector2D(0.5f, 1.0f));
}
