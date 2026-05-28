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
	int32 EnemiesKilled = 0;

	UPROPERTY(BlueprintReadOnly, Category="Stats")
	int32 Deaths = 0;

	UPROPERTY(BlueprintReadOnly, Category="Stats")
	int32 CheckpointsReached = 0;

	UFUNCTION(BlueprintCallable, Category="Stats")
	void AddItem();

	UFUNCTION(BlueprintCallable, Category="Stats")
	void AddKey();

	UFUNCTION(BlueprintCallable, Category="Stats")
	void AddEnemyKill();

	UFUNCTION(BlueprintCallable, Category="Stats")
	void AddDeath();

	UFUNCTION(BlueprintCallable, Category="Stats")
	void AddCheckpoint();
};
