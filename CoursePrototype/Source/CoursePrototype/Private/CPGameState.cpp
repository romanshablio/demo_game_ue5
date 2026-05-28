#include "CPGameState.h"
#include "CPPlayerState.h"

void ACPGameState::MarkGameStarted()
{
	bGameStarted = true;
}

void ACPGameState::AddCollectible(APlayerState* PlayerState)
{
	CollectedCollectibles++;
	if (ACPPlayerState* CoursePlayerState = Cast<ACPPlayerState>(PlayerState))
	{
		CoursePlayerState->AddItem();
	}
}

void ACPGameState::AddSoul(APlayerState* PlayerState, int32 Amount)
{
	const int32 SafeAmount = FMath::Max(Amount, 0);
	CollectedSouls += SafeAmount;
	if (ACPPlayerState* CoursePlayerState = Cast<ACPPlayerState>(PlayerState))
	{
		CoursePlayerState->AddSoul(SafeAmount);
	}
}

void ACPGameState::AddResource(APlayerState* PlayerState, int32 Amount)
{
	const int32 SafeAmount = FMath::Max(Amount, 0);
	CollectedResources += SafeAmount;
	if (ACPPlayerState* CoursePlayerState = Cast<ACPPlayerState>(PlayerState))
	{
		CoursePlayerState->AddResource(SafeAmount);
	}
}

void ACPGameState::AddDoorOpened()
{
	OpenedDoors++;
}

void ACPGameState::SetChestOpened()
{
	bChestOpened = true;
}

void ACPGameState::SetFinalItemCollected(APlayerState* PlayerState)
{
	bFinalItemCollected = true;
	if (ACPPlayerState* CoursePlayerState = Cast<ACPPlayerState>(PlayerState))
	{
		CoursePlayerState->AddFinalItem();
	}
}

void ACPGameState::AddEnemyKill(APlayerState* PlayerState)
{
	EnemyKills++;
	if (ACPPlayerState* CoursePlayerState = Cast<ACPPlayerState>(PlayerState))
	{
		CoursePlayerState->AddEnemyKill();
	}
}

void ACPGameState::AddBossKill(APlayerState* PlayerState)
{
	BossKills++;
	if (ACPPlayerState* CoursePlayerState = Cast<ACPPlayerState>(PlayerState))
	{
		CoursePlayerState->AddEnemyKill();
	}
}

bool ACPGameState::AreRegularEnemiesDefeated() const
{
	return EnemyKills >= RequiredEnemyKillsBeforeBoss;
}

bool ACPGameState::IsBossDefeated() const
{
	return BossKills > 0;
}

bool ACPGameState::HasEnoughCollectibles() const
{
	return CollectedCollectibles >= RequiredCollectibles;
}

bool ACPGameState::HasEnoughSouls() const
{
	return CollectedSouls >= RequiredSouls;
}

bool ACPGameState::AreLevelObjectivesComplete() const
{
	return HasEnoughSouls() && bChestOpened && bFinalItemCollected;
}

void ACPGameState::MarkLevelComplete()
{
	bLevelComplete = true;
}
