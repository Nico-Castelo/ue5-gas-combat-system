#include "BladeAttributeBarWidget.h"

#include "AbilitySystemComponent.h"
#include "Components/ProgressBar.h"

void UBladeAttributeBarWidget::SetAbilitySystemComponent(UAbilitySystemComponent* InASC)
{
	if (!ensure(InASC)) return;
	
	AbilitySystemComponent = InASC;
	
	InASC->GetGameplayAttributeValueChangeDelegate(Attribute).AddUObject(this, &UBladeAttributeBarWidget::OnAttributeChanged);
	InASC->GetGameplayAttributeValueChangeDelegate(MaxAttribute).AddUObject(this, &UBladeAttributeBarWidget::OnAttributeChanged);
	
	UpdatePercent();
}

void UBladeAttributeBarWidget::NativePreConstruct()
{
	Super::NativePreConstruct();

	if (ProgressBar)
	{
		ProgressBar->SetFillColorAndOpacity(FillColor);
	}
}

void UBladeAttributeBarWidget::NativeDestruct()
{
	if (UAbilitySystemComponent* ASC = AbilitySystemComponent.Get())
	{
		ASC->GetGameplayAttributeValueChangeDelegate(Attribute).RemoveAll(this);
		ASC->GetGameplayAttributeValueChangeDelegate(MaxAttribute).RemoveAll(this);
	}

	Super::NativeDestruct();
}

void UBladeAttributeBarWidget::OnAttributeChanged(const FOnAttributeChangeData& Data)
{
	UpdatePercent();
}

void UBladeAttributeBarWidget::UpdatePercent()
{
	const UAbilitySystemComponent* ASC = AbilitySystemComponent.Get();
	if (!ASC) return;
	
	const float Value = ASC->GetNumericAttribute(Attribute);
	const float MaxValue = ASC->GetNumericAttribute(MaxAttribute);

	// @todo: Show recent damage as a trail that catches up after a short delay.
	ProgressBar->SetPercent(FMath::IsNearlyZero(MaxValue) ? 0.0f : Value / MaxValue);
}
