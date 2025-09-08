// Fill out your copyright notice in the Description page of Project Settings.


#include "HA/SuperSkill.h"
#include "Components/SphereComponent.h"
#include "FFL/FFLCharacter.h"
#include "Net/UnrealNetwork.h"

// Sets default values
ASuperSkill::ASuperSkill()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	sphereComp = CreateDefaultSubobject<USphereComponent>(TEXT("Box Component"));
	SetRootComponent(sphereComp);
	sphereComp->SetSphereRadius(100.0f);
	
	meshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh Component"));
	// rootComponent로 설정해야 나중에 변경할때 편하다!
	meshComp -> SetupAttachment(RootComponent);
	meshComp -> SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

// Called when the game starts or when spawned
void ASuperSkill::BeginPlay()
{
	Super::BeginPlay();
	sphereComp->OnComponentBeginOverlap.AddDynamic(this,&ASuperSkill::OnOverlap);
	sphereComp->OnComponentEndOverlap.AddDynamic(this,&ASuperSkill::OnEndOverlap);
	
	FTimerHandle ChangeHandler;
	GetWorldTimerManager().SetTimer(ChangeHandler, this, &ASuperSkill::Detect, 1.f, false);
	SetLifeSpan(5.0f);
}

// Called every frame
void ASuperSkill::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if(!player)
	{
		player = Cast<AFFLCharacter>(GetOwner());
	}
	// Bigger(DeltaTime);
}

void ASuperSkill::OnOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSeep, const FHitResult& SweepResult)
{
	AFFLCharacter* hitChar = Cast<AFFLCharacter>(OtherActor);
	if(hitChar)
	{
		if(bIsRedTeam != hitChar->isRedTeam && player && player != hitChar)
		{
			hitChar->SetDie(word);
		}
	}
}

void ASuperSkill::OnEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	AFFLCharacter* hitChar = Cast<AFFLCharacter>(OtherActor);
	if(hitChar && hitChar->eState != EPState1::Dead)
	{
		if(bIsRedTeam != hitChar->isRedTeam && player && player != hitChar)
		{
			// 한번만 실행하게 하고싶은데 방법을 모르겠음
			// hitChar->SetDie(word);
		}
	}
}

void ASuperSkill::Detect()
{
	TArray<FOverlapResult> hitResults;
	FVector centorLoc = GetActorLocation();
	FQuat playerRot = GetActorQuat();
	FCollisionQueryParams params;
	params.AddIgnoredActor(this);
	params.AddIgnoredActor(player);
	bool bIsHit = GetWorld()->OverlapMultiByChannel(hitResults,centorLoc,playerRot,ECC_Pawn,FCollisionShape::MakeSphere(300),params);
	if(bIsHit)
	{
		for(const FOverlapResult hitResult : hitResults)
		{
			// UE_LOG(LogTemp,Warning,TEXT("Overlap Test: %s"),*hitResult.GetActor()->GetActorNameOrLabel());
			// DrawDebugSphere(GetWorld(),hitResult.GetActor()->GetActorLocation(),50,20,FColor::Red,false,0,0,2.0f);
			AFFLCharacter* pl = Cast<AFFLCharacter>(hitResult.GetActor());
			if(pl && pl->isRedTeam != bIsRedTeam) pl->SetDie(word);
		}
	}
	// DrawDebugSphere(GetWorld(),GetActorLocation(),500,20,FColor::Green,false,0,0,2.0f);
}

void ASuperSkill::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ASuperSkill, bIsRedTeam);
}
