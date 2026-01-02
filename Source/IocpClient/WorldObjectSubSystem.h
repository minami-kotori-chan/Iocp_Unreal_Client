// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "WorldObjectSubSystem.generated.h"

/**
 * 
 */
UCLASS()
class IOCPCLIENT_API UWorldObjectSubSystem : public UWorldSubsystem
{
	GENERATED_BODY()
	
	
public:
	// 서브시스템 초기화
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	// 유저 스폰
	// 내 캐릭터인지 여부를 판단하기 위해 bIsMyPlayer 사용
	void SpawnUser(int32 UserID, FVector Location, FRotator Rotation, bool bIsMyPlayer);

	// 유저 제거
	void DespawnUser(int32 UserID);
	void DespawnMonster(uint32 MonsterId);

	// 이동 동기화
	void UpdateUserMovement(int32 UserID, FVector Location, FRotator Rotation, uint8 State=0, uint32 health = 100);

	void UpdateChatting(int32 UserID,FString& Message);

	void UpdateMonsterMovement(uint32 ObjectId,uint32 MonsterType, FVector Location, FRotator Rotation, uint8 State = 0, uint32 Health = 100);
	void SpawnMonster(uint32 ObjectId, uint32 MonsterType, FVector Location, FRotator Rotation, uint8 State = 0,uint32 Health=100);

	void OnUserAttack(uint32 Userid);
	void OnMonsterAttack(uint32 ObjectId);
	//유저 검색
	AActor* FindUser(int32 UserID);

	void ChangeRoomId(int32 Roomid) { PlayerRoomId = Roomid; };
	void ChangeUserId(int32 UId) { UserId = UId; };
	int32 GetUserId() { return UserId; };

	void ExitRoom();

	TSubclassOf<AActor> PlayerClass;
	TSubclassOf<AActor> OtherPlayerClass;

	TSubclassOf<AActor> MonsterClass;
protected:
	class APlayerCharacter* PlayerInstance;
private:
	

	int32 PlayerRoomId;
	int32 UserId;

	UPROPERTY()
	TMap<int32, AActor*> PlayerMap;//find의 반환형이 포인터임 이중포인터를 써야함 주의 필요
	TMap<uint32, AActor*> ObjectMap;//모든 필드상의 object들을 담는 맵
};
