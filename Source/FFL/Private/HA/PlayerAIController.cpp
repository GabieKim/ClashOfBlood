// Fill out your copyright notice in the Description page of Project Settings.

#include "HA/PlayerAIController.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/BlackboardData.h"


APlayerAIController::APlayerAIController()
{
	static ConstructorHelpers::FObjectFinder<UBlackboardData> BB_playerRef(TEXT("/Script/AIModule.BlackboardData'/Game/Develop/BP_HA/BT/BB_player.BB_player'"));
	if(nullptr != BB_playerRef.Object)
	{
		BB_player = BB_playerRef.Object;
	}

	static ConstructorHelpers::FObjectFinder<UBehaviorTree> BT_playerRef(TEXT("/Script/AIModule.BehaviorTree'/Game/Develop/BP_HA/BT/BT_player.BT_player'"));
	if(nullptr != BT_playerRef.Object)
	{
		BT_player = BT_playerRef.Object;
	}
}

void APlayerAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	RunAI();
}

void APlayerAIController::RunAI()
{
	UBlackboardComponent* blackboardPtr = Blackboard.Get();
	if(UseBlackboard(BB_player,blackboardPtr))
	{
		bool RunResult = RunBehaviorTree(BT_player);
		// 잘 구동되는지 확인
		ensure(RunResult);
	}
}

void APlayerAIController::StopAI()
{
	UBehaviorTreeComponent* btComp = Cast<UBehaviorTreeComponent>(BrainComponent);
	if(btComp)
	{
		btComp->StopTree();
	}
}
