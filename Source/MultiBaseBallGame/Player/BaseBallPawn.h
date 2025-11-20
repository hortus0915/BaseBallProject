// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "BaseBallPawn.generated.h"

UCLASS()
class MULTIBASEBALLGAME_API ABaseBallPawn : public APawn
{
	GENERATED_BODY()

public:
	ABaseBallPawn();

protected:
	virtual void BeginPlay() override;

	virtual void PossessedBy(AController* NewController) override;
};
