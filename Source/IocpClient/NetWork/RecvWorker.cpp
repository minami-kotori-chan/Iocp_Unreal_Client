// Fill out your copyright notice in the Description page of Project Settings.


#include "RecvWorker.h"
#include "HAL/RunnableThread.h"
#include "../Packet/PacketStruct.h"
#include "../ClientGameInstance.h"

RecvWorker::RecvWorker(FSocket* InSocket, UClientGameInstance* InGameInstance) : Socket(InSocket), GameInstanceRef(InGameInstance)
{

}

RecvWorker::~RecvWorker()
{
    if (Thread)
    {
        Thread->Kill(true);
        delete Thread;
    }
}

bool RecvWorker::Init() 
{
    bRunning = true;
    return true;
}

uint32 RecvWorker::Run()
{

    
    while (bRunning && Socket)
    {
        int32 BytesRead = 0;

        // 소켓에서 데이터 읽기 시도
        if (Socket->Recv(TempBuffer, RecvBufferSize, BytesRead))
        {
            if (BytesRead > 0)
            {
                // 읽은 데이터를 메인 버퍼 뒤에 추가 (Append)
                RecvBuffer.Append(TempBuffer, BytesRead);

                // 패킷 조립 시도 (데이터가 남아있을 수 있으므로 반복문)
                while (RecvBuffer.Num() >= sizeof(PacketHead))
                {
                    // 버퍼의 맨 앞부분을 헤더로 해석 (복사 없이 캐스팅)
                    PacketHead* Header = reinterpret_cast<PacketHead*>(RecvBuffer.GetData());
                    // 패킷의 전체 크기 확인
                    // 서버가 보낸 사이즈가 버퍼 크기 이상이거나 0이면 에러 처리 필요
                    if (Header->PacketSize <= 0 || Header->PacketSize > 1024 * 4)
                    {
                        break;
                    }

                    // 패킷 전체가 다 도착했는지 확인
                    if (RecvBuffer.Num() >= Header->PacketSize)
                    {
                        // 패킷 완성
                        TArray<uint8> PacketData;
                        PacketData.Append(RecvBuffer.GetData(), Header->PacketSize);

                        UE_LOG(LogTemp, Log, TEXT("Packet Completed! ID: %d, Size: %d"), (int)Header->PacketId, Header->PacketSize);
                        if (GameInstanceRef.IsValid())
                        {
                            UClientGameInstance* GI = GameInstanceRef.Get();
                            GI->PushPacketOnQue(MoveTemp(PacketData));
                        }
                        // 처리한 패킷만큼 버퍼 앞에서 제거
                        RecvBuffer.RemoveAt(0, Header->PacketSize);
                    }
                    else
                    {
                        // 아직 바디 데이터가 덜 도착함 -> 다음 Recv를 기다림
                        break;
                    }
                }
            }
        }
        else
        {
            // 연결 끊김 감지 등
            // FPlatformProcess::Sleep(0.01f);
        }
    }
     return 0;
}

void RecvWorker::Stop()
{
    bRunning = false;
}

void RecvWorker::Exit()
{
}

void RecvWorker::Start()
{
    // 스레드 생성 및 시작
    Thread = FRunnableThread::Create(this, TEXT("RecvThread"));
}