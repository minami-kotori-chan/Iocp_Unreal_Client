// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "HAL/Runnable.h"
#include "UObject/WeakObjectPtr.h"
#include "HAL/Event.h"
/**
 * 
 */
class UClientGameInstance;
class FSocket;

class IOCPCLIENT_API SendWorker : public FRunnable
{
public:
    SendWorker(FSocket* InSocket, UClientGameInstance* InGameInstance);
    virtual ~SendWorker();

    virtual bool Init() override;
    virtual uint32 Run() override;
    virtual void Stop() override;
    virtual void Exit() override;

    void Start();

    void WakeUp();

protected:



private:
    // 스레드
    class FRunnableThread* Thread = nullptr;

    // 통신용 소켓 (GameInstance에서 넘겨받음)
    FSocket* Socket = nullptr;

    // 스레드 실행 여부 플래그
    FThreadSafeBool bRunning = false;
    TWeakObjectPtr<UClientGameInstance> GameInstanceRef;

    FEventRef SendSignal;
};
