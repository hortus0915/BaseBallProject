// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/BaseBallPawn.h"

#include "MultiBaseBallGame.h"


ABaseBallPawn::ABaseBallPawn()
{

	PrimaryActorTick.bCanEverTick = true;

}

void ABaseBallPawn::BeginPlay()
{
	Super::BeginPlay();

	FString NetRoleString = MultiBaseBallGameFunctionLibrary::GetRoleString(this);
	FString CombinedString = FString::Printf(TEXT("BaseBallPawn::BeginPlay() %s [%s]"), *MultiBaseBallGameFunctionLibrary::GetNetModeString(this), *NetRoleString);
	MultiBaseBallGameFunctionLibrary::MyPrintString(this, CombinedString, 10.f);
	
}

void ABaseBallPawn::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	FString NetRoleString = MultiBaseBallGameFunctionLibrary::GetRoleString(this);
	FString CombinedString = FString::Printf(TEXT("BaseBallPawn::PossessedBy() %s [%s]"), *MultiBaseBallGameFunctionLibrary::GetNetModeString(this), *NetRoleString);
	MultiBaseBallGameFunctionLibrary::MyPrintString(this, CombinedString, 10.f);
}


