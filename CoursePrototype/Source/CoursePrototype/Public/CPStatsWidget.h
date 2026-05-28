#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CPStatsWidget.generated.h"

UCLASS()
class COURSEPROTOTYPE_API UCPStatsWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual TSharedRef<SWidget> RebuildWidget() override;

private:
	FText GetStatsText() const;
};
