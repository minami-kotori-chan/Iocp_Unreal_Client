// Fill out your copyright notice in the Description page of Project Settings.


#include "ClientGameInstance.h"
#include "Sockets.h"
#include "SocketSubsystem.h"
#include "Networking.h"
#include "IPAddress.h"
#include "NetWork/RecvWorker.h"
#include "NetWork/SendWorker.h"
#include "Packet/PacketStruct.h"
#include "NetWork/ClientPacketProcessor.h"
#include "NetWork/NetworkProcessor.h"
#include "WorldObjectSubSystem.h"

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

        OnConnected();

        // 월드 서브시스템 가져오기
        UWorldObjectSubSystem* MySubsystem = GetWorld()->GetSubsystem<UWorldObjectSubSystem>();
        if (MySubsystem)
        {
            // 게임모드에 설정된 값을 서브시스템에 전달
            MySubsystem->PlayerClass = this->PlayerClass;
            MySubsystem->OtherPlayerClass = this->OtherPlayerClass;
            MySubsystem->MonsterClass = this->MonsterClass;
        }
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

void UClientGameInstance::OnConnected()
{
    //수신 스레드 시작
    recvWorker = new RecvWorker(Socket, this);
    recvWorker->Start();

    //송신 스레드 시작
    sendWorker = new SendWorker(Socket, this);
    sendWorker->Start();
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
    // SendWorker 정리
    if (sendWorker)
    {
        sendWorker->Stop();
        delete sendWorker;
        sendWorker = nullptr;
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

bool UClientGameInstance::EmptyQue()
{
    //queue가 비었으면 true
    return RecvPacketQueue.IsEmpty();
}

void UClientGameInstance::PushPacketOnQue(TArray<uint8>&& InPacket)
{
    //que에 패킷을 넣음
    RecvPacketQueue.Enqueue(MoveTemp(InPacket));
}

bool UClientGameInstance::PopPacketOnQue(TArray<uint8>& OutPacket)
{
    return RecvPacketQueue.Dequeue(OutPacket);
}

void UClientGameInstance::SendPacket(TArray<uint8>&& InPacketData)
{
    SendQueue.Enqueue(MoveTemp(InPacketData));


    if (sendWorker)
    {
        sendWorker->WakeUp();
    }
}
bool UClientGameInstance::PopSendPacketOnQue(TArray<uint8>& OutPacket)
{
    return SendQueue.Dequeue(OutPacket);
}

void UClientGameInstance::SendMovingData(const FVector& Location, const FRotator& Rotation,uint8 State)
{
    NetworkProcessor::HandleMoveReq(this, Location, Rotation,State);
}

void UClientGameInstance::SendChatData(const FString& Message)
{
    NetworkProcessor::HandleChatReq(this, Message);
}

void UClientGameInstance::SendAttack(const FVector& Location, const FRotator& Rotation)
{
    NetworkProcessor::HandleAttackReq(this, Location, Rotation);
}

void UClientGameInstance::EnterRoom(int32 RoomId)
{
    NetworkProcessor::HandleEnterRoomReq(this,(uint16)RoomId);
}

void UClientGameInstance::ExitRoom()
{
    NetworkProcessor::HandleExitRoomReq(this);
}

void UClientGameInstance::Tick(float DeltaTime)
{
    //매 틱마다 확인하고 있는데 틱마다 말고 0.2초마다가 적당할듯
    ProcessPacket();
}

void UClientGameInstance::ProcessPacket()
{
    while (!RecvPacketQueue.IsEmpty())//큐가 빌때까지 처리함
    {
        TArray<uint8> PacketData;
        if (RecvPacketQueue.Dequeue(PacketData))
        {
            PacketHead* Header = reinterpret_cast<PacketHead*>(PacketData.GetData());
            
            // 패킷 ID에 해당하는 함수 자동 호출 (너무 길어지면 해시사용 고려하자)
            switch (Header->PacketId)
            {
            case PACKET_ID::LOGIN_RESPONSE ://로그인 패킷과 게스트 로그인 패킷은 구조적으로 동일함 다만 로그인은 실패할 수 있음(실패시 SUCCESS만 날아옴)

            case PACKET_ID::GUEST_RESPONSE:
                ClientPacketProcessor::HandleLogin(this, PacketData); // 정적 함수 호출
                NetworkProcessor::HandleEnterRoomReq(this,0);
                break;
            case PACKET_ID::MESSAGE_RESPONSE:
                //ClientPacketProcessor::HandleChat(this, PacketData);
                NetworkProcessor::HandleGuestLoginReq(this,FString("Test"));
                break;
            case PACKET_ID::GAME_ROOM_ENTER_RESPONSE:
                ClientPacketProcessor::HandleRoomEnter(this, PacketData);
                break;
            case PACKET_ID::NOTICE_ROOM_NEW_USER:
                ClientPacketProcessor::HandleNoticeRoomEnter(this, PacketData);
                break;
            case PACKET_ID::EXIT_ROOM_RESPONSE:
                ClientPacketProcessor::HandleRoomExit(this, PacketData);
                break;
            case PACKET_ID::NOTICE_ROOM_EXIT_USER:
                ClientPacketProcessor::HandleNoticeRoomExit(this, PacketData);
                break;
            case PACKET_ID::UNIT_MOVING_DATA_RESPONSE:
                ClientPacketProcessor::HandleMove(this, PacketData);
                break;
            case PACKET_ID::GAME_MESSAGE_RESPONSE:
                ClientPacketProcessor::HandleChat(this, PacketData);
                break;
            case PACKET_ID::MONSTER_DATA:
                ClientPacketProcessor::HandleMonsterData(this, PacketData);
                break;
            case PACKET_ID::NOTICE_USER_ATTACK:
                ClientPacketProcessor::HandleAttack(this, PacketData);
                break;
            case PACKET_ID::MONSTER_ATTACK:
                ClientPacketProcessor::HandleMonsterAttack(this, PacketData);
                break;
            case PACKET_ID::NOTICE_MONSTER_DEAD:
                ClientPacketProcessor::HandleMonsterDead(this, PacketData);
                break;
            default :
                break;
            }
            
        }
    }
}
