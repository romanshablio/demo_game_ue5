#include "CPNPCCharacter.h"
#include "CPCharacter.h"
#include "CPHealthComponent.h"
#include "CPInventoryComponent.h"
#include "CPPlayerController.h"
#include "CPPlayerState.h"
#include "AIController.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "UObject/ConstructorHelpers.h"

ACPNPCCharacter::ACPNPCCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
	AIControllerClass = AAIController::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

	GetCapsuleComponent()->InitCapsuleSize(42.0f, 96.0f);
	GetCharacterMovement()->MaxWalkSpeed = 220.0f;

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
}

void ACPNPCCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);
	if (PlayerPawn && FVector::DistSquared(PlayerPawn->GetActorLocation(), GetActorLocation()) <= FMath::Square(InteractionDistance))
	{
		if (AAIController* AIController = Cast<AAIController>(GetController()))
		{
			AIController->StopMovement();
		}
		return;
	}

	UpdatePatrol();
}

bool ACPNPCCharacter::Interact(AActor* Interactor)
{
	ACPCharacter* Character = Cast<ACPCharacter>(Interactor);
	if (!Character)
	{
		return false;
	}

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
	UGameplayStatics::GetAllActorsWithTag(this, PatrolTag, PatrolPoints);
	PatrolIndex = 0;
}

void ACPNPCCharacter::UpdatePatrol()
{
	if (PatrolPoints.Num() == 0)
	{
		return;
	}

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
