// Fill out your copyright notice in the Description page of Project Settings.


#include "Master/LobbyGameStateBase.h"
#include "Master/MGameInstance.h"

void ALobbyGameStateBase::BeginPlay()
{
	Super::BeginPlay();
	gi = GetGameInstance<UMGameInstance>();
}

void ALobbyGameStateBase::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	
}