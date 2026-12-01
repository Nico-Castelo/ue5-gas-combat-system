#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "BladeMainHUDWidget.generated.h"


class UCanvasPanel;

UCLASS(Abstract)
class BLADE_API UBladeMainHUDWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCanvasPanel> MainCanvas;
};
