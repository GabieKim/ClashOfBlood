// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Monster_HA.h"
#include "GameFramework/Actor.h"
#include "Spawner_HA.generated.h"

UCLASS()
class FFL_API ASpawner_HA : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ASpawner_HA();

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
	float spawnCoolTime = 3.0f;

	UPROPERTY(EditAnywhere, Category = "MySettings")
	TSubclassOf<class AMonster_HA> monsters;

	float spawnTimerTime;
	
	void SpawnEnemy();
	void SpawnCoolTime(float cooltime, float deltaTime);
	
protected:
	class ADefenseGameStateBase* gs;
};
