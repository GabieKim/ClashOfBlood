// Fill out your copyright notice in the Description page of Project Settings.


#include "HA/KillFloor.h"

#include "Components/BoxComponent.h"
#include "FFL/FFLCharacter.h"

// Sets default values
AKillFloor::AKillFloor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	boxComp = CreateDefaultSubobject<UBoxComponent>(TEXT("Box Component"));
	SetRootComponent(boxComp);
	boxComp->SetBoxExtent(FVector(100,100,100));

	meshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh Component"));
	// rootComponent로 설정해야 나중에 변경할때 편하다!
	meshComp -> SetupAttachment(RootComponent);
}

// Called when the game starts or when spawned
void AKillFloor::BeginPlay()
{
	Super::BeginPlay();
	boxComp->OnComponentBeginOverlap.AddDynamic(this,&AKillFloor::OnOverlap);
}

// Called every frame
void AKillFloor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AKillFloor::OnOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex, bool bFromSeep, const FHitResult& SweepResult)
{
	// 현재 한번 오버랩 된 후 다음에 오버랩 되면 위젯이 안뜨는 문제점이 있다
	// 나중에 고치자
	// overlap을 고치면 될듯? 딜레이 줘서 잠시동안 overlap 안되게해
	player = Cast<AFFLCharacter>(OtherActor);
	if(player && player->eState == EPState1::Live)
	{
		player->SetDie(word);
	}
}

