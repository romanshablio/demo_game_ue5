#include "CPEnemyCharacter.h"
#include "CPGameState.h"
#include "CPHealthComponent.h"
#include "CPPlayerController.h"
#include "AIController.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"

ACPEnemyCharacter::ACPEnemyCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
	AIControllerClass = AAIController::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

	GetCapsuleComponent()->InitCapsuleSize(42.0f, 96.0f);
	GetCharacterMovement()->MaxWalkSpeed = 340.0f;

	HealthComponent = CreateDefaultSubobject<UCPHealthComponent>(TEXT("HealthComponent"));

	EnemyColorMarker = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("EnemyColorMarker"));
	EnemyColorMarker->SetupAttachment(RootComponent);
	EnemyColorMarker->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	EnemyColorMarker->SetRelativeLocation(FVector(0.0f, 0.0f, 135.0f));
	EnemyColorMarker->SetRelativeScale3D(FVector(0.45f));

	static ConstructorHelpers::FObjectFinder<UStaticMesh> MarkerMesh(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	if (MarkerMesh.Succeeded())
	{
		EnemyColorMarker->SetStaticMesh(MarkerMesh.Object);
	}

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

void ACPEnemyCharacter::BeginPlay()
{
	Super::BeginPlay();
	GuardLocation = GetActorLocation();
	HealthComponent->OnDeath.AddDynamic(this, &ACPEnemyCharacter::HandleDeath);
	ApplyEnemyColor();
}

void ACPEnemyCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	ACharacter* PlayerCharacter = UGameplayStatics::GetPlayerCharacter(this, 0);
	if (!PlayerCharacter || HealthComponent->bIsDead)
	{
		return;
	}

	const float Distance = FVector::Dist(PlayerCharacter->GetActorLocation(), GuardLocation);
	const float TimeSeconds = GetWorld()->GetTimeSeconds();

	if (Distance <= GuardRadius || (EnemyState == ECPEnemyState::Chase && TimeSeconds - LastPlayerSeenTime <= ReturnDelay))
	{
		EnemyState = ECPEnemyState::Chase;
		LastPlayerSeenTime = TimeSeconds;
		UpdateCombat(PlayerCharacter, FVector::Dist(PlayerCharacter->GetActorLocation(), GetActorLocation()));
		return;
	}

	if (EnemyState == ECPEnemyState::Chase && TimeSeconds - LastPlayerSeenTime > ReturnDelay)
	{
		EnemyState = ECPEnemyState::Return;
	}

	if (EnemyState == ECPEnemyState::Return)
	{
		if (FVector::DistSquared(GetActorLocation(), GuardLocation) <= FMath::Square(90.0f))
		{
			EnemyState = ECPEnemyState::Guard;
			return;
		}

		if (AAIController* AIController = Cast<AAIController>(GetController()))
		{
			AIController->MoveToLocation(GuardLocation, 80.0f);
		}
		AddMovementInput((GuardLocation - GetActorLocation()).GetSafeNormal(), 0.8f);
	}
}

void ACPEnemyCharacter::UpdateCombat(ACharacter* PlayerCharacter, float Distance)
{
	if (Distance <= AttackRange)
	{
		if (AAIController* AIController = Cast<AAIController>(GetController()))
		{
			AIController->StopMovement();
		}
		AttackPlayer(PlayerCharacter);
		return;
	}

	if (AAIController* AIController = Cast<AAIController>(GetController()))
	{
		AIController->MoveToActor(PlayerCharacter, AttackRange * 0.7f);
	}
	AddMovementInput((PlayerCharacter->GetActorLocation() - GetActorLocation()).GetSafeNormal(), 1.0f);
}

void ACPEnemyCharacter::AttackPlayer(ACharacter* PlayerCharacter)
{
	const float TimeSeconds = GetWorld()->GetTimeSeconds();
	if (TimeSeconds < NextAttackTime)
	{
		return;
	}

	NextAttackTime = TimeSeconds + AttackCooldown;
	UGameplayStatics::ApplyDamage(PlayerCharacter, AttackDamage, GetController(), this, nullptr);
}

void ACPEnemyCharacter::ApplyEnemyColor()
{
	UMaterialInterface* BaseMaterial = LoadObject<UMaterialInterface>(nullptr, TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
	if (!BaseMaterial)
	{
		BaseMaterial = GetMesh()->GetMaterial(0);
	}

	for (int32 MaterialIndex = 0; MaterialIndex < GetMesh()->GetNumMaterials(); MaterialIndex++)
	{
		UMaterialInstanceDynamic* DynamicMaterial = UMaterialInstanceDynamic::Create(BaseMaterial, this);
		if (DynamicMaterial)
		{
			DynamicMaterial->SetVectorParameterValue(TEXT("Color"), EnemyColor);
			DynamicMaterial->SetVectorParameterValue(TEXT("BaseColor"), EnemyColor);
			GetMesh()->SetMaterial(MaterialIndex, DynamicMaterial);
		}
	}

	if (EnemyColorMarker && BaseMaterial)
	{
		UMaterialInstanceDynamic* MarkerMaterial = UMaterialInstanceDynamic::Create(BaseMaterial, this);
		if (MarkerMaterial)
		{
			MarkerMaterial->SetVectorParameterValue(TEXT("Color"), EnemyColor);
			MarkerMaterial->SetVectorParameterValue(TEXT("BaseColor"), EnemyColor);
			EnemyColorMarker->SetMaterial(0, MarkerMaterial);
		}
	}
}

float ACPEnemyCharacter::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	LastDamageInstigator = EventInstigator;
	HealthComponent->ApplyHealthChange(-DamageAmount, DamageCauser);
	return DamageAmount;
}

void ACPEnemyCharacter::HandleDeath(AActor* DeadActor)
{
	if (ACPGameState* CourseGameState = GetWorld()->GetGameState<ACPGameState>())
	{
		APlayerState* InstigatorPlayerState = LastDamageInstigator.IsValid() ? LastDamageInstigator->PlayerState : nullptr;
		CourseGameState->AddEnemyKill(InstigatorPlayerState);
	}

	Destroy();
}

ACPMeleeEnemyCharacter::ACPMeleeEnemyCharacter()
{
	AttackRange = 160.0f;
	AttackDamage = 20.0f;
	AttackCooldown = 1.1f;
	GuardRadius = 850.0f;
	EnemyColor = FLinearColor(1.0f, 0.02f, 0.0f);
	GetCharacterMovement()->MaxWalkSpeed = 380.0f;
}

ACPRangedEnemyCharacter::ACPRangedEnemyCharacter()
{
	AttackRange = 760.0f;
	AttackDamage = 10.0f;
	AttackCooldown = 1.8f;
	GuardRadius = 1200.0f;
	EnemyColor = FLinearColor(0.75f, 0.05f, 1.0f);
	GetCharacterMovement()->MaxWalkSpeed = 260.0f;
}

void ACPRangedEnemyCharacter::UpdateCombat(ACharacter* PlayerCharacter, float Distance)
{
	if (Distance < 420.0f)
	{
		const FVector Away = (GetActorLocation() - PlayerCharacter->GetActorLocation()).GetSafeNormal();
		if (AAIController* AIController = Cast<AAIController>(GetController()))
		{
			AIController->MoveToLocation(GetActorLocation() + Away * 450.0f, 90.0f);
		}
		AddMovementInput(Away, 1.0f);
		return;
	}

	if (Distance <= AttackRange)
	{
		if (AAIController* AIController = Cast<AAIController>(GetController()))
		{
			AIController->StopMovement();
		}
		AttackPlayer(PlayerCharacter);
		return;
	}

	if (AAIController* AIController = Cast<AAIController>(GetController()))
	{
		AIController->MoveToActor(PlayerCharacter, AttackRange * 0.8f);
	}
	AddMovementInput((PlayerCharacter->GetActorLocation() - GetActorLocation()).GetSafeNormal(), 0.7f);
}

void ACPRangedEnemyCharacter::AttackPlayer(ACharacter* PlayerCharacter)
{
	const float TimeSeconds = GetWorld()->GetTimeSeconds();
	if (TimeSeconds < NextAttackTime)
	{
		return;
	}

	NextAttackTime = TimeSeconds + AttackCooldown;
	UGameplayStatics::ApplyDamage(PlayerCharacter, AttackDamage, GetController(), this, nullptr);

	if (ACPPlayerController* PC = Cast<ACPPlayerController>(UGameplayStatics::GetPlayerController(this, 0)))
	{
		PC->ShowCourseMessage(TEXT("Дальний враг попал по тебе."), 1.5f);
	}
}
