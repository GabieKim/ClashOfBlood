// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "HUD_YJ.generated.h"

/**
 * 
 */

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FCalcPaintDele);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FCaptureDele);

UCLASS()
class FFL_API AHUD_YJ : public AHUD
{
	GENERATED_BODY()
protected:
	virtual void PreInitializeComponents() override;
	virtual void BeginPlay() override;
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="MySettings")
	TSubclassOf<class UResultWidget_YJ> resultWidget;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="MySettings")
	class UResultWidget_YJ* resultUI;

	UPROPERTY(EditAnywhere, BlueprintAssignable, Category = "MySettings")
	FCalcPaintDele onCalcPaintDele;

	UPROPERTY(EditAnywhere, BlueprintAssignable, Category = "MySettings")
	FCaptureDele onCaptureDele;

	UFUNCTION(BlueprintCallable, Category = "MySettings")
	void ToggleResultUI();

	// 인벤토리 ,샵 의 위젯 생성 

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "InventoryWidget")
	TSubclassOf<class UInventoryWidget> WBP_InventoryWidget;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "InventoryWidget")
	class UInventoryWidget* InventoryWidgetUI;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "InventoryWidget")
	TSubclassOf<class UShopWidget> WBP_ShopWidget;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "InventoryWidget")
	class UShopWidget* ShopWidgetUI;

	UFUNCTION(BlueprintCallable, Category = "InventoryWidget")
	void ToggleShopUI();

	UFUNCTION(BlueprintCallable, Category = "InventoryWidget")
	void ToggleInventoryUI();

	/*UFUNCTION(BlueprintCallable, Category = "InventoryWidget")
	void ClickedInventoryItemUI(int32 ItemNum);

	UFUNCTION(Server, reliable)
	virtual void Server_SetHatItem(int32 InventoryItemNum);

	UFUNCTION(NetMulticast, reliable)
	virtual void Multicast_SetHatItem(int32 InventoryItemNum);*/

	UPROPERTY(VisibleAnywhere, Category = "MySetting")
	class ALobbyCharacter* player;

};
