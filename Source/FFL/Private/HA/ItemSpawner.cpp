// Fill out your copyright notice in the Description page of Project Settings.


#include "HA/ItemSpawner.h"
#include "HA/Item.h"
#include "Components/BoxComponent.h"
#include "FFL/FFLCharacter.h"
#include "GameFramework/GameStateBase.h"
#include "Net/UnrealNetwork.h"

// Sets default values
AItemSpawner::AItemSpawner()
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
void AItemSpawner::BeginPlay()
{
	Super::BeginPlay();
	boxComp->OnComponentBeginOverlap.AddDynamic(this,&AItemSpawner::OnOverlap);
	// SetOwner(GetWorld()->GetGameState()->PlayerArray[0]);
}

// Called every frame
void AItemSpawner::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	SpawnCoolTime(spawnCoolTime,DeltaTime);
}

void AItemSpawner::SpawnItem()
{
	if(HasAuthority())
	{
		//UE_LOG(LogTemp,Warning,TEXT("Timer Done"));
		FActorSpawnParameters params;
		params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		item = GetWorld()->SpawnActor<AItem>(items[Rand],GetActorTransform(),params);
		if(item)
		{
			item->nyamnyam.AddDynamic(this,&AItemSpawner::SetFalse);
			isSpawned = true;
		}	
	}
}

void AItemSpawner::SpawnCoolTime(float cooltime, float deltaTime)
{
	if(!isSpawned && HasAuthority())
	{
		if(spawnTimerTime<cooltime)
		{
			spawnTimerTime += deltaTime;
			// UE_LOG(LogTemp,Warning,TEXT("Timer: %.2f"),spawnTimerTime);
		}
		else if(spawnTimerTime >= cooltime)
		{
			spawnTimerTime = 0;
			ServerRand();
			SpawnItem();
		}
	}
}

void AItemSpawner::OnOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSeep, const FHitResult& SweepResult)
{
	player = Cast<AFFLCharacter>(OtherActor);
	if(player) SetOwner(player);
}

void AItemSpawner::SetFalse_Implementation()
{
	isSpawned = false;
	// UE_LOG(LogTemp,Warning,TEXT("Set False"));
}

void AItemSpawner::ServerRand_Implementation()
{
	Rand = FMath::RandRange(0,items.Num()-1);
}

void AItemSpawner::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AItemSpawner, spawnTimerTime);
	DOREPLIFETIME(AItemSpawner, Rand);
	DOREPLIFETIME(AItemSpawner, isSpawned);
}
