// Fill out your copyright notice in the Description page of Project Settings.

#include "HA/NewTutorialWidget.h"
#include "master/MainGameStateBase_Master.h"
#include "HA/MainGameWidget.h"
#include "../FFLCharacter.h"
#include "Master/PlayerController_Master.h"


void UNewTutorialWidget::NativeConstruct()
{
	Super::NativeConstruct();
	tutorialController = GetOwningPlayer<APlayerController_Master>();
	if(tutorialController) tutorialPlayer = tutorialController->GetPawn<AFFLCharacter>();
	tutorialGM = GetWorld()->GetGameState<AMainGameStateBase_Master>();
	// if(tutorialGM) UE_LOG(LogTemp,Warning,TEXT("GS ITTA"));
}

void UNewTutorialWidget::SetMessage()
{
	
}
