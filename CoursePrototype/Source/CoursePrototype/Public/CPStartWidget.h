#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CPStartWidget.generated.h"

UCLASS()
class COURSEPROTOTYPE_API UCPStartWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual TSharedRef<SWidget> RebuildWidget() override;

private:
	FReply HandleStartClicked();
};
