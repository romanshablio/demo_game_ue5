#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "CPCharacter.generated.h"

class UCameraComponent;
class UAnimSequence;
class UAnimInstance;
class USpringArmComponent;
class UStaticMeshComponent;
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

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Combat")
	UStaticMeshComponent* AttackCueComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Interaction")
	float InteractionRadius = 220.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat")
	float AttackDamage = 25.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat")
	float UnarmedAttackDamage = 25.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat")
	float AttackRange = 95.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat")
	float AttackAnimationTime = 0.45f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat")
	UAnimSequence* AttackAnimation;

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

	UFUNCTION(BlueprintCallable, Category="Equipment")
	void EquipWeapon(const FString& WeaponName, float NewAttackDamage);

	virtual float TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void Landed(const FHitResult& Hit) override;

private:
	float LastFallSpeed = 0.0f;

	UPROPERTY()
	TSubclassOf<UAnimInstance> DefaultAnimInstanceClass;

	FTimerHandle AttackVisualTimerHandle;

	void PlayAttackVisual();
	void ResetAttackVisual();

	UFUNCTION()
	void HandleDeath(AActor* DeadActor);
};
