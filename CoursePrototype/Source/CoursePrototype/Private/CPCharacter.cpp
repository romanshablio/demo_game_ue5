#include "CPCharacter.h"
#include "CPGameMode.h"
#include "CPHealthComponent.h"
#include "CPInteractableActor.h"
#include "CPInventoryComponent.h"
#include "CPNPCCharacter.h"
#include "CPPlayerController.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/OverlapResult.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Kismet/GameplayStatics.h"
#include "UObject/ConstructorHelpers.h"

ACPCharacter::ACPCharacter()
{
	PrimaryActorTick.bCanEverTick = false;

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

	static ConstructorHelpers::FObjectFinder<USkeletalMesh> MeshAsset(TEXT("/Game/Characters/Mannequins/Meshes/SKM_Quinn_Simple.SKM_Quinn_Simple"));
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

void ACPCharacter::BeginPlay()
{
	Super::BeginPlay();
	HealthComponent->OnDeath.AddDynamic(this, &ACPCharacter::HandleDeath);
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
	const FVector Start = GetActorLocation() + FVector(0.0f, 0.0f, 40.0f) + GetActorForwardVector() * 60.0f;
	const FVector End = Start + GetActorForwardVector() * AttackRange;

	TArray<FHitResult> Hits;
	FCollisionQueryParams Params(SCENE_QUERY_STAT(CPAttack), false, this);
	GetWorld()->SweepMultiByChannel(Hits, Start, End, FQuat::Identity, ECC_Pawn, FCollisionShape::MakeSphere(75.0f), Params);

	for (const FHitResult& Hit : Hits)
	{
		AActor* HitActor = Hit.GetActor();
		if (HitActor && HitActor != this)
		{
			UGameplayStatics::ApplyDamage(HitActor, AttackDamage, GetController(), this, nullptr);
			if (ACPPlayerController* PC = Cast<ACPPlayerController>(GetController()))
			{
				PC->ShowCourseMessage(TEXT("Атака попала по цели."), 1.5f);
			}
			return;
		}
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
