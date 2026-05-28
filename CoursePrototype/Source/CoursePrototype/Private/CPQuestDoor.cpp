#include "CPQuestDoor.h"
#include "CPCharacter.h"
#include "CPGameState.h"
#include "CPInventoryComponent.h"
#include "CPPlayerController.h"
#include "Components/StaticMeshComponent.h"

ACPQuestDoor::ACPQuestDoor()
{
	InteractionText = TEXT("Дверь");
	MeshComponent->SetRelativeScale3D(FVector(1.0f, 0.25f, 2.0f));
}

bool ACPQuestDoor::Interact(AActor* Interactor)
{
	ACPCharacter* Character = Cast<ACPCharacter>(Interactor);
	if (!Character)
	{
		return false;
	}

	ACPPlayerController* PC = Cast<ACPPlayerController>(Character->GetController());
	const ACPGameState* CourseGameState = GetWorld()->GetGameState<ACPGameState>();
	if (bRequireCollectibles && CourseGameState && !CourseGameState->HasEnoughCollectibles())
	{
		if (PC)
		{
			PC->ShowCourseMessage(TEXT("Сначала собери 3 фрагмента."));
		}
		return false;
	}

	if (!Character->InventoryComponent->ConsumeKey())
	{
		if (PC)
		{
			PC->ShowCourseMessage(TEXT("Нужен ключ."));
		}
		return false;
	}

	if (ACPGameState* MutableGameState = GetWorld()->GetGameState<ACPGameState>())
	{
		MutableGameState->AddDoorOpened();
	}

	SetActorHiddenInGame(true);
	SetActorEnableCollision(false);

	if (PC)
	{
		PC->ShowCourseMessage(TEXT("Дверь открыта."));
	}

	return true;
}
