// Fill out your copyright notice in the Description page of Project Settings.


#include "ClientPacketProcessor.h"
#include "../Packet/PacketStruct.h"
#include "../WorldObjectSubSystem.h"
#include "../ClientGameInstance.h"

void ClientPacketProcessor::HandleLogin(UClientGameInstance* GameInstance, const TArray<uint8>& Data)
{
    const LoginResult* Pkt = reinterpret_cast<const LoginResult*>(Data.GetData());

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

void ClientPacketProcessor::HandleRoomEnter(UClientGameInstance* GameInstance, const TArray<uint8>& Data)
{
    const EnterRoomPacketResponse* Pkt = reinterpret_cast<const EnterRoomPacketResponse*>(Data.GetData());
    GetObjectSubSystem(GameInstance)->ChangeRoomId(Pkt->RoomId);
    GetObjectSubSystem(GameInstance)->ChangeUserId(Pkt->UserId);

    UE_LOG(LogTemp, Log, TEXT("방입장 완료 : %d"), Pkt->RoomId);
}

void ClientPacketProcessor::HandleNoticeRoomEnter(UClientGameInstance* GameInstance, const TArray<uint8>& Data)
{
    const NoticeNewUserEnterGame* Pkt = reinterpret_cast<const NoticeNewUserEnterGame*>(Data.GetData());
    GetObjectSubSystem(GameInstance)->SpawnUser(Pkt->UserId,FVector(Pkt->PlayerLocate.x, Pkt->PlayerLocate.y, Pkt->PlayerLocate.z), FRotator(0.f, Pkt->PlayerLocate.Yaw, 0.f), Pkt->UserId == GetObjectSubSystem(GameInstance)->GetUserId());

    //UE_LOG(LogTemp, Log, TEXT("좌표 : %f %f %f"), Pkt->PlayerLocate.x, Pkt->PlayerLocate.y, Pkt->PlayerLocate.z);
    //UE_LOG(LogTemp, Log, TEXT("유저 아이디 : %d"), Pkt->UserId);
    //UE_LOG(LogTemp, Log, TEXT("유저 스폰 완료"));

}

void ClientPacketProcessor::HandleRoomExit(UClientGameInstance* GameInstance, const TArray<uint8>& Data)
{
    GetObjectSubSystem(GameInstance)->ExitRoom();
}

void ClientPacketProcessor::HandleNoticeRoomExit(UClientGameInstance* GameInstance, const TArray<uint8>& Data)
{
    const NoticeUserExit* Pkt = reinterpret_cast<const NoticeUserExit*>(Data.GetData());
    GetObjectSubSystem(GameInstance)->DespawnUser(Pkt->UserId);
}

void ClientPacketProcessor::HandleMove(UClientGameInstance* GameInstance, const TArray<uint8>& Data)
{
    const PacketMoveRes* Pkt = reinterpret_cast<const PacketMoveRes*>(Data.GetData());
    GetObjectSubSystem(GameInstance)->UpdateUserMovement(Pkt->UserId, FVector(Pkt->x, Pkt->y, Pkt->z),FRotator(0.f,Pkt->Yaw,0.f),Pkt->State,Pkt->Health);
}

enum class MonsterState : UINT8 {
    IDLE = 0,
    PATROLL = 1,
    WALK = 2,
    SPAWNED = 200,
};

void ClientPacketProcessor::HandleMonsterData(UClientGameInstance* GameInstance, const TArray<uint8>& Data)
{
    //UE_LOG(LogTemp, Log, TEXT("몬스터 패킷 수신"));
    const MonsterMovingData* Pkt = reinterpret_cast<const MonsterMovingData*>(Data.GetData());
    GetObjectSubSystem(GameInstance)->SpawnMonster(Pkt->UserId, Pkt->MonsterType
        , FVector(Pkt->x, Pkt->y, Pkt->z), FRotator(0.f, Pkt->Yaw, 0.f), Pkt->State, Pkt->Health);

    /*
    if (Pkt->State == (uint8)MonsterState::SPAWNED)
    {
        GetObjectSubSystem(GameInstance)->SpawnMonster(Pkt->UserId,Pkt->MonsterType
            , FVector(Pkt->x, Pkt->y, Pkt->z), FRotator(0.f, Pkt->Yaw, 0.f), Pkt->State);
    }
    else
    {
        GetObjectSubSystem(GameInstance)->UpdateMonsterMovement(Pkt->UserId, Pkt->MonsterType
            , FVector(Pkt->x, Pkt->y, Pkt->z), FRotator(0.f, Pkt->Yaw, 0.f), Pkt->State);
    }
    */
}

void ClientPacketProcessor::HandleChat(UClientGameInstance* GameInstance, const TArray<uint8>& Data)
{
	const MessagePacketResponse* Pkt = reinterpret_cast<const MessagePacketResponse*>(Data.GetData());
    // 패킷 헤더에 적힌 전체 크기에서 헤더 크기를 빼서 길이 계산
    int32 MsgLen = Pkt->PacketSize - sizeof(PacketHead) - sizeof(Pkt->UserId);

    // 문자열 생성
    FString Msg = FString(MsgLen, UTF8_TO_TCHAR(Pkt->Msg));

    UE_LOG(LogTemp, Log, TEXT("채팅 수신: %s 길이 : %d"), *Msg, Pkt->PacketSize);

    GetObjectSubSystem(GameInstance)->UpdateChatting(Pkt->UserId,Msg);
}

void ClientPacketProcessor::HandleAttack(UClientGameInstance* GameInstance, const TArray<uint8>& Data)
{
    const ExitRoomPacket* Pkt = reinterpret_cast<const ExitRoomPacket*>(Data.GetData());
    GetObjectSubSystem(GameInstance)->OnUserAttack(Pkt->UserId);
}

void ClientPacketProcessor::HandleMonsterAttack(UClientGameInstance* GameInstance, const TArray<uint8>& Data)
{
    const ExitRoomPacket* Pkt = reinterpret_cast<const ExitRoomPacket*>(Data.GetData());
    GetObjectSubSystem(GameInstance)->OnMonsterAttack(Pkt->UserId);
}

void ClientPacketProcessor::HandleMonsterDead(UClientGameInstance* GameInstance, const TArray<uint8>& Data)
{
    const ExitRoomPacket* Pkt = reinterpret_cast<const ExitRoomPacket*>(Data.GetData());
    GetObjectSubSystem(GameInstance)->DespawnMonster(Pkt->UserId);
}

UWorldObjectSubSystem* ClientPacketProcessor::GetObjectSubSystem(UClientGameInstance* GameInstance)
{
    if (GameInstance && GameInstance->GetWorld()) 
    {
        return GameInstance->GetWorld()->GetSubsystem<UWorldObjectSubSystem>();
    }
    return nullptr;
}
