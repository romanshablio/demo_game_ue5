#include "CPEnemyCharacter.h"
#include "CPEnemyHealthWidget.h"
#include "CPGameMode.h"
#include "CPGameState.h"
#include "CPHealthComponent.h"
#include "CPPlayerController.h"
#include "AIController.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimSequence.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/WidgetComponent.h"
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
	GetCharacterMovement()->MaxWalkSpeed = 340.0f;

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
	AttackCueComponent->SetupAttachment(GetMesh(), TEXT("hand_r"));
	AttackCueComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	AttackCueComponent->SetHiddenInGame(true);
	AttackCueComponent->SetVisibility(false);
	AttackCueComponent->SetRelativeLocation(FVector(8.0f, 0.0f, 0.0f));
	AttackCueComponent->SetRelativeScale3D(FVector(0.12f));

	if (MarkerMesh.Succeeded())
	{
		AttackCueComponent->SetStaticMesh(MarkerMesh.Object);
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
		DefaultAnimInstanceClass = AnimClass.Class;
	}

	static ConstructorHelpers::FObjectFinder<UAnimSequence> AttackAnimationAsset(TEXT("/Game/Characters/Mannequins/Anims/Unarmed/Attack/MM_Attack_02.MM_Attack_02"));
	if (AttackAnimationAsset.Succeeded())
	{
		AttackAnimation = AttackAnimationAsset.Object;
	}
}

void ACPEnemyCharacter::BeginPlay()
{
	Super::BeginPlay();
	GuardLocation = GetActorLocation();
	HealthComponent->OnDeath.AddDynamic(this, &ACPEnemyCharacter::HandleDeath);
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
	PlayAttackVisual();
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

float ACPEnemyCharacter::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	LastDamageInstigator = EventInstigator;
	HealthComponent->ApplyHealthChange(-DamageAmount, DamageCauser);
	return DamageAmount;
}

void ACPEnemyCharacter::HandleDeath(AActor* DeadActor)
{
	ACPPlayerController* PC = Cast<ACPPlayerController>(UGameplayStatics::GetPlayerController(this, 0));

	if (ACPGameState* CourseGameState = GetWorld()->GetGameState<ACPGameState>())
	{
		APlayerState* InstigatorPlayerState = LastDamageInstigator.IsValid() ? LastDamageInstigator->PlayerState : nullptr;
		if (bIsBoss)
		{
			CourseGameState->AddBossKill(InstigatorPlayerState);
			CourseGameState->MarkLevelComplete();
			if (ACPGameMode* CourseGameMode = GetWorld()->GetAuthGameMode<ACPGameMode>())
			{
				CourseGameMode->FinishLevel(PC);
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
	AttackRange = 160.0f;
	AttackDamage = 12.0f;
	AttackCooldown = 1.35f;
	GuardRadius = 850.0f;
	EnemyColor = FLinearColor(1.0f, 0.02f, 0.0f);
	HealthComponent->MaxHealth = 75.0f;
	GetCharacterMovement()->MaxWalkSpeed = 380.0f;
}

ACPRangedEnemyCharacter::ACPRangedEnemyCharacter()
{
	AttackRange = 170.0f;
	AttackDamage = 8.0f;
	AttackCooldown = 1.45f;
	GuardRadius = 1200.0f;
	EnemyColor = FLinearColor(0.75f, 0.05f, 1.0f);
	HealthComponent->MaxHealth = 75.0f;
	GetCharacterMovement()->MaxWalkSpeed = 430.0f;
}

void ACPRangedEnemyCharacter::UpdateCombat(ACharacter* PlayerCharacter, float Distance)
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
	AttackRange = 190.0f;
	AttackDamage = 14.0f;
	AttackCooldown = 1.5f;
	GuardRadius = 1400.0f;
	EnemyColor = FLinearColor(0.02f, 0.18f, 1.0f);
	HealthComponent->MaxHealth = 150.0f;
	AttackCueComponent->SetRelativeScale3D(FVector(0.2f));
	HealthBarComponent->SetRelativeLocation(FVector(0.0f, 0.0f, 190.0f));
	HealthBarComponent->SetDrawSize(FVector2D(150.0f, 20.0f));
	GetMesh()->SetRelativeScale3D(FVector(1.25f));
	GetCharacterMovement()->MaxWalkSpeed = 340.0f;
}
