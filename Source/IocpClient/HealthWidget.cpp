// Fill out your copyright notice in the Description page of Project Settings.


#include "HealthWidget.h"

void UHealthWidget::UpdateHP(int32 NewHP)
{
	if (HPText)
	{
		// FString::Printf를 사용하여 문자열 포맷팅
		FString HPString = FString::Printf(TEXT("HP : %d"), NewHP);
		HPText->SetText(FText::FromString(HPString));
	}
}
