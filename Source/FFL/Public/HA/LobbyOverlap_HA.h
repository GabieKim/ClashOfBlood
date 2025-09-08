// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LobbyOverlap_HA.generated.h"

UCLASS()
class FFL_API ALobbyOverlap_HA : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ALobbyOverlap_HA();

protected:
	virtual void BeginPlay() override;

public:	
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditAnywhere, Category = "MySettings")
	class UBoxComponent* boxComp;
	UPROPERTY(EditAnywhere, Category = "MySettings")
	class UStaticMeshComponent* meshComp;	
	UPROPERTY(EditAnywhere, Category = "MySettings")
	TSubclassOf<class ULobbyOverlapWidget> lobbyOverlapWidget;

	ULobbyOverlapWidget* lobbyOverlapUI;

	UPROPERTY(EditAnywhere, Category = "MySettings")
	class UMGameInstance* GI;
	
public:
	UFUNCTION()
	void OnOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex, bool bFromSeep, const FHitResult& SweepResult);
	UFUNCTION()
	void SetMove();

private:
	class AFFLCharacter* player;
	class ACharacter* commonPlayer;
};
