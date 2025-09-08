// Fill out your copyright notice in the Description page of Project Settings.


#include "YJ/ShopItemWidget.h"
#include "Components/Button.h"

void UShopItemWidget::NativeOnInitialized()
{
}

void UShopItemWidget::NativeConstruct()
{
	Btn_shopItem->OnClicked.AddDynamic(this, &UShopItemWidget::BtnshopItemClicked);
}

void UShopItemWidget::BtnshopItemClicked()
{
	// 클릭하면 구매여부를 묻는 ui 를 Visible 하도록 만들기 
		//  구매여부를 묻는 ui 는 Shop 위젯에 있음 
		//  델리게이트로 실행만 시키자
	shopItemBuyBoxDele.Broadcast(ShopItemNum);

	//클릭한 자신이 몇번인지 ShopItemNum를 전달해야함 
	
  
}
