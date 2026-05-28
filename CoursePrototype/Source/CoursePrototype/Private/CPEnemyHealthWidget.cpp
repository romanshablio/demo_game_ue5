#include "CPEnemyHealthWidget.h"
#include "CPEnemyCharacter.h"
#include "CPHealthComponent.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Notifications/SProgressBar.h"
#include "Widgets/Text/STextBlock.h"

void UCPEnemyHealthWidget::SetEnemy(ACPEnemyCharacter* InEnemy)
{
	Enemy = InEnemy;
}

TSharedRef<SWidget> UCPEnemyHealthWidget::RebuildWidget()
{
	return SNew(SBox)
		.WidthOverride(120.0f)
		.HeightOverride(18.0f)
		[
			SNew(SOverlay)
			+ SOverlay::Slot()
			[
				SNew(SProgressBar)
				.Percent_UObject(this, &UCPEnemyHealthWidget::GetHealthPercent)
			]
			+ SOverlay::Slot()
			.HAlign(HAlign_Center)
			.VAlign(VAlign_Center)
			[
				SNew(STextBlock)
				.Text_UObject(this, &UCPEnemyHealthWidget::GetHealthText)
			]
		];
}

FText UCPEnemyHealthWidget::GetHealthText() const
{
	if (!Enemy.IsValid() || !Enemy->HealthComponent)
	{
		return FText::FromString(TEXT("0 / 0"));
	}

	return FText::FromString(FString::Printf(
		TEXT("%.0f / %.0f"),
		Enemy->HealthComponent->Health,
		Enemy->HealthComponent->MaxHealth));
}

TOptional<float> UCPEnemyHealthWidget::GetHealthPercent() const
{
	if (!Enemy.IsValid() || !Enemy->HealthComponent)
	{
		return 0.0f;
	}

	return Enemy->HealthComponent->GetHealthPercent();
}
