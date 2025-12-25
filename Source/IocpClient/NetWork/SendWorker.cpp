// Fill out your copyright notice in the Description page of Project Settings.


#include "SendWorker.h"
#include "Sockets.h"
#include "HAL/RunnableThread.h"
#include "../ClientGameInstance.h"
#include "HAL/Event.h"
#include "GenericPlatform/GenericPlatformProcess.h"

SendWorker::SendWorker(FSocket* InSocket, class UClientGameInstance* InGameInstance) : Socket(InSocket), GameInstanceRef(InGameInstance)
{
    //이벤트 풀에서 이벤트를 가져와서 초기화
    SendSignal = FPlatformProcess::GetSynchEventFromPool(false);
}

SendWorker::~SendWorker()
{
    //스레드 종료
	if (Thread)
	{
		Thread->Kill(true);
		delete Thread;
	}

    //이벤트 객체 반납
    if (SendSignal)
    {
        FPlatformProcess::ReturnSynchEventToPool(SendSignal);
        SendSignal = nullptr;
    }
}

bool SendWorker::Init()
{
	bRunning = true;
	return true;
}

uint32 SendWorker::Run()
{
    while (bRunning && Socket)
    {
        // GameInstance가 살아있는지 확인
        if (!GameInstanceRef.IsValid())
        {
            break;
        }

        UClientGameInstance* GI = GameInstanceRef.Get();
        TArray<uint8> PacketData;

        // 큐에서 보낼 패킷 꺼내기
        if (GI->PopSendPacketOnQue(PacketData))
        {
            int32 BytesSent = 0;
            // 소켓으로 전송
            bool bSuccessful = Socket->Send(PacketData.GetData(), PacketData.Num(), BytesSent);

            if (!bSuccessful)
            {
                // 전송 실패 처리
                UE_LOG(LogTemp, Log, TEXT("전송 실패"));
            }
            else 
            {
                UE_LOG(LogTemp, Log, TEXT("전송 성공"));
            }
        }
        else
        {
            // 보낼 게 없으면 슬립(CV방식 대기)
            if (bRunning)
            {
                SendSignal->Wait(1000); // 1초마다 자동으로 한번씩 깨어남
            }
        }
    }
    return 0;
}

void SendWorker::Stop()
{
	bRunning = false;
    WakeUp();
}

void SendWorker::Exit()
{
}
void SendWorker::Start()
{
	Thread = FRunnableThread::Create(this, TEXT("SendThread"));
}

void SendWorker::WakeUp()
{
    if (SendSignal)
    {
        // Wait하고 있던 스레드 깨움 Conditional_varialbe의 Notify_one과 동일 동작
        SendSignal->Trigger();
    }

}
