// Fill out your copyright notice in the Description page of Project Settings.


#include "YJ/ShopTrigger_YJ.h"
#include "Components/BoxComponent.h"
#include "GameFramework/Controller.h"
#include "Kismet/GameplayStatics.h"
#include "FFL/FFLCharacter.h"
#include "Master/PlayerController_Master.h"
#include "YJ/HUD_YJ.h"
#include "HA/LobbyCharacter.h"
#include "Components/SceneCaptureComponent2D.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/TextBlock.h"
#include "YJ/ShopWidget.h"

// Sets default values
AShopTrigger_YJ::AShopTrigger_YJ()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	boxComp = CreateDefaultSubobject<UBoxComponent>(TEXT("Box Component"));
	SetRootComponent(boxComp);
	boxComp->SetBoxExtent(FVector(200, 200, 200));

	meshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh Component"));
	// rootComponent�� �����ؾ� ���߿� �����Ҷ� ���ϴ�!
	meshComp->SetupAttachment(RootComponent);
}

// Called when the game starts or when spawned
void AShopTrigger_YJ::BeginPlay()
{
	Super::BeginPlay();
	boxComp->OnComponentBeginOverlap.AddDynamic(this, &AShopTrigger_YJ::BeginOverlap);
	boxComp->OnComponentEndOverlap.AddDynamic(this, &AShopTrigger_YJ::EndOverlap);

	pc = Cast<APlayerController_Master>(UGameplayStatics::GetPlayerController(GetWorld(), 0));
	if (pc)
	{
		hUD_YJ = Cast<AHUD_YJ>(pc->GetHUD());
	}

}

// Called every frame
void AShopTrigger_YJ::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AShopTrigger_YJ::BeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSeep, const FHitResult& SweepResult)
{
	player = Cast<ALobbyCharacter>(OtherActor);
	//UE_LOG(LogTemp, Warning, TEXT("ALobbyCharacter Overlap"));
	if (player && player->GetController()&& player->GetController()->IsLocalPlayerController())
	{
		hUD_YJ->ShopWidgetUI->SetVisibility(ESlateVisibility::Visible);
		auto playerMoveMovement = player->GetCharacterMovement();
		playerMoveMovement->StopMovementImmediately();
		//playerMoveMovement->StopActiveMovement();


		//���콺�� ui Ŭ���Ҽ��ֵ��� ����
		pc->SetInputMode(FInputModeGameAndUI());
		pc->SetShowMouseCursor(true);

		player->sceneCaptureComponent2D->CaptureScene();
		player->sceneCaptureComponent2D->bCaptureEveryFrame = true;

		hUD_YJ->ShopWidgetUI->text_Coin->SetText(FText::AsNumber(player->GetCoin()));
	}
}

void AShopTrigger_YJ::EndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	player = Cast<ALobbyCharacter>(OtherActor);
	UE_LOG(LogTemp, Warning, TEXT("ALobbyCharacter EndOverlap"));
	if (player && GetWorld()->GetFirstPlayerController())
	{
		hUD_YJ->ShopWidgetUI->SetVisibility(ESlateVisibility::Hidden);
		pc->SetInputMode(FInputModeGameOnly());
		pc->SetShowMouseCursor(false);
		player->sceneCaptureComponent2D->bCaptureEveryFrame = false;
	}
}

