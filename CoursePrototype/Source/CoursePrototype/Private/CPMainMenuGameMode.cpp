#include "CPMainMenuGameMode.h"
#include "CPMenuWidget.h"
#include "Blueprint/UserWidget.h"
#include "GameFramework/PlayerController.h"

ACPMainMenuGameMode::ACPMainMenuGameMode()
{
	DefaultPawnClass = nullptr;
	PlayerControllerClass = APlayerController::StaticClass();
}

void ACPMainMenuGameMode::BeginPlay()
{
	Super::BeginPlay();

	APlayerController* PC = GetWorld()->GetFirstPlayerController();
	if (!PC)
	{
		return;
	}

	UCPMenuWidget* MenuWidget = CreateWidget<UCPMenuWidget>(PC, UCPMenuWidget::StaticClass());
	if (MenuWidget)
	{
		MenuWidget->AddToViewport();
	}

	PC->SetShowMouseCursor(true);
	FInputModeUIOnly InputMode;
	PC->SetInputMode(InputMode);
}
