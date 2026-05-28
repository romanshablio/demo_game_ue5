#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "CPPlayerController.generated.h"

class UCPStatsWidget;
class UCPHUDWidget;
class UCPStartWidget;
class UCPEndScreenWidget;

UCLASS()
class COURSEPROTOTYPE_API ACPPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="UI")
	void ShowCourseMessage(const FString& Message, float Duration = 3.0f);

	UFUNCTION(BlueprintCallable, Category="UI")
	void ShowEndMessage();

	UFUNCTION(BlueprintCallable, Category="Flow")
	void SetGameplayInputEnabled(bool bEnabled);

	UFUNCTION(BlueprintCallable, Category="UI")
	void ShowStartScreen();

	UFUNCTION(BlueprintCallable, Category="UI")
	void HideStartScreen();

protected:
	virtual void SetupInputComponent() override;
	virtual void BeginPlay() override;

private:
	UPROPERTY()
	UCPStatsWidget* StatsWidget = nullptr;

	UPROPERTY()
	UCPHUDWidget* HUDWidget = nullptr;

	UPROPERTY()
	UCPStartWidget* StartWidget = nullptr;

	UPROPERTY()
	UCPEndScreenWidget* EndScreenWidget = nullptr;

	bool bGameplayInputEnabled = false;

	bool CanProcessGameplayInput() const;
	void MoveForward(float Value);
	void MoveRight(float Value);
	void Turn(float Value);
	void LookUp(float Value);
	void StartJump();
	void StopJump();
	void Interact();
	void Attack();
	void ToggleStats();
};
