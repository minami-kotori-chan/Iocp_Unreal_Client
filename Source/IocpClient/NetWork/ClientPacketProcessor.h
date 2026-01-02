// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "../Packet/PacketStruct.h"
/**
 * 
 */

class UClientGameInstance;
class UWorldObjectSubSystem;

class IOCPCLIENT_API ClientPacketProcessor
{
public:
    /////////////////
    /*수신 패킷 처리*/
    /////////////////
    // 로그인 패킷 처리
    static void HandleLogin(UClientGameInstance* GameInstance, const TArray<uint8>& Data);

    // 게스트로그인 패킷 처리
    static void HandleGuestLogin(UClientGameInstance* GameInstance, const TArray<uint8>& Data);

    // 방 입장 완료 패킷 처리
    static void HandleRoomEnter(UClientGameInstance* GameInstance, const TArray<uint8>& Data);

    // 방입장 알림 패킷 처리
    static void HandleNoticeRoomEnter(UClientGameInstance* GameInstance, const TArray<uint8>& Data);

    // 방퇴장 요청 응답 처리
    static void HandleRoomExit(UClientGameInstance* GameInstance, const TArray<uint8>& Data);

    // 방퇴장 알림 처리
    static void HandleNoticeRoomExit(UClientGameInstance* GameInstance, const TArray<uint8>& Data);

    // 이동 패킷 처리
    static void HandleMove(UClientGameInstance* GameInstance, const TArray<uint8>& Data);

    // 몬스터 패킷 처리
    static void HandleMonsterData(UClientGameInstance* GameInstance, const TArray<uint8>& Data);

    // 채팅 패킷 처리
    static void HandleChat(UClientGameInstance* GameInstance, const TArray<uint8>& Data);

    static void HandleAttack(UClientGameInstance* GameInstance, const TArray<uint8>& Data);

    static void HandleMonsterAttack(UClientGameInstance* GameInstance, const TArray<uint8>& Data);
    
    static void HandleMonsterDead(UClientGameInstance* GameInstance, const TArray<uint8>& Data);
protected:



private:
    static FORCEINLINE UWorldObjectSubSystem* GetObjectSubSystem(UClientGameInstance* GameInstance);


};
