// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Ui3dSr.generated.h"

UCLASS()
class FFL_API AUi3dSr : public AActor
{
	GENERATED_BODY()
	
public:		
	AUi3dSr();

protected:	
	virtual void BeginPlay() override;

public:		
	virtual void Tick(float DeltaTime) override;

public:
	/*UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "MySettings")
	class USkeletalMeshComponent* Skeletal;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "MySettings")
	class USceneCaptureComponent2D* SceneCapture;*/
};
