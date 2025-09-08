// Fill out your copyright notice in the Description page of Project Settings.


#include "SR/WeaponPopupSr.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "SR/WeaponWidget_Sr.h"
#include "Kismet/GameplayStatics.h"
#include "../FFLCharacter.h"
#include "SR/SelectTotalSr.h"
#include "Master/PlayerStateMaster.h"
#include "SR/CharacterChoiceSr.h"

AWeaponPopupSr::AWeaponPopupSr()
{
	PrimaryActorTick.bCanEverTick = true;

	/*콜리전*/
	BoxCollider = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxCollider"));
	SetRootComponent(BoxCollider);

	/*스태틱메쉬*/
	MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));
	MeshComp->SetupAttachment(BoxCollider);
}

void AWeaponPopupSr::BeginPlay()
{
	Super::BeginPlay();
	MyPlayerController = UGameplayStatics::GetPlayerController(this, 0);
	
	BoxCollider->OnComponentBeginOverlap.AddDynamic(this, &AWeaponPopupSr::PopupActorOverlap);	
}

void AWeaponPopupSr::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AWeaponPopupSr::PopupActorOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	AFFLCharacter* MasterPlayer = Cast<AFFLCharacter>(OtherActor);

	if (MasterPlayer && CharacterChoiceWidgetRef)
	{
		BoxCollider->SetCollisionEnabled(ECollisionEnabled::NoCollision);

		CharacterChoiceWidget = CreateWidget<UCharacterChoiceSr>(GetWorld(), CharacterChoiceWidgetRef);
		
		if (CharacterChoiceWidget)
		{
			CharacterChoiceWidget->AddToViewport();			
			CharacterChoiceWidget->OwnerActor = this;
			
			CharacterChoiceWidget->MasterCharacter = MasterPlayer;
			
			APlayerStateMaster* Ps = Cast<APlayerStateMaster>(MasterPlayer->GetPlayerState());
			CharacterChoiceWidget->PlayerStateMaster = Ps;
		}

	}
	PreviousViewTarget = MyPlayerController->GetViewTarget();
	
	MyPlayerController->SetViewTargetWithBlend(this, 1.f);
	MyPlayerController->SetInputMode(FInputModeUIOnly());
	MyPlayerController->SetShowMouseCursor(true);
}

void AWeaponPopupSr::CancelAction()
{
	MyPlayerController = UGameplayStatics::GetPlayerController(this, 0);
    
	// 이전의 뷰 타겟으로 돌아가기
	MyPlayerController->SetViewTargetWithBlend(PreviousViewTarget, 1.f);
	MyPlayerController->SetInputMode(FInputModeGameOnly());
	MyPlayerController->SetShowMouseCursor(false);

	BoxCollider->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	//MyDelayedFunction();
}

void AWeaponPopupSr::MyDelayedFunction()
{
	BoxCollider->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);	
}

void AWeaponPopupSr::SetCollisionEnabled()
{
	BoxCollider->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);	
}

