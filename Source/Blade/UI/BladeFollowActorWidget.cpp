#include "BladeFollowActorWidget.h"

#include "Blueprint/WidgetLayoutLibrary.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "UI/BladeHUD.h"
#include "UI/BladeMainHUDWidget.h"

void UBladeFollowActorWidget::SetTargetActor(AActor* InActor)
{
	TargetActor = InActor;
	
	if (TargetSocketName != NAME_None && InActor)
	{
		TargetMesh = InActor->FindComponentByClass<USkeletalMeshComponent>();
	}
	else
	{
		TargetMesh = nullptr;
	}
}

void UBladeFollowActorWidget::AddToMainCanvas()
{
	APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0);
	if (!PC) return;

	ABladeHUD* HUD = PC->GetHUD<ABladeHUD>();
	if (!HUD) return;

	UBladeMainHUDWidget* MainWidget = HUD->GetMainWidget();
	if (!MainWidget) return;
	
	UCanvasPanelSlot* PanelSlot = MainWidget->MainCanvas->AddChildToCanvas(this);
	PanelSlot->SetAutoSize(true);
	PanelSlot->SetAlignment(ScreenAlignment);
}

void UBladeFollowActorWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	
	const AActor* Actor = TargetActor.Get();
	if (!Actor)
	{
		RemoveFromParent();
		return;
	}
	
	const USceneComponent* Mesh = TargetMesh.Get();
	const FVector TargetLocation = Mesh ? Mesh->GetSocketLocation(TargetSocketName) : Actor->GetActorLocation();
	const FVector WorldLocation = TargetLocation + WorldOffset;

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
