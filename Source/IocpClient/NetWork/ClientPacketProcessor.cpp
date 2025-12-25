// Fill out your copyright notice in the Description page of Project Settings.


#include "ClientPacketProcessor.h"
#include "../Packet/PacketStruct.h"

void ClientPacketProcessor::HandleLogin(UClientGameInstance* GameInstance, const TArray<uint8>& Data)
{
    const LoginResult* Pkt = reinterpret_cast<const LoginResult*>(Data.GetData());
    // 패킷 헤더에 적힌 전체 크기에서 헤더 크기를 빼서 길이 계산
    if (Pkt->Success == false) return;

    int32 HeaderSize = sizeof(PacketHead);
    int32 MsgLen = Pkt->NameSize;

    // 문자열 생성
    FString UserName = FString(MsgLen, UTF8_TO_TCHAR(Pkt->UserName));

    UE_LOG(LogTemp, Log, TEXT("로그인 완료 : %s"), *UserName);

}

void ClientPacketProcessor::HandleGuestLogin(UClientGameInstance* GameInstance, const TArray<uint8>& Data)
{

}

void ClientPacketProcessor::HandleNoticeRoomEnter(UClientGameInstance* GameInstance, const TArray<uint8>& Data)
{

}

void ClientPacketProcessor::HandleNoticeRoomExit(UClientGameInstance* GameInstance, const TArray<uint8>& Data)
{

}

void ClientPacketProcessor::HandleMove(UClientGameInstance* GameInstance, const FVector& Location, const FRotator& Rotation)
{

}

void ClientPacketProcessor::HandleChat(UClientGameInstance* GameInstance, const TArray<uint8>& Data)
{
	const MessagePacket* Pkt = reinterpret_cast<const MessagePacket*>(Data.GetData());
    // 패킷 헤더에 적힌 전체 크기에서 헤더 크기를 빼서 길이 계산
    int32 HeaderSize = sizeof(PacketHead);
    int32 MsgLen = Pkt->PacketSize - HeaderSize;

    // 문자열 생성
    FString Msg = FString(MsgLen, UTF8_TO_TCHAR(Pkt->Msg));

    UE_LOG(LogTemp, Log, TEXT("채팅 수신: %s"), *Msg);
}
