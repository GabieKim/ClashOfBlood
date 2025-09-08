// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GameModeBase_SR.generated.h"

/**
 * 
 */
class UTexture2D;
class UImage;

USTRUCT(BlueprintType)
struct FWeaponData
{
	GENERATED_BODY()
public:
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	int32 WeaponIndex = 0;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	FText WeaponTextName;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	UImage* WeaponImage;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	float Range = 0;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	int32 Damage = 0;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	float ChargingTime = 0;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	float UsingTime = 0;
};

UCLASS()
class FFL_API AGameModeBase_SR : public AGameModeBase
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Meta = (AllowPrivateAccess = true))
	TArray<FWeaponData> WeaponDataArray;

	UFUNCTION(BlueprintCallable)
	TArray<FWeaponData> GetWeaponDataArray() const;

	UFUNCTION(BlueprintCallable)
	FWeaponData GetWeaponData() const;

	UFUNCTION(BlueprintCallable)
	void InitWeaponIndex(int32 NewProcessIndex);
	
private:
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Meta = (AllowPrivateAccess = true))
	bool bShowWeaponDetail = false;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Meta = (AllowPrivateAccess = true))
	int32 CurrentWeaponIndex = 0;
};
