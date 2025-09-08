// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "weapon3DSr.generated.h"

/**
 * 
 */
UCLASS()
class FFL_API Uweapon3DSr : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

public:
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (BindWidget), Category = "MySetting")
	class UImage* Img_0; // Rolling
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (BindWidget), Category = "MySetting")
	class UImage* Img_1; // Shooting
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (BindWidget), Category = "MySetting")
	class UImage* Img_2; // Idle2
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (BindWidget), Category = "MySetting")
	class UImage* Img_Idle;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (BindWidget), Category = "MySetting")
	class UImage* Img_NosPistol;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (BindWidget), Category = "MySetting")
	class UImage* Img_NosRolling;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (BindWidget), Category = "MySetting")
	class UImage* Img_NosIdle;

public:
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "MySettings")
	class UMGameInstance* GI;

	
public:
	UFUNCTION(BlueprintCallable)
	void InitVisibility();


};
