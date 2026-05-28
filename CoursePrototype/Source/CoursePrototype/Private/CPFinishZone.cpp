#include "CPFinishZone.h"
#include "CPCharacter.h"
#include "CPGameMode.h"
#include "CPGameState.h"
#include "CPPlayerController.h"
#include "Components/BoxComponent.h"

ACPFinishZone::ACPFinishZone()
{
	PrimaryActorTick.bCanEverTick = false;

	BoxComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxComponent"));
	SetRootComponent(BoxComponent);
	BoxComponent->SetBoxExtent(FVector(180.0f, 180.0f, 140.0f));
	BoxComponent->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	BoxComponent->OnComponentBeginOverlap.AddDynamic(this, &ACPFinishZone::HandleOverlap);
}

void ACPFinishZone::HandleOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	ACPCharacter* Character = Cast<ACPCharacter>(OtherActor);
	if (!Character)
	{
		return;
	}

	if (ACPGameState* CourseGameState = GetWorld()->GetGameState<ACPGameState>())
	{
		if (!CourseGameState->HasEnoughCollectibles())
		{
			if (ACPPlayerController* PC = Cast<ACPPlayerController>(Character->GetController()))
			{
				PC->ShowCourseMessage(TEXT("Для выхода нужны все фрагменты."));
			}
			return;
		}

		CourseGameState->MarkLevelComplete();
	}

	if (ACPGameMode* CourseGameMode = GetWorld()->GetAuthGameMode<ACPGameMode>())
	{
		CourseGameMode->FinishLevel(Character->GetController());
	}
}
