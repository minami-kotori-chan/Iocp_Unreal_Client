// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

/**
 * 
 */
class UClientGameInstance;
class IOCPCLIENT_API NetworkProcessor
{
public:
    /////////////////
    /*송신 패킷 처리*/
    /////////////////
    // 로그인 패킷 처리
    static void HandleLoginReq(UClientGameInstance* GameInstance, const TArray<uint8>& Data);

    // 로그인 패킷 처리
    static void HandleGuestLoginReq(UClientGameInstance* GameInstance, const FString& UserName);

    // 방 입장 패킷 처리
    static void HandleEnterRoomReq(UClientGameInstance* GameInstance, const uint16 RoomNumber);

    // 방 나가기 패킷 처리
    static void HandleExitRoomReq(UClientGameInstance* GameInstance);

    // 이동 패킷 처리
    static void HandleMoveReq(UClientGameInstance* GameInstance, const FVector& Location, const FRotator& Rotation);

    // 이동 패킷 처리(상태 추가)
    static void HandleMoveReq(UClientGameInstance* GameInstance, const FVector& Location, const FRotator& Rotation,const uint8 State);

    // 채팅 패킷 처리
    static void HandleChatReq(UClientGameInstance* GameInstance, const FString& Message);

    static void HandleAttackReq(UClientGameInstance* GameInstance, const FVector& Location, const FRotator& Rotation);

    

protected:



private:
    //내부적으로 send하는 함수(게임인스턴스에서 불러와서 해야하는거 랩핑함 인라인함수로 만들어도 상관없을듯)
    static FORCEINLINE void PushPacketOnQue(UClientGameInstance* GameInstance, TArray<uint8>&& Data);
    static FORCEINLINE void PushPacketOnQue(UClientGameInstance* GameInstance, uint8* Packet,uint64 DataSize);

};