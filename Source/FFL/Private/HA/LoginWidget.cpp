// Fill out your copyright notice in the Description page of Project Settings.


#include "HA/LoginWidget.h"

#include "Components/Button.h"
#include "Components/CheckBox.h"
#include "Components/EditableText.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"
#include "Master/MGameInstance.h"

void ULoginWidget::NativeConstruct()
{
	Super::NativeConstruct();

	gi = GetGameInstance<UMGameInstance>();
	btn_setNickname->OnClicked.AddDynamic(this, &ULoginWidget::OnClickedNickBtn);
	btn_setNickname->SetIsEnabled(true);
	cb_gameFast->OnCheckStateChanged.AddDynamic(this, &ULoginWidget::OnCheckedBox);
	if(messages.Num()>0) text_gamestart->SetText(messages[0]);
}

void ULoginWidget::OnClickedNickBtn()
{
	btn_setNickname->SetIsEnabled(false);
	if(messages.Num()>1) text_gamestart->SetText(messages[1]);
	gi->playerName = eText_nickName->GetText().ToString();
	
	if(toGameFast)
	{
		gi->chosenGameMode = 1;
		gi->isPrivate = false;
		gi->FindMySession(FName(FString::FromInt(123)),FName(FString::FromInt(123)));
	}
	else
	{
		gi->chosenGameMode = 0;
		gi->FindLobbySession();
	}
	
	//UGameplayStatics::OpenLevel(this, newLevel);
	//UE_LOG(LogTemp,Warning,TEXT("Nick: %s"),*gi->playerName);
}

void ULoginWidget::OnCheckedBox(bool bIsTrue)
{
	if(bIsTrue)
	{
		toGameFast = true;
	}
}
