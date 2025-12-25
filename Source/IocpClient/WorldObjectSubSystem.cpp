// Fill out your copyright notice in the Description page of Project Settings.


#include "WorldObjectSubSystem.h"

void UWorldObjectSubSystem::Initialize(FSubsystemCollectionBase& Collection)
{
}

void UWorldObjectSubSystem::Deinitialize()
{
}

void UWorldObjectSubSystem::SpawnUser(int32 UserID, FVector Location, FRotator Rotation, bool bIsMyPlayer)
{

}

void UWorldObjectSubSystem::DespawnUser(int32 UserID)
{

}

void UWorldObjectSubSystem::UpdateUserMovement(int32 UserID, FVector Location, FRotator Rotation)
{
}

AActor* UWorldObjectSubSystem::FindUser(int32 UserID)
{
	return nullptr;
}
