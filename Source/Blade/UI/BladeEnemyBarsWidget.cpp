#include "BladeEnemyBarsWidget.h"

#include "UI/BladeAttributeBarWidget.h"

void UBladeEnemyBarsWidget::SetAbilitySystemComponent(UAbilitySystemComponent* InASC)
{
	HealthBar->SetAbilitySystemComponent(InASC);
	PostureBar->SetAbilitySystemComponent(InASC);
}
