// Fill out your copyright notice in the Description page of Project Settings.


#include "SR/Ui3dSr.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/SceneCaptureComponent2D.h"
#include "Components/SceneComponent.h"



AUi3dSr::AUi3dSr()
{
	PrimaryActorTick.bCanEverTick = true;

	/*Skeletal = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Skeletal"));
	Skeletal->SetRelativeLocationAndRotation(FVector(160, 0, -90), FRotator(0, 0, 90));
	SceneCapture = CreateDefaultSubobject<USceneCaptureComponent2D>(TEXT("2D"));*/
}

void AUi3dSr::BeginPlay()
{
	Super::BeginPlay();

	//SceneCapture->ShowOnlyComponent(Skeletal);	
}

void AUi3dSr::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	//Skeletal->AddRelativeRotation(FRotator(0,1,0));
}

