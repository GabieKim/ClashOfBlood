// Fill out your copyright notice in the Description page of Project Settings.


#include "HA/OnlyUpCharacter.h"
#include "Blueprint/UserWidget.h"
#include "GameFramework/PlayerState.h"
#include "HA/OnlyUpWidget.h"
#include "Kismet/GameplayStatics.h"
#include "Master/MGameInstance.h"
#include "Net/UnrealNetwork.h"

void AOnlyUpCharacter::BeginPlay()
{
	Super::BeginPlay();

	if (onlyUpWidget != nullptr)
	{
		onlyUpUI = CreateWidget<UOnlyUpWidget>(GetWorld(), onlyUpWidget);
		if (onlyUpUI && GetController() && GetController()->IsLocalPlayerController())
		{
			onlyUpUI->AddToViewport();
		}
	}

	

	gs = GetWorld()->GetGameState<AOnlyUpGameState>();
	gi = GetGameInstance<UMGameInstance>();
	if(gs) gs->OnNotifyWidget.AddDynamic(this,&AOnlyUpCharacter::savePlayerData);

}

void AOnlyUpCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	
}



void AOnlyUpCharacter::playUpSound(int32 i)
{
	if(onlyUpSounds.Num()>=i)
	{
		UGameplayStatics::PlaySound2D(GetWorld(),onlyUpSounds[i]);
	}
}

void AOnlyUpCharacter::savePlayerData(EOnlyUpProgress game)
{
	if(GetController() && GetController()->IsLocalController() && game == EOnlyUpProgress::Success)
	{
		gi->SaveGameData(GetPlayerState()->GetPlayerName(),gs->time_total);
	}
}