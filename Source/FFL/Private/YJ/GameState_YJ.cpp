// Fill out your copyright notice in the Description page of Project Settings.


#include "YJ/GameState_YJ.h"

#include "Components/TextBlock.h"
#include "GameFramework/PlayerState.h"
#include "YJ/HUD_YJ.h"
#include "YJ/PlayerController_YJ.h"
#include "YJ/TestWidget_YJ.h"
#include "Net/UnrealNetwork.h"

AGameState_YJ::AGameState_YJ()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AGameState_YJ::BeginPlay()
{
	Super::BeginPlay();
	

	for( auto ps :PlayerArray)
	{
		if(ps->GetPlayerController() && ps->GetPlayerController()->IsLocalController())
		{
			pc = Cast<APlayerController_YJ>(ps->GetPlayerController());
		}
	}
	
}

void AGameState_YJ::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	//TimerTest();
	/*if(GetWorld()->bMatchStarted)
	{
		StartTimer();
	}*/
}

// tick처럼 작동 !
void AGameState_YJ::UpdateServerTimeSeconds()
{
	Super::UpdateServerTimeSeconds();
	GEngine->AddOnScreenDebugMessage(3, 10.0f, FColor::Black, FString::Printf(TEXT("%f"),ReplicatedWorldTimeSecondsDouble),true);
	double time = GetServerWorldTimeSeconds();
	float floatTime = Chaos::ConvertDoubleToFloat(time);
	GEngine->AddOnScreenDebugMessage(0, 10.0f, FColor::Green, FString::Printf(TEXT("%f"),floatTime),true);
}

void AGameState_YJ::TimerTest()
{
	double time = GetServerWorldTimeSeconds();
	float floatTime = Chaos::ConvertDoubleToFloat(time);
	GEngine->AddOnScreenDebugMessage(0, 10.0f, FColor::Green, FString::Printf(TEXT("%f"),floatTime),true);
		
	if(TestWidget)
	{
	TestWidget->text_Timer->SetText(FText::AsNumber(time));
	}
}

void AGameState_YJ::StartTimer()
{
	double tempTime = GetPlayerStartTime(pc);
 	double countDown = -(GetServerWorldTimeSeconds()-tempTime);
	GEngine->AddOnScreenDebugMessage(1, 10.0f, FColor::Red, FString::Printf(TEXT("Start time : %f"),countDown));
}

