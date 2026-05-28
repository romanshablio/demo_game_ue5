#include "CPEquippableActor.h"
#include "CPCharacter.h"
#include "CPHealthComponent.h"
#include "CPInventoryComponent.h"
#include "CPPlayerController.h"
#include "CPPlayerState.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"

ACPEquippableActor::ACPEquippableActor()
{
	InteractionText = TEXT("Экипировка");
	MeshComponent->SetRelativeScale3D(FVector(0.22f, 0.9f, 0.16f));
}

void ACPEquippableActor::BeginPlay()
{
	Super::BeginPlay();
	RefreshEquipmentVisual();
}

bool ACPEquippableActor::Interact(AActor* Interactor)
{
	ACPCharacter* Character = Cast<ACPCharacter>(Interactor);
	if (!Character)
	{
		return false;
	}

	ACPPlayerController* PC = Cast<ACPPlayerController>(Character->GetController());
	ACPPlayerState* CoursePlayerState = PC ? PC->GetPlayerState<ACPPlayerState>() : nullptr;

	switch (EquipableType)
	{
	case ECPEquippableType::Weapon:
		Character->EquipWeapon(EquipableName, WeaponDamage);
		if (CoursePlayerState)
		{
			CoursePlayerState->AddItem();
		}
		if (PC)
		{
			PC->ShowCourseMessage(FString::Printf(TEXT("Оружие экипировано: %s"), *EquipableName));
		}
		break;
	case ECPEquippableType::Equipment:
		if (CoursePlayerState)
		{
			CoursePlayerState->AddItem();
		}
		if (PC)
		{
			PC->ShowCourseMessage(FString::Printf(TEXT("Экипировка получена: %s"), *EquipableName));
		}
		break;
	case ECPEquippableType::Usable:
		Character->HealthComponent->ApplyHealthChange(HealAmount, this);
		if (CoursePlayerState)
		{
			CoursePlayerState->AddItem();
		}
		if (PC)
		{
			PC->ShowCourseMessage(TEXT("Используемый предмет применен."));
		}
		break;
	default:
		break;
	}

	Destroy();
	return true;
}

void ACPEquippableActor::RefreshEquipmentVisual()
{
	if (!MeshComponent)
	{
		return;
	}

	FLinearColor EquipmentColor(0.75f, 0.75f, 0.85f);
	if (EquipableType == ECPEquippableType::Weapon)
	{
		EquipmentColor = FLinearColor(0.82f, 0.82f, 0.9f);
		if (UStaticMesh* SwordMesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Art/Adventurers/Props/sword_1handed.sword_1handed")))
		{
			MeshComponent->SetStaticMesh(SwordMesh);
			MeshComponent->SetRelativeScale3D(FVector(1.0f));
			MeshComponent->SetRelativeRotation(FRotator(0.0f, 0.0f, 0.0f));
			return;
		}
		MeshComponent->SetRelativeScale3D(FVector(0.18f, 1.0f, 0.14f));
	}
	else if (EquipableType == ECPEquippableType::Usable)
	{
		EquipmentColor = FLinearColor(0.2f, 0.9f, 0.2f);
		MeshComponent->SetRelativeScale3D(FVector(0.28f));
	}

	UMaterialInterface* BaseMaterial = LoadObject<UMaterialInterface>(nullptr, TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
	if (!BaseMaterial)
	{
		return;
	}

	UMaterialInstanceDynamic* DynamicMaterial = UMaterialInstanceDynamic::Create(BaseMaterial, this);
	if (DynamicMaterial)
	{
		DynamicMaterial->SetVectorParameterValue(TEXT("Color"), EquipmentColor);
		DynamicMaterial->SetVectorParameterValue(TEXT("BaseColor"), EquipmentColor);
		MeshComponent->SetMaterial(0, DynamicMaterial);
	}
}
