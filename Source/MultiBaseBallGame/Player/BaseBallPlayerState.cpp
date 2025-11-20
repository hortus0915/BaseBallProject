// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/BaseBallPlayerState.h"
#include "Net/UnrealNetwork.h"

ABaseBallPlayerState::ABaseBallPlayerState()
	: PlayerNameString(TEXT("Player")),
	CurrentOutCount(0),
	MaxOutCount(3)
{
	bReplicates =true;
}

void ABaseBallPlayerState::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ThisClass,PlayerNameString);
	DOREPLIFETIME(ThisClass,CurrentOutCount);
	DOREPLIFETIME(ThisClass,MaxOutCount);
}

FString ABaseBallPlayerState::GetPlayerInfoString()
{
	FString PlayerInfoString = PlayerNameString+TEXT("(")+FString::FromInt(CurrentOutCount)+TEXT(")");
	return PlayerInfoString;
}

FString ABaseBallPlayerState::GetOutCountString()
{
	return FString::Printf(TEXT("%d / %d"),CurrentOutCount,MaxOutCount);
}
