#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "CPNPCCharacter.generated.h"

class UCPHealthComponent;

UENUM(BlueprintType)
enum class ECPNPCState : uint8
{
	Patrol,
	Interaction,
	ReturnToPatrol
};

UCLASS()
class COURSEPROTOTYPE_API ACPNPCCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	ACPNPCCharacter();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="AI")
	FName PatrolTag = TEXT("NPCPatrol");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="AI")
	float InteractionDistance = 280.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="AI")
	float ResumePatrolDistance = 420.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="AI")
	float PatrolAcceptRadius = 80.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="AI")
	float PatrolSpeed = 220.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="AI")
	float ReturnSpeed = 260.0f;

	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category="AI")
	TArray<AActor*> PatrolPoints;

	UPROPERTY(BlueprintReadOnly, Category="AI")
	ECPNPCState NPCState = ECPNPCState::Patrol;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Debug")
	bool bDrawDebugZones = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
	UCPHealthComponent* HealthComponent;

	UFUNCTION(BlueprintCallable, Category="Interaction")
	bool Interact(AActor* Interactor);

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

private:
	int32 PatrolIndex = 0;
	bool bGaveKey = false;

	void FindPatrolPoints();
	void TickStateMachine(APawn* PlayerPawn);
	void SetNPCState(ECPNPCState NewState);
	void UpdatePatrol(float Speed);
	void UpdateInteraction(APawn* PlayerPawn);
	void UpdateReturnToPatrol(float Speed);
	void DrawDebugZones() const;
};
