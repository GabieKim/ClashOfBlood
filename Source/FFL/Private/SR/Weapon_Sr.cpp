
#include "SR/Weapon_Sr.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "../FFLCharacter.h"
#include "Master/MGameInstance.h"


AWeapon_Sr::AWeapon_Sr()
{
	PrimaryActorTick.bCanEverTick = true;

	BoxComp = CreateDefaultSubobject<UBoxComponent>(TEXT("WeaponCollider"));
	SetRootComponent(BoxComp);
	BoxComp->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	BoxComp->SetGenerateOverlapEvents(true);
	BoxComp->SetSimulatePhysics(true);
	BoxComp->SetEnableGravity(true);
	BoxComp->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	BoxComp->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Block);

	MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("WeaponMeshComponent"));
	MeshComp->SetupAttachment(RootComponent);
	MeshComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

int32 AWeapon_Sr::GetWeaponIndex() const
{
	return WeaponIndex;
}

void AWeapon_Sr::BeginPlay()
{
	Super::BeginPlay();
	BoxComp->OnComponentBeginOverlap.AddDynamic(this, &AWeapon_Sr::OnOverlap);	
}

void AWeapon_Sr::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AWeapon_Sr::OnOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	class UMGameInstance* GI = GetGameInstance<UMGameInstance>();	
	AFFLCharacter* MasterPlayer = Cast<AFFLCharacter>(OtherActor);
	
	if (MasterPlayer != nullptr && MasterPlayer->GetOwningWeapon() == nullptr && GetOwner() == nullptr)
	{
		GrabWeapon(MasterPlayer, GI->WeaponName);
	}	
}

/* 해당 함수는 무기위젯 선택 후 로비에서만 사용함 */
void AWeapon_Sr::GrabWeapon(AFFLCharacter* MasterPlayer, FName WeaponName)
{
	BoxComp->SetSimulatePhysics(false);
	
	if(WeaponName == "Pistol")
	{
		AttachToComponent(MasterPlayer->GetMesh(), FAttachmentTransformRules::SnapToTargetNotIncludingScale, FName("PistolR"));
	}
	else if(WeaponName == "PaintRoller")
	{
		AttachToComponent(MasterPlayer->GetMesh(), FAttachmentTransformRules::SnapToTargetNotIncludingScale, FName("RollerR"));
	}
	
	BoxComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	// 총의 폰 타입에 대한 충돌 응답을 Ignore로 변경한다.
	BoxComp->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
}

void AWeapon_Sr::SetCollisionResponse()
{
	BoxComp->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
}






