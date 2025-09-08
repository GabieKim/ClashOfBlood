// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "../FFLCharacter.h"
#include "Character_HA.generated.h"


UCLASS()
class FFL_API ACharacter_HA : public AFFLCharacter
{
	GENERATED_BODY()

	ACharacter_HA();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	
};