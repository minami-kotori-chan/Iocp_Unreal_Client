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

	// 이동 동기화
	void UpdateUserMovement(int32 UserID, FVector Location, FRotator Rotation);

	//유저 검색
	AActor* FindUser(int32 UserID);
protected:

private:
	UPROPERTY(EditAnywhere)
	TSubclassOf<AActor> PlayerClass;


	UPROPERTY()
	TMap<int32, AActor*> PlayerMap;
};
