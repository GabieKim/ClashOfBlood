// Fill out your copyright notice in the Description page of Project Settings.


#include "HA/LobbyOverlap_HA.h"
#include "Components/BoxComponent.h"
#include "HA/LobbyOverlapWidget.h"
#include "../FFLCharacter.h"
#include "Master/MGameInstance.h"

// Sets default values
ALobbyOverlap_HA::ALobbyOverlap_HA()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	boxComp = CreateDefaultSubobject<UBoxComponent>(TEXT("Box Component"));
	SetRootComponent(boxComp);
	boxComp->SetBoxExtent(FVector(100,100,100));
	// boxComp->SetCollisionResponseToAllChannels(ECR_Overlap);
	// Overlap만 쓸거면 Query만 켜도 된다.. 어차피 닿자마자 사라질꺼니까
	// boxComp->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);

	meshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh Component"));
	// rootComponent로 설정해야 나중에 변경할때 편하다!
	meshComp -> SetupAttachment(RootComponent);
}

// Called when the game starts or when spawned
void ALobbyOverlap_HA::BeginPlay()
{
	Super::BeginPlay();

	GI = GetGameInstance<UMGameInstance>();
	
	boxComp->OnComponentBeginOverlap.AddDynamic(this,&ALobbyOverlap_HA::OnOverlap);
}

// Called every frame
void ALobbyOverlap_HA::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
}

void ALobbyOverlap_HA::OnOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSeep, const FHitResult& SweepResult)
{
	// if(GI->WeaponName != "Null") return;
	player = Cast<AFFLCharacter>(OtherActor);
	commonPlayer = Cast<ACharacter>(OtherActor);
	if(commonPlayer && commonPlayer->GetController() && commonPlayer->GetController()->IsLocalController())
	{
		boxComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		if(lobbyOverlapWidget && !lobbyOverlapUI)
		{
			lobbyOverlapUI = CreateWidget<ULobbyOverlapWidget>(GetWorld(),lobbyOverlapWidget);
			if(lobbyOverlapUI || player->GetController()->IsLocalPlayerController())
			{
				lobbyOverlapUI->ShowOverlapWidget();
				lobbyOverlapUI->OnEndBtnClick.AddDynamic(this,&ALobbyOverlap_HA::SetMove);
			}
		}
	}
}

void ALobbyOverlap_HA::SetMove()
{
	// 위젯 닫고 움직이게 하는 함수
	boxComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	APlayerController* pc = Cast<APlayerController>(commonPlayer->GetController());
	if(!(pc && pc->IsLocalController())) return;
	pc->DisableInput(pc);
	pc->SetViewTarget(commonPlayer);
	lobbyOverlapUI = nullptr;
	
	FTimerHandle cool;
	GetWorldTimerManager().SetTimer(cool,FTimerDelegate::CreateLambda([this,pc]
	{
		boxComp->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
		pc->EnableInput(pc);
	}),3.0f,false);
}