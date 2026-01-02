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
	virtual void OnAttack();

	void SetHp(int Hp);

	int health = 100;
protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	bool IsPlayer = false;

	UPROPERTY(BlueprintReadOnly, Category = "Movement")
	FVector SimulatedAcceleration;

	ECharacterState CharacterState = ECharacterState::Idle;
	ECharacterState LastSentState = ECharacterState::Idle;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animation")
	UAnimMontage* AttackMontage;

	bool bIsAttacking = false;

	// 몽타주가 끝났을 때 호출될 델리게이트 함수
	UFUNCTION()
	void OnAttackMontageEnded(UAnimMontage* Montage, bool bInterrupted);

	// 위젯 컴포넌트 선언
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI")
	class UWidgetComponent* HPWidgetComp;



private:

	FVector DestinationLocationVector;
	FRotator DestinationLocationRotate;

	
};
