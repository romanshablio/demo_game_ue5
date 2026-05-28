#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "CPMainMenuGameMode.generated.h"

UCLASS()
class COURSEPROTOTYPE_API ACPMainMenuGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ACPMainMenuGameMode();

protected:
	virtual void BeginPlay() override;
};
