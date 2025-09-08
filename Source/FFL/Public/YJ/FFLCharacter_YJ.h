// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PaintGageWidget_YJ.h"
#include "Components/WidgetComponent.h"
#include "FFL/FFLCharacter.h"
#include "FFLCharacter_YJ.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FStartPlayDele);

/**
 * 
 */
UCLASS()
class FFL_API AFFLCharacter_YJ : public AFFLCharacter
{
	GENERATED_BODY()
	
public:
	AFFLCharacter_YJ();
protected:	
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

};
