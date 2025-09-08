// Fill out your copyright notice in the Description page of Project Settings.


#include "HA/Monster_HA.h"
#include "FFL/FFLCharacter.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
AMonster_HA::AMonster_HA()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AMonster_HA::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AMonster_HA::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AMonster_HA::ChasePlayer()
{
	
}

void AMonster_HA::AttackPlayer()
{
	// AFFLCharacter* player;
}

void AMonster_HA::PaintColor()
{
	
}

