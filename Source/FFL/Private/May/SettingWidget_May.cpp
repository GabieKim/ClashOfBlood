// Fill out your copyright notice in the Description page of Project Settings.


#include "May/SettingWidget_May.h"
#include "Components/Slider.h"
#include "Master/MGameInstance.h"
#include "Master/PlayerController_Master.h"

void USettingWidget_May::NativeConstruct()
{
	Super::NativeConstruct();	
}

void USettingWidget_May::BindPlayerController(APlayerController_Master* _PlayerController)
{
	MasterPlayerController = _PlayerController;
}

void USettingWidget_May::MusicVolumeChanged(float _NewVolume)
{
	if (MasterPlayerController)
	{
		//MasterPlayerController->SetBackgroundMusicVolume(_NewVolume);
	}
}

