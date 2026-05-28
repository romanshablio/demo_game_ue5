#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CPInteractableActor.generated.h"

class USphereComponent;
class UStaticMeshComponent;
class UPrimitiveComponent;
class UWidgetComponent;
struct FHitResult;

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

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
	UWidgetComponent* InteractionPromptComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Interaction")
	FString InteractionText = TEXT("Объект");

	UFUNCTION(BlueprintCallable, Category="Interaction")
	virtual bool Interact(AActor* Interactor);

protected:
	UFUNCTION()
	void HandleInteractionBegin(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult);

	UFUNCTION()
	void HandleInteractionEnd(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex);

	void SetInteractionPromptVisible(bool bVisible);
};
