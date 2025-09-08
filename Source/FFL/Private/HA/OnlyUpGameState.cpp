// Fill out your copyright notice in the Description page of Project Settings.

#include "HA/OnlyUpGameState.h"


AOnlyUpGameState::AOnlyUpGameState()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AOnlyUpGameState::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	
	if(isStart)
	{
		StartTime(DeltaSeconds);
	}
}

void AOnlyUpGameState::StartGame()
{
	// eGame = EOnlyUpProgress::Play;
	OnNotifyWidget.Broadcast(eGame);
	UE_LOG(LogTemp,Warning,TEXT("Play Start"));
	isStart = true;
	time_total = 0;
}

void AOnlyUpGameState::StartTime(float delta)
{
	//UE_LOG(LogTemp, Warning, TEXT("This a testing statement. %s"), *this->GetName());
	time_total += delta;
	CalTime(time_total);
}

void AOnlyUpGameState::CalTime(float totalTime)
{
	minute = ((int)totalTime%3600) / 60;
	second = totalTime - minute*60;
}

void AOnlyUpGameState::Success(float totalTime)
{
	// eGame = EOnlyUpProgress::Success;
	OnNotifyWidget.Broadcast(eGame);
	// totalTime을 기록
	isStart = false;
}

void AOnlyUpGameState::Fail()
{
	eGame = EOnlyUpProgress::Fail;
	OnNotifyWidget.Broadcast(eGame);
	isStart = false;
	eGame = EOnlyUpProgress::BeforeStart;
}
