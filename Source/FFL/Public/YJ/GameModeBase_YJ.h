// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GameModeBase_YJ.generated.h"

/**
 * 
 */
UCLASS()
class FFL_API AGameModeBase_YJ : public AGameModeBase
{
	GENERATED_BODY()
	AGameModeBase_YJ();
	virtual void BeginPlay() override;
	virtual void PostLogin(APlayerController* NewPlayer) override;
	virtual void StartPlay() override;
	virtual void StartMatch();
	
};
