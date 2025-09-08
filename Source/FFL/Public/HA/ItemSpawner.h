// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ItemSpawner.generated.h"

UCLASS()
class FFL_API AItemSpawner : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AItemSpawner();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	UPROPERTY(EditAnywhere, Category = "MySettings")
	class UBoxComponent* boxComp;

	UPROPERTY(EditAnywhere, Category = "MySettings")
	class UStaticMeshComponent* meshComp;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MySettings")
	float spawnCoolTime = 20.0f;

	UPROPERTY(EditAnywhere, Category = "MySettings")
	TSubclassOf<class AMonster_HA> monsters;

	UPROPERTY(Replicated)
	float spawnTimerTime;
	
	void SpawnItem();
	
	void SpawnCoolTime(float cooltime, float deltaTime);

	UFUNCTION(Server,Reliable)
	void ServerRand();

	UFUNCTION(Server,Reliable)
	void SetFalse();

	UFUNCTION()
	void OnOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex, bool bFromSeep, const FHitResult& SweepResult);
	
protected:
	UPROPERTY(Replicated)
	bool isSpawned;

	UPROPERTY(EditAnywhere, Category = "MySettings")
	TArray<TSubclassOf<class AItem>> items;

	UPROPERTY(Replicated)
	int Rand = 0;

	AItem* item;
	class AFFLCharacter* player;
};
