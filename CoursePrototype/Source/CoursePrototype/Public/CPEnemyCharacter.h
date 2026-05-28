#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "CPEnemyCharacter.generated.h"

class UAnimSequence;
class UAnimInstance;
class UCPHealthComponent;
class UStaticMeshComponent;
class UWidgetComponent;

UENUM(BlueprintType)
enum class ECPEnemyState : uint8
{
	Guard,
	Chase,
	Return
};

UCLASS()
class COURSEPROTOTYPE_API ACPEnemyCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	ACPEnemyCharacter();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
	UCPHealthComponent* HealthComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Combat")
	UStaticMeshComponent* AttackCueComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="UI")
	UWidgetComponent* HealthBarComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Visual")
	FLinearColor EnemyColor = FLinearColor(1.0f, 0.05f, 0.02f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat")
	float AttackAnimationTime = 0.45f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat")
	UAnimSequence* AttackAnimation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="AI")
	float GuardRadius = 900.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="AI")
	float AttackRange = 160.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="AI")
	float ReturnDelay = 3.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat")
	float AttackDamage = 15.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat")
	float AttackCooldown = 1.25f;

	UPROPERTY(BlueprintReadOnly, Category="AI")
	ECPEnemyState EnemyState = ECPEnemyState::Guard;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Boss")
	bool bIsBoss = false;

	virtual float TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void UpdateCombat(ACharacter* PlayerCharacter, float Distance);
	virtual void AttackPlayer(ACharacter* PlayerCharacter);
	void ApplyEnemyColor();
	void PlayAttackVisual();
	void ResetAttackVisual();

	UFUNCTION()
	virtual void HandleDeath(AActor* DeadActor);

	FVector GuardLocation = FVector::ZeroVector;
	float LastPlayerSeenTime = -1000.0f;
	float NextAttackTime = 0.0f;
	TWeakObjectPtr<AController> LastDamageInstigator;

	UPROPERTY()
	TSubclassOf<UAnimInstance> DefaultAnimInstanceClass;

	FTimerHandle AttackVisualTimerHandle;
};

UCLASS()
class COURSEPROTOTYPE_API ACPMeleeEnemyCharacter : public ACPEnemyCharacter
{
	GENERATED_BODY()

public:
	ACPMeleeEnemyCharacter();
};

UCLASS()
class COURSEPROTOTYPE_API ACPRangedEnemyCharacter : public ACPEnemyCharacter
{
	GENERATED_BODY()

public:
	ACPRangedEnemyCharacter();

protected:
	virtual void UpdateCombat(ACharacter* PlayerCharacter, float Distance) override;
	virtual void AttackPlayer(ACharacter* PlayerCharacter) override;
};

UCLASS()
class COURSEPROTOTYPE_API ACPBossEnemyCharacter : public ACPEnemyCharacter
{
	GENERATED_BODY()

public:
	ACPBossEnemyCharacter();
};
