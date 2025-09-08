// Fill out your copyright notice in the Description page of Project Settings.


#include "HA/MainGameWidget.h"
#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "Components/WidgetSwitcher.h"
#include "FFL/FFLCharacter.h"
#include "Master/MainGameStateBase_Master.h"
#include "Master/MGameInstance.h"
#include "Master/PlayerStateMaster.h"

void UMainGameWidget::NativeConstruct()
{
	Super::NativeConstruct();
	gi = GetGameInstance<UMGameInstance>();
	gs = Cast<AMainGameStateBase_Master>(GetWorld()->GetGameState());
	player = GetOwningPlayerPawn<AFFLCharacter>();
	
	if (gs)
	{
		gs->onNotifyStart.AddDynamic(this, &UMainGameWidget::ShowPlay);
		gs->onNotifyEnd.AddDynamic(this, &UMainGameWidget::ShowEnd);
		gs->onNotifyTime.AddDynamic(this, &UMainGameWidget::UMainGameWidget::CheckTime);
	}

	text_killerUser->SetVisibility(ESlateVisibility::Hidden);
	text_die->SetVisibility(ESlateVisibility::Hidden);

	text_killedUser->SetVisibility(ESlateVisibility::Hidden);
	text_killer->SetVisibility(ESlateVisibility::Hidden);
	
	text_notify1m->SetVisibility(ESlateVisibility::Hidden);
	text_Countdown->SetVisibility(ESlateVisibility::Hidden);

	img_die1->SetVisibility(ESlateVisibility::Hidden);
	img_die2->SetVisibility(ESlateVisibility::Hidden);
	img_die3->SetVisibility(ESlateVisibility::Hidden);
	img_die4->SetVisibility(ESlateVisibility::Hidden);
	
	btn_toLobby->OnClicked.AddDynamic(this, &UMainGameWidget::OnClickedLobby);
	btn_restart->OnClicked.AddDynamic(this, &UMainGameWidget::OnClickecRestart);
	btn_restart->SetIsEnabled(true);

	img_Damaged_1->SetVisibility(ESlateVisibility::Hidden);
	img_Damaged_3->SetVisibility(ESlateVisibility::Hidden);
	img_Damaged_2->SetVisibility(ESlateVisibility::Hidden);

}

void UMainGameWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	// PlayAnimationForward(Anim5);
	
	if (gs)
	{
		if(gs->eGame == EGameProgress::BeforeStart)
		{
			FString tp = FString::Printf(TEXT("( %d / %d )"), gs->PlayerArray.Num(), gi->playerRange);
			text_howmany->SetText(FText::FromString(tp));
		}
		else if (gs->eGame == EGameProgress::BeginPlay)
		{
			FString tem = FString::Printf(TEXT("%d"),gs->timeSecond+1); // 시간초로 바꿔
			text_howmany->SetText(FText::FromString(tem));

			FString st = "Start Soon..";
			text_whenstart->SetText(FText::FromString(st));
		}
		else if (gs->eGame == EGameProgress::Play)
		{
			// ws_WidgetSwitcher->SetActiveWidgetIndex(1);
			FText forTime;
			FString temp = FString::Printf(TEXT("%02d:%02d"), gs->timeMinute, gs->timeSecond);
			forTime = FText::FromString(temp);
			text_CurrentTime->SetText(forTime);

			if(player) percentSuper = (player->superGage)/(player->maxSuperGage);
			
			if (check1m && (int)(gs->time_Max - gs->time_total) == 60)
			{
				PlayAnimationForward(Anim1m);
				check1m = false;
			}
			
			if ((int)(gs->time_Max - gs->time_total) < 6 && (int)(gs->time_Max - gs->time_total) > 0)
			{
				text_Countdown->SetText(FText::AsNumber((int)(gs->time_Max - gs->time_total)));
				PlayAnimationForward(Anim5);
				check5s = false;
			}

			if(!ps)
			{
				ps = GetOwningPlayerPawn()->GetPlayerState<APlayerStateMaster>();
			}
			else
			{
				text_score->SetText(FText::AsNumber(ps->GetScore()));
			}

			if(ws_WidgetSwitcher->GetActiveWidgetIndex() != 1) ws_WidgetSwitcher->SetActiveWidgetIndex(1);
		}
		else if(gs->eGame == EGameProgress::EndPlay)
		{
			StopAnimation(Die02);
			StopAnimation(SpacebarAnim);
			text_Countdown->SetVisibility(ESlateVisibility::Hidden);
			if(ws_WidgetSwitcher->GetActiveWidgetIndex() != 2) ws_WidgetSwitcher->SetActiveWidgetIndex(3);
		}
		
		
		/*
		else if(gs->eGame == EGameProgress::EndPlay)
			ws_WidgetSwitcher->SetActiveWidgetIndex(3);
		*/
	}
}




void UMainGameWidget::OnClickedLobby()
{
	btn_toLobby->SetIsEnabled(false);
	if (GetOwningPlayer()->HasAuthority())
	{
		gi->chosenGameMode = 0;
		GetWorld()->ServerTravel("/Game/Develop/Master/Map/Lv_Lobby_May?Listen", true);
	}
	else
	{
		gi->FindLobbySession();
	}
	gi->isSessionCreate = false;
}

void UMainGameWidget::OnClickecRestart()
{
	btn_restart->SetIsEnabled(false);
	if (GetOwningPlayer()->HasAuthority())
	{
		GetWorld()->ServerTravel("/Game/Develop/Master/Map/LV_InGameMain?Listen", true);
	}
	else
	{
		UE_LOG(LogTemp,Warning,TEXT("Merong"));
	}
}

void UMainGameWidget::ShowDie(bool a)
{
	if (a)
	{
		text_killerUser->SetVisibility(ESlateVisibility::Visible);
		text_die->SetVisibility(ESlateVisibility::Visible);
	}
	else
	{
		text_killerUser->SetVisibility(ESlateVisibility::Hidden);
		text_die->SetVisibility(ESlateVisibility::Hidden);
	}
}

void UMainGameWidget::ShowKiller(bool value)
{
	if (value)
	{
		text_killedUser->SetVisibility(ESlateVisibility::Visible);
		text_killer->SetVisibility(ESlateVisibility::Visible);
	}
	else
	{
		text_killedUser->SetVisibility(ESlateVisibility::Hidden);
		text_killer->SetVisibility(ESlateVisibility::Hidden);
	}
}

void UMainGameWidget::ShowPlay()
{
	PlayAnimationForward(AnimStart);
	ws_WidgetSwitcher->SetActiveWidgetIndex(1);
}

void UMainGameWidget::ShowEnd()
{
	text_Countdown->SetVisibility(ESlateVisibility::Hidden);
	ws_WidgetSwitcher->SetActiveWidgetIndex(3);
	PlayAnimationForward(End01);
}

void UMainGameWidget::CheckTime()
{
	PlayAnimationForward(Anim1m);

	text_notify1m->SetVisibility(ESlateVisibility::Visible);
	text_Countdown->SetVisibility(ESlateVisibility::Visible);
}

void UMainGameWidget::DieRemove(int32 k)
{
	switch(k)
	{
	case 1:
		img_die1->SetVisibility(ESlateVisibility::Hidden);
		break;
	case 2:
		img_die2->SetVisibility(ESlateVisibility::Hidden);
		break;
	case 3:
		img_die3->SetVisibility(ESlateVisibility::Hidden);
		break;
	case 4:
		img_die4->SetVisibility(ESlateVisibility::Hidden);
		break;
	default:
		break;
	}
}

void UMainGameWidget::DieExpress(int32 k)
{
	// GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, TEXT("Die!"));
	switch(k)
	{
	case 1:
		img_die1->SetVisibility(ESlateVisibility::Visible);
		break;
	case 2:
		img_die2->SetVisibility(ESlateVisibility::Visible);
		break;
	case 3:
		img_die3->SetVisibility(ESlateVisibility::Visible);
		break;
	case 4:
		img_die4->SetVisibility(ESlateVisibility::Visible);
		break;
	default:
		break;
	}
}


void UMainGameWidget::ShowDamagedUI(int32 life)
{
	//if(!gs) return;
	//받아오는 life에 따라서 ui를 작동시키기
	switch (life)
	{
	case 3:
		img_Damaged_1->SetVisibility(ESlateVisibility::Hidden);
		img_Damaged_3->SetVisibility(ESlateVisibility::Hidden);
		img_Damaged_2->SetVisibility(ESlateVisibility::Hidden);
		break;
	case 2:
		img_Damaged_1->SetVisibility(ESlateVisibility::Visible);
		img_Damaged_2->SetVisibility(ESlateVisibility::Hidden);
		img_Damaged_3->SetVisibility(ESlateVisibility::Hidden);
		//PlayAnimationForward(Damaged_1);
		break;
	case 1:
		img_Damaged_1->SetVisibility(ESlateVisibility::Hidden);
		img_Damaged_2->SetVisibility(ESlateVisibility::Visible);
		img_Damaged_3->SetVisibility(ESlateVisibility::Hidden);
		//PlayAnimationForward(Damaged_2);
		break;
	case 0:
		img_Damaged_1->SetVisibility(ESlateVisibility::Hidden);
		img_Damaged_2->SetVisibility(ESlateVisibility::Hidden);
		img_Damaged_3->SetVisibility(ESlateVisibility::Visible);
		//PlayAnimationForward(Damaged_3);
		break;	
	}
}