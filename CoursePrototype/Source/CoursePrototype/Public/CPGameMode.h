#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "CPGameMode.generated.h"

UCLASS()
class COURSEPROTOTYPE_API ACPGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ACPGameMode();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Respawn")
	float RespawnDelay = 2.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Level")
	int32 RequiredSoulsToFinish = 3;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Level")
	int32 RequiredRegularEnemiesBeforeBoss = 2;

	UFUNCTION(BlueprintCallable, Category="Respawn")
	void SetCheckpoint(AController* Controller, const FTransform& CheckpointTransform);

	UFUNCTION(BlueprintCallable, Category="Respawn")
	void HandlePlayerDeath(AController* Controller);

	UFUNCTION(BlueprintCallable, Category="Level")
	void FinishLevel(AController* Controller);

	UFUNCTION(BlueprintCallable, Category="Level")
	void SpawnBoss();

	UFUNCTION(BlueprintCallable, Category="Flow")
	void StartLevel(APlayerController* StartingPlayer);

	UFUNCTION(BlueprintCallable, Category="Level")
	void CheckLevelCompletion(AController* Controller);

protected:
	virtual void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override;
	virtual void BeginPlay() override;
	virtual void HandleStartingNewPlayer_Implementation(APlayerController* NewPlayer) override;

private:
	TMap<TWeakObjectPtr<AController>, FTransform> CheckpointTransforms;
	bool bGeneratedLevel = false;
	bool bBossSpawned = false;
	bool bStartRequestedFromOptions = false;

	void RespawnController(AController* Controller);
	void GenerateCourseLevel();
	void ApplyStartupState(APlayerController* NewPlayer);
	void ConfigureGameState() const;
};
