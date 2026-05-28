#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CPEndScreenWidget.generated.h"

UCLASS()
class COURSEPROTOTYPE_API UCPEndScreenWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual TSharedRef<SWidget> RebuildWidget() override;
};
