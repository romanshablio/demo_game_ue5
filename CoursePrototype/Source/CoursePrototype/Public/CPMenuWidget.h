#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CPMenuWidget.generated.h"

class STextBlock;

UCLASS()
class COURSEPROTOTYPE_API UCPMenuWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual TSharedRef<SWidget> RebuildWidget() override;

private:
	TSharedPtr<STextBlock> AboutTextBlock;

	FReply HandleStartClicked();
	FReply HandleAboutClicked();
	FReply HandleQuitClicked();
};
