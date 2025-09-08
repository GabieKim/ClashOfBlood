// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ShopItemWidget.generated.h"

/**
 * 
 */

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FshopItemBuyBoxDele,int32,ItemNum);

UCLASS()
class FFL_API UShopItemWidget : public UUserWidget
{
	GENERATED_BODY()
protected:

	virtual void NativeOnInitialized() override;

	virtual void NativeConstruct() override;

public:
	//ShopWidget 에서 받아올 가격 , 이름 , 이미지 , material 변수


	UPROPERTY(VisibleAnywhere, meta = (BindWidget), Category = "ShopItem")
	class UTextBlock* text_shopItemName;

	UPROPERTY(VisibleAnywhere, meta = (BindWidget), Category = "ShopItem")
	class UTextBlock* text_ShopItemPrice;

	UPROPERTY(VisibleAnywhere, meta = (BindWidget), Category = "ShopItem")
	class UImage* Image_shopItem;


	// 아이템 인스턴스를 구별할 number 설정
	UPROPERTY(VisibleAnywhere, Category = "ShopItem")
	int32 ShopItemNum;

	// 클릭 버튼 과 클릭하면 실행할 함수
	UPROPERTY(VisibleAnywhere, meta = (BindWidget), Category = "ShopItem")
	class UButton* Btn_shopItem;

	UFUNCTION(BlueprintCallable)
	void BtnshopItemClicked();

	UPROPERTY(EditAnywhere, Category = "ShopItem")
	FshopItemBuyBoxDele shopItemBuyBoxDele;

	// 버튼 호버하면 메쉬 부착하는 거 보여주는 함수 
};
