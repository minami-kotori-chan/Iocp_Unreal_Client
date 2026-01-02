// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerCharacter.h"
#include "Engine/LocalPlayer.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/Controller.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "ClientGameInstance.h"
#include "ChatWidget.h"
#include "GameFramework/PlayerController.h"

//////////////////////////////////////////////////////////////////////////
// ATP_ThirdPersonCharacter

APlayerCharacter::APlayerCharacter()
{
	// Create a camera boom (pulls in towards the player if there is a collision)
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f; // The camera follows at this distance behind the character	
	CameraBoom->bUsePawnControlRotation = true; // Rotate the arm based on the controller

	// Create a follow camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName); // Attach the camera to the end of the boom and let the boom adjust to match the controller orientation
	FollowCamera->bUsePawnControlRotation = false; // Camera does not rotate relative to arm

	IsPlayer = true;
}

//////////////////////////////////////////////////////////////////////////
// Input

void APlayerCharacter::NotifyControllerChanged()
{
	Super::NotifyControllerChanged();

	// Add Input Mapping Context
	if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
			UE_LOG(LogTemp, Error, TEXT("Detact Possed"));
		}
	}
}

void APlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent)) {

		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &APlayerCharacter::Move);

		// Looking
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &APlayerCharacter::Look);
		EnhancedInputComponent->BindAction(ChatAction, ETriggerEvent::Completed, this, &APlayerCharacter::Chat);
		EnhancedInputComponent->BindAction(AttackAction, ETriggerEvent::Triggered, this, &APlayerCharacter::OnAttack);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("'%s' Failed to find an Enhanced Input component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}

void APlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	// 타이머 누적
	MoveSendTimer += DeltaTime;

	// 0.1초마다 체크
	if (MoveSendTimer >= MoveSendInterval)
	{
		// 타이머 초기화
		MoveSendTimer -= MoveSendInterval;

		if (!GetCharacterMovement()->IsFalling())
		{
			// 땅에 있는 상태
			CharacterState = ECharacterState::Idle;
		}

		// 현재 위치 가져오기
		FVector CurrentLocation = GetActorLocation();

		// 이전 위치와 비교하여 실제로 움직였을 때만 전송
		if (FVector::DistSquared(CurrentLocation, LastSentLocation) > 1.0f)
		{
			UClientGameInstance* GI = Cast<UClientGameInstance>(GetGameInstance());
			if (GI)
			{
				GI->SendMovingData(CurrentLocation, GetActorRotation(), (uint8)CharacterState);

				// 마지막 전송 위치 갱신
				LastSentLocation = CurrentLocation;
			}
		}
	}
	
}
void APlayerCharacter::Jump()
{
	Super::Jump();
	CharacterState = ECharacterState::Jumping;

	Cast<UClientGameInstance>(GetGameInstance())->SendMovingData(GetActorLocation(), GetActorRotation(), (uint8)CharacterState);
	// 마지막 전송 위치 갱신
	LastSentLocation = GetActorLocation();
}

void APlayerCharacter::BeginPlay()
{
	Super::BeginPlay();

	
}

void APlayerCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);


	APlayerController* PC = Cast<APlayerController>(GetController());

	ChatWidgetInstance = CreateWidget<UChatWidget>(PC, ChatWidgetClass);
	if (ChatWidgetInstance)
	{
		ChatWidgetInstance->AddToViewport();
	}

}

void APlayerCharacter::Chat()
{
	UE_LOG(LogTemp, Error, TEXT("챗함수 실행"));
	// 채팅 위젯이 유효한지 확인
	if (ChatWidgetInstance)
	{
		APlayerController* PC = Cast<APlayerController>(GetController());
		if (PC)
		{
			// 위젯에 포커스 요청
			ChatWidgetInstance->FocusChatInput();

			// 입력 모드를 UI 우선으로 변경 (그래야 엔터 누른 뒤 움직이지 않고 글이 써짐)
			//FInputModeUIOnly UIInputMode;
			//UIInputMode.SetWidgetToFocus(ChatWidgetInstance->GetCachedWidget()); // 포커스 대상 지정
			// LockMouseToViewportBehavior는 상황에 따라 조절

			//PC->SetInputMode(UIInputMode);
			// 마우스 커서가 필요하면 true (보통 채팅칠 땐 필요 없으나 상황에 따라 다름)
			// PC->SetShowMouseCursor(true); 
		}
	}
}

void APlayerCharacter::RecvChat(const FString& Sender, const FString& Text)
{
	ChatWidgetInstance->AddMessage(Sender, Text);
}

void APlayerCharacter::OnAttack()
{
	Super::OnAttack();//애니메이션 실행
	UClientGameInstance* GI = Cast<UClientGameInstance>(GetGameInstance());
	if (GI)
	{
		GI->SendAttack(GetActorLocation(),GetActorRotation());
	}
}

void APlayerCharacter::Move(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D MovementVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		// find out which way is forward
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		// get forward vector
		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

		// get right vector 
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		// add movement 
		AddMovementInput(ForwardDirection, MovementVector.Y);
		AddMovementInput(RightDirection, MovementVector.X);
		UE_LOG(LogTemp, Error, TEXT("MOVE INPUT: X=%f, Y=%f"), MovementVector.X, MovementVector.Y);
	}
}

void APlayerCharacter::Look(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		// add yaw and pitch input to controller
		AddControllerYawInput(LookAxisVector.X);
		AddControllerPitchInput(LookAxisVector.Y);
	}
}