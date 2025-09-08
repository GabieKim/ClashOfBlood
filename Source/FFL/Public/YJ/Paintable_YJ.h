// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Paintable_YJ.generated.h"

UCLASS()
class FFL_API APaintable_YJ : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	APaintable_YJ();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
public:
	class USceneComponent* sceneComponent;
	
	UPROPERTY(EditAnywhere, Category = "MySettings")
	class USceneCaptureComponent2D* sceneCaptureComponent2D;
	
	UPROPERTY(EditAnywhere, Category = "MySettings")
	class UStaticMeshComponent* staticMesh;

	UPROPERTY(EditAnywhere, Category = "Mysetting")
	UMaterialInterface* M_Unwrap;
	UPROPERTY(EditAnywhere, Category = "Mysetting")
	UMaterialInterface* M_PaintTexture;
	
	UPROPERTY(EditAnywhere, Category = "Mysetting")
	UTextureRenderTarget2D* CRT_UnWrap;
	
	UPROPERTY(EditAnywhere, Category = "Mysetting")
	UTextureRenderTarget2D* CRT_DamageMask;
	
	UPROPERTY(EditAnywhere, Category = "Mysetting")
	TArray<UMaterialInstanceDynamic*> TempMatArray;
	UPROPERTY(EditAnywhere, Category = "Mysetting")
	TArray<UMaterialInterface*> originMatArray;
	
	/*UPROPERTY(EditAnywhere, Category = "Mysetting")
	UMaterialInstanceDynamic* MI_OriginMesh;*/
	UPROPERTY(EditAnywhere, Category = "Mysetting")
	UMaterialInstanceDynamic* MI_PaintTexture;

	UPROPERTY(EditAnywhere, Category = "Mysetting")
	float brushSize=300.f;
	UPROPERTY(EditAnywhere, Category = "Mysetting")
	UMaterialInterface* M_Brush_TeamRed;
	UPROPERTY(EditAnywhere, Category = "Mysetting")
	UMaterialInterface* M_Brush_NotTeamRed;
	UFUNCTION(BlueprintCallable)
	void BePainted(bool isTeamRed,FVector2D DrawLocation);
private:
	UFUNCTION()
	void Unwrap();
};
