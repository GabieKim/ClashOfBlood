// Fill out your copyright notice in the Description page of Project Settings.


#include "HA/LobbyOverlapWidget.h"
#include "Components/Button.h"
#include "Components/EditableText.h"
#include "Components/WidgetSwitcher.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Master/MGameInstance.h"
#include "../FFLCharacter.h"
#include "Components/CheckBox.h"
#include "Components/TextBlock.h"
#include "HA/LobbyCharacter.h"
#include "Master/LobbyGameStateBase.h"

void ULobbyOverlapWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	player = GetOwningPlayerPawn<AFFLCharacter>();
	commonPlayer = GetOwningPlayerPawn<ACharacter>();
	lplayer = GetOwningPlayerPawn<ALobbyCharacter>();
	if(lplayer) lplayer->bCanMove = false;
	
	pc = GetWorld()->GetFirstPlayerController();
	gi = GetGameInstance<UMGameInstance>();
	gs = GetWorld()->GetGameState<ALobbyGameStateBase>();

	if(!(pc && pc->IsLocalController())) return;
	
	if(gi)
	{
		text_nick->SetText(FText::FromString(gi->playerName));
		gi->OnFound.AddDynamic(this,&ULobbyOverlapWidget::SetBtnEnable);
		gi->OnNotFound.AddDynamic(this,&ULobbyOverlapWidget::OnClickedPrivate);
	}
	
	// 버튼에 함수 바인드
	btn_random->OnClicked.AddDynamic(this, &ULobbyOverlapWidget::OnClickedRandom);
	btn_private->OnClicked.AddDynamic(this, &ULobbyOverlapWidget::OnClickedPrivate);
	btn_endMakingRoom->OnClicked.AddDynamic(this, &ULobbyOverlapWidget::OnClickedEndMaking);
	btn_endJoinRoom->OnClicked.AddDynamic(this, &ULobbyOverlapWidget::OnClickedEndJoining);
	btn_startJoinRoom->OnClicked.AddDynamic(this,&ULobbyOverlapWidget::OnClickedStartJoinRoom);
	btn_end->OnClicked.AddDynamic(this,&ULobbyOverlapWidget::OnClickedEnd);

	ws_widgetSwitcher->SetActiveWidgetIndex(0);
}

void ULobbyOverlapWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	
	if(gi->isSessionCreate)
	{
		gi->isSessionCreate = false;
	}
	FString playerCount = FString::Printf(TEXT("( %d / %d )"),gi->GetSessionPlayerNum(),gi->playerRange);
	text_currentPlayerNum->SetText(FText::FromString(playerCount));
}

void ULobbyOverlapWidget::ShowOverlapWidget()
{
	AddToViewport();
	pc->SetShowMouseCursor(true);
	pc->SetInputMode(FInputModeUIOnly());
	if(player) player->eState = EPState1::Widget;
	gi->chosenGameMode = 1;
}

void ULobbyOverlapWidget::OnClickedRandom()
{
	if(cb_1vs1->IsChecked())
	{
		gi->playerRange = 2;
	}
	else
	{
		gi->playerRange = 3;
	}
	
	// 랜덤 매칭을 선택했을 때
	// gi->StartMatchmaking();
	// gi->SteamMatch();
	gi->isPrivate = false;
	gi->FindMySession(gi->playerRoomName,gi->playerPassword);
	ToWaiting();
	btn_startJoinRoom->SetIsEnabled(false);
}

void ULobbyOverlapWidget::OnClickedPrivate()
{
	if(cb_1vs1->IsChecked())
	{
		gi->playerRange = 2;
	}
	else
	{
		gi->playerRange = 2;
	}
	
	// 프라이빗 매칭을 선택했을 때
	gi->isPrivate = true;
	ws_widgetSwitcher->SetActiveWidgetIndex(2);
}

void ULobbyOverlapWidget::OnClickedEndMaking()
{
	// 방만들기 선택 후 방만들기
	gi->CreateMySession(eText_roomName->GetText().ToString(),eText_password->GetText().ToString());
}

void ULobbyOverlapWidget::OnClickedEndJoining()
{
	// 방 참여 선택 후 접속 과정
	// 비밀번호가 맞을 때만 들어갈 수 있다
	gi->playerRoomName = FName(eText_roomName->GetText().ToString());
	gi->playerPassword = FName(eText_password->GetText().ToString());
	gi->FindMySession(gi->playerRoomName,gi->playerPassword);
	ToWaiting();
	btn_startJoinRoom->SetIsEnabled(false);
}

void ULobbyOverlapWidget::OnClickedStartJoinRoom()
{
	gi->JoinMySession(gi->roomNumber);
}

void ULobbyOverlapWidget::OnClickedEnd()
{
	gi->chosenGameMode = 0;

	if(lplayer) lplayer->bCanMove = true;
	
	if(gi->isSessionCreate)
	{
		gi->ExitMySession();
		gi->isSessionCreate = false;
	}
	if(player) player->eState = EPState1::Live;
	pc->SetShowMouseCursor(false);
	pc->SetInputMode(FInputModeGameOnly());
	OnEndBtnClick.Broadcast();
	RemoveFromParent();

	btn_endJoinRoom->SetIsEnabled(true);
	btn_endMakingRoom->SetIsEnabled(true);
}

void ULobbyOverlapWidget::SetBtnEnable()
{
	btn_startJoinRoom->SetIsEnabled(true);
}

void ULobbyOverlapWidget::ToWaiting()
{
	ws_widgetSwitcher->SetActiveWidgetIndex(1);
	
	// player->eState = EPState1::Live;
	// pc->SetShowMouseCursor(false);
	// pc->SetInputMode(FInputModeGameOnly());
}
