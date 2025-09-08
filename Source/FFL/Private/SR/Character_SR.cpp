// Fill out your copyright notice in the Description page of Project Settings.


#include "SR/Character_SR.h"
#include "SR/Weapon_Sr.h"
#include "SR/GunSr.h"
#include "SR/PaintRoller_Sr.h"
#include "Components/SkinnedMeshComponent.h"

ACharacter_SR::ACharacter_SR()
{
//	PrimaryActorTick.bCanEverTick = true;
	
	// 부모에선 fasle임
	bUseControllerRotationYaw = true;

}

// 매개변수로 받는 무기이름에 따라 스폰하는 함수
void ACharacter_SR::SpawnWeapon(FName NewWeaponName)
{	
	if (NewWeaponName == FName("ShotGun"))
	{
		FTransform GunSocketTransform = GetMesh()->GetBoneTransform(FName("PistolR"), ERelativeTransformSpace::RTS_World);

		SpawnedWeapon = GetWorld()->SpawnActor<AGunSr>(AGunSr::StaticClass(), GunSocketTransform);
	}
	else if (NewWeaponName == FName("PaintRoller"))
	{
		FTransform RollerSocketTransform = GetMesh()->GetBoneTransform(FName("RollerR"), ERelativeTransformSpace::RTS_World);

		SpawnedWeapon = GetWorld()->SpawnActor<APaintRoller_Sr>(APaintRoller_Sr::StaticClass(), RollerSocketTransform);
	}

	SetOwningWeapon(SpawnedWeapon);	
}



