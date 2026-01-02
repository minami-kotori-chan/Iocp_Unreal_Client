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

void UWorldObjectSubSystem::DespawnMonster(uint32 MonsterId)
{
	// 1. 맵에서 찾기
	if (AActor** FoundActor = ObjectMap.Find(MonsterId))
	{
		AActor* ActorToRemove = *FoundActor;

		// 2. 월드에서 제거
		if (ActorToRemove)
		{
			ActorToRemove->Destroy();
		}

		// 3. 맵에서 제거
		PlayerMap.Remove(MonsterId);
		UE_LOG(LogTemp, Log, TEXT("%d번 몬스터 삭제"), MonsterId);
	}
}

void UWorldObjectSubSystem::UpdateUserMovement(int32 UserID, FVector Location, FRotator Rotation,uint8 State,uint32 health)
{
	//UE_LOG(LogTemp, Log, TEXT("%d번 유저 좌표 갱신 %s"), UserID, *Location.ToString());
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
	
	if (AActor** FoundActor = PlayerMap.Find(UserID))
	{
		AActor* Character = *FoundActor;
		AOtherPlayerCharacter* OtherCharacter = Cast<AOtherPlayerCharacter>(Character);

		if (OtherCharacter)
		{
			if (this->UserId == UserID)
			{
				OtherCharacter->health = health;
				return;
			}
			//Character->SetActorLocation(Location);
			//Character->SetActorRotation(Rotation);
			OtherCharacter->SetDestination(Location, Rotation);
			OtherCharacter->SetCharacterState(State);
			//UE_LOG(LogTemp, Log, TEXT("받은 체력 :%d"), health);
			OtherCharacter->health = health;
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

void UWorldObjectSubSystem::UpdateMonsterMovement(uint32 ObjectId, uint32 MonsterType, FVector Location, FRotator Rotation, uint8 State, uint32 Health)
{
	
	if (AActor** FoundActor = ObjectMap.Find(ObjectId))//만약 state가 spawned라면 순간이동을 시켜야함
	{
		AActor* Character = *FoundActor;

		// 위치 동기화
		// 지금은 단순히 순간이동
		//Character->SetActorLocation(Location);
		//Character->SetActorRotation(Rotation);
		//UE_LOG(LogTemp, Log, TEXT("몬스터 동기화 완료"));
		AOtherPlayerCharacter* OMonster = Cast<AOtherPlayerCharacter>(Character);

		if (OMonster)
		{
			OMonster->SetDestination(Location, Rotation);
			OMonster->SetCharacterState(State);
			OMonster->SetHp((int32)Health);
		}
	}
	
}

void UWorldObjectSubSystem::SpawnMonster(uint32 ObjectId, uint32 MonsterType, FVector Location, FRotator Rotation, uint8 State, uint32 Health)
{
	// 이미 존재하는 유저면 스킵
	if (ObjectMap.Contains(ObjectId))
	{
		//UE_LOG(LogTemp, Warning, TEXT("오브젝트 %d는 이미 존재합니다."), ObjectId);
		UpdateMonsterMovement(ObjectId, MonsterType, Location, Rotation, State, Health);
		return;

	}
	if (!MonsterClass)
	{
		UE_LOG(LogTemp, Warning, TEXT("몬스터 클래스가 존재하지 않습니다"));
		return;
	}

	UClass* MClass = MonsterClass;
	// 액터 스폰 수행
	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	AActor* NewMonster = GetWorld()->SpawnActor<AActor>(MClass, Location, Rotation, SpawnParams);

	if (NewMonster) 
	{
		ObjectMap.Add(ObjectId, NewMonster);
		UpdateMonsterMovement(ObjectId, MonsterType, Location, Rotation, State, Health);//복사생성자가 호출될것임 그렇다고 레퍼런스로 오버로딩하는건 투머치고 고민해보자
	}
}

void UWorldObjectSubSystem::OnUserAttack(uint32 Userid)
{
	if (Userid == this->UserId) return;
	if (AActor** FoundActor = PlayerMap.Find(Userid))
	{
		AActor* Character = *FoundActor;
		AOtherPlayerCharacter* OtherCharacter = Cast<AOtherPlayerCharacter>(Character);

		if (OtherCharacter)
		{
			OtherCharacter->OnAttack();
		}
	}
}

void UWorldObjectSubSystem::OnMonsterAttack(uint32 ObjectId)
{
	if (AActor** FoundActor = ObjectMap.Find(ObjectId))
	{
		AActor* Character = *FoundActor;
		AOtherPlayerCharacter* OtherCharacter = Cast<AOtherPlayerCharacter>(Character);
		if (OtherCharacter)
		{
			OtherCharacter->OnAttack();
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
