// Fill out your copyright notice in the Description page of Project Settings.


#include "OtherCharacter.h"
#include "Engine/LocalPlayer.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/Controller.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "GameFramework/CharacterMovementComponent.h"

//////////////////////////////////////////////////////////////////////////
// ATP_ThirdPersonCharacter

AOtherPlayerCharacter::AOtherPlayerCharacter()
{
	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);

	// Don't rotate when the controller rotates. Let that just affect the camera.
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true; // Character moves in the direction of input...	
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f); // ...at this rotation rate

	// Note: For faster iteration times these variables, and many more, can be tweaked in the Character Blueprint
	// instead of recompiling to adjust them
	GetCharacterMovement()->JumpZVelocity = 700.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;

}

void AOtherPlayerCharacter::SetDestination(FVector& DestinyV, FRotator& DestinyR)
{
	DestinationLocationVector = DestinyV;
	DestinationLocationRotate = DestinyR;
}

void AOtherPlayerCharacter::BeginPlay()
{
	Super::BeginPlay();

	DestinationLocationVector = GetActorLocation();
	DestinationLocationRotate = GetActorRotation();
}

void AOtherPlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	if (IsPlayer) return;
    
    // 1. 목표 지점까지의 거리와 방향 계산
    FVector CurrentLocation = GetActorLocation();
    FVector DirectionVector = DestinationLocationVector - CurrentLocation;

    // 지상 이동 캐릭터라면 Z축(높이) 차이는 무시하는 것이 좋습니다. 
    // (경사로 등에서 땅을 파고들거나 하늘로 뜨려는 움직임 방지)
    DirectionVector.Z = 0.0f;

    float Distance = DirectionVector.Size();

    // 2. 이동 입력 처리 (Movement Input)
    // 목표에 거의 도착했다면(예: 10cm 이내) 입력을 멈춰서 떨림(Jittering) 방지
    float AcceptanceRadius = 10.0f;

    if (Distance > AcceptanceRadius)
    {
        // 방향 정규화 (크기를 1로 만듦)
        DirectionVector.Normalize();

        // 이동 입력 추가 (Scale Value는 1.0f로 최대 속도)
        AddMovementInput(DirectionVector, 1.0f);
    }

    // 3. 회전 처리 (Rotation)
    // 0.1초 간격으로 회전값이 튀는 것을 방지하기 위해 보간(RInterpTo) 사용
    FRotator CurrentRotation = GetActorRotation();

    // 목표 회전값으로 부드럽게 회전 (InterpSpeed는 반응 속도 조절, 보통 10~15 추천)
    FRotator SmoothRotation = FMath::RInterpTo(CurrentRotation, DestinationLocationRotate, DeltaTime, 10.0f);

    SetActorRotation(SmoothRotation);
}
