// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "InventoryWidget.generated.h"

/**
 * 
 */

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnInvenItemClicked, int32, ItemID);

UCLASS()
class FFL_API UInventoryWidget : public UUserWidget
{
	GENERATED_BODY()

protected:

	virtual void NativeOnInitialized() override;

	virtual void NativeConstruct() override;

public:
	//생성은 HUD_YJ 에서

	//그리드의 자식으로 inventoryItemWidget을 생성 
	UPROPERTY(VisibleAnywhere, meta = (BindWidget), Category = "InventoryItem")
	class UGridPanel* InventoryGridPanel;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "InventoryWidget")
	TSubclassOf<class UInventoryItemWidget> WBP_InventoryItemWidget;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "InventoryWidget")
	class UInventoryItemWidget* InventoryItemWidgetUI;

	

	UFUNCTION(BlueprintCallable, Category = "InventoryWidget")
	void createInventoryItem(int32 boughtItemNum);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "InventoryWidget")
	int boughtItemOrder = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ShopItem")
	TArray<int32> PriceArray;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ShopItem")
	TArray<FString> NameArray;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ShopItem")
	TArray<UTexture2D*> ImageArray;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ShopItem")
	TArray<UStaticMesh*> MeshArray;
	
	UPROPERTY(BlueprintAssignable, Category = "Event")
	FOnInvenItemClicked OnItemClicked;

	//캐릭터 이미지
	UPROPERTY(VisibleAnywhere, meta = (BindWidget), Category = "ShopItem")
	class UImage* Img_Character;

	UFUNCTION()
	void HandleItemClicked(int32 ItemID);

};
