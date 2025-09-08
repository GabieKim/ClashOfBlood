// Fill out your copyright notice in the Description page of Project Settings.


#include "YJ/ShopWidget.h"
#include "YJ/ShopItemWidget.h"
#include "Components/TextBlock.h"
#include "Components/GridPanel.h"
#include "Components/Image.h"
#include "Components/VerticalBox.h"
#include "Components/Button.h"
#include "YJ/InventoryItemWidget.h"
#include "UObject/ConstructorHelpers.h"
#include "HA/LobbyCharacter.h"
#include "Components/Border.h"
#include "Master/MGameInstance.h"
#include "Materials/MaterialInstanceDynamic.h"

void UShopWidget::NativeOnInitialized()
{
}

//UShopWidget::UShopWidget(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
//{
//	static ConstructorHelpers::FObjectFinder<UDataTable> DataTable(
//		TEXT("/Game/Develop/YoonJu/ShopData/ShopItemDataTable.ShopItemDataTable"));
//	if (DataTable.Succeeded())
//	{
//		shopItemDataTable = DataTable.Object;
//	}
//}

void UShopWidget::NativeConstruct()
{

	//for 문으로 반복해서 
	for (int i = 0; i < PriceArray.Num(); i++)
	{
		// 위젯을 생성하고
		ShopItemWidgetUI = CreateWidget<UShopItemWidget>(GetWorld(), WBP_ShopItemWidget);
		ShopItemWidgetUI->ShopItemNum = i;
		ShopItemWidgetUIArray.Add(ShopItemWidgetUI);
		// 자식으로 붙이고
		int32 q = i / 4;
		int32 remain = i % 4;
		shopGridPanel->AddChildToGrid(ShopItemWidgetUI, q, remain);

		// 값을 하나씩 넣어줌 
		ShopItemWidgetUI->text_shopItemName->SetText(FText::FromString(*NameArray[i]));

		ShopItemWidgetUI->text_ShopItemPrice->SetText(FText::AsNumber(PriceArray[i]));

		ShopItemWidgetUI->Image_shopItem->SetBrushFromTexture(ImageArray[i]);
		// 
		ShopItemWidgetUI->shopItemBuyBoxDele.AddDynamic(this, &UShopWidget::UShopWidget::VBox_shopItemBuy_Visible);

	}
	//초기세팅값
	//VBox_shopItemBuy->SetVisibility(ESlateVisibility::Hidden);
	UBorder_shopItemBuy->SetVisibility(ESlateVisibility::Hidden);

	Btn_shopItemBuyYes->OnClicked.AddDynamic(this, &UShopWidget::BtnshopItem_BuyYes_Clicked);
	Btn_shopItemBuyNo->OnClicked.AddDynamic(this, &UShopWidget::BtnshopItem_BuyNo_Clicked);

	player = GetOwningPlayerPawn<ALobbyCharacter>();
	//  캐릭터의 코인값을 가져와서
	if(player)
	{
		text_Coin->SetText(FText::AsNumber(player->GetCoin()));
	}
	else
	{
		//UE_LOG(LogTemp, Warning, TEXT("player null"));
		player = GetOwningPlayerPawn<ALobbyCharacter>();
	}

	gi = GetGameInstance<UMGameInstance>();

	//딜레이 걸고 Delay_Construct 
	FTimerHandle ItemDele;
	GetWorld()->GetTimerManager().SetTimer(ItemDele,this,&UShopWidget::Delay_Construct,1.0f,false);

}

void UShopWidget::Delay_Construct()
{
	
	if (gi && gi->boughtItemArray.Num() > 0)
	{
		//boughtItemArray 있으면 구매한 아이템이 있다는거 

		for (auto boughtItemNum : gi->boughtItemArray)
		{
			boughtShopItemNUm = boughtItemNum;
			// 샵의 그리드창에 생성해주고
			boughtItemOrder++;

			InventoryItemWidgetUI = CreateWidget<UInventoryItemWidget>(GetWorld(), WBP_InventoryItemWidget);

			InventoryItemWidgetUI->InventoryItemNum = boughtShopItemNUm;

			InventoryItemWidgetUI->text_invenItemName->SetText(FText::FromString(*NameArray[boughtShopItemNUm]));

			InventoryItemWidgetUI->text_invenItemPrice->SetText(FText::AsNumber(PriceArray[boughtShopItemNUm]));

			InventoryItemWidgetUI->Image_invenItem->SetBrushFromTexture(ImageArray[boughtShopItemNUm]);

			InventoryItemWidgetUI->Mesh_invenItem = MeshArray[boughtShopItemNUm];

			InventoryItemWidgetUI->OnClickedInventoryItem.AddDynamic(this, &UShopWidget::HandleItemClicked);

			int32 q = boughtItemOrder / 4;
			int32 remain = boughtItemOrder % 4;

			boughtGridPanel->AddChildToGrid(InventoryItemWidgetUI, q, remain);


			// 인벤토리창에 구매한아이템에 대한 정보를 전달하고
				//  인벤토리 아이템을 생성하도록 한다

			/*FTimerHandle ItemDele;

			GetWorld()->GetTimerManager().SetTimer(ItemDele, FTimerDelegate::CreateLambda([this]()
				{

					OnCreateInventoryItemDele.Broadcast(boughtShopItemNUm);

				}), 0.5f, false);*/
			OnCreateInventoryItemDele.Broadcast(boughtItemNum);

		}
	}
}


void UShopWidget::VBox_shopItemBuy_Visible(int32 itemNum)
{
	//VBox_shopItemBuy->SetVisibility(ESlateVisibility::Visible);
	UBorder_shopItemBuy->SetVisibility(ESlateVisibility::Visible);

	ClickedShopItemNUm = itemNum;
}

void UShopWidget::BtnshopItem_BuyYes_Clicked()
{
	// 실제구매
	//  
	boughtShopItemNUm = ClickedShopItemNUm;
	// 샵의 그리드창에 생성해주고
	boughtItemOrder++;
	
	InventoryItemWidgetUI = CreateWidget<UInventoryItemWidget>(GetWorld(), WBP_InventoryItemWidget);

	InventoryItemWidgetUI->InventoryItemNum = boughtShopItemNUm;

	InventoryItemWidgetUI->text_invenItemName->SetText(FText::FromString(*NameArray[boughtShopItemNUm]));

	InventoryItemWidgetUI->text_invenItemPrice->SetText(FText::AsNumber(PriceArray[boughtShopItemNUm]));

	InventoryItemWidgetUI->Image_invenItem->SetBrushFromTexture(ImageArray[boughtShopItemNUm]);

	InventoryItemWidgetUI->Mesh_invenItem = MeshArray[boughtShopItemNUm];

	InventoryItemWidgetUI->OnClickedInventoryItem.AddDynamic(this, &UShopWidget::HandleItemClicked);

	int32 q = (boughtItemOrder-1) / 4;
	int32 remain = (boughtItemOrder - 1) % 4;

	boughtGridPanel->AddChildToGrid(InventoryItemWidgetUI, q, remain);


	// 인벤토리창에 구매한아이템에 대한 정보를 전달하고
		//  인벤토리 아이템을 생성하도록 한다

	OnCreateInventoryItemDele.Broadcast(boughtShopItemNUm);
	//VBox_shopItemBuy->SetVisibility(ESlateVisibility::Hidden);
	UBorder_shopItemBuy->SetVisibility(ESlateVisibility::Hidden);

	//구매한 샵아이템은 회색처리+ 버튼클릭 방지하기 
	ShopItemWidgetUIArray[ClickedShopItemNUm]->SetVisibility(ESlateVisibility::HitTestInvisible);
	ShopItemWidgetUIArray[ClickedShopItemNUm]->Btn_shopItem->SetColorAndOpacity(FLinearColor::Gray);

	// 구매한 아이템 금액만큼 코인은 차감하기 
	if (player)
	{
		player->SetCoin(-PriceArray[boughtShopItemNUm]);
		text_Coin->SetText(FText::AsNumber(player->GetCoin()));
	}
	
	gi->boughtItemArray.Add(ClickedShopItemNUm);
}

void UShopWidget::BtnshopItem_BuyNo_Clicked()
{
	//창닫기
	//VBox_shopItemBuy->SetVisibility(ESlateVisibility::Hidden);
	UBorder_shopItemBuy->SetVisibility(ESlateVisibility::Hidden);
}



void UShopWidget::HandleItemClicked(int32 ItemID)
{
	OnItemClicked.Broadcast(ItemID);
}
