#pragma once

#include "CoreMinimal.h"
#include "CPInteractableActor.h"
#include "CPChestActor.generated.h"

class ACPPickableActor;

UCLASS()
class COURSEPROTOTYPE_API ACPChestActor : public ACPInteractableActor
{
	GENERATED_BODY()

public:
	ACPChestActor();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Chest")
	int32 RequiredSouls = 3;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Chest")
	FVector FinalItemSpawnOffset = FVector(0.0f, 0.0f, 130.0f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Chest")
	TSubclassOf<ACPPickableActor> FinalItemClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Chest")
	FString FinalItemName = TEXT("Реликвия башни");

	UPROPERTY(BlueprintReadOnly, Category="Chest")
	bool bOpened = false;

	virtual bool Interact(AActor* Interactor) override;

protected:
	virtual void BeginPlay() override;

private:
	void SpawnFinalItem();
	void ApplyChestVisual();
};
