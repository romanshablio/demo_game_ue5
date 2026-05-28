#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CPLevelBlock.generated.h"

class UStaticMeshComponent;

UCLASS()
class COURSEPROTOTYPE_API ACPLevelBlock : public AActor
{
	GENERATED_BODY()

public:
	ACPLevelBlock();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
	UStaticMeshComponent* MeshComponent;

	UFUNCTION(BlueprintCallable, Category="Level")
	void SetMesh(UStaticMesh* Mesh);
};
