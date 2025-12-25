// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "HAL/Runnable.h"
#include "Sockets.h"
#include "UObject/WeakObjectPtr.h"
/**
 * 
 */

class IOCPCLIENT_API RecvWorker : public FRunnable
{
public:
    //생성자는 소켓을 인자로 받음
    RecvWorker(FSocket* InSocket,class UClientGameInstance* InGameInstance=nullptr);
    virtual ~RecvWorker();

    // FRunnable 인터페이스 구현
    virtual bool Init() override;
    virtual uint32 Run() override;
    virtual void Stop() override;
    virtual void Exit() override;

    // 스레드 시작 관리
    void Start();

private:
    

    // 스레드
    class FRunnableThread* Thread = nullptr;

    // 통신용 소켓 (GameInstance에서 넘겨받음)
    FSocket* Socket = nullptr;

    // 스레드 실행 여부 플래그
    FThreadSafeBool bRunning = false;

    // 수신 버퍼
    TArray<uint8> RecvBuffer;
    static const int32 RecvBufferSize = 4096;
    uint8 TempBuffer[RecvBufferSize];

    TWeakObjectPtr<UClientGameInstance> GameInstanceRef;
};
