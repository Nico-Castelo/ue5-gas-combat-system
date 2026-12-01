#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "Blueprint/UserWidget.h"
#include "BladeAttributeBarWidget.generated.h"


struct FOnAttributeChangeData;
class UProgressBar;
class UAbilitySystemComponent;

UCLASS(Abstract)
class BLADE_API UBladeAttributeBarWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	
	void SetAbilitySystemComponent(UAbilitySystemComponent* InASC);
	
protected:

	virtual void NativePreConstruct() override;

	virtual void NativeDestruct() override;
	
	void OnAttributeChanged(const FOnAttributeChangeData& Data);
	
	void UpdatePercent();
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UProgressBar> ProgressBar;
	
	UPROPERTY(EditAnywhere, Category = "Attribute")
	FGameplayAttribute Attribute;
	
	UPROPERTY(EditAnywhere, Category = "Attribute")
	FGameplayAttribute MaxAttribute;

	UPROPERTY(EditAnywhere, Category = "Appearance")
	FLinearColor FillColor = FLinearColor::White;

	TWeakObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;
};
