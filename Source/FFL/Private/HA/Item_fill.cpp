// Fill out your copyright notice in the Description page of Project Settings.


#include "HA/Item_fill.h"
#include "Components/BoxComponent.h"
#include "FFL/FFLCharacter.h"

// Sets default values
AItem_fill::AItem_fill()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void AItem_fill::BeginPlay()
{
	Super::BeginPlay();
	boxComp->OnComponentBeginOverlap.AddDynamic(this,&AItem_fill::OnFillOverlap);
}

// Called every frame
void AItem_fill::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AItem_fill::OnFillOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex, bool bFromSeep, const FHitResult& SweepResult)
{
	player = Cast<AFFLCharacter>(OtherActor);
	if(player && player->HasAuthority())
	{
		player->ServerFill();
		player->SetLiquidMesh();
		boxComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		nyamnyam.Broadcast();
		// UE_LOG(LogTemp,Warning,TEXT("Fill Nyam Nyam"));
		Destroy();
	}
}

