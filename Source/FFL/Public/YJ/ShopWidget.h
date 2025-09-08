// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ShopWidget.generated.h"

/**
 * 
 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FCreateInventoryItem,int32,ItemNUm);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnItemClicked, int32, ItemID);
UCLASS()
class FFL_API UShopWidget : public UUserWidget
{
	GENERATED_BODY()
protected:
	//생성은 HUD_YJ 에서d

	virtual void NativeOnInitialized() override;

	virtual void NativeConstruct() override;

public:
	//UShopWidget(const FObjectInitializer& ObjectInitializer);
	// 생성할 아이템ui 에대한 정보 배열 : 가격 , 이름 , 이미지 , 부착할 메쉬 정보
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category = "ShopItem")
	TArray<int32> PriceArray;

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category = "ShopItem")
	TArray<FString> NameArray;

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category = "ShopItem")
	TArray<UTexture2D*> ImageArray;

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category = "ShopItem")
	TArray<UStaticMesh*> MeshArray;



	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category = "ShopItem")
	TSubclassOf<class UShopItemWidget> WBP_ShopItemWidget;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ShopItem")
	class UShopItemWidget* ShopItemWidgetUI;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ShopItem")
	TArray<UShopItemWidget*> ShopItemWidgetUIArray;

	//그리드의 자식으로 ShopItemWidget을 생성 
	UPROPERTY(VisibleAnywhere, meta = (BindWidget), Category = "ShopItem")
	class UGridPanel* shopGridPanel;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "InventoryWidget")
	TSubclassOf<class UInventoryItemWidget> WBP_InventoryItemWidget;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "InventoryWidget")
	class UInventoryItemWidget* InventoryItemWidgetUI;


	UPROPERTY(VisibleAnywhere, meta = (BindWidget), Category = "ShopItem")
	class UGridPanel* boughtGridPanel;

	//캐릭터 이미지
	UPROPERTY(VisibleAnywhere, meta = (BindWidget), Category = "ShopItem")
	class UImage* Img_Character;

	/*UPROPERTY(EditAnywhere, Category = "Mysetting")
	UMaterialInstanceDynamic* MI_ShopItemOn_Local;*/

	UPROPERTY(EditAnywhere, Category = "Mysetting")
	UMaterialInterface* M_ShopItemOn;

	// 아이템 넘버
	UPROPERTY(VisibleAnywhere, Category = "ShopItem")
	int32 CreateShopItemNUm;

	UPROPERTY(VisibleAnywhere, Category = "ShopItem")
	int32 ClickedShopItemNUm;

	UPROPERTY(VisibleAnywhere, Category = "ShopItem")
	int32 boughtShopItemNUm;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "InventoryWidget")
	int boughtItemOrder = 0;

	//구매창 
	UPROPERTY(VisibleAnywhere, meta = (BindWidget), Category = "ShopItem")
	class UBorder* UBorder_shopItemBuy;

	UPROPERTY(VisibleAnywhere, meta = (BindWidget), Category = "ShopItem")
	class UVerticalBox* VBox_shopItemBuy;

	UPROPERTY(VisibleAnywhere, meta = (BindWidget), Category = "ShopItem")
	class UButton* Btn_shopItemBuyYes;

	UPROPERTY(VisibleAnywhere, meta = (BindWidget), Category = "ShopItem")
	class UButton* Btn_shopItemBuyNo;

	// 코인 넣기 
	UPROPERTY(VisibleAnywhere, meta = (BindWidget), Category = "ShopItem")
	class UTextBlock* text_Coin;

	UPROPERTY(VisibleAnywhere, Category = "MySetting")
	class ALobbyCharacter* player;

	UFUNCTION(BlueprintCallable)
	void VBox_shopItemBuy_Visible(int32 itemNum);

	UFUNCTION(BlueprintCallable)
	void  BtnshopItem_BuyYes_Clicked();

	UFUNCTION(BlueprintCallable)
	void  BtnshopItem_BuyNo_Clicked();

	UFUNCTION(BlueprintCallable)
	void  Delay_Construct();

	UPROPERTY(EditAnywhere, Category = "InventoryWidget")
	FCreateInventoryItem OnCreateInventoryItemDele;

	UPROPERTY(BlueprintAssignable, Category = "Event")
	FOnItemClicked OnItemClicked;
	
	UFUNCTION()
	void HandleItemClicked(int32 ItemID);

	class UMGameInstance* gi;

public:
	class UDataTable* shopItemDataTable;
   
};
