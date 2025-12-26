// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "OtherCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UInputMappingContext;
class UInputAction;
struct FInputActionValue;

UCLASS()
class IOCPCLIENT_API AOtherPlayerCharacter : public ACharacter
{
	GENERATED_BODY()
	
public:
	AOtherPlayerCharacter();


protected:
	virtual void BeginPlay() override;
private:


};
