// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Bullect_YJ.generated.h"

UCLASS()
class FFL_API ABullect_YJ : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABullect_YJ();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditAnywhere, Category = "MySettings")
	class USphereComponent* sphereComp;

	UPROPERTY(EditAnywhere, Category = "MySettings")
	class UStaticMeshComponent* meshComp;

	UPROPERTY(EditAnywhere, Category = "MySettings")
	class UProjectileMovementComponent* ProjectileMovementCom;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MatColorSettings")
	UMaterialInterface* M_Bullect;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MatColorSettings")
	UMaterialInstanceDynamic* MI_Bullect;
	UFUNCTION()
	void SetBullectMaterial(FLinearColor Color);
};
