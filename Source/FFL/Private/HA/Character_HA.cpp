// Fill out your copyright notice in the Description page of Project Settings.

#include "HA/Character_HA.h"
#include "HA/TempWidget_HA.h"
#include "Camera/CameraComponent.h"
#include "Components/TextBlock.h"
#include "HA/PlayerAIController.h"

ACharacter_HA::ACharacter_HA()
{
	// AI 컨트롤러 클래스를 지정
	AIControllerClass = APlayerAIController::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
}

void ACharacter_HA::BeginPlay()
{
	Super::BeginPlay();
	
}

void ACharacter_HA::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

}