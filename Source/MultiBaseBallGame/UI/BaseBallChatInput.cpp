// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/BaseBallChatInput.h"
#include "Components/EditableTextBox.h"
#include "Player/BaseBallPlayerController.h"

void UBaseBallChatInput::NativeConstruct()
{
	Super::NativeConstruct();

	if (EditableTextBox_ChatInput->OnTextCommitted.IsAlreadyBound(this,&ThisClass::OnChatInputTextCommitted)==false)
	{
		EditableTextBox_ChatInput->OnTextCommitted.AddDynamic(this,&ThisClass::OnChatInputTextCommitted);
	}
}

void UBaseBallChatInput::NativeDestruct()
{
	Super::NativeDestruct();
	if (EditableTextBox_ChatInput->OnTextCommitted.IsAlreadyBound(this,&ThisClass::OnChatInputTextCommitted)==true)
	{
		EditableTextBox_ChatInput->OnTextCommitted.RemoveDynamic(this,&ThisClass::OnChatInputTextCommitted);
	}
}

void UBaseBallChatInput::OnChatInputTextCommitted(const FText& InText, ETextCommit::Type CommitMethod)
{
	if (CommitMethod == ETextCommit::OnEnter)
	{
		APlayerController* OwningPlayerController = GetOwningPlayer();
		if (IsValid(OwningPlayerController)==true)
		{
			ABaseBallPlayerController* OwningCXPlayerController = Cast<ABaseBallPlayerController>(OwningPlayerController);
			if (IsValid(OwningCXPlayerController)==true)
			{
				OwningCXPlayerController->SetChatMessageString(InText.ToString());
				EditableTextBox_ChatInput->SetText(FText());
			}
		}
	}
}