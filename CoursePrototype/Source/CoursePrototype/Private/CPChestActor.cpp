#include "CPChestActor.h"
#include "CPCharacter.h"
#include "CPGameMode.h"
#include "CPGameState.h"
#include "CPPickableActor.h"
#include "CPPlayerController.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"

namespace
{
bool TrySetChestMesh(UStaticMeshComponent* MeshComponent, const TCHAR* MeshPath, const FVector& Scale)
{
	if (!MeshComponent)
	{
		return false;
	}

	if (UStaticMesh* Mesh = LoadObject<UStaticMesh>(nullptr, MeshPath))
	{
		MeshComponent->SetStaticMesh(Mesh);
		MeshComponent->SetRelativeScale3D(Scale);
		return true;
	}

	return false;
}
}

ACPChestActor::ACPChestActor()
{
	InteractionText = TEXT("Сундук");
	MeshComponent->SetRelativeScale3D(FVector(0.85f, 0.55f, 0.45f));
}

void ACPChestActor::BeginPlay()
{
	Super::BeginPlay();
	ApplyChestVisual();
}

bool ACPChestActor::Interact(AActor* Interactor)
{
	ACPCharacter* Character = Cast<ACPCharacter>(Interactor);
	if (!Character)
	{
		return false;
	}

	ACPPlayerController* PC = Cast<ACPPlayerController>(Character->GetController());
	ACPGameState* CourseGameState = GetWorld() ? GetWorld()->GetGameState<ACPGameState>() : nullptr;
	if (!CourseGameState)
	{
		return false;
	}

	if (bOpened)
	{
		if (PC)
		{
			PC->ShowCourseMessage(TEXT("Сундук уже открыт. Забери реликвию."));
		}
		return true;
	}

	if (CourseGameState->CollectedSouls < RequiredSouls)
	{
		if (PC)
		{
			PC->ShowCourseMessage(FString::Printf(TEXT("Нужно душ: %d / %d"), CourseGameState->CollectedSouls, RequiredSouls));
		}
		return false;
	}

	bOpened = true;
	CourseGameState->SetChestOpened();
	SpawnFinalItem();
	ApplyChestVisual();

	if (PC)
	{
		PC->ShowCourseMessage(TEXT("Сундук открыт. Забери реликвию."), 4.0f);
	}

	if (ACPGameMode* CourseGameMode = GetWorld()->GetAuthGameMode<ACPGameMode>())
	{
		CourseGameMode->CheckLevelCompletion(Character->GetController());
	}

	return true;
}

void ACPChestActor::SpawnFinalItem()
{
	TSubclassOf<ACPPickableActor> SpawnClass = FinalItemClass;
	if (!SpawnClass)
	{
		SpawnClass = ACPPickableActor::StaticClass();
	}
	ACPPickableActor* FinalItem = GetWorld()->SpawnActor<ACPPickableActor>(
		SpawnClass,
		GetActorLocation() + FinalItemSpawnOffset,
		FRotator::ZeroRotator);

	if (FinalItem)
	{
		FinalItem->PickupType = ECPPickupType::FinalItem;
		FinalItem->PickupName = FinalItemName;
		FinalItem->RefreshPickupVisual();
	}
}

void ACPChestActor::ApplyChestVisual()
{
	if (!MeshComponent)
	{
		return;
	}

	const TCHAR* MeshPath = bOpened ? TEXT("/Game/Art/Pickups/Chest_Open.Chest_Open") : TEXT("/Game/Art/Pickups/Chest_Closed.Chest_Closed");
	const bool bUsesImportedMesh = TrySetChestMesh(MeshComponent, MeshPath, FVector(0.95f));
	if (bUsesImportedMesh)
	{
		return;
	}

	MeshComponent->SetRelativeScale3D(bOpened ? FVector(0.9f, 0.55f, 0.22f) : FVector(0.85f, 0.55f, 0.45f));

	UMaterialInterface* BaseMaterial = LoadObject<UMaterialInterface>(nullptr, TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
	if (!BaseMaterial)
	{
		return;
	}

	UMaterialInstanceDynamic* DynamicMaterial = UMaterialInstanceDynamic::Create(BaseMaterial, this);
	if (DynamicMaterial)
	{
		const FLinearColor ChestColor = bOpened ? FLinearColor(0.55f, 0.32f, 0.12f) : FLinearColor(0.95f, 0.55f, 0.12f);
		DynamicMaterial->SetVectorParameterValue(TEXT("Color"), ChestColor);
		DynamicMaterial->SetVectorParameterValue(TEXT("BaseColor"), ChestColor);
		MeshComponent->SetMaterial(0, DynamicMaterial);
	}
}
