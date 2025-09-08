// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Monster_HA.generated.h"

UCLASS()
class FFL_API AMonster_HA : public ACharacter
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AMonster_HA();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	void ChasePlayer();

	UFUNCTION(BlueprintCallable, Blueprintable)
	void AttackPlayer();

	// 복붙할 예정, 걸어가면서 페인트 쏘는 애
	UFUNCTION(BlueprintCallable)
	void PaintColor();
};
