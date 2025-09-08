// Fill out your copyright notice in the Description page of Project Settings.


#include "Master/MainGameModeBase_Master.h"
#include "HA/MainGameWidget.h"
#include "EngineUtils.h"
#include "FFL/FFLCharacter.h"
#include "GameFramework/GameMode.h"
#include "Master/MainGameStateBase_Master.h"
#include "Master/MGameInstance.h"
#include "Master/PlayerController_Master.h"
#include "Master/PlayerStateMaster.h"

void AMainGameModeBase_Master::BeginPlay()
{
	Super::BeginPlay();
	
}

void AMainGameModeBase_Master::StartMyPlay()
{
	// 게임 시작 시 필요한 로직
	// 원래 StartPlay라는 GameModeBase의 함수를 쓸려고 했지만 원하는 타이밍에 실행이 안되서 버림!!
	UE_LOG(LogTemp,Warning,TEXT("Game Start!!!!"));
	gs = GetGameState<AMainGameStateBase_Master>();
	gs->eGame = EGameProgress::BeginPlay;
}

void AMainGameModeBase_Master::ForceStart()
{
	gs->eGame = EGameProgress::Play;
}

void AMainGameModeBase_Master::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);
	UE_LOG(LogTemp,Warning,TEXT("Player joined"));
	// 직접 실행시켜보니 호스트 로그에만 뜬다!! 대박
	// 여기에 플레이어의 팀을 지정하는 코드를 넣으면 될 듯
	// 팀 정하기
	SetTeam(NewPlayer);
	gi = GetGameInstance<UMGameInstance>();
	
	// 모든 플레이어 컨트롤러를 Array에 담아두기
	APlayerController_Master* temppc = Cast<APlayerController_Master>(NewPlayer);
	if(temppc)
	{
		pcs.Add(temppc);
		// UE_LOG(LogTemp,Warning,TEXT("Add PlayerController in Array"));
		AFFLCharacter* player = Cast<AFFLCharacter>(temppc->GetPawn());
		if(player)
		{
			APlayerStateMaster* ps = Cast<APlayerStateMaster>(player->GetPlayerState());
			ps->TeamNum = idx;

			if(gi->playerRange==2)
			{
				if(idx>1) player->isRedTeam = true;
			}
			else
			{
				if(idx>2) player->isRedTeam = true;
			}
			
			// UE_LOG(LogTemp,Warning,TEXT("Team Color is %d"),player->isRedTeam);
		}
	}
	
	gs = GetGameState<AMainGameStateBase_Master>();
	
	if(gs->eGame == EGameProgress::BeforeStart && GetNumPlayers() == gi->playerRange)
	{
		// 모든 인원이 다 차면 게임 시작
		FTimerHandle startDelay;
		GetWorldTimerManager().SetTimer(startDelay,this,&AMainGameModeBase_Master::StartMyPlay,5.0f,false);
	}
}

void AMainGameModeBase_Master::Logout(AController* Exiting)
{
	Super::Logout(Exiting);
	// 플레이어가 게임에 로그아웃 했을 때
	// 플레이어 한명이 나가면 자동으로 실행된다
	// 게임 도중에 플레이어가 나가면 실행되게 하면 될 듯? 혹은 게임 끝난 후 재시작 기다릴 때
	// 팀 별로 사람 수 체크해서 한팀 다 나가면 게임 종료하게 해
	UE_LOG(LogTemp,Warning,TEXT("LOGOUT!!"));
	idx--;
}

void AMainGameModeBase_Master::PreLogin(const FString& Options, const FString& Address,
	const FUniqueNetIdRepl& UniqueId, FString& ErrorMessage)
{
	Super::PreLogin(Options, Address, UniqueId, ErrorMessage);
	gi = GetGameInstance<UMGameInstance>();
	if(gi && gi->playerRange == 2)
	{
		UE_LOG(LogTemp,Warning,TEXT("PreLogin GI Exist"));
		idx++;
	}
		// 게임 시작 후 플레이어의 입장을 제한함 
}


AActor* AMainGameModeBase_Master::ChoosePlayerStart_Implementation(AController* Player)
{
	// 플레이어가 어디에 스폰될지 정하는 함수
	// 지금은 그냥 들어오는 순서대로 위치가 정해짐
	APlayerStart* pt = Cast<APlayerStart>(FindPlayerStart(Player,FString::FromInt(idx)));
	// UE_LOG(LogTemp,Warning,TEXT("idx in GameMode: %d"),idx);
	return pt;
}

void AMainGameModeBase_Master::SetTeam(APlayerController* NewPlayer)
{
	APlayerStateMaster* ps = NewPlayer->GetPlayerState<APlayerStateMaster>();
	if(ps)
	{
		ps->TeamNum = idx;
		UE_LOG(LogTemp,Warning,TEXT("Set Team Num : %d"),ps->TeamNum);
	}
	idx++;
}