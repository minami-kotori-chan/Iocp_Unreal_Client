// Fill out your copyright notice in the Description page of Project Settings.


#include "ClientPacketProcessor.h"
#include "../Packet/PacketStruct.h"

void ClientPacketProcessor::HandleLogin(UClientGameInstance* GameInstance, const TArray<uint8>& Data)
{


}

void ClientPacketProcessor::HandleGuestLogin(UClientGameInstance* GameInstance, const TArray<uint8>& Data)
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
    // ※ 만약 한글이 깨지면 UTF8_TO_TCHAR 대신 ANSI_TO_TCHAR를 사용하세요.

    UE_LOG(LogTemp, Log, TEXT("채팅 수신: %s"), *Msg);
}
