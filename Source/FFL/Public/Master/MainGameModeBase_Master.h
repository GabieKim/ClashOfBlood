// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PlayerController_Master.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/PlayerStart.h"
#include "MainGameModeBase_Master.generated.h"

/**
 * 
 */

UCLASS()
class FFL_API AMainGameModeBase_Master : public AGameModeBase
{
	GENERATED_BODY()
	
	virtual void BeginPlay() override;
	virtual void PostLogin(APlayerController* NewPlayer) override;
	virtual void Logout(AController* Exiting) override;
	virtual void PreLogin(const FString& Options, const FString& Address, const FUniqueNetIdRepl& UniqueId, FString& ErrorMessage) override;
	
	// virtual void RestartPlayer(AController* NewPlayer) override;
	// virtual void HandleStartingNewPlayer_Implementation(APlayerController* NewPlayer) override;
	// virtual APawn* SpawnDefaultPawnAtTransform_Implementation(AController* NewPlayer, const FTransform& SpawnTransform) override;
	virtual AActor* ChoosePlayerStart_Implementation(AController* Player) override;
	
protected:
	void SetTeam(APlayerController* NewPlayer);
	void StartMyPlay();

	UFUNCTION(BlueprintCallable)
	void ForceStart();
	
private:
	
	class AMainGameStateBase_Master* gs;
	class UMGameInstance* gi;
	int32 idx = 0;

public:
	TArray<APlayerController_Master*> pcs;
};
