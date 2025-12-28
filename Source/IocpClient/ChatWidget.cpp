// Fill out your copyright notice in the Description page of Project Settings.


#include "ChatWidget.h"
#include "Components/EditableTextBox.h"
#include "Components/ScrollBox.h"
#include <Components/TextBlock.h>
#include "Components/EditableText.h"
#include "ClientGameInstance.h"

void UChatWidget::AddMessage(const FString& Sender, const FString& Message)
{
    if (!ScrollBox) return;

    // 간단하게 TextBlock 생성해서 추가
    UTextBlock* NewBlock = NewObject<UTextBlock>(ScrollBox);
    if (NewBlock)
    {
        FString FinalMsg = FString::Printf(TEXT("[%s]: %s"), *Sender, *Message);
        NewBlock->SetText(FText::FromString(FinalMsg));

        // 폰트 설정 (필요하면)
        // NewBlock->SetFont(...); 

        ScrollBox->AddChild(NewBlock);

        // 스크롤 맨 아래로 내리기 (자동 스크롤)
        ScrollBox->ScrollToEnd();
    }
}

void UChatWidget::FocusChatInput()
{
    if (EditableText)
    {
        EditableText->SetFocus();
        EditableText->SetKeyboardFocus();
    }
}

void UChatWidget::NativeConstruct()
{
    Super::NativeConstruct();

    if (EditableText)
    {
        // 텍스트 입력 후 엔터키 이벤트 바인딩
        EditableText->OnTextCommitted.AddDynamic(this, &UChatWidget::HandleChatInputCommitted);
    }
}

void UChatWidget::HandleChatInputCommitted(const FText& Text, ETextCommit::Type CommitMethod)
{
    UE_LOG(LogTemp, Warning, TEXT("Chat Committed: %s, Method: %d"), *Text.ToString(), (int32)CommitMethod);
    // 엔터를 쳐서 커밋된 경우에만 처리 (포커스 잃어서 커밋된 건 무시)
    if (CommitMethod == ETextCommit::OnEnter)
    {
        FString ChatMsg = Text.ToString();

        if (!ChatMsg.IsEmpty())
        {
            // 1. 서버로 패킷 전송!
            // SendChatPacket(ChatMsg); 

            // (테스트용) 내 채팅은 화면에 바로 띄우기
            //AddMessage(TEXT("Me"), ChatMsg);
            UE_LOG(LogTemp, Warning, TEXT("Chat Data : %s"), *Text.ToString());
            Cast<UClientGameInstance>(GetGameInstance())->SendChatData(Text.ToString());
        }

        // 2. 입력창 비우기
        EditableText->SetText(FText::GetEmpty());

        // 3. 입력 모드를 다시 게임으로 돌려주기 (중요!)
        APlayerController* PC = GetOwningPlayer();
        if (PC)
        {
            // 게임 모드로 전환 (WASD 이동 가능하게)
            FInputModeGameOnly InputMode;
            PC->SetInputMode(InputMode);

            // 마우스 커서 숨기기 (필요하다면)
            PC->SetShowMouseCursor(false);
            //FSlateApplication::Get().SetAllUserFocusToGameViewport();
        }
    }
}

