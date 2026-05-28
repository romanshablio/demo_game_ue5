#include "CPPlayerState.h"

void ACPPlayerState::AddItem()
{
	ItemsCollected++;
}

void ACPPlayerState::AddKey()
{
	KeysCollected++;
}

void ACPPlayerState::AddEnemyKill()
{
	EnemiesKilled++;
}

void ACPPlayerState::AddDeath()
{
	Deaths++;
}

void ACPPlayerState::AddCheckpoint()
{
	CheckpointsReached++;
}
