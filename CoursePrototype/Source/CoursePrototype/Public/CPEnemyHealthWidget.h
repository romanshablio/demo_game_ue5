#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CPEnemyHealthWidget.generated.h"

class ACPEnemyCharacter;

UCLASS()
class COURSEPROTOTYPE_API UCPEnemyHealthWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void SetEnemy(ACPEnemyCharacter* InEnemy);

protected:
	virtual TSharedRef<SWidget> RebuildWidget() override;

private:
	TWeakObjectPtr<ACPEnemyCharacter> Enemy;

	FText GetHealthText() const;
	TOptional<float> GetHealthPercent() const;
};
