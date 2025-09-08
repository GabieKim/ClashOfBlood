// Fill out your copyright notice in the Description page of Project Settings.


#include "SR/GameModeBase_SR.h"
#include "SR/Weapon_Sr.h"

TArray<FWeaponData> AGameModeBase_SR::GetWeaponDataArray() const
{
	return WeaponDataArray;
}

FWeaponData AGameModeBase_SR::GetWeaponData() const
{
	return WeaponDataArray[CurrentWeaponIndex];
}

void AGameModeBase_SR::InitWeaponIndex(int32 NewProcessIndex)
{
	CurrentWeaponIndex = WeaponDataArray.Num() - NewProcessIndex - 1;
}
