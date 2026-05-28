#pragma once

#include "CoreMinimal.h"
#include "CPInteractableActor.h"
#include "CPPickableActor.generated.h"

UENUM(BlueprintType)
enum class ECPPickupType : uint8
{
	Collectible,
	Key,
	Health,
	Soul,
	Item,
	Resource,
	FinalItem
};

UCLASS()
class COURSEPROTOTYPE_API ACPPickableActor : public ACPInteractableActor
{
	GENERATED_BODY()

public:
	ACPPickableActor();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Pickup")
	ECPPickupType PickupType = ECPPickupType::Collectible;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Pickup")
	float HealAmount = 35.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Pickup")
	int32 PickupAmount = 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Pickup")
	FString PickupName = TEXT("Предмет");

	UFUNCTION(BlueprintCallable, Category="Pickup")
	void RefreshPickupVisual();

	virtual bool Interact(AActor* Interactor) override;

protected:
	virtual void BeginPlay() override;
	virtual void OnConstruction(const FTransform& Transform) override;
};
