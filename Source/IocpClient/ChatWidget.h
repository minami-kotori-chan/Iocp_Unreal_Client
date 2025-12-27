// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ChatWidget.generated.h"

/**
 * 
 */

class UScrollBox;
class UEditableText;

UCLASS()
class IOCPCLIENT_API UChatWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	// UI에 메시지 추가하는 함수
	void AddMessage(const FString& Sender, const FString& Message);
	void FocusChatInput();
protected:
	virtual void NativeConstruct() override;

	// 블루프린트의 위젯과 바인딩 (이름이 똑같아야 함!)
	UPROPERTY(meta = (BindWidget))
	UScrollBox* ScrollBox;

	UPROPERTY(meta = (BindWidget))
	UEditableText* EditableText;

private:

	// 입력창에서 엔터 쳤을 때 호출될 함수
	UFUNCTION()
	void HandleChatInputCommitted(const FText& Text, ETextCommit::Type CommitMethod);

};
