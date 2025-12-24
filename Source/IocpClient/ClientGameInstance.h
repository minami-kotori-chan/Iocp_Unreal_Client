// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "ClientGameInstance.generated.h"

/**
 * 
 */
UCLASS()
class IOCPCLIENT_API UClientGameInstance : public UGameInstance
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable)
	void ConnectServer();
	UFUNCTION(BlueprintCallable)
	void DisConnectServer();

protected:


private:
	class FSocket* Socket=nullptr;
	FString IPAddress = TEXT("127.0.0.1");
	uint16 port = 11021;

	class RecvWorker* recvWorker = nullptr;
};
