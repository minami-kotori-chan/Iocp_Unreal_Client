// Fill out your copyright notice in the Description page of Project Settings.


#include "WorldObjectSubSystem.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"
#include "OtherCharacter.h"
#include "PlayerCharacter.h"

void UWorldObjectSubSystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
}

void UWorldObjectSubSystem::Deinitialize()
{
	PlayerMap.Empty();
	Super::Deinitialize();
}

void UWorldObjectSubSystem::SpawnUser(int32 UserID, FVector Location, FRotator Rotation, bool bIsMyPlayer)
{
	// 이미 존재하는 유저면 스킵
	if (PlayerMap.Contains(UserID))
	{
		UE_LOG(LogTemp, Warning, TEXT("유저 %d는 이미 존재합니다."), UserID);
		return;
	}

	UWorld* World = GetWorld();
	if (!World) return;

	UClass* CharacterClass;
	bIsMyPlayer ? CharacterClass = PlayerClass : CharacterClass = OtherPlayerClass;
	

	if (!CharacterClass)
	{
		UE_LOG(LogTemp, Error, TEXT("액터를 읽을 수 없음"));
		return;
	}

	// 액터 스폰 수행
	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	AActor* NewUser = World->SpawnActor<AActor>(CharacterClass, Location, Rotation, SpawnParams);

	if (NewUser)
	{
		// 4. 맵에 등록
		PlayerMap.Add(UserID, NewUser);

		// 머리 위 텍스트 렌더 등으로 ID 표시 가능
		// NewUser->SetIDTag(UserID); 

		UE_LOG(LogTemp, Log, TEXT("%d 유저 스폰, 위치 : %s"), UserID, *Location.ToString());

		// 5. 만약 '나(MyPlayer)'라면 컨트롤러 빙의(Possess)
		if (bIsMyPlayer)
		{
			APlayerController* PC = World->GetFirstPlayerController();
			if (PC)
			{
				APawn* CharacterPawn = Cast<APawn>(NewUser);
				PlayerInstance = Cast<APlayerCharacter>(NewUser);
				if (CharacterPawn) 
				{
					PC->Possess(CharacterPawn);
					UE_LOG(LogTemp, Log, TEXT("%d번 유저 플레이어 컨트롤"), UserID);
				}
				
			}
		}
	}
}

void UWorldObjectSubSystem::DespawnUser(int32 UserID)
{
	// 1. 맵에서 찾기
	if (AActor** FoundActor = PlayerMap.Find(UserID))
	{
		AActor* ActorToRemove = *FoundActor;

		// 2. 월드에서 제거
		if (ActorToRemove)
		{
			ActorToRemove->Destroy();
		}

		// 3. 맵에서 제거
		PlayerMap.Remove(UserID);
		UE_LOG(LogTemp, Log, TEXT("%d번 유저 삭제"), UserID);
	}
}

void UWorldObjectSubSystem::UpdateUserMovement(int32 UserID, FVector Location, FRotator Rotation,uint8 State)
{
	UE_LOG(LogTemp, Log, TEXT("%d번 유저 좌표 갱신 %s"), UserID, *Location.ToString());
	/*
	if (AActor** FoundActor = PlayerMap.Find(UserID))
	{
		AActor* Character = *FoundActor;

		// 위치 동기화
		// 지금은 단순히 순간이동
		Character->SetActorLocation(Location);
		Character->SetActorRotation(Rotation);
		UE_LOG(LogTemp, Log, TEXT("동기화 완료"));
	}
	*/
	if (this->UserId == UserID) return;
	if (AActor** FoundActor = PlayerMap.Find(UserID))
	{
		AActor* Character = *FoundActor;
		AOtherPlayerCharacter* OtherCharacter = Cast<AOtherPlayerCharacter>(Character);

		if (OtherCharacter)
		{
			//Character->SetActorLocation(Location);
			//Character->SetActorRotation(Rotation);
			OtherCharacter->SetDestination(Location, Rotation);
			OtherCharacter->SetCharacterState(State);
			//UE_LOG(LogTemp, Log, TEXT("동기화 완료"));
		}
		
	}
	
}

void UWorldObjectSubSystem::UpdateChatting(int32 UserID, FString& Message)
{
	//if (UserId == UserID) return;
	if (AActor** FoundActor = PlayerMap.Find(UserID))
	{

		if (PlayerInstance)
		{
			PlayerInstance->RecvChat(FString::FromInt(UserID), Message);
		}

	}
}

AActor* UWorldObjectSubSystem::FindUser(int32 UserID)
{
	if (AActor** FoundActor = PlayerMap.Find(UserID))
	{
		return *FoundActor;
	}
	return nullptr;
}

void UWorldObjectSubSystem::ExitRoom()
{
	// 해시에 있는 모든 액터 순회
	for (auto& Elem : PlayerMap)
	{
		AActor* ActorRemove = Elem.Value;

		if (IsValid(ActorRemove))
		{
			ActorRemove->Destroy();
		}
	}

	PlayerMap.Empty();
	PlayerRoomId = -1;
	UserId = -1;
}
