#include "CPCheckpoint.h"
#include "CPCharacter.h"
#include "CPGameMode.h"
#include "CPPlayerController.h"
#include "CPPlayerState.h"
#include "Components/BoxComponent.h"

ACPCheckpoint::ACPCheckpoint()
{
	PrimaryActorTick.bCanEverTick = false;

	BoxComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxComponent"));
	SetRootComponent(BoxComponent);
	BoxComponent->SetBoxExtent(FVector(140.0f, 140.0f, 120.0f));
	BoxComponent->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	BoxComponent->OnComponentBeginOverlap.AddDynamic(this, &ACPCheckpoint::HandleOverlap);
}

void ACPCheckpoint::HandleOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	ACPCharacter* Character = Cast<ACPCharacter>(OtherActor);
	if (!Character)
	{
		return;
	}

	if (ACPGameMode* CourseGameMode = GetWorld()->GetAuthGameMode<ACPGameMode>())
	{
		FTransform SpawnTransform = GetActorTransform();
		SpawnTransform.AddToTranslation(FVector(0.0f, 0.0f, 120.0f));
		CourseGameMode->SetCheckpoint(Character->GetController(), SpawnTransform);
	}

	if (ACPPlayerController* PC = Cast<ACPPlayerController>(Character->GetController()))
	{
		if (ACPPlayerState* CoursePlayerState = PC->GetPlayerState<ACPPlayerState>())
		{
			CoursePlayerState->AddCheckpoint();
		}
		PC->ShowCourseMessage(TEXT("Контрольная точка сохранена."));
	}
}
