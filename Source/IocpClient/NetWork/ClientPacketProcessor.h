// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "../Packet/PacketStruct.h"
/**
 * 
 */

class UClientGameInstance;

class IOCPCLIENT_API ClientPacketProcessor
{
public:
    /////////////////
    /*수신 패킷 처리*/
    /////////////////
    // 로그인 패킷 처리
    static void HandleLogin(UClientGameInstance* GameInstance, const TArray<uint8>& Data);

    // 로그인 패킷 처리
    static void HandleGuestLogin(UClientGameInstance* GameInstance, const TArray<uint8>& Data);

    // 이동 패킷 처리
    static void HandleMove(UClientGameInstance* GameInstance, const FVector& Location, const FRotator& Rotation);

    // 채팅 패킷 처리
    static void HandleChat(UClientGameInstance* GameInstance, const TArray<uint8>& Data);

    /////////////////
    /*송신 패킷 처리*/
    /////////////////

protected:



private:



};
