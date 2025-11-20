// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "BaseBallPlayerController.generated.h"

class UBaseBallChatInput;
class UUserWidget;

UCLASS()
class MULTIBASEBALLGAME_API ABaseBallPlayerController : public APlayerController
{
	GENERATED_BODY()
public:
	ABaseBallPlayerController();
	virtual void BeginPlay() override;
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;

	void SetChatMessageString(const FString& InChatMessageString);
	void PrintChatMessageString(const FString& InChatMessageString);

	UFUNCTION(Client,Reliable)
	void ClientRPCPrintChatMessageString(const FString& InChatMessageString);

	UFUNCTION(Server,Reliable)
	void ServerRPCPrintChatMessageString(const FString& InChatMessageString);

	UPROPERTY(Replicated, BlueprintReadOnly)
	FText NotificationText;

	UPROPERTY(Replicated, BlueprintReadOnly)
	FText StatusText;



	
protected:
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UBaseBallChatInput> ChatInputWidgetClass;
	
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UBaseBallChatInput> ChatInputWidgetInstance;

	FString ChatMessageString;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UUserWidget> NotificationTextWidgetClass;

	UPROPERTY()
	TObjectPtr<UUserWidget> NotificationTextWidgetInstance;

	

};
