#include "CPPickableActor.h"
#include "CPCharacter.h"
#include "CPGameState.h"
#include "CPHealthComponent.h"
#include "CPInventoryComponent.h"
#include "CPPlayerController.h"
#include "CPPlayerState.h"
#include "Components/StaticMeshComponent.h"

ACPPickableActor::ACPPickableActor()
{
	InteractionText = TEXT("Предмет");
	MeshComponent->SetRelativeScale3D(FVector(0.35f));
}

bool ACPPickableActor::Interact(AActor* Interactor)
{
	ACPCharacter* Character = Cast<ACPCharacter>(Interactor);
	if (!Character)
	{
		return false;
	}

	ACPPlayerController* PC = Cast<ACPPlayerController>(Character->GetController());
	ACPPlayerState* CoursePlayerState = PC ? PC->GetPlayerState<ACPPlayerState>() : nullptr;

	switch (PickupType)
	{
	case ECPPickupType::Collectible:
		Character->InventoryComponent->AddCollectible();
		if (ACPGameState* CourseGameState = GetWorld()->GetGameState<ACPGameState>())
		{
			CourseGameState->AddCollectible(CoursePlayerState);
		}
		if (PC)
		{
			PC->ShowCourseMessage(TEXT("Фрагмент найден."));
		}
		break;
	case ECPPickupType::Key:
		Character->InventoryComponent->AddKey();
		if (CoursePlayerState)
		{
			CoursePlayerState->AddKey();
		}
		if (PC)
		{
			PC->ShowCourseMessage(TEXT("Ключ добавлен."));
		}
		break;
	case ECPPickupType::Health:
		Character->HealthComponent->ApplyHealthChange(HealAmount, this);
		if (PC)
		{
			PC->ShowCourseMessage(TEXT("Здоровье восстановлено."));
		}
		break;
	default:
		break;
	}

	Destroy();
	return true;
}
