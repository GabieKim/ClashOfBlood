// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "HA/LobbyCharacter.h"
#include "OnlyUpCharacter.generated.h"

/**
 * 
 */
UCLASS()
class FFL_API AOnlyUpCharacter : public ALobbyCharacter
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	
public:

	UPROPERTY(EditAnywhere, Category = "MySettings")
	TSubclassOf<class UOnlyUpWidget> onlyUpWidget;
	class UOnlyUpWidget* onlyUpUI;

	UPROPERTY(EditAnywhere, Category="Sounds")
	TArray<USoundBase*> onlyUpSounds;
	
	UFUNCTION(BlueprintCallable)
	void playUpSound(int32 i);

	class AOnlyUpGameState* gs;
	class UMGameInstance* gi;
	
	UFUNCTION()
	void savePlayerData(EOnlyUpProgress game);

};
