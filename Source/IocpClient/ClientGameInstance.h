// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "Containers/Queue.h"
#include "ClientGameInstance.generated.h"

/**
 * 
 */
UCLASS()
class IOCPCLIENT_API UClientGameInstance : public UGameInstance, public FTickableGameObject
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable)
	void ConnectServer();
	UFUNCTION(BlueprintCallable)
	void DisConnectServer();

	void PushPacketOnQue(TArray<uint8>&& InPacket);

	bool PopPacketOnQue(TArray<uint8> OutPacket);

	bool EmptyQue();

protected:

	// FTickableGameObject 인터페이스 구현
	virtual void Tick(float DeltaTime) override;
	virtual bool IsTickable() const override { return true; } // 항상 Tick 가능
	virtual TStatId GetStatId() const override { RETURN_QUICK_DECLARE_CYCLE_STAT(UClientGameInstance, STATGROUP_Tickables); }

private:
	void ProcessPacket();

	class FSocket* Socket=nullptr;
	FString IPAddress = TEXT("127.0.0.1");
	uint16 port = 11021;

	class RecvWorker* recvWorker = nullptr;
	TQueue<TArray<uint8>> PacketQueue;
};
