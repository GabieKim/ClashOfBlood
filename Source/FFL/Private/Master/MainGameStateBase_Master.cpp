// Fill out your copyright notice in the Description page of Project Settings.


#include "Master/MainGameStateBase_Master.h"
#include "GameFramework/PlayerState.h"
#include "Master/MainGameModeBase_Master.h"
#include "Master/PlayerStateMaster.h"
#include "Net/UnrealNetwork.h"

AMainGameStateBase_Master::AMainGameStateBase_Master()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AMainGameStateBase_Master::BeginPlay()
{
	Super::BeginPlay();
	gm = Cast<AMainGameModeBase_Master>(GetWorld()->GetAuthGameMode());

	time_forCheck = time_Max;
}

void AMainGameStateBase_Master::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	
	// 게임이 시작하면 타이머 작동
	if(HasAuthority())
	{
		switch(eGame)
		{
		case EGameProgress::BeforeStart:
			break;
		
		case EGameProgress::BeginPlay:
			// 대충 5초 기다리는 함수?
			StartTime(DeltaSeconds,5);
			break;
		
		case EGameProgress::Play:
			StartTime(DeltaSeconds,time_Max);
			break;
		
		case EGameProgress::EndPlay:
			break;
		}
	}
}

void AMainGameStateBase_Master::StartTime_Implementation(float delta,float max)
{
	time_total += delta;
	if(time_total>=max)
	{
		time_total = max;
		// GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Red, TEXT("Finish"));
		if(eGame == EGameProgress::Play)
		{
			MultiNotify(1);
			eGame = EGameProgress::EndPlay;
			time_total = 0;
		}
		else if(eGame == EGameProgress::BeginPlay)
		{
			MultiNotify(0);
			eGame = EGameProgress::Play;
			time_total = 0;
		}
	}

	if(eGame == EGameProgress::Play)
	{
		if(time_Max - time_total <= time_forCheck)
		{
			// onNotifyTime.Broadcast();
		}
	}
	MultiStartTime(max);
}

void AMainGameStateBase_Master::MultiStartTime_Implementation(float max)
{
	setTime(max - time_total);
	// GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, FString::Printf(TEXT("Minute:%d Second:%d"), timeMinute,timeSecond));
}

void AMainGameStateBase_Master::MultiNotify_Implementation(int32 i)
{
	if(i==0)
	{
		onNotifyStart.Broadcast();
	}
	else if(i==1)
	{
		onNotifyEnd.Broadcast();
	}
}

void AMainGameStateBase_Master::OnRep_GP()
{
	switch(eGame)
	{
	case EGameProgress::BeforeStart:
		break;
		
	case EGameProgress::BeginPlay:
		// 대충 5초 기다리는 함수?
		break;
		
	case EGameProgress::Play:
		// UE_LOG(LogTemp,Warning,TEXT("Play Start"));
		break;
		
	case EGameProgress::EndPlay:
		break;
	}
}

void AMainGameStateBase_Master::setTime(float time)
{
	timeMinute = (int)(time/60);
	timeSecond = (int)(time - timeMinute*60);
}

void AMainGameStateBase_Master::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME(AMainGameStateBase_Master, time_total);
	DOREPLIFETIME(AMainGameStateBase_Master, eGame);
}