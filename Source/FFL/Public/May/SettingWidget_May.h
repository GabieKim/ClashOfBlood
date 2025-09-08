// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "SettingWidget_May.generated.h"

/**
 * 
 */
UCLASS()
class FFL_API USettingWidget_May : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	
public:
	/* Slider */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (BindWidget), Category = "MySetting")
	class USlider* SL_BGM;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (BindWidget), Category = "MySetting")
	class USlider* SL_EffectSound;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (BindWidget), Category = "MySetting")
	class USlider* SL_SystemSound;

	/* ETC */
	UPROPERTY(BlueprintReadOnly, Category = "MySetting")
	class APlayerController_Master* MasterPlayerController;

public:
	
	UFUNCTION(BlueprintCallable)
	void BindPlayerController(APlayerController_Master* _PlayerController);
	
	UFUNCTION(BlueprintCallable)
	void MusicVolumeChanged(float _NewVolume);
	
};
