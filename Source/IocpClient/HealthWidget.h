// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/TextBlock.h" // 텍스트 블록 사용을 위해 필수
#include "HealthWidget.generated.h"

/**
 * 
 */
UCLASS()
class IOCPCLIENT_API UHealthWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	// HP를 업데이트하는 함수
	void UpdateHP(int32 NewHP);

protected:
	UPROPERTY(meta = (BindWidget))
	UTextBlock* HPText;
};
