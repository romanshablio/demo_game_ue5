#include "CPPlayerController.h"
#include "CPCharacter.h"
#include "CPEndScreenWidget.h"
#include "CPGameState.h"
#include "CPHUDWidget.h"
#include "CPStartWidget.h"
#include "CPStatsWidget.h"
#include "Blueprint/UserWidget.h"
#include "Engine/Engine.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"

void ACPPlayerController::BeginPlay()
{
	Super::BeginPlay();
	SetShowMouseCursor(false);
	SetInputMode(FInputModeGameOnly());

	HUDWidget = CreateWidget<UCPHUDWidget>(this, UCPHUDWidget::StaticClass());
	if (HUDWidget)
	{
		HUDWidget->AddToViewport(5);
	}
	const ACPGameState* CourseGameState = GetWorld() ? GetWorld()->GetGameState<ACPGameState>() : nullptr;
	SetGameplayInputEnabled(CourseGameState && CourseGameState->bGameStarted && !CourseGameState->bLevelComplete);
}

void ACPPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	InputComponent->BindAxis(TEXT("MoveForward"), this, &ACPPlayerController::MoveForward);
	InputComponent->BindAxis(TEXT("MoveRight"), this, &ACPPlayerController::MoveRight);
	InputComponent->BindAxis(TEXT("Turn"), this, &ACPPlayerController::Turn);
	InputComponent->BindAxis(TEXT("LookUp"), this, &ACPPlayerController::LookUp);
	InputComponent->BindAction(TEXT("Jump"), IE_Pressed, this, &ACPPlayerController::StartJump);
	InputComponent->BindAction(TEXT("Jump"), IE_Released, this, &ACPPlayerController::StopJump);
	InputComponent->BindAction(TEXT("Interact"), IE_Pressed, this, &ACPPlayerController::Interact);
	InputComponent->BindAction(TEXT("Attack"), IE_Pressed, this, &ACPPlayerController::Attack);
	InputComponent->BindAction(TEXT("Stats"), IE_Pressed, this, &ACPPlayerController::ToggleStats);
}

void ACPPlayerController::MoveForward(float Value)
{
	if (!CanProcessGameplayInput() || FMath::IsNearlyZero(Value) || !GetPawn())
	{
		return;
	}

	const FRotator Rotation(0.0f, GetControlRotation().Yaw, 0.0f);
	GetPawn()->AddMovementInput(FRotationMatrix(Rotation).GetUnitAxis(EAxis::X), Value);
}

void ACPPlayerController::MoveRight(float Value)
{
	if (!CanProcessGameplayInput() || FMath::IsNearlyZero(Value) || !GetPawn())
	{
		return;
	}

	const FRotator Rotation(0.0f, GetControlRotation().Yaw, 0.0f);
	GetPawn()->AddMovementInput(FRotationMatrix(Rotation).GetUnitAxis(EAxis::Y), Value);
}

void ACPPlayerController::Turn(float Value)
{
	if (!CanProcessGameplayInput())
	{
		return;
	}

	AddYawInput(Value);
}

void ACPPlayerController::LookUp(float Value)
{
	if (!CanProcessGameplayInput())
	{
		return;
	}

	AddPitchInput(Value);
}

void ACPPlayerController::StartJump()
{
	if (!CanProcessGameplayInput())
	{
		return;
	}

	if (ACharacter* PlayerCharacter = Cast<ACharacter>(GetPawn()))
	{
		PlayerCharacter->Jump();
	}
}

void ACPPlayerController::StopJump()
{
	if (!CanProcessGameplayInput())
	{
		return;
	}

	if (ACharacter* PlayerCharacter = Cast<ACharacter>(GetPawn()))
	{
		PlayerCharacter->StopJumping();
	}
}

void ACPPlayerController::Interact()
{
	if (!CanProcessGameplayInput())
	{
		return;
	}

	if (ACPCharacter* PlayerCharacter = Cast<ACPCharacter>(GetPawn()))
	{
		PlayerCharacter->Interact();
	}
}

void ACPPlayerController::Attack()
{
	if (!CanProcessGameplayInput())
	{
		return;
	}

	if (ACPCharacter* PlayerCharacter = Cast<ACPCharacter>(GetPawn()))
	{
		PlayerCharacter->Attack();
	}
}

void ACPPlayerController::ToggleStats()
{
	if (!CanProcessGameplayInput())
	{
		return;
	}

	if (StatsWidget && StatsWidget->IsInViewport())
	{
		StatsWidget->RemoveFromParent();
		SetShowMouseCursor(false);
		return;
	}

	if (!StatsWidget)
	{
		StatsWidget = CreateWidget<UCPStatsWidget>(this, UCPStatsWidget::StaticClass());
	}

	if (StatsWidget)
	{
		StatsWidget->AddToViewport(20);
	}
}

void ACPPlayerController::ShowCourseMessage(const FString& Message, float Duration)
{
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, Duration, FColor::Green, Message);
	}
}

void ACPPlayerController::ShowEndMessage()
{
	ShowCourseMessage(TEXT("Level Complete"), 10.0f);
	SetGameplayInputEnabled(false);
	HideStartScreen();

	if (!EndScreenWidget)
	{
		EndScreenWidget = CreateWidget<UCPEndScreenWidget>(this, UCPEndScreenWidget::StaticClass());
	}

	if (EndScreenWidget && !EndScreenWidget->IsInViewport())
	{
		EndScreenWidget->AddToViewport(50);
	}

	SetShowMouseCursor(true);
	FInputModeUIOnly InputMode;
	SetInputMode(InputMode);
}

void ACPPlayerController::SetGameplayInputEnabled(bool bEnabled)
{
	bGameplayInputEnabled = bEnabled;
	SetIgnoreMoveInput(!bEnabled);
	SetIgnoreLookInput(!bEnabled);

	if (ACharacter* PlayerCharacter = Cast<ACharacter>(GetPawn()))
	{
		if (UCharacterMovementComponent* Movement = PlayerCharacter->GetCharacterMovement())
		{
			if (bEnabled)
			{
				Movement->SetMovementMode(MOVE_Walking);
			}
			else
			{
				Movement->StopMovementImmediately();
			}
		}
	}

	if (bEnabled)
	{
		SetShowMouseCursor(false);
		SetInputMode(FInputModeGameOnly());
	}
}

void ACPPlayerController::ShowStartScreen()
{
	if (!StartWidget)
	{
		StartWidget = CreateWidget<UCPStartWidget>(this, UCPStartWidget::StaticClass());
	}

	if (StartWidget && !StartWidget->IsInViewport())
	{
		StartWidget->AddToViewport(40);
	}

	SetGameplayInputEnabled(false);
	SetShowMouseCursor(true);
	FInputModeUIOnly InputMode;
	SetInputMode(InputMode);
}

void ACPPlayerController::HideStartScreen()
{
	if (StartWidget && StartWidget->IsInViewport())
	{
		StartWidget->RemoveFromParent();
	}
}

bool ACPPlayerController::CanProcessGameplayInput() const
{
	return bGameplayInputEnabled && !UGameplayStatics::IsGamePaused(this);
}
