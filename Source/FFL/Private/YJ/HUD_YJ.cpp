// Fill out your copyright notice in the Description page of Project Settings.


#include "YJ/HUD_YJ.h"

#include "Kismet/GameplayStatics.h"
#include "Master/MainGameStateBase_Master.h"
#include "YJ/ResultWidget_YJ.h"
#include "YJ/CalcPaint_YJ.h"
#include "YJ/TestWidget_YJ.h"
#include "YJ/InventoryWidget.h"
#include "YJ/ShopWidget.h"
#include "HA/LobbyCharacter.h"
#include "Components/SceneCaptureComponent2D.h"



void AHUD_YJ::PreInitializeComponents()
{
	Super::PreInitializeComponents();
	
	if (resultWidget != nullptr)
	{
		resultUI = CreateWidget<UResultWidget_YJ>(GetWorld(), resultWidget);

		if (resultUI != nullptr)
		{
			resultUI->AddToViewport();
			resultUI->SetVisibility(ESlateVisibility::Hidden);
		}
	}

	if (WBP_InventoryWidget != nullptr)
	{
		InventoryWidgetUI = CreateWidget<UInventoryWidget>(GetWorld(), WBP_InventoryWidget);

		if (InventoryWidgetUI != nullptr)
		{
			InventoryWidgetUI->AddToViewport();
			InventoryWidgetUI->SetVisibility(ESlateVisibility::Hidden);
		}
	}

	if (WBP_ShopWidget != nullptr)
	{
		ShopWidgetUI = CreateWidget<UShopWidget>(GetWorld(), WBP_ShopWidget);

		if (ShopWidgetUI != nullptr)
		{
			ShopWidgetUI->AddToViewport();
			ShopWidgetUI->SetVisibility(ESlateVisibility::Hidden);
			//ShopWidgetUI->OnItemClicked.AddDynamic(this, &AHUD_YJ::ClickedInventoryItemUI);
		}
	}
}

void AHUD_YJ::BeginPlay()
{
	Super::BeginPlay();
	resultUI->SetVisibility(ESlateVisibility::Hidden);

	//UGameplayStatics::GetActorOfClass(GetWorld(),CalcPaint_YJ);
	AMainGameStateBase_Master* gs = GetWorld()->GetGameState<AMainGameStateBase_Master>();
	if(gs)
	{
		gs->onNotifyEnd.AddDynamic(this,&AHUD_YJ::ToggleResultUI);
	}
	ShopWidgetUI->OnCreateInventoryItemDele.AddDynamic(InventoryWidgetUI, &UInventoryWidget::createInventoryItem);
	//ShopWidgetUI->OnCreateInventoryItemDele.AddDynamic(InventoryWidgetUI, &UInventoryWidget::createInventoryItem);
	ShopWidgetUI->player = PlayerOwner->GetPawn<ALobbyCharacter>();

	player = PlayerOwner->GetPawn<ALobbyCharacter>();
}

void AHUD_YJ::ToggleResultUI()
{
	onCalcPaintDele.Broadcast();
	
	if(resultUI->IsVisible())
	{
		resultUI->SetVisibility(ESlateVisibility::Hidden);
	}
	else
	{
		FTimerHandle delayWidget;
		GetWorldTimerManager().SetTimer(delayWidget,FTimerDelegate::CreateLambda(
			[this]()->
			void{resultUI->SetVisibility(ESlateVisibility::Visible);}),
			2.25f,false);
		//resultUI->SetVisibility(ESlateVisibility::Visible);
	}
}

void AHUD_YJ::ToggleShopUI()
{

	if (ShopWidgetUI->IsVisible())
	{
		ShopWidgetUI->SetVisibility(ESlateVisibility::Hidden);
	}
	else
	{
		ShopWidgetUI->SetVisibility(ESlateVisibility::Visible);
	}
}

void AHUD_YJ::ToggleInventoryUI()
{
	if (InventoryWidgetUI->IsVisible())
	{
		InventoryWidgetUI->SetVisibility(ESlateVisibility::Hidden);
		PlayerOwner->SetInputMode(FInputModeGameOnly());
		PlayerOwner->SetShowMouseCursor(false);
		player->sceneCaptureComponent2D->bCaptureEveryFrame = false;
	}
	else
	{
		InventoryWidgetUI->SetVisibility(ESlateVisibility::Visible);

		//¾ÀÄ¸Ã³·Î Âï±â
		PlayerOwner->SetInputMode(FInputModeGameAndUI());
		PlayerOwner->SetShowMouseCursor(true);

		player->sceneCaptureComponent2D->CaptureScene();
		player->sceneCaptureComponent2D->bCaptureEveryFrame = true;

	}
}

//void AHUD_YJ::ClickedInventoryItemUI(int32 ItemNum)
//{
//	//UStaticMesh* HatMesh = ShopWidgetUI->MeshArray[ItemNum];
//	//player->hatComponent->SetStaticMesh(HatMesh);
//	Server_SetHatItem(ItemNum);
//}
//
//void AHUD_YJ::Server_SetHatItem_Implementation(int32 InventoryItemNum)
//{
//	Multicast_SetHatItem(InventoryItemNum);
//}
//
//void AHUD_YJ::Multicast_SetHatItem_Implementation(int32 InventoryItemNum)
//{
//	player->hatComponent->SetStaticMesh(player->MeshArray[InventoryItemNum]);
//}
//


