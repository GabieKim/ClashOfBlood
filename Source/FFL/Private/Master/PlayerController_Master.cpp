// Fill out your copyright notice in the Description page of Project Settings.


#include "Master/PlayerController_Master.h"

#include "FFL/FFLCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "Master/MainGameModeBase_Master.h"
#include "Master/MainGameStateBase_Master.h"
#include "Net/UnrealNetwork.h"
#include "Components/AudioComponent.h"
#include "Components/Slider.h"
#include "HA/SettingWidget.h"
#include "Master/MGameInstance.h"


APlayerController_Master::APlayerController_Master()
{
	BGMComponent = CreateDefaultSubobject<UAudioComponent>(TEXT("BGMComponent"));
	BGMComponent->AttachToComponent(GetRootComponent(), FAttachmentTransformRules::KeepRelativeTransform);
	//BGMComponent->bAutoActivate = false; // 초기에는 비활성 상태로 설정

}

void APlayerController_Master::BeginPlay()
{
	Super::BeginPlay();
	
	bReplicates = true;
		
	gs = GetWorld()->GetGameState<AMainGameStateBase_Master>();
	if(gs)
	{
		SetInputMode(FInputModeGameOnly());
		gs->onNotifyStart.AddDynamic(this,&APlayerController_Master::makePlayerLive);
		gs->onNotifyEnd.AddDynamic(this,&APlayerController_Master::makePlayerEnd);
	}

	gi = GetWorld()->GetGameInstance<UMGameInstance>();
	if (BGMComponent && gi)
	{
		BGMComponent->SetVolumeMultiplier(gi->soundVolume);
	}
	//SettingWidget->SL_BGM->SetValue(BackgroundMusicVolume);
}

void APlayerController_Master::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	
}

void APlayerController_Master::makePlayerLive()
{
	AFFLCharacter* player = Cast<AFFLCharacter>(GetPawn());
	if(player)
	{
		// ������ �����ϸ� �÷��̾ ������ �� �ְ� ��
		SetInputMode(FInputModeGameOnly());
		player->PlayerRespawn();
		playBGM(2);
	}
}

void APlayerController_Master::makePlayerEnd()
{
	AFFLCharacter* player = Cast<AFFLCharacter>(GetPawn());
	if(player)
	{
		player->eState = EPState1::Widget;
		SetInputMode(FInputModeUIOnly());
		SetShowMouseCursor(true);
	}
}

void APlayerController_Master::playBGM(int32 k)
{
	//if(sounds.Num() >= k) UGameplayStatics::PlaySound2D(GetWorld(),sounds[k]);
	
	if(sounds[k] && IsLocalController())
	{
		BGMComponent->SetSound(sounds[k]);
		BGMComponent->Play();
	}	
}

void APlayerController_Master::OnVolumeChanged(float NewValue)
{	
	if (BGMComponent)
	{
		BGMComponent->SetVolumeMultiplier(NewValue);
		gi->soundVolume = NewValue;
	}	
}

void APlayerController_Master::ShowSetting()
{
	if (settingWidget && IsLocalController())
	{
		settingUI = CreateWidget<USettingWidget>(GetWorld(), settingWidget);
		if (settingUI)
		{
			// settingUI->player = this;
			settingUI->pc = this;
			if(gs)
			{
				settingUI->gs = gs;
				settingUI->OpenSetting();
				return;
			}
			settingUI->OpenSettingLobby();
		}
	}
}