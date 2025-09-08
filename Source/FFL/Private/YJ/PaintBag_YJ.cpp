// Fill out your copyright notice in the Description page of Project Settings.


#include "YJ/PaintBag_YJ.h"

// Sets default values
APaintBag_YJ::APaintBag_YJ()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	sceneComp = CreateDefaultSubobject<USceneComponent>(TEXT("Scene Component"));
	SetRootComponent(sceneComp);

	sceneComp_position = CreateDefaultSubobject<USceneComponent>(TEXT("Scene_position Component"));
	sceneComp_position->SetupAttachment(RootComponent);
	
	meshComp_bag = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh_bag Component"));
	meshComp_bag->SetupAttachment(RootComponent);

	meshComp_Liquid = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh_Liquid Component"));
	meshComp_Liquid->SetupAttachment(sceneComp_position);

	bReplicates = true;
}

// Called when the game starts or when spawned
void APaintBag_YJ::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void APaintBag_YJ::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

