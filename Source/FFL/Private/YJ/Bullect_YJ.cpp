// Fill out your copyright notice in the Description page of Project Settings.


#include "YJ/Bullect_YJ.h"

#include "Components/SphereComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"

// Sets default values
ABullect_YJ::ABullect_YJ()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	sphereComp = CreateDefaultSubobject<USphereComponent>(TEXT("Sphere Component"));
	SetRootComponent(sphereComp);

	meshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh Component"));
	meshComp->SetupAttachment(RootComponent);

	ProjectileMovementCom  = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovement Component"));
	
	SetLifeSpan(5.0f);

	bReplicates = true;
	SetReplicateMovement(true);
}

// Called when the game starts or when spawned
void ABullect_YJ::BeginPlay()
{
	Super::BeginPlay();
}

// Called every frame
void ABullect_YJ::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
}

void ABullect_YJ::SetBullectMaterial(FLinearColor Color)
{
	MI_Bullect->SetVectorParameterValue(FName("Teamcolor"),Color);
	
}

