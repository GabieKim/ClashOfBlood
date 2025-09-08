// Fill out your copyright notice in the Description page of Project Settings.


#include "HA/OnlyUpOerlapActor.h"

#include "Components/BoxComponent.h"
#include "HA/OnlyUpCharacter.h"
#include "HA/OnlyUpGameState.h"

// Sets default values
AOnlyUpOerlapActor::AOnlyUpOerlapActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	boxComp = CreateDefaultSubobject<UBoxComponent>(TEXT("boxComp"));
	SetRootComponent(boxComp);
	
}

// Called when the game starts or when spawned
void AOnlyUpOerlapActor::BeginPlay()
{
	Super::BeginPlay();

	boxComp->OnComponentBeginOverlap.AddDynamic(this,&AOnlyUpOerlapActor::SetGame);
	
}

// Called every frame
void AOnlyUpOerlapActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AOnlyUpOerlapActor::SetGame(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	AOnlyUpCharacter* player = Cast<AOnlyUpCharacter>(OtherActor);
	if(player && player->GetController() && player->GetController()->IsLocalPlayerController())
	{
		AOnlyUpGameState* gs = player->GetWorld()->GetGameState<AOnlyUpGameState>();
		if(gs && gs->eGame == firstState)
		{
			gs->eGame = secondState;
			//UE_LOG(LogTemp,Warning,TEXT("Success Change State"));
			switch(secondState)
			{
			case EOnlyUpProgress::BeforeStart:
				break;
			case EOnlyUpProgress::Play:
				gs->StartGame();
				//player->playUpSound(3);
				break;
			case EOnlyUpProgress::Fail:
				gs->Fail();
				//player->playUpSound(1);
				break;
			case EOnlyUpProgress::Success:
				gs->Success(gs->time_total);
				//player->playUpSound(2);
				break;
				default: break;
			}
		}
		else
		{
			//UE_LOG(LogTemp,Warning,TEXT("Fail to get GS"));
		}
	}
}