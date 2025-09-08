// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DetailWidgetSR.generated.h"

/**
 * 
 */
UCLASS()
class FFL_API UDetailWidgetSR : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
	
public:
	/* Button */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (BindWidget), Category = "MySetting")
	class UButton* Btn_Cancle;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (BindWidget), Category = "MySetting")
	class UButton* Btn_Select;	

	/* Image */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (BindWidget), Category = "MySetting")
	class UImage* Img_WeaponImage;

	/* ProgressBar */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (BindWidget), Category = "MySetting")
	class UProgressBar* Pb_ChargingTime;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (BindWidget), Category = "MySetting")
	class UProgressBar* Pb_Damage;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (BindWidget), Category = "MySetting")
	class UProgressBar* Pb_Range;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (BindWidget), Category = "MySetting")
	class UProgressBar* Pb_UsingTime;

	/* Text */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (BindWidget), Category = "MySetting")
	class UTextBlock *Txt_WeaponName;

	/* ETC */
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "MySettings")
	class UMGameInstance* GI;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MySetting")
	class AWeaponPopupSr* OwnerActor;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MySetting")
	class AFFLCharacter* MasterCharacter;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MySetting")
	class APlayerStateMaster* PlayerStateMaster;
	
public:
	UFUNCTION(BlueprintCallable)
	void OnclickedSelectButton();
};
