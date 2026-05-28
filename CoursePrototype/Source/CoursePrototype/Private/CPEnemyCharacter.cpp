#include "CPEnemyCharacter.h"
#include "CPEnemyHealthWidget.h"
#include "CPGameMode.h"
#include "CPGameState.h"
#include "CPHealthComponent.h"
#include "CPPickableActor.h"
#include "CPPlayerController.h"
#include "AIController.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimSequence.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/WidgetComponent.h"
#include "DrawDebugHelpers.h"
#include "Engine/SkeletalMesh.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"
#include "TimerManager.h"
#include "UObject/ConstructorHelpers.h"

ACPEnemyCharacter::ACPEnemyCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
	AIControllerClass = AAIController::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

	GetCapsuleComponent()->InitCapsuleSize(42.0f, 96.0f);
	GetCharacterMovement()->MaxWalkSpeed = GuardSpeed;

	HealthComponent = CreateDefaultSubobject<UCPHealthComponent>(TEXT("HealthComponent"));

	HealthBarComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("HealthBarComponent"));
	HealthBarComponent->SetupAttachment(RootComponent);
	HealthBarComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	HealthBarComponent->SetRelativeLocation(FVector(0.0f, 0.0f, 145.0f));
	HealthBarComponent->SetWidgetSpace(EWidgetSpace::Screen);
	HealthBarComponent->SetDrawSize(FVector2D(120.0f, 18.0f));
	HealthBarComponent->SetWidgetClass(UCPEnemyHealthWidget::StaticClass());

	static ConstructorHelpers::FObjectFinder<UStaticMesh> MarkerMesh(TEXT("/Engine/BasicShapes/Sphere.Sphere"));

	AttackCueComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("AttackCueComponent"));
	AttackCueComponent->SetupAttachment(GetMesh());
	AttackCueComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	AttackCueComponent->SetHiddenInGame(true);
	AttackCueComponent->SetVisibility(false);
	AttackCueComponent->SetRelativeLocation(FVector(8.0f, 0.0f, 0.0f));
	AttackCueComponent->SetRelativeScale3D(FVector(0.12f));

	if (MarkerMesh.Succeeded())
	{
		AttackCueComponent->SetStaticMesh(MarkerMesh.Object);
	}

	static ConstructorHelpers::FObjectFinder<USkeletalMesh> BarbarianMesh(TEXT("/Game/Art/Adventurers/Characters/Barbarian1.Barbarian1"));
	if (BarbarianMesh.Succeeded())
	{
		GetMesh()->SetSkeletalMesh(BarbarianMesh.Object);
		GetMesh()->SetRelativeLocation(FVector(0.0f, 0.0f, -92.0f));
		GetMesh()->SetRelativeRotation(FRotator(0.0f, -90.0f, 0.0f));
		GetMesh()->SetRelativeScale3D(FVector(1.0f));
		AttackCueComponent->SetupAttachment(GetMesh(), TEXT("hand.r"));
	}
	else
	{
		static ConstructorHelpers::FObjectFinder<USkeletalMesh> MeshAsset(TEXT("/Game/Characters/Mannequins/Meshes/SKM_Manny_Simple.SKM_Manny_Simple"));
		if (MeshAsset.Succeeded())
		{
			GetMesh()->SetSkeletalMesh(MeshAsset.Object);
			GetMesh()->SetRelativeLocation(FVector(0.0f, 0.0f, -90.0f));
			GetMesh()->SetRelativeRotation(FRotator(0.0f, -90.0f, 0.0f));
			AttackCueComponent->SetupAttachment(GetMesh(), TEXT("hand_r"));
		}

		static ConstructorHelpers::FClassFinder<UAnimInstance> AnimClass(TEXT("/Game/Characters/Mannequins/Anims/Unarmed/ABP_Unarmed"));
		if (AnimClass.Succeeded())
		{
			GetMesh()->SetAnimInstanceClass(AnimClass.Class);
			DefaultAnimInstanceClass = AnimClass.Class;
		}

		static ConstructorHelpers::FObjectFinder<UAnimSequence> AttackAnimationAsset(TEXT("/Game/Characters/Mannequins/Anims/Unarmed/Attack/MM_Attack_02.MM_Attack_02"));
		if (AttackAnimationAsset.Succeeded())
		{
			AttackAnimation = AttackAnimationAsset.Object;
		}
	}
}

void ACPEnemyCharacter::BeginPlay()
{
	Super::BeginPlay();
	GuardLocation = GetActorLocation();
	HealthComponent->OnDeath.AddDynamic(this, &ACPEnemyCharacter::HandleDeath);
	SetEnemyState(ECPEnemyState::Guard);

	if (!DefaultAnimInstanceClass && GetMesh()->GetAnimInstance())
	{
		DefaultAnimInstanceClass = GetMesh()->GetAnimInstance()->GetClass();
	}

	if (HealthBarComponent)
	{
		HealthBarComponent->InitWidget();
		if (UCPEnemyHealthWidget* HealthWidget = Cast<UCPEnemyHealthWidget>(HealthBarComponent->GetUserWidgetObject()))
		{
			HealthWidget->SetEnemy(this);
		}
	}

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

	const ACPGameState* CourseGameState = GetWorld() ? GetWorld()->GetGameState<ACPGameState>() : nullptr;
	if (CourseGameState && !CourseGameState->bGameStarted)
	{
		return;
	}

	TickStateMachine(PlayerCharacter);
	DrawDebugZones();
}

void ACPEnemyCharacter::TickStateMachine(ACharacter* PlayerCharacter)
{
	if (!PlayerCharacter)
	{
		return;
	}

	const float DistanceToGuard = FVector::Dist(PlayerCharacter->GetActorLocation(), GuardLocation);
	const float DistanceToEnemy = FVector::Dist(PlayerCharacter->GetActorLocation(), GetActorLocation());
	const bool bPlayerInDetection = DistanceToGuard <= DetectionRadius;

	if (bPlayerInDetection)
	{
		LastPlayerSeenTime = GetWorld()->GetTimeSeconds();
	}

	// FSM держит явные состояния: охрана, преследование, атака, возврат.
	switch (EnemyState)
	{
	case ECPEnemyState::Guard:
		UpdateGuard(PlayerCharacter, DistanceToGuard);
		break;
	case ECPEnemyState::Chase:
		UpdateChase(PlayerCharacter, DistanceToEnemy, bPlayerInDetection);
		break;
	case ECPEnemyState::Attack:
		UpdateAttack(PlayerCharacter, DistanceToEnemy, bPlayerInDetection);
		break;
	case ECPEnemyState::ReturnToGuard:
		UpdateReturnToGuard(PlayerCharacter, bPlayerInDetection);
		break;
	default:
		break;
	}
}

void ACPEnemyCharacter::UpdateGuard(ACharacter* PlayerCharacter, float DistanceToGuard)
{
	GetCharacterMovement()->MaxWalkSpeed = GuardSpeed;

	if (DistanceToGuard <= DetectionRadius)
	{
		SetEnemyState(ECPEnemyState::Chase);
	}
}

void ACPEnemyCharacter::UpdateChase(ACharacter* PlayerCharacter, float DistanceToEnemy, bool bPlayerInDetection)
{
	if (!bPlayerInDetection && GetWorld()->GetTimeSeconds() - LastPlayerSeenTime > ChaseAfterLostTime)
	{
		SetEnemyState(ECPEnemyState::ReturnToGuard);
		return;
	}

	if (DistanceToEnemy <= AttackRadius)
	{
		SetEnemyState(ECPEnemyState::Attack);
		return;
	}

	GetCharacterMovement()->MaxWalkSpeed = ChaseSpeed;
	if (AAIController* AIController = Cast<AAIController>(GetController()))
	{
		AIController->MoveToActor(PlayerCharacter, AttackRadius * 0.7f);
	}
	AddMovementInput((PlayerCharacter->GetActorLocation() - GetActorLocation()).GetSafeNormal(), 1.0f);
}

void ACPEnemyCharacter::UpdateAttack(ACharacter* PlayerCharacter, float DistanceToEnemy, bool bPlayerInDetection)
{
	if (!bPlayerInDetection && GetWorld()->GetTimeSeconds() - LastPlayerSeenTime > ChaseAfterLostTime)
	{
		SetEnemyState(ECPEnemyState::ReturnToGuard);
		return;
	}

	if (DistanceToEnemy > AttackRadius)
	{
		SetEnemyState(ECPEnemyState::Chase);
		return;
	}

	if (AAIController* AIController = Cast<AAIController>(GetController()))
	{
		AIController->StopMovement();
	}
	AttackPlayer(PlayerCharacter);
}

void ACPEnemyCharacter::UpdateReturnToGuard(ACharacter* PlayerCharacter, bool bPlayerInDetection)
{
	if (bPlayerInDetection)
	{
		SetEnemyState(ECPEnemyState::Chase);
		return;
	}

	if (FVector::DistSquared(GetActorLocation(), GuardLocation) <= FMath::Square(90.0f))
	{
		SetEnemyState(ECPEnemyState::Guard);
		return;
	}

	GetCharacterMovement()->MaxWalkSpeed = ReturnSpeed;
	if (AAIController* AIController = Cast<AAIController>(GetController()))
	{
		AIController->MoveToLocation(GuardLocation, 80.0f);
	}
	AddMovementInput((GuardLocation - GetActorLocation()).GetSafeNormal(), 0.8f);
}

void ACPEnemyCharacter::AttackPlayer(ACharacter* PlayerCharacter)
{
	const float TimeSeconds = GetWorld()->GetTimeSeconds();
	if (TimeSeconds < NextAttackTime)
	{
		return;
	}

	NextAttackTime = TimeSeconds + AttackCooldown;
	PlayAttackVisual();
	UGameplayStatics::ApplyDamage(PlayerCharacter, AttackDamage, GetController(), this, nullptr);
}

void ACPEnemyCharacter::SetEnemyState(ECPEnemyState NewState)
{
	if (EnemyState == NewState)
	{
		return;
	}

	EnemyState = NewState;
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

	if (AttackCueComponent && BaseMaterial)
	{
		UMaterialInstanceDynamic* AttackMaterial = UMaterialInstanceDynamic::Create(BaseMaterial, this);
		if (AttackMaterial)
		{
			const FLinearColor AttackColor(1.0f, 0.85f, 0.04f);
			AttackMaterial->SetVectorParameterValue(TEXT("Color"), AttackColor);
			AttackMaterial->SetVectorParameterValue(TEXT("BaseColor"), AttackColor);
			AttackCueComponent->SetMaterial(0, AttackMaterial);
		}
	}
}

void ACPEnemyCharacter::PlayAttackVisual()
{
	if (AttackAnimation)
	{
		GetMesh()->PlayAnimation(AttackAnimation, false);
	}

	if (AttackCueComponent)
	{
		AttackCueComponent->SetVisibility(true);
		AttackCueComponent->SetHiddenInGame(false);
	}

	GetWorldTimerManager().ClearTimer(AttackVisualTimerHandle);
	GetWorldTimerManager().SetTimer(AttackVisualTimerHandle, this, &ACPEnemyCharacter::ResetAttackVisual, AttackAnimationTime, false);
}

void ACPEnemyCharacter::ResetAttackVisual()
{
	if (AttackCueComponent)
	{
		AttackCueComponent->SetVisibility(false);
		AttackCueComponent->SetHiddenInGame(true);
	}

	if (DefaultAnimInstanceClass)
	{
		GetMesh()->SetAnimationMode(EAnimationMode::AnimationBlueprint);
		GetMesh()->SetAnimInstanceClass(DefaultAnimInstanceClass);
	}
}

void ACPEnemyCharacter::DrawDebugZones() const
{
	if (!bDrawDebugZones || !GetWorld())
	{
		return;
	}

	DrawDebugSphere(GetWorld(), GuardLocation, DetectionRadius, 32, FColor::Red, false, 0.0f, 0, 1.5f);
	DrawDebugSphere(GetWorld(), GetActorLocation(), AttackRadius, 20, FColor::Yellow, false, 0.0f, 0, 1.0f);
	DrawDebugSphere(GetWorld(), GuardLocation, 45.0f, 12, FColor(255, 165, 0), false, 0.0f, 0, 2.0f);
}

void ACPEnemyCharacter::DropSoul()
{
	if (!GetWorld() || SoulReward <= 0)
	{
		return;
	}

	TSubclassOf<ACPPickableActor> DropClass = SoulDropClass;
	if (!DropClass)
	{
		DropClass = ACPPickableActor::StaticClass();
	}
	ACPPickableActor* Soul = GetWorld()->SpawnActor<ACPPickableActor>(
		DropClass,
		GetActorLocation() + FVector(0.0f, 0.0f, 80.0f),
		FRotator::ZeroRotator);

	if (Soul)
	{
		Soul->PickupType = ECPPickupType::Soul;
		Soul->PickupAmount = SoulReward;
		Soul->PickupName = TEXT("Душа");
		Soul->RefreshPickupVisual();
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
	ACPPlayerController* PC = Cast<ACPPlayerController>(UGameplayStatics::GetPlayerController(this, 0));
	DropSoul();

	if (ACPGameState* CourseGameState = GetWorld()->GetGameState<ACPGameState>())
	{
		APlayerState* InstigatorPlayerState = LastDamageInstigator.IsValid() ? LastDamageInstigator->PlayerState : nullptr;
		if (bIsBoss)
		{
			CourseGameState->AddBossKill(InstigatorPlayerState);
			if (PC)
			{
				PC->ShowCourseMessage(TEXT("Босс побежден. Забери душу и открой сундук."), 6.0f);
			}
		}
		else
		{
			CourseGameState->AddEnemyKill(InstigatorPlayerState);
			if (CourseGameState->AreRegularEnemiesDefeated())
			{
				if (PC)
				{
					PC->ShowCourseMessage(TEXT("Победите босса"), 6.0f);
				}
				if (ACPGameMode* CourseGameMode = GetWorld()->GetAuthGameMode<ACPGameMode>())
				{
					CourseGameMode->SpawnBoss();
				}
			}
		}
	}

	Destroy();
}

ACPMeleeEnemyCharacter::ACPMeleeEnemyCharacter()
{
	AttackRadius = 160.0f;
	AttackDamage = 12.0f;
	AttackCooldown = 1.35f;
	DetectionRadius = 850.0f;
	EnemyColor = FLinearColor(1.0f, 0.02f, 0.0f);
	HealthComponent->MaxHealth = 75.0f;
	ChaseSpeed = 380.0f;
	GetCharacterMovement()->MaxWalkSpeed = ChaseSpeed;
}

ACPRangedEnemyCharacter::ACPRangedEnemyCharacter()
{
	AttackRadius = 170.0f;
	AttackDamage = 8.0f;
	AttackCooldown = 1.45f;
	DetectionRadius = 1200.0f;
	EnemyColor = FLinearColor(0.75f, 0.05f, 1.0f);
	HealthComponent->MaxHealth = 75.0f;
	ChaseSpeed = 430.0f;
	GetCharacterMovement()->MaxWalkSpeed = ChaseSpeed;
}

void ACPRangedEnemyCharacter::AttackPlayer(ACharacter* PlayerCharacter)
{
	const float TimeSeconds = GetWorld()->GetTimeSeconds();
	if (TimeSeconds < NextAttackTime)
	{
		return;
	}

	NextAttackTime = TimeSeconds + AttackCooldown;
	PlayAttackVisual();
	UGameplayStatics::ApplyDamage(PlayerCharacter, AttackDamage, GetController(), this, nullptr);

	if (ACPPlayerController* PC = Cast<ACPPlayerController>(UGameplayStatics::GetPlayerController(this, 0)))
	{
		PC->ShowCourseMessage(TEXT("Фиолетовый враг ударил тебя."), 1.5f);
	}
}

ACPBossEnemyCharacter::ACPBossEnemyCharacter()
{
	bIsBoss = true;
	GetCapsuleComponent()->SetCapsuleSize(78.0f, 125.0f);
	AttackRadius = 190.0f;
	AttackDamage = 14.0f;
	AttackCooldown = 1.5f;
	DetectionRadius = 1400.0f;
	EnemyColor = FLinearColor(0.02f, 0.18f, 1.0f);
	HealthComponent->MaxHealth = 150.0f;
	AttackCueComponent->SetRelativeScale3D(FVector(0.2f));
	HealthBarComponent->SetRelativeLocation(FVector(0.0f, 0.0f, 190.0f));
	HealthBarComponent->SetDrawSize(FVector2D(150.0f, 20.0f));
	GetMesh()->SetRelativeScale3D(FVector(1.25f));
	ChaseSpeed = 340.0f;
	GetCharacterMovement()->MaxWalkSpeed = ChaseSpeed;
}
