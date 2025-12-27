// Fill out your copyright notice in the Description page of Project Settings.


#include "NetworkProcessor.h"
#include "../Packet/PacketStruct.h"
#include "../ClientGameInstance.h"

void NetworkProcessor::HandleLoginReq(UClientGameInstance* GameInstance, const TArray<uint8>& Data)
{

}

void NetworkProcessor::HandleGuestLoginReq(UClientGameInstance* GameInstance, const FString& UserName)
{
    // 패킷 구조체 생성 및 채우기
    GuestPacket Packet;
    Packet.PacketId = PACKET_ID::GUEST_REQUEST;
    Packet.PacketSize = sizeof(GuestPacket);
    Packet.NameSize = UserName.Len();

    // 문자열 처리 FString -> char[]
    // TCHAR_TO_ANSI를 사용하거나, 바로 복사
    FTCHARToUTF8 Convert(*UserName);
    FMemory::Memset(Packet.UserName, 0, sizeof(Packet.UserName)); // 0으로 초기화

    // 넘치지 않게 복사 (최대 31자 + null)
    int32 CopyLen = FMath::Min(Convert.Length(), (int32)(sizeof(Packet.UserName) - 1));
    FMemory::Memcpy(Packet.UserName, Convert.Get(), CopyLen);

    // 전송
    PushPacketOnQue(GameInstance, (uint8*)&Packet, Packet.PacketSize);

    UE_LOG(LogTemp, Log, TEXT("[Send] GuestLoginReq:, Name=%s NameSize : %d"), *UserName, Packet.NameSize);
}

void NetworkProcessor::HandleEnterRoomReq(UClientGameInstance* GameInstance, const uint16 RoomNumber)
{
    // 패킷 구조체 생성
    EnterRoomPacket Packet;
    Packet.PacketId = PACKET_ID::GAME_ROOM_ENTER_REQUEST;
    Packet.PacketSize = sizeof(EnterRoomPacket);
    Packet.RoomId = RoomNumber;

    // 전송
    PushPacketOnQue(GameInstance, (uint8*)&Packet, Packet.PacketSize);

    UE_LOG(LogTemp, Log, TEXT("[Send] EnterRoomPacket"));
}

void NetworkProcessor::HandleExitRoomReq(UClientGameInstance* GameInstance)
{
    PacketHead Packet;
    Packet.PacketId = PACKET_ID::GAME_ROOM_EXIT_REQUEST;
    Packet.PacketSize = sizeof(PacketHead);

    PushPacketOnQue(GameInstance, (uint8*)&Packet, Packet.PacketSize);

    UE_LOG(LogTemp, Log, TEXT("[Send] RoomExitPacket"));

}

void NetworkProcessor::HandleMoveReq(UClientGameInstance* GameInstance, const FVector& Location, const FRotator& Rotation)
{
    HandleMoveReq(GameInstance, Location, Rotation,0);
}

void NetworkProcessor::HandleMoveReq(UClientGameInstance* GameInstance, const FVector& Location, const FRotator& Rotation, const uint8 State)
{
    PacketMoveReqWithState Packet;
    Packet.PacketId = PACKET_ID::UNIT_MOVING_DATA_REQUEST;
    Packet.PacketSize = sizeof(PacketMoveReqWithState);
    Packet.x = Location.X;
    Packet.y = Location.Y;
    Packet.z = Location.Z;
    Packet.Yaw = Rotation.Yaw;
    Packet.State = State;

    PushPacketOnQue(GameInstance, (uint8*)&Packet, Packet.PacketSize);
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

    // TArray<uint8> 버퍼 생성
    TArray<uint8> SendBuffer;
    SendBuffer.SetNumUninitialized(DataSize);

    // 메모리 복사 (Struct to TArray)
    FMemory::Memcpy(SendBuffer.GetData(), Packet, DataSize);

    PushPacketOnQue(GameInstance, MoveTemp(SendBuffer));
}
