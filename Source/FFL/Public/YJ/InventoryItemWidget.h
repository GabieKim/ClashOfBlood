// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "InventoryItemWidget.generated.h"

/**
 * 
 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnClickedInventoryItem, int32, ItemID);


UCLASS()
class FFL_API UInventoryItemWidget : public UUserWidget
{
	GENERATED_BODY()

protected:

	virtual void NativeOnInitialized() override;

	virtual void NativeConstruct() override;

public:
	FOnClickedInventoryItem OnClickedInventoryItem;
	
	UPROPERTY(VisibleAnywhere, meta = (BindWidget), Category = "ShopItem")
	class UButton* Btn_InventoryItem;

	// 아이템 인스턴스를 구별할 number 설정
	UPROPERTY(VisibleAnywhere, Category = "ShopItem")
	int32 InventoryItemNum;

	UPROPERTY(VisibleAnywhere, meta = (BindWidget), Category = "ShopItem")
	class UTextBlock* text_invenItemName;

	UPROPERTY(VisibleAnywhere, meta = (BindWidget), Category = "ShopItem")
	class UTextBlock* text_invenItemPrice;

	UPROPERTY(VisibleAnywhere, meta = (BindWidget), Category = "ShopItem")
	class UImage* Image_invenItem;

	UPROPERTY(VisibleAnywhere, Category = "ShopItem")
	class UStaticMesh* Mesh_invenItem;

	// 클릭버튼 과 클릭하면 실행할 함수
	UFUNCTION(BlueprintCallable)
	void BtnInventoryItemClicked();

	//UFUNCTION(Server, reliable)
	//virtual void Server_SetHatItem();

	//UFUNCTION(NetMulticast, reliable)
	//virtual void Multicast_SetHatItem();

	//
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MySetting")
	class UMGameInstance* GI;

	UPROPERTY(VisibleAnywhere, Category = "MySetting")
	class ALobbyCharacter* player;

};
