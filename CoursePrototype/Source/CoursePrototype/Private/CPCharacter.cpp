#include "CPCharacter.h"
#include "CPGameMode.h"
#include "CPEnemyCharacter.h"
#include "CPHealthComponent.h"
#include "CPInteractableActor.h"
#include "CPInventoryComponent.h"
#include "CPNPCCharacter.h"
#include "CPPlayerController.h"
#include "CPPlayerState.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimSequence.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/OverlapResult.h"
#include "Engine/SkeletalMesh.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"
#include "TimerManager.h"
#include "UObject/ConstructorHelpers.h"

ACPCharacter::ACPCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	GetCapsuleComponent()->InitCapsuleSize(42.0f, 96.0f);
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f);
	GetCharacterMovement()->JumpZVelocity = 700.0f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.0f;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 420.0f;
	CameraBoom->bUsePawnControlRotation = true;

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	HealthComponent = CreateDefaultSubobject<UCPHealthComponent>(TEXT("HealthComponent"));
	InventoryComponent = CreateDefaultSubobject<UCPInventoryComponent>(TEXT("InventoryComponent"));

	AttackCueComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("AttackCueComponent"));
	AttackCueComponent->SetupAttachment(GetMesh());
	AttackCueComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	AttackCueComponent->SetHiddenInGame(true);
	AttackCueComponent->SetVisibility(false);
	AttackCueComponent->SetRelativeLocation(FVector(8.0f, 0.0f, 0.0f));
	AttackCueComponent->SetRelativeScale3D(FVector(0.12f));

	static ConstructorHelpers::FObjectFinder<UStaticMesh> AttackCueMesh(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	if (AttackCueMesh.Succeeded())
	{
		AttackCueComponent->SetStaticMesh(AttackCueMesh.Object);
	}

	static ConstructorHelpers::FObjectFinder<USkeletalMesh> KnightMesh(TEXT("/Game/Art/Adventurers/Characters/Knight1.Knight1"));
	if (KnightMesh.Succeeded())
	{
		GetMesh()->SetSkeletalMesh(KnightMesh.Object);
		GetMesh()->SetRelativeLocation(FVector(0.0f, 0.0f, -92.0f));
		GetMesh()->SetRelativeRotation(FRotator(0.0f, -90.0f, 0.0f));
		GetMesh()->SetRelativeScale3D(FVector(1.0f));
		AttackCueComponent->SetupAttachment(GetMesh(), TEXT("hand.r"));
	}
	else
	{
		static ConstructorHelpers::FObjectFinder<USkeletalMesh> MeshAsset(TEXT("/Game/Characters/Mannequins/Meshes/SKM_Quinn_Simple.SKM_Quinn_Simple"));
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

		static ConstructorHelpers::FObjectFinder<UAnimSequence> AttackAnimationAsset(TEXT("/Game/Characters/Mannequins/Anims/Unarmed/Attack/MM_Attack_01.MM_Attack_01"));
		if (AttackAnimationAsset.Succeeded())
		{
			AttackAnimation = AttackAnimationAsset.Object;
		}
	}
}

void ACPCharacter::BeginPlay()
{
	Super::BeginPlay();
	AttackDamage = UnarmedAttackDamage;
	HealthComponent->OnDeath.AddDynamic(this, &ACPCharacter::HandleDeath);

	if (!DefaultAnimInstanceClass && GetMesh()->GetAnimInstance())
	{
		DefaultAnimInstanceClass = GetMesh()->GetAnimInstance()->GetClass();
	}

	UMaterialInterface* BaseMaterial = LoadObject<UMaterialInterface>(nullptr, TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
	if (BaseMaterial && AttackCueComponent)
	{
		UMaterialInstanceDynamic* DynamicMaterial = UMaterialInstanceDynamic::Create(BaseMaterial, this);
		if (DynamicMaterial)
		{
			DynamicMaterial->SetVectorParameterValue(TEXT("Color"), FLinearColor(1.0f, 0.82f, 0.05f));
			DynamicMaterial->SetVectorParameterValue(TEXT("BaseColor"), FLinearColor(1.0f, 0.82f, 0.05f));
			AttackCueComponent->SetMaterial(0, DynamicMaterial);
		}
	}
}

void ACPCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (HealthComponent->bIsDead)
	{
		return;
	}

	if (ACPPlayerState* CoursePlayerState = GetPlayerState<ACPPlayerState>())
	{
		CoursePlayerState->SetCurrentHealth(HealthComponent->Health);
	}

	if (GetActorLocation().Z <= FallDeathZ)
	{
		if (ACPPlayerController* PC = Cast<ACPPlayerController>(GetController()))
		{
			PC->ShowCourseMessage(TEXT("Падение. Респавн через 2 секунды."), 2.0f);
		}
		HealthComponent->ApplyHealthChange(-HealthComponent->MaxHealth, this);
		return;
	}

	if (GetCharacterMovement()->IsFalling())
	{
		const float DownSpeed = FMath::Abs(FMath::Min(GetVelocity().Z, 0.0f));
		LastFallSpeed = FMath::Max(LastFallSpeed, DownSpeed);
	}
}

void ACPCharacter::Landed(const FHitResult& Hit)
{
	Super::Landed(Hit);

	if (HealthComponent->bIsDead)
	{
		LastFallSpeed = 0.0f;
		return;
	}

	if (LastFallSpeed >= FatalFallSpeed)
	{
		if (ACPPlayerController* PC = Cast<ACPPlayerController>(GetController()))
		{
			PC->ShowCourseMessage(TEXT("Смертельное падение. Респавн через 2 секунды."), 2.0f);
		}
		HealthComponent->ApplyHealthChange(-HealthComponent->MaxHealth, this);
	}
	else if (LastFallSpeed >= DamagingFallSpeed)
	{
		const float Alpha = FMath::Clamp((LastFallSpeed - DamagingFallSpeed) / (FatalFallSpeed - DamagingFallSpeed), 0.0f, 1.0f);
		const float FallDamage = FMath::Lerp(20.0f, 80.0f, Alpha);
		HealthComponent->ApplyHealthChange(-FallDamage, this);

		if (ACPPlayerController* PC = Cast<ACPPlayerController>(GetController()))
		{
			PC->ShowCourseMessage(FString::Printf(TEXT("Урон от падения: %.0f"), FallDamage), 1.5f);
		}
	}

	LastFallSpeed = 0.0f;
}

void ACPCharacter::Interact()
{
	TArray<FOverlapResult> Results;
	FCollisionObjectQueryParams ObjectParams;
	ObjectParams.AddObjectTypesToQuery(ECC_WorldDynamic);
	ObjectParams.AddObjectTypesToQuery(ECC_Pawn);

	FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(CPInteract), false, this);
	GetWorld()->OverlapMultiByObjectType(
		Results,
		GetActorLocation(),
		FQuat::Identity,
		ObjectParams,
		FCollisionShape::MakeSphere(InteractionRadius),
		QueryParams);

	AActor* BestActor = nullptr;
	float BestDistanceSq = TNumericLimits<float>::Max();

	for (const FOverlapResult& Result : Results)
	{
		AActor* Candidate = Result.GetActor();
		if (!Candidate || Candidate == this)
		{
			continue;
		}

		const bool bCanInteract = Candidate->IsA<ACPInteractableActor>() || Candidate->IsA<ACPNPCCharacter>();
		if (!bCanInteract)
		{
			continue;
		}

		const float DistanceSq = FVector::DistSquared(GetActorLocation(), Candidate->GetActorLocation());
		if (DistanceSq < BestDistanceSq)
		{
			BestDistanceSq = DistanceSq;
			BestActor = Candidate;
		}
	}

	if (ACPInteractableActor* Interactable = Cast<ACPInteractableActor>(BestActor))
	{
		Interactable->Interact(this);
		return;
	}

	if (ACPNPCCharacter* NPC = Cast<ACPNPCCharacter>(BestActor))
	{
		NPC->Interact(this);
		return;
	}

	if (ACPPlayerController* PC = Cast<ACPPlayerController>(GetController()))
	{
		PC->ShowCourseMessage(TEXT("Рядом нет объекта для действия."));
	}
}

void ACPCharacter::Attack()
{
	if (HealthComponent->bIsDead)
	{
		return;
	}

	PlayAttackVisual();

	const FVector PunchLocation = AttackCueComponent ? AttackCueComponent->GetComponentLocation() : GetActorLocation() + GetActorForwardVector() * 60.0f + FVector(0.0f, 0.0f, 55.0f);
	const FVector DamageLocation = PunchLocation + GetActorForwardVector() * 35.0f;
	auto ApplyAttackDamage = [this](ACPEnemyCharacter* Enemy) -> bool
	{
		if (!Enemy || !Enemy->HealthComponent || Enemy->HealthComponent->bIsDead)
		{
			return false;
		}

		UGameplayStatics::ApplyDamage(Enemy, AttackDamage, GetController(), this, nullptr);
		UE_LOG(LogTemp, Log, TEXT("Player attack hit enemy %s for %.1f damage"), *Enemy->GetName(), AttackDamage);
		if (ACPPlayerController* PC = Cast<ACPPlayerController>(GetController()))
		{
			PC->ShowCourseMessage(Enemy->bIsBoss ? TEXT("Атака попала по боссу.") : TEXT("Атака попала по врагу."), 1.5f);
		}
		return true;
	};

	TArray<FOverlapResult> Hits;
	FCollisionQueryParams Params(SCENE_QUERY_STAT(CPAttack), false, this);
	GetWorld()->OverlapMultiByChannel(Hits, DamageLocation, FQuat::Identity, ECC_Pawn, FCollisionShape::MakeSphere(AttackRange), Params);

	ACPEnemyCharacter* BestOverlapEnemy = nullptr;
	float BestOverlapDistanceSq = TNumericLimits<float>::Max();
	for (const FOverlapResult& Hit : Hits)
	{
		ACPEnemyCharacter* Enemy = Cast<ACPEnemyCharacter>(Hit.GetActor());
		if (!Enemy || !Enemy->HealthComponent || Enemy->HealthComponent->bIsDead)
		{
			continue;
		}

		const float DistanceSq = FVector::DistSquared(DamageLocation, Enemy->GetActorLocation());
		if (DistanceSq < BestOverlapDistanceSq)
		{
			BestOverlapDistanceSq = DistanceSq;
			BestOverlapEnemy = Enemy;
		}
	}

	if (ApplyAttackDamage(BestOverlapEnemy))
	{
		return;
	}

	ACPEnemyCharacter* BestForwardEnemy = nullptr;
	float BestForwardDistanceSq = TNumericLimits<float>::Max();
	TArray<AActor*> EnemyActors;
	UGameplayStatics::GetAllActorsOfClass(this, ACPEnemyCharacter::StaticClass(), EnemyActors);
	for (AActor* EnemyActor : EnemyActors)
	{
		ACPEnemyCharacter* Enemy = Cast<ACPEnemyCharacter>(EnemyActor);
		if (!Enemy || !Enemy->HealthComponent || Enemy->HealthComponent->bIsDead)
		{
			continue;
		}

		const FVector DirectionToEnemy = (Enemy->GetActorLocation() - GetActorLocation()).GetSafeNormal();
		const float FacingDot = FVector::DotProduct(GetActorForwardVector(), DirectionToEnemy);
		const FVector EnemyHitLocation = Enemy->GetActorLocation() + FVector(0.0f, 0.0f, Enemy->bIsBoss ? 70.0f : 55.0f);
		const float HitDistance = AttackRange + (Enemy->bIsBoss ? 170.0f : 95.0f);
		const float DistanceSq = FVector::DistSquared(DamageLocation, EnemyHitLocation);
		if (FacingDot > 0.15f && DistanceSq <= FMath::Square(HitDistance) && DistanceSq < BestForwardDistanceSq)
		{
			BestForwardDistanceSq = DistanceSq;
			BestForwardEnemy = Enemy;
		}
	}

	if (ApplyAttackDamage(BestForwardEnemy))
	{
		return;
	}
}

void ACPCharacter::EquipWeapon(const FString& WeaponName, float NewAttackDamage)
{
	AttackDamage = FMath::Max(NewAttackDamage, UnarmedAttackDamage);
	InventoryComponent->EquipWeapon(WeaponName);

	if (ACPPlayerState* CoursePlayerState = GetPlayerState<ACPPlayerState>())
	{
		CoursePlayerState->SetEquippedWeapon(WeaponName);
	}
}

void ACPCharacter::PlayAttackVisual()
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
	GetWorldTimerManager().SetTimer(AttackVisualTimerHandle, this, &ACPCharacter::ResetAttackVisual, AttackAnimationTime, false);
}

void ACPCharacter::ResetAttackVisual()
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

float ACPCharacter::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	HealthComponent->ApplyHealthChange(-DamageAmount, DamageCauser);
	return DamageAmount;
}

void ACPCharacter::HandleDeath(AActor* DeadActor)
{
	GetCharacterMovement()->DisableMovement();
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	if (ACPGameMode* CourseGameMode = GetWorld()->GetAuthGameMode<ACPGameMode>())
	{
		CourseGameMode->HandlePlayerDeath(GetController());
	}
}
