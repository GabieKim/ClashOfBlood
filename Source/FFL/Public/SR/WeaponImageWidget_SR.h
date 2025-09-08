// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WeaponImageWidget_SR.generated.h"

/**
 * 
 */
UCLASS()
class FFL_API UWeaponImageWidget_SR : public UUserWidget
{
	GENERATED_BODY()
	
protected:
	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

public:
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (BindWidget), Category = "MySetting")
	class UImage* Img_Weapon;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (BindWidget), Category = "MySetting")
	class UButton* Btn_Weapon;

private:	

};
