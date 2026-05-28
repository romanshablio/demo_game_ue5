#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "CPHealthComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FCPOnDeathSignature, AActor*, DeadActor);

UCLASS(ClassGroup=(CoursePrototype), meta=(BlueprintSpawnableComponent))
class COURSEPROTOTYPE_API UCPHealthComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UCPHealthComponent();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Health")
	float MaxHealth = 100.0f;

	UPROPERTY(BlueprintReadOnly, Category="Health")
	float Health = 100.0f;

	UPROPERTY(BlueprintReadOnly, Category="Health")
	bool bIsDead = false;

	UPROPERTY(BlueprintAssignable, Category="Health")
	FCPOnDeathSignature OnDeath;

	UFUNCTION(BlueprintCallable, Category="Health")
	bool ApplyHealthChange(float Delta, AActor* DamageCauser);

	UFUNCTION(BlueprintCallable, Category="Health")
	float GetHealthPercent() const;

protected:
	virtual void BeginPlay() override;
};
