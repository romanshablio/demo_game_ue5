#include "CPGameState.h"
#include "CPPlayerState.h"

void ACPGameState::AddCollectible(APlayerState* PlayerState)
{
	CollectedCollectibles++;
	if (ACPPlayerState* CoursePlayerState = Cast<ACPPlayerState>(PlayerState))
	{
		CoursePlayerState->AddItem();
	}
}

void ACPGameState::AddDoorOpened()
{
	OpenedDoors++;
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

void ACPGameState::MarkLevelComplete()
{
	bLevelComplete = true;
}
