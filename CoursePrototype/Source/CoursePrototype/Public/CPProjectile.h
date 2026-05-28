#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CPProjectile.generated.h"

class UProjectileMovementComponent;
class USphereComponent;
class UStaticMeshComponent;

UCLASS()
class COURSEPROTOTYPE_API ACPProjectile : public AActor
{
	GENERATED_BODY()

public:
	ACPProjectile();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Collision")
	USphereComponent* SphereComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Visual")
	UStaticMeshComponent* MeshComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Movement")
	UProjectileMovementComponent* MovementComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat")
	float Damage = 20.0f;

	UFUNCTION(BlueprintCallable, Category="Combat")
	void Launch(const FVector& Direction);

protected:
	virtual void BeginPlay() override;

private:
	UFUNCTION()
	void HandleOverlap(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult);
};
