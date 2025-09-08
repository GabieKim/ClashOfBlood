// Fill out your copyright notice in the Description page of Project Settings.


#include "YJ/GameModeBase_YJ.h"

#include "YJ/FFLCharacter_YJ.h"
#include "YJ/PlayerController_YJ.h"

AGameModeBase_YJ::AGameModeBase_YJ()
{
	
}

void AGameModeBase_YJ::BeginPlay()
{
	Super::BeginPlay();
}

void AGameModeBase_YJ::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);
	APlayerController_YJ* pc = Cast<APlayerController_YJ>(NewPlayer);
	AFFLCharacter_YJ* FFLCharacter = Cast<AFFLCharacter_YJ>(pc->GetPawn());
	//FFLCharacter->OnStartPlayDele.AddDynamic(this,&AGameModeBase_YJ::StartMatch);
}

void AGameModeBase_YJ::StartPlay()
{
	Super::StartPlay();
}

void AGameModeBase_YJ::StartMatch()
{
	GetWorld()->OnWorldMatchStarting.Broadcast();
}

