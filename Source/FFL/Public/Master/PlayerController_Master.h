// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "PlayerController_Master.generated.h"

/**
 * 
 */
UCLASS()
class FFL_API APlayerController_Master : public APlayerController
{
	GENERATED_BODY()

protected:
	APlayerController_Master();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	
public:
	UFUNCTION()
	void makePlayerLive();
	UFUNCTION()
	void makePlayerEnd();
	UFUNCTION()
	void playBGM(int32 k);

	UFUNCTION()
	void OnVolumeChanged(float NewValue);
	
private:
	class AMainGameModeBase_Master* gm;
	class AMainGameStateBase_Master* gs;
	class UMGameInstance* gi;
	//class USettingWidget* SettingWidget;

public:
	float BackgroundMusicVolume = 1.0f;
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category = "MySounds")
	class UAudioComponent* BGMComponent;
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite, Category = "MySounds")
	TArray<USoundBase*> sounds;

	UPROPERTY(EditAnywhere, Category = "MySettings")
	TSubclassOf<class USettingWidget> settingWidget;
	USettingWidget* settingUI;

	UFUNCTION(BlueprintCallable)
	void ShowSetting();
	
};
