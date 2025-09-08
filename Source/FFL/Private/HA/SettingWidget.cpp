// Fill out your copyright notice in the Description page of Project Settings.


#include "HA/SettingWidget.h"
#include "HA/LobbyCharacter.h"
#include "Components/Button.h"
#include "Components/WidgetSwitcher.h"
#include "Components/CanvasPanel.h"
#include "Components/Slider.h"
#include "Components/TextBlock.h"
#include "FFL/FFLCharacter.h"
#include "GameFramework/PlayerState.h"
#include "HA/OnlyUpGameState.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Master/MGameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "Master/PlayerController_Master.h"
#include "YJ/CalcPaint_YJ.h"
#include "YJ/HUD_YJ.h"

void USettingWidget::NativeConstruct()
{
	Super::NativeConstruct();

	player = GetOwningPlayerPawn<AFFLCharacter>();
	commonPlayer = GetOwningPlayerPawn<ACharacter>();
	lplayer = GetOwningPlayerPawn<ALobbyCharacter>();
	if(lplayer) ogs = lplayer->GetWorld()->GetGameState<AOnlyUpGameState>();
	
	if (!pc) pc = GetWorld()->GetFirstPlayerController();
	if (!gi) gi = GetGameInstance<UMGameInstance>();
	if(pc) MasterPc = GetWorld()->GetFirstPlayerController<APlayerController_Master>();

	btn_lobby->SetIsEnabled(true);
	text_btnLobby->SetText(words[0]);
	
	btn_Key->OnClicked.AddDynamic(this, &USettingWidget::OnClickedKey);
	btn_Settings->OnClicked.AddDynamic(this, &USettingWidget::OnClickedSettings);
	btn_minimap->OnClicked.AddDynamic(this, &USettingWidget::OnClickedMinimap);
	btn_end->OnClicked.AddDynamic(this, &USettingWidget::OnClickedEnd);
	btn_exit->OnClicked.AddDynamic(this, &USettingWidget::OnClickedExit);
	btn_LobbymapChar->OnClicked.AddDynamic(this, &USettingWidget::OnClickedChar);
	btn_LobbymapGame->OnClicked.AddDynamic(this, &USettingWidget::OnClickedGame);
	btn_LobbymapSquare->OnClicked.AddDynamic(this, &USettingWidget::OnClickedSquare);
	btn_lobby->OnClicked.AddDynamic(this, &USettingWidget::OnClickedLobby);
	btn_tutorial->OnClicked.AddDynamic(this, &USettingWidget::OnClickedTutorial);
	btn_reUp->OnClicked.AddDynamic(this,&USettingWidget::OnClickedReUp);
	SL_BGM->OnValueChanged.AddDynamic(this, &USettingWidget::MusicVolumeChanged);
	gi->OnBackLobbies.AddDynamic(this,&USettingWidget::OnFindLobbyFailed);

	throb_Loading->SetVisibility(ESlateVisibility::Hidden);
}

void USettingWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
}

void USettingWidget::OnClickedReUp()
{
	if(!lplayer) return;
	if(lplayer && lplayer->GetController() && lplayer->GetController()->IsLocalPlayerController())
	{
		if(ogs)
		{
			ogs->eGame = EOnlyUpProgress::BeforeStart;
			lplayer->ServerSetPlayerLocation(FVector(217,376,810));
			if(pc) pc->SetControlRotation(FRotator(0,90,0));
		}
	}
}

void USettingWidget::ShowPlayersName()
{
	commonPlayer = GetOwningPlayerPawn<ACharacter>();
	if(commonPlayer)
	{
		AGameState* ggs = GetWorld()->GetGameState<AGameState>();
		FString playerString;
		if(!ggs) return;
		for(APlayerState* pss : ggs->PlayerArray)
		{
			playerString.Append(pss->GetPlayerName());
			playerString.Append(TEXT("\n"));
		}
		FText playersText = FText::FromString(playerString);
		text_Players->SetText(playersText);
	}
}

void USettingWidget::OnClickedKey()
{
	if (!bKeyAnimup)
	{
		PlayAnimationForward(KeyAnim_Up);
	}
	bKeyAnimup = true;

	if (bminimapAnimup && ws_ws->GetWidgetAtIndex(0))
	{
		PlayAnimationForward(MinimapAnim_Down);
		bminimapAnimup = false;
	}
	
	if (bsettingsAnimup && ws_ws->GetWidgetAtIndex(1))
	{
		PlayAnimationForward(SettingsAnim_Down);
		bsettingsAnimup = false;
	}
	ws_ws->SetActiveWidgetIndex(2);
}

void USettingWidget::OnClickedChar()
{
	lplayer->ServerSetPlayerLocation(lotChar);
	commonPlayer->GetController()->SetControlRotation(rotChar);
	if(player) player->ServerTelpoNia();
}

void USettingWidget::OnClickedGame()
{
	lplayer->ServerSetPlayerLocation(lotGame);
	commonPlayer->GetController()->SetControlRotation(rotGame);
	if(player) player->ServerTelpoNia();
}

void USettingWidget::OnClickedSquare()
{
	lplayer->ServerSetPlayerLocation(lotSquare);
	commonPlayer->GetController()->SetControlRotation(rotSquare);
	if(player) player->ServerTelpoNia();
}

void USettingWidget::OnClickedLobby()
{
	btn_lobby->SetIsEnabled(false);
	throb_Loading->SetVisibility(ESlateVisibility::Visible);
	text_btnLobby->SetText(words[1]);
	gi->isSessionCreate = false;
	gi->chosenGameMode = 0;
	gi->ExitMySession();
	pc->SetInputMode(FInputModeUIOnly());
	gi->FindLobbySession();
}

void USettingWidget::OnFindLobbyFailed()
{
	btn_lobby->SetIsEnabled(true);
	text_btnLobby->SetText(words[0]);
}

void USettingWidget::OnClickedTutorial()
{
	//튜토리얼 위젯 생성
	UGameplayStatics::OpenLevel(this, newLevel);
}

void USettingWidget::OnClickedSettings()
{
	if (!bsettingsAnimup)
	{
		PlayAnimationForward(SettingsAnim_Up);
	}
	bsettingsAnimup = true;

	if (bminimapAnimup && ws_ws->GetWidgetAtIndex(0))
	{
		PlayAnimationForward(MinimapAnim_Down);
		bminimapAnimup = false;
	}
	if (bKeyAnimup && ws_ws->GetWidgetAtIndex(2))
	{
		PlayAnimationForward(KeyAnim_Down);
		bKeyAnimup = false;
	}
	ws_ws->SetActiveWidgetIndex(1);
}

void USettingWidget::OnClickedMinimap()
{
	if (!bminimapAnimup)
	{
		PlayAnimationForward(MinimapAnim_Up);
	}
	bminimapAnimup = true;
	if (bKeyAnimup && ws_ws->GetWidgetAtIndex(1))
	{
		PlayAnimationForward(KeyAnim_Down);
		bKeyAnimup = false;
	}
	if (bsettingsAnimup && ws_ws->GetWidgetAtIndex(2))
	{
		PlayAnimationForward(SettingsAnim_Down);
		bsettingsAnimup = false;
	}
	ws_ws->SetActiveWidgetIndex(0);
}

void USettingWidget::OnClickedEnd()
{
	if((player || commonPlayer) && pc)
	{
		// if (player->eState == EPState1::Widget) player->eState = EPState1::Live;
		pc->SetInputMode(FInputModeGameOnly());
		pc->SetShowMouseCursor(false);
	}
	RemoveFromParent();
}

void USettingWidget::OnClickedExit()
{
	UKismetSystemLibrary::QuitGame(GetWorld(), nullptr, EQuitPreference::Quit, false);
}

void USettingWidget::OpenSetting()
{
	if (player && player->eState != EPState1::Live) return;
	// 밑 한줄이 문제임!!
	// player->eState = EPState1::Widget;
	pc->SetShowMouseCursor(true);
	pc->SetInputMode(FInputModeUIOnly());
	SetFocus();
	
	AHUD_YJ* HUD =Cast<AHUD_YJ>(pc->GetHUD());
	HUD->onCaptureDele.Broadcast();
	//May
	// 레벨 이름 확인
	// 현재 레벨 이름 가져오기
	FString CurrentLevelName = UGameplayStatics::GetCurrentLevelName(GetWorld());
	//로비면 로비미니맵
	if (CurrentLevelName == "Lv_Lobby_May")
	{
		Lobbyminimap->SetVisibility(ESlateVisibility::Visible);
		InGameminimap->SetVisibility(ESlateVisibility::Hidden);
		OnlyUpMap->SetVisibility(ESlateVisibility::Hidden);

		btn_tutorial->SetVisibility(ESlateVisibility::Visible);
		btn_lobby->SetVisibility(ESlateVisibility::Hidden);
		
	}
	else if (CurrentLevelName == "LV_InGameMain")
	{
		// UE_LOG(LogTemp,Warning,TEXT("InGameMain"));
		Lobbyminimap->SetVisibility(ESlateVisibility::Hidden);
		InGameminimap->SetVisibility(ESlateVisibility::Visible);
		OnlyUpMap->SetVisibility(ESlateVisibility::Hidden);

		btn_tutorial->SetVisibility(ESlateVisibility::Hidden);
		btn_lobby->SetVisibility(ESlateVisibility::Visible);
	}
	else
	{
		// UE_LOG(LogTemp,Warning,TEXT("ONLY UP"));
		Lobbyminimap->SetVisibility(ESlateVisibility::Hidden);
		InGameminimap->SetVisibility(ESlateVisibility::Hidden);
		OnlyUpMap->SetVisibility(ESlateVisibility::Visible);
		
		btn_tutorial->SetVisibility(ESlateVisibility::Hidden);
		btn_lobby->SetVisibility(ESlateVisibility::Visible);
	}
	
	AddToViewport();
}

void USettingWidget::OpenSettingLobby()
{
	pc->SetShowMouseCursor(true);
	pc->SetInputMode(FInputModeUIOnly());
	SetFocus();
	
	FString CurrentLevelName = UGameplayStatics::GetCurrentLevelName(GetWorld());
	//로비면 로비미니맵
	if (CurrentLevelName == "Lv_Lobby_May")
	{
		Lobbyminimap->SetVisibility(ESlateVisibility::Visible);
		InGameminimap->SetVisibility(ESlateVisibility::Hidden);
		OnlyUpMap->SetVisibility(ESlateVisibility::Hidden);

		btn_tutorial->SetVisibility(ESlateVisibility::Visible);
		btn_lobby->SetVisibility(ESlateVisibility::Hidden);
		
	}
	else if(CurrentLevelName == "LV_OnlyUp")
	{
		Lobbyminimap->SetVisibility(ESlateVisibility::Hidden);
		InGameminimap->SetVisibility(ESlateVisibility::Hidden);
		OnlyUpMap->SetVisibility(ESlateVisibility::Visible);
		
		btn_tutorial->SetVisibility(ESlateVisibility::Hidden);
		btn_lobby->SetVisibility(ESlateVisibility::Visible);

		ShowPlayersName();
	}
	
	if(MasterPc) SL_BGM->SetValue(MasterPc->BackgroundMusicVolume);
	
	AddToViewport();
}

void USettingWidget::BindPlayerController(APlayerController_Master* _PlayerController)
{
	if (MasterPc) MasterPc = _PlayerController;
}

void USettingWidget::MusicVolumeChanged(float _NewVolume)
{
	if (MasterPc)
	{
		MasterPc->OnVolumeChanged(_NewVolume);		
	}
}