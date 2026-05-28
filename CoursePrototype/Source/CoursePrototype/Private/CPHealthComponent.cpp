#include "CPHealthComponent.h"

UCPHealthComponent::UCPHealthComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UCPHealthComponent::BeginPlay()
{
	Super::BeginPlay();
	Health = MaxHealth;
	bIsDead = false;
}

bool UCPHealthComponent::ApplyHealthChange(float Delta, AActor* DamageCauser)
{
	if (bIsDead && Delta <= 0.0f)
	{
		return false;
	}

	const float OldHealth = Health;
	Health = FMath::Clamp(Health + Delta, 0.0f, MaxHealth);

	if (!bIsDead && Health <= 0.0f)
	{
		bIsDead = true;
		OnDeath.Broadcast(GetOwner());
	}

	return !FMath::IsNearlyEqual(OldHealth, Health);
}

float UCPHealthComponent::GetHealthPercent() const
{
	return MaxHealth > 0.0f ? Health / MaxHealth : 0.0f;
}
