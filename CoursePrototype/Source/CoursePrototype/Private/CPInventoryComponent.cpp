#include "CPInventoryComponent.h"

UCPInventoryComponent::UCPInventoryComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UCPInventoryComponent::AddKey(int32 Amount)
{
	KeyCount += FMath::Max(Amount, 0);
}

bool UCPInventoryComponent::ConsumeKey(int32 Amount)
{
	const int32 SafeAmount = FMath::Max(Amount, 0);
	if (KeyCount < SafeAmount)
	{
		return false;
	}

	KeyCount -= SafeAmount;
	return true;
}

void UCPInventoryComponent::AddCollectible(int32 Amount)
{
	CollectibleCount += FMath::Max(Amount, 0);
}

void UCPInventoryComponent::AddSoul(int32 Amount)
{
	SoulCount += FMath::Max(Amount, 0);
}

void UCPInventoryComponent::AddResource(int32 Amount)
{
	ResourceCount += FMath::Max(Amount, 0);
}

void UCPInventoryComponent::AddFinalItem()
{
	bHasFinalItem = true;
}

void UCPInventoryComponent::EquipWeapon(const FString& WeaponName)
{
	EquippedWeaponName = WeaponName.IsEmpty() ? TEXT("Кулаки") : WeaponName;
}
