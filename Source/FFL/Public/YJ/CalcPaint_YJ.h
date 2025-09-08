// Fill out your copyright notice in the Description page of Project Settings.

//월드에 sceneCapture 2d 카메라를 배치하고 텍스처를 받아와서 그텍스처에 대해 계산을 실행할 것.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HLSLTree/HLSLTreeEmit.h"
#include "CalcPaint_YJ.generated.h"

UCLASS()
class FFL_API ACalcPaint_YJ : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ACalcPaint_YJ();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MySetting")
	USceneComponent* sceneComponent;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MySetting")
	USceneCaptureComponent2D* sceneCaptureComponent2D;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MySetting")
	UTextureRenderTarget2D* calcRenderTarget;

	UFUNCTION(BlueprintCallable, Category = "MySetting")
	void CalcTexture();
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MySetting")
	float RedTeamRate;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MySetting")
	float BlueTeamRate;
	UFUNCTION(BlueprintCallable, Category = "MySetting")
	void UpdateBteamInfo(float DeltaTime);
	UFUNCTION(BlueprintCallable, Category = "MySetting")
	void UpdateRteamInfo(float DeltaTime);
	bool startBTeamLerp;
	bool startRTeamLerp;

	UFUNCTION(BlueprintCallable, Category = "MySetting")
	bool WinnerTeamIsRed();
	/*UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MySetting")
	bool winnerTeamIsRed = false;*/
	//캐릭터의 isRedTeam 변수가 true 이면

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MySettings")
	FLinearColor RedColor = FLinearColor(1.,0.023f,0.023f,1.0f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MySettings")
	FLinearColor BlueColor = FLinearColor(0.73f,0.98f,0.12f,1.0f);

	UFUNCTION(BlueprintCallable, Category = "MySetting")
	void Capture();
	
private:
	UPROPERTY(VisibleAnywhere, Category = "MySetting")
	class AHUD_YJ* hUD_YJ;
	UPROPERTY(VisibleAnywhere, Category = "MySetting")
	class UResultWidget_YJ* resultWidget;
	UPROPERTY(VisibleAnywhere, Category = "MySetting")
	class APlayerController_YJ* pc;
	
};
