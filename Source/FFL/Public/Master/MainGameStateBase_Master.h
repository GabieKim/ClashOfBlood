// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "MainGameStateBase_Master.generated.h"

// 게임 시작 알리는 델리게이트
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FStartGame);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FEndGame);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FNotifyTime);

UENUM()
enum class EGameProgress : uint8
{
	BeforeStart, // 게임 시작 전 (팀정하기 / 캐릭터 스폰 등)
	BeginPlay, // 게임 시작 직후 (대충 시네마틱..? 보여줌)
	Play, // 게임 진행 중 (총쏜당)
	EndPlay, // 게임이 끝남 (끝났당)
};

UCLASS()
class FFL_API AMainGameStateBase_Master : public AGameStateBase
{
	GENERATED_BODY()
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

public:
	
	AMainGameStateBase_Master();

	FStartGame onNotifyStart;
	FEndGame onNotifyEnd;
	FNotifyTime onNotifyTime;
	
	// UPROPERTY(Replicated, VisibleAnywhere, Category = "MySettings")
	UPROPERTY(Replicated,ReplicatedUsing=OnRep_GP, BlueprintReadWrite, Category = "MySettings")
	EGameProgress eGame = EGameProgress::BeforeStart;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	int32 timeMinute = 0;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	int32 timeSecond = 0;
	
	UPROPERTY(Replicated)
	float time_total;

	float time_forCheck;
	
	UFUNCTION(Server, Reliable)
	void StartTime(float delta,float max);

	UFUNCTION(NetMulticast, Reliable)
	void MultiStartTime(float max);

	UFUNCTION(NetMulticast, Reliable)
	void MultiNotify(int32 i);

	UFUNCTION()
	void OnRep_GP();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Time")
	float time_Max = 180;

private:
	
	class UMGameInstance* gi;
	class AMainGameModeBase_Master* gm;
	class AFFLCharacter* player;
	void setTime(float time);
};
