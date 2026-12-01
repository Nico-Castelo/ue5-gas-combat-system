#include "BladeMainHUDWidget.h"

#include "UI/BladeAttributeBarWidget.h"

void UBladeMainHUDWidget::SetPlayerAbilitySystemComponent(UAbilitySystemComponent* InASC)
{
	PlayerHealthBar->SetAbilitySystemComponent(InASC);
	PlayerPostureBar->SetAbilitySystemComponent(InASC);
}
