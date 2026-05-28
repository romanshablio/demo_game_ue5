#pragma once

#include "CoreMinimal.h"
#include "CPInteractableActor.h"
#include "CPPickableActor.generated.h"

UENUM(BlueprintType)
enum class ECPPickupType : uint8
{
	Collectible,
	Key,
	Health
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

	virtual bool Interact(AActor* Interactor) override;
};
