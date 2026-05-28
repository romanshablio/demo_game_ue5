#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "CPPlayerState.generated.h"

UCLASS()
class COURSEPROTOTYPE_API ACPPlayerState : public APlayerState
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadOnly, Category="Stats")
	int32 ItemsCollected = 0;

	UPROPERTY(BlueprintReadOnly, Category="Stats")
	int32 KeysCollected = 0;

	UPROPERTY(BlueprintReadOnly, Category="Stats")
	int32 SoulsCollected = 0;

	UPROPERTY(BlueprintReadOnly, Category="Stats")
	int32 ResourcesCollected = 0;

	UPROPERTY(BlueprintReadOnly, Category="Stats")
	int32 EnemiesKilled = 0;

	UPROPERTY(BlueprintReadOnly, Category="Stats")
	int32 Deaths = 0;

	UPROPERTY(BlueprintReadOnly, Category="Stats")
	int32 CheckpointsReached = 0;

	UPROPERTY(BlueprintReadOnly, Category="Stats")
	int32 FinalItemsCollected = 0;

	UPROPERTY(BlueprintReadOnly, Category="Stats")
	float CurrentHealth = 0.0f;

	UPROPERTY(BlueprintReadOnly, Category="Stats")
	FString EquippedWeapon = TEXT("Кулаки");

	UFUNCTION(BlueprintCallable, Category="Stats")
	void AddItem();

	UFUNCTION(BlueprintCallable, Category="Stats")
	void AddKey();

	UFUNCTION(BlueprintCallable, Category="Stats")
	void AddSoul(int32 Amount = 1);

	UFUNCTION(BlueprintCallable, Category="Stats")
	void AddResource(int32 Amount = 1);

	UFUNCTION(BlueprintCallable, Category="Stats")
	void AddEnemyKill();

	UFUNCTION(BlueprintCallable, Category="Stats")
	void AddDeath();

	UFUNCTION(BlueprintCallable, Category="Stats")
	void AddCheckpoint();

	UFUNCTION(BlueprintCallable, Category="Stats")
	void AddFinalItem();

	UFUNCTION(BlueprintCallable, Category="Stats")
	void SetCurrentHealth(float NewHealth);

	UFUNCTION(BlueprintCallable, Category="Stats")
	void SetEquippedWeapon(const FString& NewWeapon);
};
