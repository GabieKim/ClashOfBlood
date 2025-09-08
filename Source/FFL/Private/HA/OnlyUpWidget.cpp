// Fill out your copyright notice in the Description page of Project Settings.


#include "HA/OnlyUpWidget.h"

#include "Components/Border.h"
#include "Components/TextBlock.h"

void UOnlyUpWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	gs = GetOwningPlayer()->GetWorld()->GetGameState<AOnlyUpGameState>();
	gs->OnNotifyWidget.AddDynamic(this,&UOnlyUpWidget::ShowNotice);
}

void UOnlyUpWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	
	if(gs->eGame == EOnlyUpProgress::Play)
	{
		// 시계 표시
		// UE_LOG(LogTemp,Warning,TEXT("Widget Time GO"));
		FString temp = FString::Printf(TEXT("%02d : %05.2f"), gs->minute, gs->second);
		FText timeText = FText::FromString(temp);
		text_Time->SetText(timeText);
	}
}

void UOnlyUpWidget::ShowNotice(EOnlyUpProgress game)
{
	StopAllAnimations();
	EOnlyUpProgress realG = gs->eGame;
	switch (realG)
	{
	case EOnlyUpProgress::Play:
		//Do code
		PlayAnimationForward(StartAnim);
		break; 

	case EOnlyUpProgress::Success:
		PlayAnimationForward(SuccessAnim);
		
		//Do code
		break;
	case EOnlyUpProgress::Fail:
		PlayAnimationForward(FailAnim);
		//Do code
		break;
	default:
		break; 
	}
}
