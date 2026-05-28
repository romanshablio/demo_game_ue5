#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CPInteractableActor.generated.h"

class USphereComponent;
class UStaticMeshComponent;

UCLASS()
class COURSEPROTOTYPE_API ACPInteractableActor : public AActor
{
	GENERATED_BODY()

public:
	ACPInteractableActor();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
	USceneComponent* SceneRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
	UStaticMeshComponent* MeshComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
	USphereComponent* InteractionSphere;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Interaction")
	FString InteractionText = TEXT("Объект");

	UFUNCTION(BlueprintCallable, Category="Interaction")
	virtual bool Interact(AActor* Interactor);
};
