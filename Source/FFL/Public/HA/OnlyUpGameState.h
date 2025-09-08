// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameState.h"
#include "OnlyUpGameState.generated.h"



UENUM()
enum class EOnlyUpProgress : uint8
{
	BeforeStart, // 게임 시작 전
	Play, // 게임 진행 중 (올라가는 중)
	Fail,
	Success // 게임 성공해서 끝남
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FWidgetNotice,EOnlyUpProgress,game);

/**
 * 
 */
UCLASS()
class FFL_API AOnlyUpGameState : public AGameState
{
	GENERATED_BODY()

	AOnlyUpGameState();
	
protected:
	virtual void Tick(float DeltaSeconds) override;
	
public:
	
	// 동기화 안시켜서 혼자 진행되도 괜찮게?
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "MySettings")
	EOnlyUpProgress eGame = EOnlyUpProgress::BeforeStart;

	FWidgetNotice OnNotifyWidget;
	
	float time_total = 0;
	bool isStart = false;
	
	int minute;
	float second;
	
	void StartTime(float delta);
	void CalTime(float totalTime);
	
	UFUNCTION(BlueprintCallable)
	void StartGame();

	UFUNCTION(BlueprintCallable)
	void Success(float totalTime);

	UFUNCTION(BlueprintCallable)
	void Fail();
};