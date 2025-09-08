// Fill out your copyright notice in the Description page of Project Settings.


#include "HA/Item_fast.h"

#include "Components/BoxComponent.h"
#include "FFL/FFLCharacter.h"

// Sets default values
AItem_fast::AItem_fast()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void AItem_fast::BeginPlay()
{
	Super::BeginPlay();
	boxComp->OnComponentBeginOverlap.AddDynamic(this,&AItem_fast::OnFastOverlap);
}

// Called every frame
void AItem_fast::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AItem_fast::OnFastOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex, bool bFromSeep, const FHitResult& SweepResult)
{
	player = Cast<AFFLCharacter>(OtherActor);
	if(player && player->HasAuthority())
	{
		player->ServerFast();
		boxComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		nyamnyam.Broadcast();
		// UE_LOG(LogTemp,Warning,TEXT("Fast Nyam Nyam"));
		Destroy();
	}
}

