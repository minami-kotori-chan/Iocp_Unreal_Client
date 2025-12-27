// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "ECharacterState.h"
#include "OtherCharacter.generated.h"

UCLASS()
class IOCPCLIENT_API AOtherPlayerCharacter : public ACharacter
{
	GENERATED_BODY()
	
public:
	AOtherPlayerCharacter();
	void SetDestination(FVector& DestinyV,FRotator& DestinyR);
	void SetCharacterState(uint8 State);

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	bool IsPlayer = false;

	UPROPERTY(BlueprintReadOnly, Category = "Movement")
	FVector SimulatedAcceleration;

	ECharacterState CharacterState = ECharacterState::Idle;
	ECharacterState LastSentState = ECharacterState::Idle;

private:

	FVector DestinationLocationVector;
	FRotator DestinationLocationRotate;

	
};
