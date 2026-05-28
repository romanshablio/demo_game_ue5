#include "CPHUDWidget.h"
#include "CPCharacter.h"
#include "CPGameState.h"
#include "CPHealthComponent.h"
#include "CPPlayerState.h"
#include "Kismet/GameplayStatics.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Notifications/SProgressBar.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Text/STextBlock.h"

TSharedRef<SWidget> UCPHUDWidget::RebuildWidget()
{
	return SNew(SBorder)
		.Padding(14.0f)
		.HAlign(HAlign_Left)
		.VAlign(VAlign_Top)
		[
			SNew(SBox)
			.WidthOverride(260.0f)
			[
				SNew(SVerticalBox)
				+ SVerticalBox::Slot()
				.AutoHeight()
				.Padding(0.0f, 0.0f, 0.0f, 6.0f)
				[
					SNew(STextBlock)
					.Text_UObject(this, &UCPHUDWidget::GetHealthText)
				]
				+ SVerticalBox::Slot()
				.AutoHeight()
				.Padding(0.0f, 0.0f, 0.0f, 12.0f)
				[
					SNew(SProgressBar)
					.Percent_UObject(this, &UCPHUDWidget::GetHealthPercent)
				]
				+ SVerticalBox::Slot()
				.AutoHeight()
				[
					SNew(STextBlock)
					.Text_UObject(this, &UCPHUDWidget::GetObjectiveText)
				]
			]
		];
}

FText UCPHUDWidget::GetHealthText() const
{
	const UCPHealthComponent* HealthComponent = GetPlayerHealthComponent();
	if (!HealthComponent)
	{
		return FText::FromString(TEXT("Здоровье: 0 / 0"));
	}

	return FText::FromString(FString::Printf(
		TEXT("Здоровье: %.0f / %.0f"),
		HealthComponent->Health,
		HealthComponent->MaxHealth));
}

FText UCPHUDWidget::GetObjectiveText() const
{
	const ACPGameState* CourseGameState = GetWorld() ? GetWorld()->GetGameState<ACPGameState>() : nullptr;
	const ACPPlayerState* CoursePlayerState = GetOwningPlayerState<ACPPlayerState>();

	const int32 Souls = CourseGameState ? CourseGameState->CollectedSouls : 0;
	const int32 RequiredSouls = CourseGameState ? CourseGameState->RequiredSouls : 3;
	const int32 Enemies = CourseGameState ? CourseGameState->EnemyKills : 0;
	const int32 RequiredEnemies = CourseGameState ? CourseGameState->RequiredEnemyKillsBeforeBoss : 2;
	const bool bBossDefeated = CourseGameState && CourseGameState->IsBossDefeated();
	const bool bChestOpened = CourseGameState && CourseGameState->bChestOpened;
	const bool bFinalItemCollected = CourseGameState && CourseGameState->bFinalItemCollected;
	const int32 Keys = CoursePlayerState ? CoursePlayerState->KeysCollected : 0;
	const int32 Deaths = CoursePlayerState ? CoursePlayerState->Deaths : 0;

	return FText::FromString(FString::Printf(
		TEXT("Души: %d / %d\nКлючи: %d\nВраги: %d / %d\nБосс: %s\nСундук: %s\nРеликвия: %s\nСмерти: %d"),
		Souls,
		RequiredSouls,
		Keys,
		Enemies,
		RequiredEnemies,
		bBossDefeated ? TEXT("побежден") : TEXT("жив"),
		bChestOpened ? TEXT("открыт") : TEXT("закрыт"),
		bFinalItemCollected ? TEXT("получена") : TEXT("нет"),
		Deaths));
}

TOptional<float> UCPHUDWidget::GetHealthPercent() const
{
	const UCPHealthComponent* HealthComponent = GetPlayerHealthComponent();
	return HealthComponent ? HealthComponent->GetHealthPercent() : 0.0f;
}

UCPHealthComponent* UCPHUDWidget::GetPlayerHealthComponent() const
{
	const ACPCharacter* Character = Cast<ACPCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0));
	return Character ? Character->HealthComponent : nullptr;
}
