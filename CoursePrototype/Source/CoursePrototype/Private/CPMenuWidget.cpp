#include "CPMenuWidget.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Text/STextBlock.h"

TSharedRef<SWidget> UCPMenuWidget::RebuildWidget()
{
	AboutTextBlock.Reset();

	return SNew(SBorder)
		.Padding(48.0f)
		[
			SNew(SVerticalBox)
			+ SVerticalBox::Slot()
			.AutoHeight()
			.Padding(0.0f, 0.0f, 0.0f, 24.0f)
			[
				SNew(STextBlock)
				.Text(FText::FromString(TEXT("Башня архивов")))
			]
			+ SVerticalBox::Slot()
			.AutoHeight()
			.Padding(0.0f, 0.0f, 0.0f, 8.0f)
			[
				SNew(SButton)
				.OnClicked(BIND_UOBJECT_DELEGATE(FOnClicked, HandleStartClicked))
				[
					SNew(STextBlock).Text(FText::FromString(TEXT("Начать игру")))
				]
			]
			+ SVerticalBox::Slot()
			.AutoHeight()
			.Padding(0.0f, 0.0f, 0.0f, 8.0f)
			[
				SNew(SButton)
				.OnClicked(BIND_UOBJECT_DELEGATE(FOnClicked, HandleAboutClicked))
				[
					SNew(STextBlock).Text(FText::FromString(TEXT("О игре")))
				]
			]
			+ SVerticalBox::Slot()
			.AutoHeight()
			.Padding(0.0f, 0.0f, 0.0f, 16.0f)
			[
				SNew(SButton)
				.OnClicked(BIND_UOBJECT_DELEGATE(FOnClicked, HandleQuitClicked))
				[
					SNew(STextBlock).Text(FText::FromString(TEXT("Выйти из игры")))
				]
			]
			+ SVerticalBox::Slot()
			.AutoHeight()
			[
				SAssignNew(AboutTextBlock, STextBlock)
				.AutoWrapText(true)
				.Text(FText::GetEmpty())
			]
		];
}

FReply UCPMenuWidget::HandleStartClicked()
{
	RemoveFromParent();
	UGameplayStatics::OpenLevel(this, FName(TEXT("/Game/Maps/L_GameLevel")), true, TEXT("game=/Script/CoursePrototype.CPGameMode"));
	return FReply::Handled();
}

FReply UCPMenuWidget::HandleAboutClicked()
{
	if (AboutTextBlock.IsValid())
	{
		AboutTextBlock->SetText(FText::FromString(TEXT("Ты исследуешь многоярусную башню. Собери 3 фрагмента, получи ключ у NPC, открой дверь и доберись до выхода.")));
	}

	return FReply::Handled();
}

FReply UCPMenuWidget::HandleQuitClicked()
{
	UKismetSystemLibrary::QuitGame(this, GetOwningPlayer(), EQuitPreference::Quit, true);
	return FReply::Handled();
}
