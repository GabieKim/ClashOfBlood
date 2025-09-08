// Fill out your copyright notice in the Description page of Project Settings.


#include "YJ/InventoryItemWidget.h"
#include "HA/LobbyCharacter.h"
#include "Components/Button.h"
#include "Master/MGameInstance.h"
#include "Net/UnrealNetwork.h"
#include "Engine/Engine.h"
#include "TimerManager.h"
#include "Engine/TimerHandle.h"
#include "Engine/World.h"

void UInventoryItemWidget::NativeOnInitialized()
{
	//InventoryItemNum 에 따라서 이름/가격/이미지 를 설정하기

	Btn_InventoryItem->OnClicked.AddDynamic(this, &UInventoryItemWidget::BtnInventoryItemClicked);
}

void UInventoryItemWidget::NativeConstruct()
{
	player = GetOwningPlayerPawn<ALobbyCharacter>();

	Btn_InventoryItem->OnClicked.AddDynamic(this, &UInventoryItemWidget::BtnInventoryItemClicked);

	GI = GetGameInstance<UMGameInstance>();
}

void UInventoryItemWidget::BtnInventoryItemClicked()
{
	UE_LOG(LogTemp, Warning, TEXT("Btn_InventoryItem_OnClicked"));
	// InventoryItemNum 에 따라서 부착할 메쉬를 메쉬배열에서 가져오기
	// 메쉬 부착 ,
	//player->hatComponent->SetStaticMesh(Mesh_invenItem);
	// 게임인스턴스에 저장
	if (player && player->GetController() && player->GetController()->IsLocalPlayerController())
	{
		GI->SelectHatItemNum = InventoryItemNum;
		OnClickedInventoryItem.Broadcast(InventoryItemNum);
	}

	/*FTimerHandle ServerSetHatItemHandle;

	GetWorld()->GetTimerManager().SetTimer(ServerSetHatItemHandle, FTimerDelegate::CreateLambda([this]()
		{

			Server_SetHatItem();

		}), 0.5f, false);*/

	//클릭하면 

	

}

//void UInventoryItemWidget::Server_SetHatItem_Implementation()
//{
//	player->repSelectHatItemNum = InventoryItemNum;
//
//	Multicast_SetHatItem();
//}
//
//void UInventoryItemWidget::Multicast_SetHatItem_Implementation()
//{
//	FTimerHandle SetHatItemHandle;
//
//	GetWorld()->GetTimerManager().SetTimer(SetHatItemHandle, FTimerDelegate::CreateLambda([this]()
//		{
//
//			UStaticMesh* HatMesh = player->MeshArray[player->repSelectHatItemNum];
//			player->hatComponent->SetStaticMesh(HatMesh);
//
//		}), 0.5f, false);
//
//	
//	UE_LOG(LogTemp, Warning, TEXT("Multicast_SetHatItem"));
//}
