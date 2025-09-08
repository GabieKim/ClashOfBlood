// Fill out your copyright notice in the Description page of Project Settings.


#include "HA/Spawner_HA.h"

#include "Components/BoxComponent.h"

// Sets default values
ASpawner_HA::ASpawner_HA()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	boxComp = CreateDefaultSubobject<UBoxComponent>(TEXT("Box Component"));
	SetRootComponent(boxComp);
	boxComp->SetBoxExtent(FVector(100,100,100));

	meshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh Component"));
	meshComp -> SetupAttachment(RootComponent);
}

// Called when the game starts or when spawned
void ASpawner_HA::BeginPlay()
{
	Super::BeginPlay();
	// gs = GetWorld()->GetGameState<ADefenseGameStateBase>();
}

// Called every frame
void ASpawner_HA::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	// 게임이 시작함을 알리는 델리게이트나 뭐 게임 변수같은거..
	SpawnCoolTime(spawnCoolTime,DeltaTime);
}

void ASpawner_HA::SpawnEnemy()
{
	AMonster_HA* monster = GetWorld()->SpawnActor<AMonster_HA>(monsters,GetActorTransform());
}

void ASpawner_HA::SpawnCoolTime(float cooltime, float deltaTime)
{
	if(spawnTimerTime<cooltime)
	{
		spawnTimerTime += deltaTime;
	}
	else
	{
		spawnTimerTime = 0;
		SpawnEnemy();
	}
}

