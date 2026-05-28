#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "CPNPCCharacter.generated.h"

class UCPHealthComponent;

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
	float PatrolAcceptRadius = 80.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
	UCPHealthComponent* HealthComponent;

	UFUNCTION(BlueprintCallable, Category="Interaction")
	bool Interact(AActor* Interactor);

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

private:
	UPROPERTY()
	TArray<AActor*> PatrolPoints;

	int32 PatrolIndex = 0;
	bool bGaveKey = false;

	void FindPatrolPoints();
	void UpdatePatrol();
};
