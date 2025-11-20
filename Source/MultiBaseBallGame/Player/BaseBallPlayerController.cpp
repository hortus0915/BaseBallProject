// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/BaseBallPlayerController.h"

#include "BaseBallPlayerState.h"
#include "MultiBaseBallGame.h"
#include "Blueprint/UserWidget.h"
#include "Game/BaseBallGamemodeBase.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Net/UnrealNetwork.h"
#include "UI/BaseBallChatInput.h"


ABaseBallPlayerController::ABaseBallPlayerController()
{
	bReplicates = true;
}

void ABaseBallPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (IsLocalController() == false)
	{
		return;
	}


	UKismetSystemLibrary::PrintString(this, "Hello", true, true, FLinearColor::Red, 5.0f);


	FInputModeUIOnly InputModeUIOnly;
	SetInputMode(InputModeUIOnly);

	if (IsValid(ChatInputWidgetClass) == true)
	{
		ChatInputWidgetInstance = CreateWidget<UBaseBallChatInput>(this, ChatInputWidgetClass);
		if (IsValid(ChatInputWidgetInstance) == true)
		{
			ChatInputWidgetInstance->AddToViewport();
		}
	}

	if (IsValid(NotificationTextWidgetClass))
	{
		NotificationTextWidgetInstance = CreateWidget<UUserWidget>(this, NotificationTextWidgetClass);
		if (IsValid(NotificationTextWidgetInstance))
		{
			NotificationTextWidgetInstance->AddToViewport();
		}
	}
}

void ABaseBallPlayerController::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ThisClass, NotificationText);
	DOREPLIFETIME(ThisClass,StatusText);
}

void ABaseBallPlayerController::SetChatMessageString(const FString& InChatMessageString)
{
	ChatMessageString = InChatMessageString;

	if (IsLocalController() == true)
	{
		
		ABaseBallPlayerState* CXPS = GetPlayerState<ABaseBallPlayerState>();
		if (IsValid(CXPS))
		{
			
			FString CombinedMessageString =
				CXPS->PlayerNameString + TEXT("(") +
				CXPS->GetOutCountString() + TEXT("): ") + InChatMessageString;
			ServerRPCPrintChatMessageString(CombinedMessageString);
		}
	}
}

void ABaseBallPlayerController::PrintChatMessageString(const FString& InChatMessageString)
{
	MultiBaseBallGameFunctionLibrary::MyPrintString(this, InChatMessageString, 10.f);
}


void ABaseBallPlayerController::ServerRPCPrintChatMessageString_Implementation(const FString& InChatMessageString)
{
	AGameModeBase* GM = UGameplayStatics::GetGameMode(this);
	if (IsValid(GM) == true)
	{
		ABaseBallGamemodeBase* CXGM = Cast<ABaseBallGamemodeBase>(GM);
		if (IsValid(CXGM) == true)
		{
			CXGM->PrintChatMessageString(this, InChatMessageString);
		}
	}
}

void ABaseBallPlayerController::ClientRPCPrintChatMessageString_Implementation(const FString& InChatMessageString)
{
	PrintChatMessageString(InChatMessageString);
}
