#include "CPNPCCharacter.h"
#include "CPCharacter.h"
#include "CPHealthComponent.h"
#include "CPInventoryComponent.h"
#include "CPPlayerController.h"
#include "CPPlayerState.h"
#include "AIController.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "DrawDebugHelpers.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"

ACPNPCCharacter::ACPNPCCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
	AIControllerClass = AAIController::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

	GetCapsuleComponent()->InitCapsuleSize(42.0f, 96.0f);
	GetCharacterMovement()->MaxWalkSpeed = PatrolSpeed;

	HealthComponent = CreateDefaultSubobject<UCPHealthComponent>(TEXT("HealthComponent"));

	static ConstructorHelpers::FObjectFinder<USkeletalMesh> MeshAsset(TEXT("/Game/Characters/Mannequins/Meshes/SKM_Manny_Simple.SKM_Manny_Simple"));
	if (MeshAsset.Succeeded())
	{
		GetMesh()->SetSkeletalMesh(MeshAsset.Object);
		GetMesh()->SetRelativeLocation(FVector(0.0f, 0.0f, -90.0f));
		GetMesh()->SetRelativeRotation(FRotator(0.0f, -90.0f, 0.0f));
	}

	static ConstructorHelpers::FClassFinder<UAnimInstance> AnimClass(TEXT("/Game/Characters/Mannequins/Anims/Unarmed/ABP_Unarmed"));
	if (AnimClass.Succeeded())
	{
		GetMesh()->SetAnimInstanceClass(AnimClass.Class);
	}
}

void ACPNPCCharacter::BeginPlay()
{
	Super::BeginPlay();
	FindPatrolPoints();
	SetNPCState(ECPNPCState::Patrol);

	UMaterialInterface* BaseMaterial = LoadObject<UMaterialInterface>(nullptr, TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
	if (BaseMaterial)
	{
		UMaterialInstanceDynamic* DynamicMaterial = UMaterialInstanceDynamic::Create(BaseMaterial, this);
		if (DynamicMaterial)
		{
			DynamicMaterial->SetVectorParameterValue(TEXT("Color"), FLinearColor(0.05f, 0.8f, 0.18f));
			DynamicMaterial->SetVectorParameterValue(TEXT("BaseColor"), FLinearColor(0.05f, 0.8f, 0.18f));
			for (int32 MaterialIndex = 0; MaterialIndex < GetMesh()->GetNumMaterials(); MaterialIndex++)
			{
				GetMesh()->SetMaterial(MaterialIndex, DynamicMaterial);
			}
		}
	}
}

void ACPNPCCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);
	TickStateMachine(PlayerPawn);
	DrawDebugZones();
}

bool ACPNPCCharacter::Interact(AActor* Interactor)
{
	ACPCharacter* Character = Cast<ACPCharacter>(Interactor);
	if (!Character)
	{
		return false;
	}

	SetNPCState(ECPNPCState::Interaction);

	ACPPlayerController* PC = Cast<ACPPlayerController>(Character->GetController());
	if (!bGaveKey)
	{
		bGaveKey = true;
		Character->InventoryComponent->AddKey();

		if (PC)
		{
			if (ACPPlayerState* CoursePlayerState = PC->GetPlayerState<ACPPlayerState>())
			{
				CoursePlayerState->AddKey();
			}
			PC->ShowCourseMessage(TEXT("NPC дал ключ от верхней двери."));
		}
	}
	else if (PC)
	{
		PC->ShowCourseMessage(TEXT("NPC: Дверь наверху. Нужны 3 фрагмента."));
	}

	return true;
}

void ACPNPCCharacter::FindPatrolPoints()
{
	if (PatrolPoints.Num() == 0)
	{
		TArray<AActor*> FoundPatrolPoints;
		UGameplayStatics::GetAllActorsWithTag(this, PatrolTag, FoundPatrolPoints);
		for (AActor* Point : FoundPatrolPoints)
		{
			PatrolPoints.Add(Point);
		}
	}

	PatrolPoints.RemoveAll([](AActor* Point)
	{
		return Point == nullptr;
	});

	PatrolPoints.Sort([this](const AActor& Left, const AActor& Right)
	{
		return FVector::DistSquared(GetActorLocation(), Left.GetActorLocation()) < FVector::DistSquared(GetActorLocation(), Right.GetActorLocation());
	});
	PatrolIndex = 0;
}

void ACPNPCCharacter::TickStateMachine(APawn* PlayerPawn)
{
	// FSM переходы зависят только от дистанции до игрока и текущего состояния.
	const bool bPlayerNear = PlayerPawn && FVector::DistSquared(PlayerPawn->GetActorLocation(), GetActorLocation()) <= FMath::Square(InteractionDistance);
	const bool bPlayerFar = !PlayerPawn || FVector::DistSquared(PlayerPawn->GetActorLocation(), GetActorLocation()) >= FMath::Square(ResumePatrolDistance);

	if (bPlayerNear)
	{
		SetNPCState(ECPNPCState::Interaction);
	}
	else if (NPCState == ECPNPCState::Interaction && bPlayerFar)
	{
		SetNPCState(ECPNPCState::ReturnToPatrol);
	}

	switch (NPCState)
	{
	case ECPNPCState::Patrol:
		UpdatePatrol(PatrolSpeed);
		break;
	case ECPNPCState::Interaction:
		UpdateInteraction(PlayerPawn);
		break;
	case ECPNPCState::ReturnToPatrol:
		UpdateReturnToPatrol(ReturnSpeed);
		break;
	default:
		break;
	}
}

void ACPNPCCharacter::SetNPCState(ECPNPCState NewState)
{
	if (NPCState == NewState)
	{
		return;
	}

	NPCState = NewState;
}

void ACPNPCCharacter::UpdatePatrol(float Speed)
{
	if (PatrolPoints.Num() == 0)
	{
		return;
	}

	GetCharacterMovement()->MaxWalkSpeed = Speed;

	AActor* Target = PatrolPoints[PatrolIndex];
	if (!Target)
	{
		PatrolIndex = (PatrolIndex + 1) % PatrolPoints.Num();
		return;
	}

	if (FVector::DistSquared(GetActorLocation(), Target->GetActorLocation()) <= FMath::Square(PatrolAcceptRadius))
	{
		PatrolIndex = (PatrolIndex + 1) % PatrolPoints.Num();
		Target = PatrolPoints[PatrolIndex];
	}

	if (AAIController* AIController = Cast<AAIController>(GetController()))
	{
		AIController->MoveToActor(Target, PatrolAcceptRadius);
	}
	AddMovementInput((Target->GetActorLocation() - GetActorLocation()).GetSafeNormal(), 0.7f);
}

void ACPNPCCharacter::UpdateInteraction(APawn* PlayerPawn)
{
	if (AAIController* AIController = Cast<AAIController>(GetController()))
	{
		AIController->StopMovement();
	}

	if (PlayerPawn)
	{
		const FVector DirectionToPlayer = PlayerPawn->GetActorLocation() - GetActorLocation();
		SetActorRotation(FRotator(0.0f, DirectionToPlayer.Rotation().Yaw, 0.0f));
	}
}

void ACPNPCCharacter::UpdateReturnToPatrol(float Speed)
{
	if (PatrolPoints.Num() == 0)
	{
		SetNPCState(ECPNPCState::Patrol);
		return;
	}

	GetCharacterMovement()->MaxWalkSpeed = Speed;

	AActor* Target = PatrolPoints[PatrolIndex];
	if (!Target)
	{
		SetNPCState(ECPNPCState::Patrol);
		return;
	}

	if (FVector::DistSquared(GetActorLocation(), Target->GetActorLocation()) <= FMath::Square(PatrolAcceptRadius))
	{
		SetNPCState(ECPNPCState::Patrol);
		return;
	}

	if (AAIController* AIController = Cast<AAIController>(GetController()))
	{
		AIController->MoveToActor(Target, PatrolAcceptRadius);
	}
	AddMovementInput((Target->GetActorLocation() - GetActorLocation()).GetSafeNormal(), 1.0f);
}

void ACPNPCCharacter::DrawDebugZones() const
{
	if (!bDrawDebugZones || !GetWorld() || GetWorld()->IsGameWorld())
	{
		return;
	}

	DrawDebugSphere(GetWorld(), GetActorLocation(), InteractionDistance, 24, FColor::Green, false, 0.0f, 0, 1.5f);
	DrawDebugSphere(GetWorld(), GetActorLocation(), ResumePatrolDistance, 24, FColor::Cyan, false, 0.0f, 0, 1.0f);

	for (int32 Index = 0; Index < PatrolPoints.Num(); Index++)
	{
		const AActor* Point = PatrolPoints[Index];
		const AActor* NextPoint = PatrolPoints[(Index + 1) % PatrolPoints.Num()];
		if (!Point)
		{
			continue;
		}

		DrawDebugSphere(GetWorld(), Point->GetActorLocation(), 35.0f, 12, FColor(0, 180, 80), false, 0.0f, 0, 2.0f);
		if (NextPoint)
		{
			DrawDebugLine(GetWorld(), Point->GetActorLocation(), NextPoint->GetActorLocation(), FColor::Green, false, 0.0f, 0, 2.0f);
		}
	}
}
