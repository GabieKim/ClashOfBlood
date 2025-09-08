// Fill out your copyright notice in the Description page of Project Settings.


#include "SR/PlayerController_SR.h"
#include "SR/GameModeBase_SR.h"
#include "Net/UnrealNetwork.h"

void APlayerController_SR::BeginPlay()
{
	Super::BeginPlay();

	bReplicates = true;

	/* 플레이어컨트롤러는 클라도 다 갖고 있음
	  근데 서버만 게임모드 갖고 있으니까 조건 넣어줘야 함 */
	if (HasAuthority())
	{
		SRGameMode = GetWorld()->GetAuthGameMode<AGameModeBase_SR>();
	}
}