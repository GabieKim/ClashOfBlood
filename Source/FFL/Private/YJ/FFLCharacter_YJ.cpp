// Fill out your copyright notice in the Description page of Project Settings.


#include "YJ/FFLCharacter_YJ.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "Components/ProgressBar.h"
#include "Components/SceneCaptureComponent2D.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"
#include "YJ/Paintable_YJ.h"
#include "YJ/PaintGageWidget_YJ.h"
#include "Components/WidgetComponent.h"
#include "Engine/Canvas.h"
#include "Kismet/KismetRenderingLibrary.h"


AFFLCharacter_YJ::AFFLCharacter_YJ()
{
	
}

void AFFLCharacter_YJ::BeginPlay()
{
	Super::BeginPlay();
	
}

void AFFLCharacter_YJ::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	
}

void AFFLCharacter_YJ::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}



#pragma region Paint


#pragma endregion
