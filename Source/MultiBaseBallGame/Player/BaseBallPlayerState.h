// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "BaseBallPlayerState.generated.h"

/**
 * 
 */
UCLASS()
class MULTIBASEBALLGAME_API ABaseBallPlayerState : public APlayerState
{
	GENERATED_BODY()
public:
	ABaseBallPlayerState();

	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;

	FString GetPlayerInfoString();
	
	UPROPERTY(Replicated)
	FString PlayerNameString;

	UPROPERTY(Replicated)
	int32 CurrentOutCount;

	UPROPERTY(Replicated)
	int32 MaxOutCount;

	FString GetOutCountString();
	
};
