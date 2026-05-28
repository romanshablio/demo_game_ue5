#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "CPGameState.generated.h"

UCLASS()
class COURSEPROTOTYPE_API ACPGameState : public AGameStateBase
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadOnly, Category="Flow")
	bool bGameStarted = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Level")
	int32 RequiredCollectibles = 3;

	UPROPERTY(BlueprintReadOnly, Category="Level")
	int32 CollectedCollectibles = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Level")
	int32 RequiredSouls = 3;

	UPROPERTY(BlueprintReadOnly, Category="Level")
	int32 CollectedSouls = 0;

	UPROPERTY(BlueprintReadOnly, Category="Level")
	int32 CollectedResources = 0;

	UPROPERTY(BlueprintReadOnly, Category="Level")
	int32 OpenedDoors = 0;

	UPROPERTY(BlueprintReadOnly, Category="Level")
	bool bChestOpened = false;

	UPROPERTY(BlueprintReadOnly, Category="Level")
	bool bFinalItemCollected = false;

	UPROPERTY(BlueprintReadOnly, Category="Level")
	int32 EnemyKills = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Level")
	int32 RequiredEnemyKillsBeforeBoss = 2;

	UPROPERTY(BlueprintReadOnly, Category="Level")
	int32 BossKills = 0;

	UPROPERTY(BlueprintReadOnly, Category="Level")
	bool bLevelComplete = false;

	UFUNCTION(BlueprintCallable, Category="Flow")
	void MarkGameStarted();

	UFUNCTION(BlueprintCallable, Category="Level")
	void AddCollectible(APlayerState* PlayerState);

	UFUNCTION(BlueprintCallable, Category="Level")
	void AddSoul(APlayerState* PlayerState, int32 Amount = 1);

	UFUNCTION(BlueprintCallable, Category="Level")
	void AddResource(APlayerState* PlayerState, int32 Amount = 1);

	UFUNCTION(BlueprintCallable, Category="Level")
	void AddDoorOpened();

	UFUNCTION(BlueprintCallable, Category="Level")
	void SetChestOpened();

	UFUNCTION(BlueprintCallable, Category="Level")
	void SetFinalItemCollected(APlayerState* PlayerState);

	UFUNCTION(BlueprintCallable, Category="Level")
	void AddEnemyKill(APlayerState* PlayerState);

	UFUNCTION(BlueprintCallable, Category="Level")
	void AddBossKill(APlayerState* PlayerState);

	UFUNCTION(BlueprintCallable, Category="Level")
	bool AreRegularEnemiesDefeated() const;

	UFUNCTION(BlueprintCallable, Category="Level")
	bool IsBossDefeated() const;

	UFUNCTION(BlueprintCallable, Category="Level")
	bool HasEnoughCollectibles() const;

	UFUNCTION(BlueprintCallable, Category="Level")
	bool HasEnoughSouls() const;

	UFUNCTION(BlueprintCallable, Category="Level")
	bool AreLevelObjectivesComplete() const;

	UFUNCTION(BlueprintCallable, Category="Level")
	void MarkLevelComplete();
};
