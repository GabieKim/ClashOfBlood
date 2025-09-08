// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PaintBag_YJ.generated.h"

UCLASS()
class FFL_API APaintBag_YJ : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	APaintBag_YJ();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditAnywhere, Category = "MySettings")
	class USceneComponent* sceneComp;

	UPROPERTY(EditAnywhere, Category = "MySettings")
	class USceneComponent* sceneComp_position;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MySettings")
	class UStaticMeshComponent* meshComp_bag;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MySettings")
	class UStaticMeshComponent* meshComp_Liquid;

};
