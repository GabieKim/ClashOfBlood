// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "PlayerAIController.generated.h"

/**
 * 
 */
UCLASS()
class FFL_API APlayerAIController : public AAIController
{
	GENERATED_BODY()

public:
	APlayerAIController();

	void RunAI();
	void StopAI();
	
protected:
	// begin play랑 비슷
	virtual void OnPossess(APawn* InPawn) override;

private:
	
	UPROPERTY()
	TObjectPtr<class UBlackboardData> BB_player;

	UPROPERTY()
	TObjectPtr<class UBehaviorTree> BT_player;

	/*
	UPROPERTY(EditAnywhere, Category = "BT")
	TSubclassOf<class UBlackboardData> blakboard;

	UPROPERTY(EditAnywhere, Category = "BT")
	TSubclassOf<class UBehaviorTree> behaiortree;
	*/
};
