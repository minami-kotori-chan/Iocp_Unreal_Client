// Fill out your copyright notice in the Description page of Project Settings.


#include "ClientGameInstance.h"
#include "Sockets.h"
#include "SocketSubsystem.h"
#include "Networking.h"
#include "IPAddress.h"
#include "NetWork/RecvWorker.h"

void UClientGameInstance::ConnectServer()
{
    // 이미 소켓이 있다면 연결 중단 혹은 무시
    if (Socket != nullptr)
    {
        UE_LOG(LogTemp, Warning, TEXT("소켓이 이미 초기화 되어있음"));
        return;
    }

    // 소켓 서브시스템 가져오기
    ISocketSubsystem* SocketSubsystem = ISocketSubsystem::Get(PLATFORM_SOCKETSUBSYSTEM);
    if (SocketSubsystem == nullptr)
    {
        UE_LOG(LogTemp, Error, TEXT("소켓 서브시스템 오류"));
        return;
    }

    // 소켓 생성 (TCP)
    Socket = SocketSubsystem->CreateSocket(NAME_Stream, TEXT("MyIOCPClientSocket"), false);
    if (Socket == nullptr)
    {
        UE_LOG(LogTemp, Error, TEXT("소켓 생성 실패"));
        return;
    }

    // IP 주소 파싱 및 설정
    TSharedRef<FInternetAddr> InternetAddr = SocketSubsystem->CreateInternetAddr();
    FIPv4Address IPv4;

    // 문자열 IP를 FIPv4Address 구조체로 변환
    bool bIsValidIP = FIPv4Address::Parse(IPAddress, IPv4);
    if (bIsValidIP)
    {
        InternetAddr->SetIp(IPv4.Value);
        InternetAddr->SetPort(port);

        UE_LOG(LogTemp, Log, TEXT("%s:%d에 성공적으로 접속시도 되었음"), *IPAddress, port);
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("올바르지 않은 서버 주소 : %s"), *IPAddress);
        DisConnectServer(); // 생성된 소켓 정리
        return;
    }

    // 서버 연결 시도 (Blocking 함수임)
    bool bConnected = Socket->Connect(*InternetAddr);

    if (bConnected)
    {
        UE_LOG(LogTemp, Log, TEXT("서버 접속 성공"));
        if (GEngine)
        {
            FString ConnectMsg = FString::Printf(TEXT("서버 접속 성공 : %s:%d"), *IPAddress, port);
            GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, ConnectMsg);
        }

        //수신 스레드 시작
        recvWorker = new RecvWorker(Socket);
        recvWorker->Start();
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("서버 접속 실패"));
        if (GEngine)
        {
            GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("서버 접속 실패"));
        }
        DisConnectServer(); // 실패 시 리소스 정리
    }
}

void UClientGameInstance::DisConnectServer()
{
    // 스레드 먼저 종료
    if (recvWorker)
    {
        recvWorker->Stop();
        delete recvWorker; // 소멸자에서 Thread Kill 호출됨
        recvWorker = nullptr;
    }

    if (Socket)
    {
        // 소켓 닫기
        Socket->Close();

        // 메모리 해제
        ISocketSubsystem* SocketSubsystem = ISocketSubsystem::Get(PLATFORM_SOCKETSUBSYSTEM);
        if (SocketSubsystem)
        {
            SocketSubsystem->DestroySocket(Socket);
        }

        Socket = nullptr;
        UE_LOG(LogTemp, Log, TEXT("연결 해제"));
    }
}
