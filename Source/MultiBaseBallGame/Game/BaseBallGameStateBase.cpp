// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/BaseBallGameStateBase.h"

#include "Kismet/GameplayStatics.h"
#include "Net/UnrealNetwork.h"
#include "Player/BaseBallPlayerController.h"

void ABaseBallGameStateBase::MulticastRPCBroadcastLoginMessage_Implementation(const FString& InNameString)
{
	if (HasAuthority() == false)
	{
		APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(),0);
		if (IsValid(PC))
		{
			ABaseBallPlayerController* CXPC = Cast<ABaseBallPlayerController>(PC);
			if (CXPC)
			{
				FString NotificationString = InNameString+ TEXT("has joined the game");
				CXPC->PrintChatMessageString(NotificationString);
			}
		}
	}
}


ABaseBallGameStateBase::ABaseBallGameStateBase()
{
bReplicates = true;
}


void ABaseBallGameStateBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ThisClass, RemainingTurnTime);
}
