// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Weapon_Sr.generated.h"



UCLASS()
class FFL_API AWeapon_Sr : public AActor
{
	GENERATED_BODY()

public:
	AWeapon_Sr();

	int32 GetWeaponIndex() const;

protected:
	virtual void BeginPlay() override;

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "MySettings")
	class UBoxComponent* BoxComp;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "MySettings")
	class UStaticMeshComponent* MeshComp;

	UPROPERTY(EditInstanceOnly, Meta = (AllowPrivateAccess = true))
	int32 WeaponIndex = 0;

	// 무기 메쉬 선택용 배열
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MySettings")
	TArray<UStaticMesh*> WeaponMeshArray;
public:
	virtual void Tick(float DeltaTime) override;
	FORCEINLINE class UStaticMeshComponent* GetWeaponMesh() { return MeshComp; }

public:
	UFUNCTION()
	void OnOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
		
	UFUNCTION(BlueprintCallable)
	void GrabWeapon(AFFLCharacter* MasterPlayer, FName WeaponName);
	
	UFUNCTION(BlueprintCallable)
	void SetCollisionResponse();
};
