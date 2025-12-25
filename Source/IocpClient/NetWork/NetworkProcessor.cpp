// Fill out your copyright notice in the Description page of Project Settings.


#include "NetworkProcessor.h"
#include "../Packet/PacketStruct.h"
#include "../ClientGameInstance.h"

void NetworkProcessor::HandleLoginReq(UClientGameInstance* GameInstance, const TArray<uint8>& Data)
{

}

void NetworkProcessor::HandleGuestLoginReq(UClientGameInstance* GameInstance, const FString& UserName)
{
    // 1. 패킷 구조체 생성 및 채우기
    GuestPacket Packet;
    Packet.PacketId = PACKET_ID::GUEST_REQUEST;
    Packet.PacketSize = sizeof(GuestPacket);


    // 문자열 처리: FString -> char[] (Safe Copy)
    // TCHAR_TO_ANSI를 사용하거나, 바로 복사
    FTCHARToUTF8 Convert(*UserName);
    FMemory::Memset(Packet.UserName, 0, sizeof(Packet.UserName)); // 0으로 초기화

    // 넘치지 않게 복사 (최대 31자 + null)
    int32 CopyLen = FMath::Min(Convert.Length(), (int32)(sizeof(Packet.UserName) - 1));
    FMemory::Memcpy(Packet.UserName, Convert.Get(), CopyLen);

    // 2. 전송
    PushPacketOnQue(GameInstance, (uint8*)&Packet, Packet.PacketSize);

    UE_LOG(LogTemp, Log, TEXT("[Send] GuestLoginReq:, Name=%s"), *UserName);
}

void NetworkProcessor::HandleMoveReq(UClientGameInstance* GameInstance, const FVector& Location, const FRotator& Rotation)
{

}

void NetworkProcessor::HandleChatReq(UClientGameInstance* GameInstance, const TArray<uint8>& Data)
{

}

void NetworkProcessor::PushPacketOnQue(UClientGameInstance* GameInstance,TArray<uint8>&& Data)
{
	GameInstance->SendPacket(MoveTemp(Data));
}

void NetworkProcessor::PushPacketOnQue(UClientGameInstance* GameInstance, uint8* Packet, uint64 DataSize)
{
    if (!GameInstance) return;

    // 1. TArray<uint8> 버퍼 생성
    TArray<uint8> SendBuffer;
    SendBuffer.SetNumUninitialized(DataSize);

    // 2. 메모리 복사 (Struct -> TArray)
    FMemory::Memcpy(SendBuffer.GetData(), Packet, DataSize);

    // 3. GameInstance의 전송 함수 호출 (큐에 넣고 워커 깨우기)
    PushPacketOnQue(GameInstance, MoveTemp(SendBuffer));
}
