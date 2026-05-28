#include "CPPlayerController.h"
#include "CPCharacter.h"
#include "CPHUDWidget.h"
#include "CPStatsWidget.h"
#include "Blueprint/UserWidget.h"
#include "Engine/Engine.h"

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
	InputComponent->BindAction(TEXT("Shoot"), IE_Pressed, this, &ACPPlayerController::Shoot);
	InputComponent->BindAction(TEXT("Stats"), IE_Pressed, this, &ACPPlayerController::ToggleStats);
}

void ACPPlayerController::MoveForward(float Value)
{
	if (FMath::IsNearlyZero(Value) || !GetPawn())
	{
		return;
	}

	const FRotator Rotation(0.0f, GetControlRotation().Yaw, 0.0f);
	GetPawn()->AddMovementInput(FRotationMatrix(Rotation).GetUnitAxis(EAxis::X), Value);
}

void ACPPlayerController::MoveRight(float Value)
{
	if (FMath::IsNearlyZero(Value) || !GetPawn())
	{
		return;
	}

	const FRotator Rotation(0.0f, GetControlRotation().Yaw, 0.0f);
	GetPawn()->AddMovementInput(FRotationMatrix(Rotation).GetUnitAxis(EAxis::Y), Value);
}

void ACPPlayerController::Turn(float Value)
{
	AddYawInput(Value);
}

void ACPPlayerController::LookUp(float Value)
{
	AddPitchInput(Value);
}

void ACPPlayerController::StartJump()
{
	if (ACharacter* Character = Cast<ACharacter>(GetPawn()))
	{
		Character->Jump();
	}
}

void ACPPlayerController::StopJump()
{
	if (ACharacter* Character = Cast<ACharacter>(GetPawn()))
	{
		Character->StopJumping();
	}
}

void ACPPlayerController::Interact()
{
	if (ACPCharacter* Character = Cast<ACPCharacter>(GetPawn()))
	{
		Character->Interact();
	}
}

void ACPPlayerController::Attack()
{
	if (ACPCharacter* Character = Cast<ACPCharacter>(GetPawn()))
	{
		Character->Attack();
	}
}

void ACPPlayerController::Shoot()
{
	if (ACPCharacter* Character = Cast<ACPCharacter>(GetPawn()))
	{
		Character->Shoot();
	}
}

void ACPPlayerController::ToggleStats()
{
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
	ShowCourseMessage(TEXT("Уровень завершен. Игра остановлена."), 10.0f);
	SetShowMouseCursor(true);
}
