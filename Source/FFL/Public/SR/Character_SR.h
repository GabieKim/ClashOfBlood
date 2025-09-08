// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "../FFLCharacter.h"
#include "Character_SR.generated.h"

/**
 * 
 */
class AGunSr;
class APaintRoller_Sr;

UCLASS()
class FFL_API ACharacter_SR : public AFFLCharacter
{
	GENERATED_BODY()
	
public:
	ACharacter_SR();

public:
	UFUNCTION(BlueprintCallable)
	FORCEINLINE class AWeapon_Sr* GetOwningWeapon() { return OwningWeapon; }
	FORCEINLINE void SetOwningWeapon(class AWeapon_Sr* Weapon) { OwningWeapon = Weapon; }

	UFUNCTION(BlueprintCallable)
	void SpawnWeapon(FName NewWeaponName);

	class AWeapon_Sr* SpawnedWeapon;

private:	
	class AWeapon_Sr* OwningWeapon;	
	
	

};
