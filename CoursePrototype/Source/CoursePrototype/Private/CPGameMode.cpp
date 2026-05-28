#include "CPGameMode.h"
#include "CPCharacter.h"
#include "CPCheckpoint.h"
#include "CPChestActor.h"
#include "CPEnemyCharacter.h"
#include "CPEquippableActor.h"
#include "CPFinishZone.h"
#include "CPGameState.h"
#include "CPLevelBlock.h"
#include "CPNPCCharacter.h"
#include "CPPickableActor.h"
#include "CPPlayerController.h"
#include "CPPlayerState.h"
#include "CPQuestDoor.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/SkyLightComponent.h"
#include "Engine/DirectionalLight.h"
#include "Engine/SkyLight.h"
#include "Engine/TargetPoint.h"
#include "Engine/World.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerStart.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"
#include "UObject/ConstructorHelpers.h"

ACPGameMode::ACPGameMode()
{
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnClass(TEXT("/Game/Blueprints/BP_CPCharacter"));
	DefaultPawnClass = ACPCharacter::StaticClass();
	if (PlayerPawnClass.Succeeded())
	{
		DefaultPawnClass = PlayerPawnClass.Class;
	}
	PlayerControllerClass = ACPPlayerController::StaticClass();
	GameStateClass = ACPGameState::StaticClass();
	PlayerStateClass = ACPPlayerState::StaticClass();
}

void ACPGameMode::InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage)
{
	Super::InitGame(MapName, Options, ErrorMessage);
	bStartRequestedFromOptions = UGameplayStatics::ParseOption(Options, TEXT("Started")) == TEXT("1") || UGameplayStatics::HasOption(Options, TEXT("Started"));
	GenerateCourseLevel();
}

void ACPGameMode::BeginPlay()
{
	Super::BeginPlay();
	GenerateCourseLevel();
	ConfigureGameState();
}

void ACPGameMode::HandleStartingNewPlayer_Implementation(APlayerController* NewPlayer)
{
	GenerateCourseLevel();
	Super::HandleStartingNewPlayer_Implementation(NewPlayer);
	ConfigureGameState();
	ApplyStartupState(NewPlayer);
}

void ACPGameMode::SetCheckpoint(AController* Controller, const FTransform& CheckpointTransform)
{
	if (Controller)
	{
		CheckpointTransforms.FindOrAdd(Controller) = CheckpointTransform;
	}
}

void ACPGameMode::HandlePlayerDeath(AController* Controller)
{
	if (!Controller)
	{
		return;
	}

	if (ACPPlayerState* CoursePlayerState = Controller->GetPlayerState<ACPPlayerState>())
	{
		CoursePlayerState->AddDeath();
	}

	if (APawn* Pawn = Controller->GetPawn())
	{
		Controller->UnPossess();
		Pawn->SetLifeSpan(RespawnDelay + 0.5f);
	}

	FTimerDelegate RespawnDelegate;
	RespawnDelegate.BindUObject(this, &ACPGameMode::RespawnController, Controller);

	FTimerHandle RespawnTimerHandle;
	GetWorldTimerManager().SetTimer(RespawnTimerHandle, RespawnDelegate, RespawnDelay, false);
}

void ACPGameMode::RespawnController(AController* Controller)
{
	if (!Controller)
	{
		return;
	}

	if (const FTransform* CheckpointTransform = CheckpointTransforms.Find(Controller))
	{
		RestartPlayerAtTransform(Controller, *CheckpointTransform);
	}
	else
	{
		RestartPlayer(Controller);
	}

	if (ACPPlayerController* PC = Cast<ACPPlayerController>(Controller))
	{
		const ACPGameState* CourseGameState = GetGameState<ACPGameState>();
		if (CourseGameState && CourseGameState->bGameStarted && !CourseGameState->bLevelComplete)
		{
			PC->SetGameplayInputEnabled(true);
		}
		else
		{
			PC->ShowStartScreen();
		}
	}
}

void ACPGameMode::FinishLevel(AController* Controller)
{
	if (ACPGameState* CourseGameState = GetGameState<ACPGameState>())
	{
		if (CourseGameState->bLevelComplete)
		{
			return;
		}
		CourseGameState->MarkLevelComplete();
	}

	if (ACPPlayerController* PC = Cast<ACPPlayerController>(Controller))
	{
		PC->ShowEndMessage();
	}
	else if (ACPPlayerController* FirstPC = Cast<ACPPlayerController>(UGameplayStatics::GetPlayerController(this, 0)))
	{
		FirstPC->ShowEndMessage();
	}

	UGameplayStatics::SetGamePaused(this, true);
}

void ACPGameMode::StartLevel(APlayerController* StartingPlayer)
{
	ConfigureGameState();

	if (ACPGameState* CourseGameState = GetGameState<ACPGameState>())
	{
		CourseGameState->MarkGameStarted();
	}

	UGameplayStatics::SetGamePaused(this, false);

	for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
	{
		if (ACPPlayerController* PC = Cast<ACPPlayerController>(It->Get()))
		{
			PC->HideStartScreen();
			PC->SetGameplayInputEnabled(true);
			PC->ShowCourseMessage(FString::Printf(TEXT("Победи врагов, собери %d души, открой сундук и забери реликвию."), RequiredSoulsToFinish), 7.0f);
		}
	}
}

void ACPGameMode::CheckLevelCompletion(AController* Controller)
{
	const ACPGameState* CourseGameState = GetGameState<ACPGameState>();
	if (CourseGameState && CourseGameState->AreLevelObjectivesComplete())
	{
		FinishLevel(Controller);
	}
}

void ACPGameMode::SpawnBoss()
{
	if (bBossSpawned || !GetWorld())
	{
		return;
	}

	bBossSpawned = true;

	TSubclassOf<ACPBossEnemyCharacter> BossEnemyClass = LoadClass<ACPBossEnemyCharacter>(nullptr, TEXT("/Game/Blueprints/BP_CPBossEnemy.BP_CPBossEnemy_C"));
	if (!BossEnemyClass)
	{
		BossEnemyClass = ACPBossEnemyCharacter::StaticClass();
	}

	GetWorld()->SpawnActor<ACPBossEnemyCharacter>(BossEnemyClass, FVector(2300.0f, -280.0f, 900.0f), FRotator(0.0f, 180.0f, 0.0f));
}

void ACPGameMode::ApplyStartupState(APlayerController* NewPlayer)
{
	ACPPlayerController* PC = Cast<ACPPlayerController>(NewPlayer);
	if (!PC)
	{
		return;
	}

	const ACPGameState* CourseGameState = GetGameState<ACPGameState>();
	if (bStartRequestedFromOptions || (CourseGameState && CourseGameState->bGameStarted))
	{
		StartLevel(PC);
	}
	else
	{
		PC->ShowStartScreen();
	}
}

void ACPGameMode::ConfigureGameState() const
{
	if (ACPGameState* CourseGameState = GetGameState<ACPGameState>())
	{
		CourseGameState->RequiredSouls = RequiredSoulsToFinish;
		CourseGameState->RequiredEnemyKillsBeforeBoss = RequiredRegularEnemiesBeforeBoss;
		CourseGameState->RequiredCollectibles = 0;
	}
}

void ACPGameMode::GenerateCourseLevel()
{
	if (bGeneratedLevel || !GetWorld())
	{
		return;
	}

	bGeneratedLevel = true;

	ADirectionalLight* SunLight = GetWorld()->SpawnActor<ADirectionalLight>(FVector(-250.0f, -300.0f, 900.0f), FRotator(-45.0f, -35.0f, 0.0f));
	if (SunLight && SunLight->GetLightComponent())
	{
		SunLight->GetLightComponent()->SetIntensity(8.0f);
	}

	ASkyLight* SkyLight = GetWorld()->SpawnActor<ASkyLight>(FVector::ZeroVector, FRotator::ZeroRotator);
	if (SkyLight && SkyLight->GetLightComponent())
	{
		SkyLight->GetLightComponent()->SetIntensity(1.5f);
		SkyLight->GetLightComponent()->SetMobility(EComponentMobility::Movable);
		SkyLight->GetLightComponent()->RecaptureSky();
	}

	UStaticMesh* CubeMesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
	UStaticMesh* RampMesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Game/LevelPrototyping/Meshes/SM_Ramp.SM_Ramp"));

	auto SpawnBlock = [this, CubeMesh](const FVector& Location, const FVector& Scale)
	{
		ACPLevelBlock* Block = GetWorld()->SpawnActor<ACPLevelBlock>(Location, FRotator::ZeroRotator);
		if (Block)
		{
			Block->SetMesh(CubeMesh);
			Block->SetActorScale3D(Scale);
		}
		return Block;
	};

	auto SpawnWall = [this, CubeMesh](const FVector& Location, const FVector& Scale)
	{
		ACPLevelBlock* Wall = GetWorld()->SpawnActor<ACPLevelBlock>(Location, FRotator::ZeroRotator);
		if (Wall)
		{
			Wall->SetMesh(CubeMesh);
			Wall->SetActorScale3D(Scale);
		}
		return Wall;
	};

	auto SpawnRamp = [this, RampMesh](const FVector& Location, const FRotator& Rotation, const FVector& Scale)
	{
		ACPLevelBlock* Ramp = GetWorld()->SpawnActor<ACPLevelBlock>(Location, Rotation);
		if (Ramp)
		{
			Ramp->SetMesh(RampMesh);
			Ramp->SetActorScale3D(Scale);
		}
		return Ramp;
	};

	SpawnBlock(FVector(0.0f, 0.0f, -50.0f), FVector(18.0f, 14.0f, 0.5f));
	SpawnBlock(FVector(850.0f, 0.0f, 230.0f), FVector(8.0f, 8.0f, 0.45f));
	SpawnBlock(FVector(1550.0f, 520.0f, 500.0f), FVector(7.0f, 7.0f, 0.45f));
	SpawnBlock(FVector(2300.0f, 0.0f, 780.0f), FVector(8.0f, 8.0f, 0.45f));
	SpawnBlock(FVector(850.0f, -520.0f, 500.0f), FVector(4.0f, 4.0f, 0.45f));
	SpawnBlock(FVector(360.0f, 0.0f, 85.0f), FVector(1.0f, 4.0f, 2.0f));
	SpawnBlock(FVector(1180.0f, 240.0f, 360.0f), FVector(1.0f, 1.0f, 2.2f));
	SpawnBlock(FVector(1980.0f, 240.0f, 640.0f), FVector(1.0f, 1.0f, 2.4f));

	// Низкие борта не дают AI случайно сходить за край платформ.
	SpawnWall(FVector(0.0f, 700.0f, 35.0f), FVector(18.0f, 0.22f, 1.2f));
	SpawnWall(FVector(0.0f, -700.0f, 35.0f), FVector(18.0f, 0.22f, 1.2f));
	SpawnWall(FVector(-900.0f, 0.0f, 35.0f), FVector(0.22f, 14.0f, 1.2f));
	SpawnWall(FVector(900.0f, 500.0f, 35.0f), FVector(0.22f, 4.0f, 1.2f));
	SpawnWall(FVector(900.0f, -500.0f, 35.0f), FVector(0.22f, 4.0f, 1.2f));

	SpawnWall(FVector(850.0f, 400.0f, 312.0f), FVector(8.0f, 0.22f, 1.2f));
	SpawnWall(FVector(850.0f, -400.0f, 312.0f), FVector(8.0f, 0.22f, 1.2f));
	SpawnWall(FVector(450.0f, 300.0f, 312.0f), FVector(0.22f, 2.0f, 1.2f));
	SpawnWall(FVector(450.0f, -300.0f, 312.0f), FVector(0.22f, 2.0f, 1.2f));
	SpawnWall(FVector(1250.0f, -230.0f, 312.0f), FVector(0.22f, 3.4f, 1.2f));

	SpawnWall(FVector(1550.0f, 870.0f, 582.0f), FVector(7.0f, 0.22f, 1.2f));
	SpawnWall(FVector(1550.0f, 170.0f, 582.0f), FVector(7.0f, 0.22f, 1.2f));
	SpawnWall(FVector(1200.0f, 520.0f, 582.0f), FVector(0.22f, 7.0f, 1.2f));
	SpawnWall(FVector(1900.0f, 735.0f, 582.0f), FVector(0.22f, 2.7f, 1.2f));
	SpawnWall(FVector(1900.0f, 335.0f, 582.0f), FVector(0.22f, 1.9f, 1.2f));

	SpawnWall(FVector(2300.0f, 400.0f, 862.0f), FVector(8.0f, 0.22f, 1.2f));
	SpawnWall(FVector(2300.0f, -400.0f, 862.0f), FVector(8.0f, 0.22f, 1.2f));
	SpawnWall(FVector(2700.0f, 0.0f, 862.0f), FVector(0.22f, 8.0f, 1.2f));
	SpawnWall(FVector(1900.0f, 300.0f, 862.0f), FVector(0.22f, 2.0f, 1.2f));
	SpawnWall(FVector(1900.0f, -300.0f, 862.0f), FVector(0.22f, 2.0f, 1.2f));

	SpawnWall(FVector(850.0f, -320.0f, 582.0f), FVector(4.0f, 0.22f, 1.2f));
	SpawnWall(FVector(850.0f, -720.0f, 582.0f), FVector(4.0f, 0.22f, 1.2f));
	SpawnWall(FVector(650.0f, -520.0f, 582.0f), FVector(0.22f, 4.0f, 1.2f));
	SpawnWall(FVector(1050.0f, -520.0f, 582.0f), FVector(0.22f, 4.0f, 1.2f));

	SpawnRamp(FVector(430.0f, 0.0f, 90.0f), FRotator(0.0f, 0.0f, 0.0f), FVector(6.0f, 3.0f, 2.0f));
	SpawnRamp(FVector(1180.0f, 280.0f, 360.0f), FRotator(0.0f, 35.0f, 0.0f), FVector(5.5f, 3.0f, 2.0f));
	SpawnRamp(FVector(1930.0f, 260.0f, 640.0f), FRotator(0.0f, -35.0f, 0.0f), FVector(5.5f, 3.0f, 2.0f));

	GetWorld()->SpawnActor<APlayerStart>(FVector(-600.0f, -250.0f, 120.0f), FRotator(0.0f, 45.0f, 0.0f));
	GetWorld()->SpawnActor<APlayerStart>(FVector(850.0f, -220.0f, 340.0f), FRotator::ZeroRotator);
	GetWorld()->SpawnActor<APlayerStart>(FVector(1550.0f, 320.0f, 610.0f), FRotator::ZeroRotator);

	GetWorld()->SpawnActor<ACPCheckpoint>(FVector(850.0f, -260.0f, 350.0f), FRotator::ZeroRotator);
	GetWorld()->SpawnActor<ACPCheckpoint>(FVector(1550.0f, 300.0f, 620.0f), FRotator::ZeroRotator);

	auto SpawnPickup = [this](const FVector& Location, ECPPickupType PickupType, int32 Amount = 1, FString Name = TEXT("Предмет"))
	{
		ACPPickableActor* Pickup = GetWorld()->SpawnActor<ACPPickableActor>(Location, FRotator::ZeroRotator);
		if (Pickup)
		{
			Pickup->PickupType = PickupType;
			Pickup->PickupAmount = Amount;
			Pickup->PickupName = Name;
			Pickup->RefreshPickupVisual();
		}
		return Pickup;
	};

	SpawnPickup(FVector(-300.0f, 200.0f, 80.0f), ECPPickupType::Resource, 1, TEXT("Руда"));
	SpawnPickup(FVector(850.0f, 260.0f, 350.0f), ECPPickupType::Resource, 1, TEXT("Руда"));
	SpawnPickup(FVector(1550.0f, 620.0f, 620.0f), ECPPickupType::Item, 1, TEXT("Записка"));
	SpawnPickup(FVector(1450.0f, 250.0f, 620.0f), ECPPickupType::Key);
	SpawnPickup(FVector(-520.0f, -160.0f, 80.0f), ECPPickupType::Health);
	SpawnPickup(FVector(900.0f, -520.0f, 620.0f), ECPPickupType::Health);
	SpawnPickup(FVector(1450.0f, 120.0f, 620.0f), ECPPickupType::Health);
	SpawnPickup(FVector(2200.0f, -260.0f, 900.0f), ECPPickupType::Health);

	auto SpawnEquipable = [this](const FVector& Location, ECPEquippableType Type, const FString& Name, float WeaponDamage)
	{
		ACPEquippableActor* Equipable = GetWorld()->SpawnActor<ACPEquippableActor>(Location, FRotator::ZeroRotator);
		if (Equipable)
		{
			Equipable->EquipableType = Type;
			Equipable->EquipableName = Name;
			Equipable->WeaponDamage = WeaponDamage;
		}
		return Equipable;
	};

	SpawnEquipable(FVector(-120.0f, -300.0f, 85.0f), ECPEquippableType::Weapon, TEXT("Учебный меч"), 32.0f);
	SpawnEquipable(FVector(980.0f, -420.0f, 620.0f), ECPEquippableType::Equipment, TEXT("Легкая броня"), 0.0f);
	SpawnEquipable(FVector(1500.0f, 420.0f, 620.0f), ECPEquippableType::Usable, TEXT("Малое зелье"), 0.0f);

	auto SpawnPatrolPoint = [this](const FVector& Location)
	{
		ATargetPoint* PatrolPoint = GetWorld()->SpawnActor<ATargetPoint>(Location, FRotator::ZeroRotator);
		if (PatrolPoint)
		{
			PatrolPoint->Tags.AddUnique(TEXT("NPCPatrol"));
		}
		return PatrolPoint;
	};

	ATargetPoint* NPCPatrolPointA = SpawnPatrolPoint(FVector(620.0f, -280.0f, 350.0f));
	ATargetPoint* NPCPatrolPointB = SpawnPatrolPoint(FVector(1080.0f, -280.0f, 350.0f));
	ATargetPoint* NPCPatrolPointC = SpawnPatrolPoint(FVector(1080.0f, 260.0f, 350.0f));
	ATargetPoint* NPCPatrolPointD = SpawnPatrolPoint(FVector(620.0f, 260.0f, 350.0f));

	TSubclassOf<ACPNPCCharacter> NPCClass = LoadClass<ACPNPCCharacter>(nullptr, TEXT("/Game/Blueprints/BP_CPNPC.BP_CPNPC_C"));
	if (!NPCClass)
	{
		NPCClass = ACPNPCCharacter::StaticClass();
	}

	// Мирный NPC стоит на второй платформе, чтобы не путаться со стартом игрока.
	ACPNPCCharacter* FriendlyNPC = GetWorld()->SpawnActor<ACPNPCCharacter>(NPCClass, FVector(620.0f, -280.0f, 350.0f), FRotator(0.0f, 45.0f, 0.0f));
	if (FriendlyNPC)
	{
		FriendlyNPC->PatrolPoints = {NPCPatrolPointA, NPCPatrolPointB, NPCPatrolPointC, NPCPatrolPointD};
		FriendlyNPC->InteractionDistance = 260.0f;
		FriendlyNPC->ResumePatrolDistance = 460.0f;
		FriendlyNPC->PatrolSpeed = 210.0f;
		FriendlyNPC->ReturnSpeed = 260.0f;
	}

	if (ACPQuestDoor* Door = GetWorld()->SpawnActor<ACPQuestDoor>(FVector(2050.0f, 80.0f, 900.0f), FRotator(0.0f, 90.0f, 0.0f)))
	{
		Door->bRequireCollectibles = false;
	}
	if (ACPChestActor* Chest = GetWorld()->SpawnActor<ACPChestActor>(FVector(2440.0f, 260.0f, 900.0f), FRotator(0.0f, 180.0f, 0.0f)))
	{
		Chest->RequiredSouls = RequiredSoulsToFinish;
	}
	GetWorld()->SpawnActor<ACPFinishZone>(FVector(2450.0f, 0.0f, 900.0f), FRotator::ZeroRotator);

	TSubclassOf<ACPMeleeEnemyCharacter> MeleeEnemyClass = LoadClass<ACPMeleeEnemyCharacter>(nullptr, TEXT("/Game/Blueprints/BP_CPMeleeEnemy.BP_CPMeleeEnemy_C"));
	if (!MeleeEnemyClass)
	{
		MeleeEnemyClass = ACPMeleeEnemyCharacter::StaticClass();
	}

	TSubclassOf<ACPRangedEnemyCharacter> RangedEnemyClass = LoadClass<ACPRangedEnemyCharacter>(nullptr, TEXT("/Game/Blueprints/BP_CPRangedEnemy.BP_CPRangedEnemy_C"));
	if (!RangedEnemyClass)
	{
		RangedEnemyClass = ACPRangedEnemyCharacter::StaticClass();
	}

	GetWorld()->SpawnActor<ACPMeleeEnemyCharacter>(MeleeEnemyClass, FVector(820.0f, 420.0f, 350.0f), FRotator(0.0f, -90.0f, 0.0f));
	GetWorld()->SpawnActor<ACPRangedEnemyCharacter>(RangedEnemyClass, FVector(1640.0f, 720.0f, 620.0f), FRotator(0.0f, -90.0f, 0.0f));
}
