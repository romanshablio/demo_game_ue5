#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "CPInventoryComponent.generated.h"

UCLASS(ClassGroup=(CoursePrototype), meta=(BlueprintSpawnableComponent))
class COURSEPROTOTYPE_API UCPInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UCPInventoryComponent();

	UPROPERTY(BlueprintReadOnly, Category="Inventory")
	int32 KeyCount = 0;

	UPROPERTY(BlueprintReadOnly, Category="Inventory")
	int32 CollectibleCount = 0;

	UPROPERTY(BlueprintReadOnly, Category="Inventory")
	int32 SoulCount = 0;

	UPROPERTY(BlueprintReadOnly, Category="Inventory")
	int32 ResourceCount = 0;

	UPROPERTY(BlueprintReadOnly, Category="Inventory")
	bool bHasFinalItem = false;

	UPROPERTY(BlueprintReadOnly, Category="Inventory")
	FString EquippedWeaponName = TEXT("Кулаки");

	UFUNCTION(BlueprintCallable, Category="Inventory")
	void AddKey(int32 Amount = 1);

	UFUNCTION(BlueprintCallable, Category="Inventory")
	bool ConsumeKey(int32 Amount = 1);

	UFUNCTION(BlueprintCallable, Category="Inventory")
	void AddCollectible(int32 Amount = 1);

	UFUNCTION(BlueprintCallable, Category="Inventory")
	void AddSoul(int32 Amount = 1);

	UFUNCTION(BlueprintCallable, Category="Inventory")
	void AddResource(int32 Amount = 1);

	UFUNCTION(BlueprintCallable, Category="Inventory")
	void AddFinalItem();

	UFUNCTION(BlueprintCallable, Category="Inventory")
	void EquipWeapon(const FString& WeaponName);
};
