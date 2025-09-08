// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "PlayerStateMaster.generated.h"

/**
 * 
 */
UCLASS()
class FFL_API APlayerStateMaster : public APlayerState
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;
	
public:
	UPROPERTY(Replicated, EditAnywhere, BlueprintReadWrite, Category = "Team")
	int32 TeamNum = 100;
	
	UFUNCTION(NetMulticast, Unreliable)
	void ShowTeam(int32 ix);
	
	UFUNCTION()
	void ControlWidget();

public:
	/*Sareum Variable*/
	UPROPERTY(Replicated, EditAnywhere, BlueprintReadWrite, Category = "Sareum")
	FName WeaponNameCpp;

	UFUNCTION(Server, Reliable)
	void ServerSetNickname(const FString& name);

private:
	class APlayerController_Master* pc;
};
