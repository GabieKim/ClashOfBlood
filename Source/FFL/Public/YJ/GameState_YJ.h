// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "GameState_YJ.generated.h"

/**
 * 
 */
UCLASS()
class FFL_API AGameState_YJ : public AGameStateBase
{
	GENERATED_BODY()

	AGameState_YJ();
	
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void UpdateServerTimeSeconds() override;
public:	
	UFUNCTION(BlueprintCallable, Category="MySettings")
	void TimerTest();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Mysetting)
	class APlayerController_YJ* pc;

	UPROPERTY(VisibleAnywhere, Category = "MySetting")
	class AHUD_YJ* hUD_YJ;

	UPROPERTY(VisibleAnywhere, Category = "MySetting")
	class UTestWidget_YJ* TestWidget;
	
	UFUNCTION(BlueprintCallable, Category="MySettings")
	void StartTimer();
	
};
