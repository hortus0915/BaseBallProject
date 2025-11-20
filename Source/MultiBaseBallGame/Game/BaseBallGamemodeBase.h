// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "BaseBallGamemodeBase.generated.h"

class ABaseBallGameStateBase;
class ABaseBallPlayerController;

UCLASS()
class MULTIBASEBALLGAME_API ABaseBallGamemodeBase : public AGameModeBase
{
	GENERATED_BODY()
public:
	ABaseBallGamemodeBase();
	virtual void OnPostLogin(AController* NewPlayer) override;
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	
	void PrintChatMessageString(ABaseBallPlayerController* Player, const FString& Msg);
	

protected:
	FString ExtractGuess(const FString& Msg);
	
	bool IsPlayerTurn(ABaseBallPlayerController* Player) const;
	void HandleNotTurn(ABaseBallPlayerController* Player, const FString& Msg);
	
	bool IsValidGuess(const FString& Guess) const;

	void BroadcastChat(const FString& Msg);

	void HandleNumberBaseball(ABaseBallPlayerController* Player, const FString& Guess, const FString& RawMsg);
	void ProcessJudgement(ABaseBallPlayerController* Player, const FString& RawMsg, int32 Strike, int32 Ball, const FString& Result);

	void HandleWin(ABaseBallPlayerController* Winner);
	void HandleLose(ABaseBallPlayerController* Loser);
	

	
	FString GenerateSecretNumber();
	FString JudgeResult(const FString& Secret, const FString& Guess);

	void SwitchTurn();
	void ChoiceTurn();
	void ResetGame();

	void HandleTurnTimeout();

protected:
	FString SecretNumberString;

	TArray<TObjectPtr<ABaseBallPlayerController>> AllPlayerControllers;
	TObjectPtr<ABaseBallPlayerController> CurrentTurnPlayer = nullptr;
	int32 CurrentTurnIndex = 0;
	
	float TurnTimeLimit = 15.f;
	float CurrentTurnTime = 0.f;
	
	bool bPlayerActedThisTurn =false;

	TObjectPtr<ABaseBallGameStateBase> CachedStateBase = nullptr;
	
	
};
