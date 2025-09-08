// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "PlayerController_SR.generated.h"

/**
 * 
 */
UCLASS()
class FFL_API APlayerController_SR : public APlayerController
{
	GENERATED_BODY()
	
protected:
	virtual void BeginPlay() override;

private:
	class AGameModeBase_SR* SRGameMode;
};
