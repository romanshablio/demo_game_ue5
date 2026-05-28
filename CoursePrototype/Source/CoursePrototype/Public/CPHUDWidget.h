#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CPHUDWidget.generated.h"

class UCPHealthComponent;

UCLASS()
class COURSEPROTOTYPE_API UCPHUDWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual TSharedRef<SWidget> RebuildWidget() override;

private:
	FText GetHealthText() const;
	FText GetObjectiveText() const;
	TOptional<float> GetHealthPercent() const;
	UCPHealthComponent* GetPlayerHealthComponent() const;
};
