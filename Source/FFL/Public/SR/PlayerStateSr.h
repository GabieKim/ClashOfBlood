// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "PlayerStateSr.generated.h"

/**
 * 
 */
UCLASS()
class FFL_API APlayerStateSr : public APlayerState
{
	GENERATED_BODY()
	
public:
	APlayerStateSr();

protected:
	virtual void BeginPlay() override;

public:

	
};
