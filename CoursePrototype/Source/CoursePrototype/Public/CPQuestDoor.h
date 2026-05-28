#pragma once

#include "CoreMinimal.h"
#include "CPInteractableActor.h"
#include "CPQuestDoor.generated.h"

UCLASS()
class COURSEPROTOTYPE_API ACPQuestDoor : public ACPInteractableActor
{
	GENERATED_BODY()

public:
	ACPQuestDoor();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Door")
	bool bRequireCollectibles = true;

	virtual bool Interact(AActor* Interactor) override;
};
