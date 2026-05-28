#include "CPPickableActor.h"
#include "CPCharacter.h"
#include "CPGameMode.h"
#include "CPGameState.h"
#include "CPHealthComponent.h"
#include "CPInventoryComponent.h"
#include "CPPlayerController.h"
#include "CPPlayerState.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"

namespace
{
bool TrySetPickupMesh(UStaticMeshComponent* MeshComponent, const TCHAR* MeshPath, const FVector& Scale)
{
	if (!MeshComponent || !MeshPath)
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

ACPPickableActor::ACPPickableActor()
{
	InteractionText = TEXT("Предмет");
	MeshComponent->SetRelativeScale3D(FVector(0.35f));
}

void ACPPickableActor::BeginPlay()
{
	Super::BeginPlay();
	RefreshPickupVisual();
}

void ACPPickableActor::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	RefreshPickupVisual();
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
	case ECPPickupType::Soul:
		Character->InventoryComponent->AddSoul(PickupAmount);
		if (ACPGameState* CourseGameState = GetWorld()->GetGameState<ACPGameState>())
		{
			CourseGameState->AddSoul(CoursePlayerState, PickupAmount);
		}
		if (PC)
		{
			PC->ShowCourseMessage(FString::Printf(TEXT("Душа получена: +%d"), PickupAmount));
		}
		break;
	case ECPPickupType::Item:
		if (CoursePlayerState)
		{
			CoursePlayerState->AddItem();
		}
		if (PC)
		{
			PC->ShowCourseMessage(FString::Printf(TEXT("Предмет получен: %s"), *PickupName));
		}
		break;
	case ECPPickupType::Resource:
		Character->InventoryComponent->AddResource(PickupAmount);
		if (ACPGameState* CourseGameState = GetWorld()->GetGameState<ACPGameState>())
		{
			CourseGameState->AddResource(CoursePlayerState, PickupAmount);
		}
		if (PC)
		{
			PC->ShowCourseMessage(FString::Printf(TEXT("Ресурс получен: +%d"), PickupAmount));
		}
		break;
	case ECPPickupType::FinalItem:
		Character->InventoryComponent->AddFinalItem();
		if (ACPGameState* CourseGameState = GetWorld()->GetGameState<ACPGameState>())
		{
			CourseGameState->SetFinalItemCollected(CoursePlayerState);
		}
		if (PC)
		{
			PC->ShowCourseMessage(TEXT("Финальный предмет получен."), 4.0f);
		}
		if (ACPGameMode* CourseGameMode = GetWorld()->GetAuthGameMode<ACPGameMode>())
		{
			CourseGameMode->CheckLevelCompletion(Character->GetController());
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

void ACPPickableActor::RefreshPickupVisual()
{
	if (!MeshComponent)
	{
		return;
	}

	FLinearColor PickupColor = FLinearColor(0.95f, 0.95f, 0.95f);
	FVector PickupScale(0.35f);
	const TCHAR* PickupMeshPath = nullptr;

	switch (PickupType)
	{
	case ECPPickupType::Soul:
		PickupColor = FLinearColor(0.25f, 0.75f, 1.0f);
		PickupScale = FVector(0.28f);
		InteractionText = TEXT("Душа");
		break;
	case ECPPickupType::Resource:
		PickupColor = FLinearColor(0.05f, 0.8f, 0.35f);
		PickupScale = FVector(0.3f);
		InteractionText = TEXT("Ресурс");
		break;
	case ECPPickupType::FinalItem:
		PickupColor = FLinearColor(1.0f, 0.85f, 0.05f);
		PickupScale = FVector(0.85f);
		PickupMeshPath = TEXT("/Game/Art/Pickups/Book2_Closed.Book2_Closed");
		InteractionText = TEXT("Реликвия");
		break;
	case ECPPickupType::Health:
		PickupColor = FLinearColor(0.1f, 1.0f, 0.1f);
		PickupScale = FVector(0.28f);
		PickupMeshPath = TEXT("/Game/Art/Pickups/FirstAidKit.FirstAidKit");
		break;
	case ECPPickupType::Key:
		PickupColor = FLinearColor(1.0f, 0.75f, 0.05f);
		PickupScale = FVector(0.8f);
		PickupMeshPath = TEXT("/Game/Art/Pickups/Key1.Key1");
		break;
	default:
		break;
	}

	const bool bUsesImportedMesh = TrySetPickupMesh(MeshComponent, PickupMeshPath, PickupScale);
	MeshComponent->SetRelativeScale3D(PickupScale);
	if (bUsesImportedMesh && PickupType == ECPPickupType::Health)
	{
		return;
	}

	UMaterialInterface* BaseMaterial = LoadObject<UMaterialInterface>(nullptr, TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
	if (!BaseMaterial)
	{
		return;
	}

	UMaterialInstanceDynamic* DynamicMaterial = UMaterialInstanceDynamic::Create(BaseMaterial, this);
	if (DynamicMaterial)
	{
		DynamicMaterial->SetVectorParameterValue(TEXT("Color"), PickupColor);
		DynamicMaterial->SetVectorParameterValue(TEXT("BaseColor"), PickupColor);
		MeshComponent->SetMaterial(0, DynamicMaterial);
	}
}
