#include "CPInteractionPromptWidget.h"
#include "Rendering/DrawElements.h"
#include "Styling/CoreStyle.h"

int32 UCPInteractionPromptWidget::NativePaint(
	const FPaintArgs& Args,
	const FGeometry& AllottedGeometry,
	const FSlateRect& MyCullingRect,
	FSlateWindowElementList& OutDrawElements,
	int32 LayerId,
	const FWidgetStyle& InWidgetStyle,
	bool bParentEnabled) const
{
	const int32 BaseLayer = Super::NativePaint(Args, AllottedGeometry, MyCullingRect, OutDrawElements, LayerId, InWidgetStyle, bParentEnabled);
	const FVector2f Size = AllottedGeometry.GetLocalSize();
	const FVector2f OuterSize(48.0f, 48.0f);
	const FVector2f OuterPosition((Size.X - OuterSize.X) * 0.5f, (Size.Y - OuterSize.Y) * 0.5f);
	const FVector2f InnerSize(38.0f, 38.0f);
	const FVector2f InnerPosition(OuterPosition.X + 5.0f, OuterPosition.Y + 5.0f);
	const FSlateBrush* WhiteBrush = FCoreStyle::Get().GetBrush(TEXT("WhiteBrush"));

	FSlateDrawElement::MakeBox(
		OutDrawElements,
		BaseLayer + 1,
		AllottedGeometry.ToPaintGeometry(OuterSize, FSlateLayoutTransform(OuterPosition)),
		WhiteBrush,
		ESlateDrawEffect::None,
		FLinearColor(0.02f, 0.02f, 0.02f, 0.78f));

	FSlateDrawElement::MakeBox(
		OutDrawElements,
		BaseLayer + 2,
		AllottedGeometry.ToPaintGeometry(InnerSize, FSlateLayoutTransform(InnerPosition)),
		WhiteBrush,
		ESlateDrawEffect::None,
		FLinearColor(0.96f, 0.96f, 0.92f, 0.95f));

	const FSlateFontInfo FontInfo = FCoreStyle::GetDefaultFontStyle(TEXT("Bold"), 28);
	FSlateDrawElement::MakeText(
		OutDrawElements,
		BaseLayer + 3,
		AllottedGeometry.ToPaintGeometry(FVector2f(18.0f, 34.0f), FSlateLayoutTransform(FVector2f(InnerPosition.X + 10.0f, InnerPosition.Y + 1.0f))),
		TEXT("E"),
		FontInfo,
		ESlateDrawEffect::None,
		FLinearColor::Black);

	return BaseLayer + 3;
}
