#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "CPEnemyCharacter.generated.h"

class UAnimSequence;
class UAnimInstance;
class UCPHealthComponent;
class UStaticMeshComponent;
class UWidgetComponent;
class ACPPickableActor;

UENUM(BlueprintType)
enum class ECPEnemyState : uint8
{
	Guard,
	Chase,
	Attack,
	ReturnToGuard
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
	float DetectionRadius = 900.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="AI")
	float AttackRadius = 160.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="AI")
	float ChaseAfterLostTime = 3.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="AI")
	float GuardSpeed = 180.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="AI")
	float ChaseSpeed = 380.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="AI")
	float ReturnSpeed = 260.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat")
	float AttackDamage = 15.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat")
	float AttackCooldown = 1.25f;

	UPROPERTY(BlueprintReadOnly, Category="AI")
	ECPEnemyState EnemyState = ECPEnemyState::Guard;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Debug")
	bool bDrawDebugZones = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Boss")
	bool bIsBoss = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Rewards")
	int32 SoulReward = 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Rewards")
	TSubclassOf<ACPPickableActor> SoulDropClass;

	virtual float TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void TickStateMachine(ACharacter* PlayerCharacter);
	virtual void UpdateGuard(ACharacter* PlayerCharacter, float DistanceToGuard);
	virtual void UpdateChase(ACharacter* PlayerCharacter, float DistanceToEnemy, bool bPlayerInDetection);
	virtual void UpdateAttack(ACharacter* PlayerCharacter, float DistanceToEnemy, bool bPlayerInDetection);
	virtual void UpdateReturnToGuard(ACharacter* PlayerCharacter, bool bPlayerInDetection);
	virtual void AttackPlayer(ACharacter* PlayerCharacter);
	void SetEnemyState(ECPEnemyState NewState);
	void ApplyEnemyColor();
	void PlayAttackVisual();
	void ResetAttackVisual();
	void DrawDebugZones() const;
	void DropSoul();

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
	virtual void AttackPlayer(ACharacter* PlayerCharacter) override;
};

UCLASS()
class COURSEPROTOTYPE_API ACPBossEnemyCharacter : public ACPEnemyCharacter
{
	GENERATED_BODY()

public:
	ACPBossEnemyCharacter();
};
