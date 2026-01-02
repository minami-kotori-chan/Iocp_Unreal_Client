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
	void OnConnected();
	UFUNCTION(BlueprintCallable)
	void DisConnectServer();
	//리시브큐 관련 함수들//
	void PushPacketOnQue(TArray<uint8>&& InPacket);//데이터를 넣을때는 반드시 move해야함
	bool PopPacketOnQue(TArray<uint8>& OutPacket);
	bool EmptyQue();

	//전송 패킷 큐에 담는 함수//
	void SendPacket(TArray<uint8>&& InPacketData);//데이터를 넣을때는 반드시 move해야함
	bool PopSendPacketOnQue(TArray<uint8>& OutPacket);

	void SendMovingData(const FVector& Location, const FRotator& Rotation,uint8 State=0);

	void SendChatData(const FString& Message);

	void SendAttack(const FVector& Location, const FRotator& Rotation);

	UFUNCTION(BlueprintCallable)
	void EnterRoom(int32 RoomId);

	UFUNCTION(BlueprintCallable)
	void ExitRoom();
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

	//TQueue는 스레드세이프한 자료구조임

	class RecvWorker* recvWorker = nullptr;
	TQueue<TArray<uint8>> RecvPacketQueue;


	class SendWorker* sendWorker = nullptr;
	TQueue<TArray<uint8>> SendQueue;

	UPROPERTY(EditAnywhere)
	TSubclassOf<AActor> PlayerClass;

	UPROPERTY(EditAnywhere)
	TSubclassOf<AActor> OtherPlayerClass;

	UPROPERTY(EditAnywhere)
	TSubclassOf<AActor> MonsterClass;
};
