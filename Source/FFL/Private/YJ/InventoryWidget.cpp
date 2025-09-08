// Fill out your copyright notice in the Description page of Project Settings.


#include "YJ/InventoryWidget.h"
#include "YJ/InventoryItemWidget.h"
#include "Components/GridPanel.h"
#include "Components/TextBlock.h"
#include "Components/Image.h"

void UInventoryWidget::NativeOnInitialized()
{
}

void UInventoryWidget::NativeConstruct()
{
}

void UInventoryWidget::createInventoryItem(int32 boughtItemNum)
{
	boughtItemOrder++;
	//인벤토리의 GridPanel 의 자식으로 생성 
	InventoryItemWidgetUI = CreateWidget<UInventoryItemWidget>(GetWorld(), WBP_InventoryItemWidget);
	InventoryItemWidgetUI->InventoryItemNum = boughtItemNum;

	InventoryItemWidgetUI->text_invenItemName->SetText(FText::FromString(*NameArray[boughtItemNum]));

	InventoryItemWidgetUI->text_invenItemPrice->SetText(FText::AsNumber(PriceArray[boughtItemNum]));

	InventoryItemWidgetUI->Mesh_invenItem = MeshArray[boughtItemNum];

	InventoryItemWidgetUI->Image_invenItem->SetBrushFromTexture(ImageArray[boughtItemNum]);

	InventoryItemWidgetUI->OnClickedInventoryItem.AddDynamic(this, &UInventoryWidget::HandleItemClicked);

	int32 q = (boughtItemOrder - 1) / 4;
	int32 remain = (boughtItemOrder - 1) % 4;

	// 자식으로 붙이고
	InventoryGridPanel->AddChildToGrid(InventoryItemWidgetUI, q, remain);

}

void UInventoryWidget::HandleItemClicked(int32 ItemID)
{
	OnItemClicked.Broadcast(ItemID);
}
