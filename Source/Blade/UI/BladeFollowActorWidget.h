#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "BladeFollowActorWidget.generated.h"

class USceneComponent;

UCLASS(Abstract)
class BLADE_API UBladeFollowActorWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	
	void SetTargetActor(AActor* InActor);
	
	void AddToMainCanvas();
	
protected:
	
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
	
	UPROPERTY(EditDefaultsOnly, Category = "World")
	FName TargetSocketName;
	
	UPROPERTY(EditDefaultsOnly, Category = "World")
	FVector WorldOffset = FVector(0.0f, 0.0f, 120.0f);

	UPROPERTY(EditDefaultsOnly, Category = "Screen")
	FVector2D ScreenAlignment = FVector2D(0.5f, 1.0f);

	TWeakObjectPtr<AActor> TargetActor;

	TWeakObjectPtr<USceneComponent> TargetMesh;
};
