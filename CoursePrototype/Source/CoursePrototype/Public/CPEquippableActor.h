#pragma once

#include "CoreMinimal.h"
#include "CPInteractableActor.h"
#include "CPEquippableActor.generated.h"

UENUM(BlueprintType)
enum class ECPEquippableType : uint8
{
	Weapon,
	Equipment,
	Usable
};

UCLASS()
class COURSEPROTOTYPE_API ACPEquippableActor : public ACPInteractableActor
{
	GENERATED_BODY()

public:
	ACPEquippableActor();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Equipment")
	ECPEquippableType EquipableType = ECPEquippableType::Weapon;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Equipment")
	FString EquipableName = TEXT("Учебный меч");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Equipment")
	float WeaponDamage = 32.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Equipment")
	float HealAmount = 25.0f;

	virtual bool Interact(AActor* Interactor) override;

	UFUNCTION(BlueprintCallable, Category="Equipment")
	void RefreshEquipmentVisual();

protected:
	virtual void BeginPlay() override;
};
