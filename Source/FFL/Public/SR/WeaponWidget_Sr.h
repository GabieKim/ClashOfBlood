// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WeaponWidget_Sr.generated.h"

/**
 * 
 */
UCLASS()
class FFL_API UWeaponWidget_Sr : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WeponPopupActor")
	class AWeaponPopupSr* OwnerActor;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (BindWidget), Category = "MySetting")
	class UImage* Img_Background;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (BindWidget), Category = "MySetting")
	class UUniformGridPanel* Grid_Weapon;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (BindWidget), Category = "MySetting")
	class UTextBlock* Txt_InfoText;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (BindWidget), Category = "MySetting")
	class UTextBlock* Txt_InfoText_1;

public:
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "MySetting")
	int64 CurrentWeaponIndex;
};
