// Fill out your copyright notice in the Description page of Project Settings.


#include "HA/LoginGameModeBase.h"
#include "Blueprint/UserWidget.h"
#include "Components/EditableText.h"
#include "HA/LoginWidget.h"
#include "Private/IPAddressSteam.h"

void ALoginGameModeBase::BeginPlay()
{
	Super::BeginPlay();
	
	if(loginWidget)
	{
		ULoginWidget* loginUI = CreateWidget<ULoginWidget>(GetWorld(),loginWidget);
		if(loginUI)
		{
			loginUI->AddToViewport();
			GetWorld()->GetFirstPlayerController()->SetShowMouseCursor(true);
			if(SteamAPI_Init())
			{
				// 스팀 로그인 되어있으면 자동으로 입력시킴
				CSteamID steamID = SteamUser()->GetSteamID();
				loginUI->eText_nickName->SetText(FText::FromString(FString(UTF8_TO_TCHAR(SteamFriends()->GetPersonaName()))));
			}
			loginUI->eText_nickName->SetKeyboardFocus();
		}
	}
}
