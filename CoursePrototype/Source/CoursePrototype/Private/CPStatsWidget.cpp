#include "CPStatsWidget.h"
#include "CPGameState.h"
#include "CPPlayerState.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Text/STextBlock.h"

TSharedRef<SWidget> UCPStatsWidget::RebuildWidget()
{
	return SNew(SBorder)
		.Padding(16.0f)
		[
				SNew(STextBlock)
				.Text_UObject(this, &UCPStatsWidget::GetStatsText)
			];
}

FText UCPStatsWidget::GetStatsText() const
{
	const ACPPlayerState* CoursePlayerState = GetOwningPlayerState<ACPPlayerState>();
	const ACPGameState* CourseGameState = GetWorld() ? GetWorld()->GetGameState<ACPGameState>() : nullptr;

	const int32 Items = CoursePlayerState ? CoursePlayerState->ItemsCollected : 0;
	const int32 Keys = CoursePlayerState ? CoursePlayerState->KeysCollected : 0;
	const int32 Souls = CoursePlayerState ? CoursePlayerState->SoulsCollected : 0;
	const int32 Resources = CoursePlayerState ? CoursePlayerState->ResourcesCollected : 0;
	const int32 Kills = CoursePlayerState ? CoursePlayerState->EnemiesKilled : 0;
	const int32 Deaths = CoursePlayerState ? CoursePlayerState->Deaths : 0;
	const int32 Checkpoints = CoursePlayerState ? CoursePlayerState->CheckpointsReached : 0;
	const int32 RequiredSouls = CourseGameState ? CourseGameState->RequiredSouls : 3;
	const float CurrentHealth = CoursePlayerState ? CoursePlayerState->CurrentHealth : 0.0f;
	const FString EquippedWeapon = CoursePlayerState ? CoursePlayerState->EquippedWeapon : TEXT("Кулаки");

	return FText::FromString(FString::Printf(
		TEXT("Статистика\nДуши: %d / %d\nРесурсы: %d\nПредметы: %d\nКлючи: %d\nВраги: %d\nСмерти: %d\nЧекпоинты: %d\nЗдоровье: %.0f\nОружие: %s"),
		Souls,
		RequiredSouls,
		Resources,
		Items,
		Keys,
		Kills,
		Deaths,
		Checkpoints,
		CurrentHealth,
		*EquippedWeapon));
}
