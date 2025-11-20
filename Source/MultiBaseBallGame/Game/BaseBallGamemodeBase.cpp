

#include "BaseBallGamemodeBase.h"

#include "BaseBallGameStateBase.h"
#include "Player/BaseBallPlayerController.h"
#include "Player/BaseBallPlayerState.h"

ABaseBallGamemodeBase::ABaseBallGamemodeBase()
{
	PrimaryActorTick.bCanEverTick = true;
}

void ABaseBallGamemodeBase::OnPostLogin(AController* NewPlayer)
{
	Super::OnPostLogin(NewPlayer);

	ABaseBallPlayerController* Player = Cast<ABaseBallPlayerController>(NewPlayer);
	if (!IsValid(Player)) return;

	AllPlayerControllers.Add(Player);

	if (ABaseBallPlayerState* PS = Player->GetPlayerState<ABaseBallPlayerState>())
	{
		PS->PlayerNameString = TEXT("Player") + FString::FromInt(AllPlayerControllers.Num());
		Player->NotificationText = FText::FromString(TEXT("Connected to Server"));
	}


	if (AllPlayerControllers.Num() >= 2)
		ChoiceTurn();
}

void ABaseBallGamemodeBase::BeginPlay()
{
	Super::BeginPlay();
	SecretNumberString = GenerateSecretNumber();

}

void ABaseBallGamemodeBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!IsValid(CurrentTurnPlayer)) return;

	CurrentTurnTime -= DeltaTime;

	
	if (!IsValid(CachedStateBase))
	{
		CachedStateBase = GetGameState<ABaseBallGameStateBase>();
	}

	if (CachedStateBase)
	{
		CachedStateBase->RemainingTurnTime = CurrentTurnTime;
	}

	
	if (CurrentTurnTime <= 0.f)
	{
		HandleTurnTimeout();
	}
}


void ABaseBallGamemodeBase::PrintChatMessageString(ABaseBallPlayerController* Player, const FString& Msg)
{
	if (!IsPlayerTurn(Player)) 
	{
		HandleNotTurn(Player, Msg);
		return; 
	}

	FString Guess = ExtractGuess(Msg);
	
	if (!IsValidGuess(Guess)) 
	{
		BroadcastChat(Msg);
		return; 
	}

	HandleNumberBaseball(Player, Guess, Msg);
	
}

FString ABaseBallGamemodeBase::ExtractGuess(const FString& Msg) 
{
	TArray<FString> Parts;
	Msg.ParseIntoArrayWS(Parts);  

	if (Parts.Num() == 0)
		return TEXT("");

	return Parts.Last(); 
}

bool ABaseBallGamemodeBase::IsPlayerTurn(ABaseBallPlayerController* Player) const
{
	return Player == CurrentTurnPlayer;
}

void ABaseBallGamemodeBase::HandleNotTurn(ABaseBallPlayerController* Player, const FString& Msg)
{
	BroadcastChat(Msg);
	Player->NotificationText = FText::FromString(TEXT("지금은 당신의 턴이 아닙니다."));
}



bool ABaseBallGamemodeBase::IsValidGuess(const FString& Guess) const
{
	if (Guess.Len() != 3) return false;
	if (!Guess.IsNumeric()) return false;

	TSet<TCHAR> Unique;
	for (TCHAR C : Guess)
	{
		if (C == '0') return false;
		Unique.Add(C);
	}
	return Unique.Num() == 3;
}


void ABaseBallGamemodeBase::BroadcastChat(const FString& Msg)
{
	for (auto& Player : AllPlayerControllers)
	{
		if (IsValid(Player))
			Player->ClientRPCPrintChatMessageString(Msg);
	}
}


void ABaseBallGamemodeBase::HandleNumberBaseball(
	ABaseBallPlayerController* Player,
	const FString& Guess,
	const FString& RawMsg)
{
	FString Result = JudgeResult(SecretNumberString, Guess);


	BroadcastChat(RawMsg + TEXT(" -> ") + Result);

	int32 Strike = 0;
	int32 Ball = 0;

	if (Result == TEXT("OUT"))
	{
		Strike = 0;
		Ball = 0;
	}
	else
	{
		Strike = FCString::Atoi(*Result.Left(1));
		Ball = FCString::Atoi(*Result.Mid(2, 1));
	}

	ProcessJudgement(Player, Guess, Strike, Ball, Result);
}


void ABaseBallGamemodeBase::ProcessJudgement(
	ABaseBallPlayerController* Player,
	const FString& RawMsg,
	int32 Strike,
	int32 Ball,
	const FString& Result)
{
	ABaseBallPlayerState* PS = Player->GetPlayerState<ABaseBallPlayerState>();
	if (!IsValid(PS)) return;

	bPlayerActedThisTurn = true;
	
	if (Strike == 0 && Ball == 0)
	{
		PS->CurrentOutCount++;

		Player->StatusText = FText::FromString(
			FString::Printf(TEXT("OUT!\n현재 OUT: %d / %d"),
			                PS->CurrentOutCount, PS->MaxOutCount));

		if (PS->CurrentOutCount >= PS->MaxOutCount)
		{
			HandleLose(Player);
			return;
		}
	}
	else
	{
		Player->StatusText = FText::FromString(
			FString::Printf(TEXT("판정:%s -> %s\n현재 OUT: %d / %d"),
			                *RawMsg, *Result, PS->CurrentOutCount, PS->MaxOutCount));
	}


	if (Strike == 3)
	{
		HandleWin(Player);
		return;
	}


	SwitchTurn();
}


void ABaseBallGamemodeBase::HandleWin(ABaseBallPlayerController* Winner)
{
	ResetGame();

	FString Msg = Winner->GetPlayerState<ABaseBallPlayerState>()->PlayerNameString + TEXT(" 승리!");

	for (auto& Player : AllPlayerControllers)
	{
		if (!IsValid(Player)) continue;

		Player->NotificationText = FText::FromString(Msg);

		if (Player == Winner)
			Player->StatusText = FText::FromString(TEXT("승리했습니다!"));
		else
			Player->StatusText = FText::FromString(TEXT("패배했습니다..."));
	}
}

void ABaseBallGamemodeBase::HandleLose(ABaseBallPlayerController* Loser)
{
	ResetGame();

	FString Msg = Loser->GetPlayerState<ABaseBallPlayerState>()->PlayerNameString + TEXT(" OUT 3회로 패배!");

	for (auto& Player : AllPlayerControllers)
	{
		if (!IsValid(Player)) continue;

		Player->NotificationText = FText::FromString(Msg);

		if (Player == Loser)
			Player->StatusText = FText::FromString(TEXT("패배했습니다..."));
		else
			Player->StatusText = FText::FromString(TEXT("승리했습니다!"));
	}
}


void ABaseBallGamemodeBase::ResetGame()
{
	SecretNumberString = GenerateSecretNumber();

	for (auto& Player : AllPlayerControllers)
	{
		if (ABaseBallPlayerState* PS = Player->GetPlayerState<ABaseBallPlayerState>())
		{
			PS->CurrentOutCount = 0;
		}
		
	}

	ChoiceTurn();
}

void ABaseBallGamemodeBase::HandleTurnTimeout()
{
	if (!IsValid(CurrentTurnPlayer)) return;

	ABaseBallPlayerState* PS = CurrentTurnPlayer->GetPlayerState<ABaseBallPlayerState>();
	if (!IsValid(PS)) return;
	
	if (bPlayerActedThisTurn) return;
	
	PS->CurrentOutCount++;

	CurrentTurnPlayer->StatusText = FText::FromString(
		FString::Printf(TEXT("시간 초과 → OUT!\n현재 OUT: %d / %d"),
						PS->CurrentOutCount, PS->MaxOutCount));

	CurrentTurnPlayer->NotificationText = FText::FromString(TEXT("시간 초과로 OUT 처리되었습니다."));
	
	if (PS->CurrentOutCount >= PS->MaxOutCount)
	{
		HandleLose(CurrentTurnPlayer);
		return;
	}
	
	SwitchTurn();
}

void ABaseBallGamemodeBase::ChoiceTurn()
{
	if (AllPlayerControllers.Num() == 0) return;

	CurrentTurnIndex = 0;
	CurrentTurnPlayer = AllPlayerControllers[0];

	for (auto& Player : AllPlayerControllers)
	{
		if (!IsValid(Player)) continue;
		if (Player == CurrentTurnPlayer)
			Player->NotificationText = FText::FromString(TEXT("당신의 턴입니다."));
		else
			Player->NotificationText = FText::FromString(TEXT("상대의 턴입니다."));
	}

	CurrentTurnTime = TurnTimeLimit;
	bPlayerActedThisTurn = false;
}

void ABaseBallGamemodeBase::SwitchTurn()
{
	if (AllPlayerControllers.Num() <= 1)
		return;

	CurrentTurnIndex = (CurrentTurnIndex + 1) % AllPlayerControllers.Num();
	CurrentTurnPlayer = AllPlayerControllers[CurrentTurnIndex];

	for (auto& Player : AllPlayerControllers)
	{
		if (!IsValid(Player)) continue;
		if (Player == CurrentTurnPlayer)
			Player->NotificationText = FText::FromString(TEXT("당신의 턴입니다."));
		else
			Player->NotificationText = FText::FromString(TEXT("상대의 턴입니다."));
	}

	CurrentTurnTime = TurnTimeLimit;
	bPlayerActedThisTurn = false;
}


FString ABaseBallGamemodeBase::GenerateSecretNumber()
{
	TArray<int32> N;
	for (int32 i = 1; i <= 9; ++i) N.Add(i);

	FString Out;
	for (int i = 0; i < 3; i++)
	{
		int32 Index = FMath::RandRange(0, N.Num() - 1);
		Out.Append(FString::FromInt(N[Index]));
		N.RemoveAt(Index);
	}

	UE_LOG(LogTemp, Error, TEXT(" Secret Number : %s"), *Out);

	return Out;
}

FString ABaseBallGamemodeBase::JudgeResult(const FString& Secret, const FString& Guess)
{
	int32 S = 0, B = 0;

	for (int32 i = 0; i < 3; i++)
	{
		if (Secret[i] == Guess[i])
			S++;
		else if (Secret.Contains(FString::Chr(Guess[i])))
			B++;
	}

	if (S == 0 && B == 0)
		return TEXT("OUT");

	return FString::Printf(TEXT("%dS%dB"), S, B);
}
