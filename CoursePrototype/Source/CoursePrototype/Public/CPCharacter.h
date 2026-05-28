#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "CPCharacter.generated.h"

class UCameraComponent;
class ACPProjectile;
class USpringArmComponent;
class UCPHealthComponent;
class UCPInventoryComponent;

UCLASS()
class COURSEPROTOTYPE_API ACPCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	ACPCharacter();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera")
	USpringArmComponent* CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera")
	UCameraComponent* FollowCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
	UCPHealthComponent* HealthComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
	UCPInventoryComponent* InventoryComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Interaction")
	float InteractionRadius = 220.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat")
	float AttackDamage = 25.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat")
	float AttackRange = 220.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat")
	float ShootDamage = 20.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat")
	float ShootCooldown = 0.45f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat")
	TSubclassOf<ACPProjectile> ProjectileClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Fall")
	float FallDeathZ = -1200.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Fall")
	float DamagingFallSpeed = 1050.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Fall")
	float FatalFallSpeed = 1750.0f;

	UFUNCTION(BlueprintCallable, Category="Interaction")
	void Interact();

	UFUNCTION(BlueprintCallable, Category="Combat")
	void Attack();

	UFUNCTION(BlueprintCallable, Category="Combat")
	void Shoot();

	virtual float TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void Landed(const FHitResult& Hit) override;

private:
	float LastFallSpeed = 0.0f;
	float NextShootTime = 0.0f;

	UFUNCTION()
	void HandleDeath(AActor* DeadActor);
};
