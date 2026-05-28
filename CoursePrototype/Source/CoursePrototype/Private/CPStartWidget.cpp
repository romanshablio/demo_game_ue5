#include "CPStartWidget.h"
#include "CPGameMode.h"
#include "Kismet/GameplayStatics.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Text/STextBlock.h"

TSharedRef<SWidget> UCPStartWidget::RebuildWidget()
{
	return SNew(SBorder)
		.Padding(42.0f)
		.HAlign(HAlign_Center)
		.VAlign(VAlign_Center)
		[
			SNew(SBox)
			.WidthOverride(420.0f)
			[
				SNew(SVerticalBox)
				+ SVerticalBox::Slot()
				.AutoHeight()
				.Padding(0.0f, 0.0f, 0.0f, 18.0f)
				[
					SNew(STextBlock)
					.AutoWrapText(true)
					.Text(FText::FromString(TEXT("Цель: победи врагов, собери души, открой сундук и забери реликвию.")))
				]
				+ SVerticalBox::Slot()
				.AutoHeight()
				[
					SNew(SButton)
					.OnClicked(BIND_UOBJECT_DELEGATE(FOnClicked, HandleStartClicked))
					[
						SNew(STextBlock)
						.Text(FText::FromString(TEXT("Start")))
					]
				]
			]
		];
}

FReply UCPStartWidget::HandleStartClicked()
{
	if (ACPGameMode* CourseGameMode = GetWorld() ? GetWorld()->GetAuthGameMode<ACPGameMode>() : nullptr)
	{
		CourseGameMode->StartLevel(GetOwningPlayer());
	}

	return FReply::Handled();
}
