// Fill out your copyright notice in the Description page of Project Settings.


#include "HA/Item.h"

#include "Components/BoxComponent.h"
#include "FFL/FFLCharacter.h"

// Sets default values
AItem::AItem()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	boxComp = CreateDefaultSubobject<UBoxComponent>(TEXT("Box Component"));
	SetRootComponent(boxComp);
	boxComp->SetBoxExtent(FVector(100,100,100));

	meshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh Component"));
	// rootComponent로 설정해야 나중에 변경할때 편하다!
	meshComp -> SetupAttachment(RootComponent);

	bReplicates = true;
}

// Called when the game starts or when spawned
void AItem::BeginPlay()
{
	Super::BeginPlay();
	boxComp->OnComponentBeginOverlap.AddDynamic(this,&AItem::OnOverlap);
}

// Called every frame
void AItem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
}

void AItem::OnOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex, bool bFromSeep, const FHitResult& SweepResult)
{
	player = Cast<AFFLCharacter>(OtherActor);
	if(player)
	{
		// boxComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
}

