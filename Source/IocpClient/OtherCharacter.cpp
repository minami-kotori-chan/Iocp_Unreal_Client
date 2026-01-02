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
#include "Components/WidgetComponent.h"
#include "HealthWidget.h"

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

	// 위젯 컴포넌트 생성
	HPWidgetComp = CreateDefaultSubobject<UWidgetComponent>(TEXT("HPWidgetComp"));

	// 부모 컴포넌트에 부착
	HPWidgetComp->SetupAttachment(GetMesh());

	// 3. 위젯 설정
	HPWidgetComp->SetWidgetSpace(EWidgetSpace::Screen); // Screen 모드 (빌보드)
	HPWidgetComp->SetDrawSize(FVector2D(500.0f, 100.0f)); // 크기 설정

	// 위치 조정
	HPWidgetComp->SetRelativeLocation(FVector(0.0f, 0.0f, 200.0f));

}

void AOtherPlayerCharacter::SetDestination(FVector& DestinyV, FRotator& DestinyR)
{
	DestinationLocationVector = DestinyV;
	DestinationLocationRotate = DestinyR;
}

void AOtherPlayerCharacter::SetCharacterState(uint8 State)
{
	
	ECharacterState NewState = (ECharacterState)State;

	if (NewState != CharacterState)
	{
		CharacterState = (ECharacterState)State;
		if (NewState == ECharacterState::Jumping)
		{
			// 걷고 있다가 점프 패킷이 오면 즉시 점프
			if (!GetCharacterMovement()->IsFalling())
			{
				Jump();
				UE_LOG(LogTemp, Log, TEXT("점프 수신"));
			}
		}
	}
	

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
	SetHp(health);
	if (IsPlayer) return;
    
    // 1. 목표 지점까지의 거리와 방향 계산
    FVector CurrentLocation = GetActorLocation();
    FVector DirectionVector = DestinationLocationVector - CurrentLocation;

    DirectionVector.Z = 0.0f;

    float Distance = DirectionVector.Size();

    // 이동 입력 처리
    // 목표에 거의 도착했다면 입력을 멈춤
    float AcceptanceRadius = 10.0f;

    if (Distance > AcceptanceRadius)
    {
        // 방향 정규화 (크기를 1로 만듦)
        DirectionVector.Normalize();

        // 이동 입력 추가 (Scale Value는 1.0f로 최대 속도)
        AddMovementInput(DirectionVector, 1.0f);
    }
	
    // 회전 처리 
    // 0.1초 간격으로 회전값이 튀는 것을 방지하기 위해 보간 사용
    FRotator CurrentRotation = GetActorRotation();

    // 목표 회전값으로 부드럽게 회전
    FRotator SmoothRotation = FMath::RInterpTo(CurrentRotation, DestinationLocationRotate, DeltaTime, 10.0f);

    SetActorRotation(SmoothRotation);
}

void AOtherPlayerCharacter::OnAttack()
{
	if (bIsAttacking) return;

	UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();

	if (AnimInstance && AttackMontage)
	{
		AnimInstance->Montage_Play(AttackMontage, 1.0f);

		bIsAttacking = true;

		FOnMontageEnded MontageEndedDelegate;
		MontageEndedDelegate.BindUObject(this, &AOtherPlayerCharacter::OnAttackMontageEnded);
		AnimInstance->Montage_SetEndDelegate(MontageEndedDelegate, AttackMontage);
	}
}

void AOtherPlayerCharacter::OnAttackMontageEnded(UAnimMontage* Montage, bool bInterrupted)
{
	bIsAttacking = false;
}

void AOtherPlayerCharacter::SetHp(int Hp)
{
	health = Hp;
	if (HPWidgetComp)
	{
		UHealthWidget* HealthWidget = Cast<UHealthWidget>(HPWidgetComp->GetUserWidgetObject());

		if (HealthWidget)
		{
			HealthWidget->UpdateHP(Hp);
		}
	}
}
