#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CPCheckpoint.generated.h"

class UBoxComponent;

UCLASS()
class COURSEPROTOTYPE_API ACPCheckpoint : public AActor
{
	GENERATED_BODY()

public:
	ACPCheckpoint();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
	UBoxComponent* BoxComponent;

protected:
	UFUNCTION()
	void HandleOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
};
