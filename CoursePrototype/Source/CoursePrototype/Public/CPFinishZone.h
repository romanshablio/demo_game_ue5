#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CPFinishZone.generated.h"

class UBoxComponent;

UCLASS()
class COURSEPROTOTYPE_API ACPFinishZone : public AActor
{
	GENERATED_BODY()

public:
	ACPFinishZone();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
	UBoxComponent* BoxComponent;

protected:
	UFUNCTION()
	void HandleOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
};
