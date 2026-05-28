#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CPInteractionPromptWidget.generated.h"

UCLASS()
class COURSEPROTOTYPE_API UCPInteractionPromptWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual int32 NativePaint(
		const FPaintArgs& Args,
		const FGeometry& AllottedGeometry,
		const FSlateRect& MyCullingRect,
		FSlateWindowElementList& OutDrawElements,
		int32 LayerId,
		const FWidgetStyle& InWidgetStyle,
		bool bParentEnabled) const override;
};
