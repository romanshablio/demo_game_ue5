#include "CPPlayerState.h"

void ACPPlayerState::AddItem()
{
	ItemsCollected++;
}

void ACPPlayerState::AddKey()
{
	KeysCollected++;
}

void ACPPlayerState::AddSoul(int32 Amount)
{
	SoulsCollected += FMath::Max(Amount, 0);
}

void ACPPlayerState::AddResource(int32 Amount)
{
	ResourcesCollected += FMath::Max(Amount, 0);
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

void ACPPlayerState::AddFinalItem()
{
	FinalItemsCollected++;
	AddItem();
}

void ACPPlayerState::SetCurrentHealth(float NewHealth)
{
	CurrentHealth = FMath::Max(NewHealth, 0.0f);
}

void ACPPlayerState::SetEquippedWeapon(const FString& NewWeapon)
{
	EquippedWeapon = NewWeapon.IsEmpty() ? TEXT("Кулаки") : NewWeapon;
}
