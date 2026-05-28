#include "CPInteractableActor.h"
#include "CPCharacter.h"
#include "CPInteractionPromptWidget.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/WidgetComponent.h"
#include "UObject/ConstructorHelpers.h"

ACPInteractableActor::ACPInteractableActor()
{
	PrimaryActorTick.bCanEverTick = false;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);

	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	MeshComponent->SetupAttachment(SceneRoot);
	MeshComponent->SetCollisionProfileName(TEXT("BlockAll"));

	InteractionSphere = CreateDefaultSubobject<USphereComponent>(TEXT("InteractionSphere"));
	InteractionSphere->SetupAttachment(SceneRoot);
	InteractionSphere->SetSphereRadius(180.0f);
	InteractionSphere->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	InteractionSphere->SetGenerateOverlapEvents(true);
	InteractionSphere->OnComponentBeginOverlap.AddDynamic(this, &ACPInteractableActor::HandleInteractionBegin);
	InteractionSphere->OnComponentEndOverlap.AddDynamic(this, &ACPInteractableActor::HandleInteractionEnd);

	InteractionPromptComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("InteractionPromptComponent"));
	InteractionPromptComponent->SetupAttachment(SceneRoot);
	InteractionPromptComponent->SetWidgetClass(UCPInteractionPromptWidget::StaticClass());
	InteractionPromptComponent->SetWidgetSpace(EWidgetSpace::Screen);
	InteractionPromptComponent->SetDrawSize(FVector2D(64.0f, 64.0f));
	InteractionPromptComponent->SetRelativeLocation(FVector(0.0f, 0.0f, 125.0f));
	InteractionPromptComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	InteractionPromptComponent->SetVisibility(false);
	InteractionPromptComponent->SetHiddenInGame(true);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (MeshAsset.Succeeded())
	{
		MeshComponent->SetStaticMesh(MeshAsset.Object);
	}
}

bool ACPInteractableActor::Interact(AActor* Interactor)
{
	return true;
}

void ACPInteractableActor::HandleInteractionBegin(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult)
{
	if (Cast<ACPCharacter>(OtherActor))
	{
		SetInteractionPromptVisible(true);
	}
}

void ACPInteractableActor::HandleInteractionEnd(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex)
{
	if (Cast<ACPCharacter>(OtherActor))
	{
		SetInteractionPromptVisible(false);
	}
}

void ACPInteractableActor::SetInteractionPromptVisible(bool bVisible)
{
	if (!InteractionPromptComponent)
	{
		return;
	}

	InteractionPromptComponent->SetVisibility(bVisible);
	InteractionPromptComponent->SetHiddenInGame(!bVisible);
}
