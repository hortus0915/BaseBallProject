// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "BaseBallGameStateBase.generated.h"

/**
 * 
 */
UCLASS()
class MULTIBASEBALLGAME_API ABaseBallGameStateBase : public AGameStateBase
{
	GENERATED_BODY()

public:
	ABaseBallGameStateBase();
	
	UFUNCTION(NetMulticast, Reliable)
	void MulticastRPCBroadcastLoginMessage(const FString& InNameString = FString(TEXT("XXXXX")));
	
	UPROPERTY(Replicated, BlueprintReadOnly)
	float RemainingTurnTime = 0.f;

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	
};
