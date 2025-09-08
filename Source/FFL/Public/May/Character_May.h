// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "FFL/FFLCharacter.h"
#include "Character_May.generated.h"

class UClimbingComponent;
UCLASS()
class FFL_API ACharacter_May : public AFFLCharacter
{
	GENERATED_BODY()
	//InputActionSlipMode
	//UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	//UInputAction* SlipModeAction;

	//void Move (const FInputActionValue& Value) override;
	
public:
	ACharacter_May();

protected:
	//virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual void BeginPlay();
	virtual void Tick(float DeltaSeconds) override;

public:
	//플레이어의 Visible상태
	//bool bPlayerVisible;
	//SlipMode 여부
	//UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category= "MySettings")
	//bool bIsSlideMode = false;
	// 같은팀 컬러 체크
	//UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category= "MySettings")
	//bool bMyTeamColor;
	//벽 체크
	//UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category= "MySettings")
	//bool bWall;
	//다른팀 컬러 체크
	//bool bOtherColor;
	//클라이밍체크
	//UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category= "MySettings")
	//bool bClimbingMode = false;
	//Flying모드 체크
	//UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category= "MySettings")
	//bool bFlyingMode = false;
	//move입력 체크
	//UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category= "MySettings")
	//bool bMove = false;
	//move입력 취소 체크
	//UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category= "MySettings")
	//bool bMoveCompleted = true;

	//UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category= "MySettings")
	//float paintgagecheck;
	
	//float DeltaTime;
	
	//UPROPERTY(BlueprintReadOnly, Category = "MySettings")
	//TEnumAsByte<EMovementMode> InitialMovementMode;
	
	//스켈레탈 콜리전 속성 저장 변수
	//FCollisionResponseContainer PlayerOriginalCollision;
	
	//UPROPERTY()
	//UCapsuleComponent* PlayerCapsuleComp;
	
	//UPROPERTY()
	//UCharacterMovementComponent* CharMoveMovement;
	
	//플레이어의 스켈레탈 메쉬.
	//UPROPERTY()
	//USkeletalMeshComponent* SkeletalMesh;

	//UPROPERTY(EditAnywhere, Category = "MySettings")
	//class UStaticMeshComponent* SlideModeMeshComp;

	//UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MySettings")
	//UTextureRenderTarget2D* RenderTarget;

	//UPROPERTY()
	//USceneCaptureComponent2D* SceneCapture;

	//SceneCapture InitialFRotator
	//UPROPERTY(VisibleAnywhere, Category = "MySettings")
	//FRotator sceneCaptureInitRotator;
	//플레이어 기본 스피드
	//UPROPERTY(VisibleAnywhere, Category = "MySettings")
	//float defaultSpeed;
	//플레이어 현재 스피드
	//UPROPERTY(VisibleAnywhere, Category = "MySettings")
	//float currentSpeed;
	//플레이어 스피드 업
	//UPROPERTY(VisibleAnywhere, Category = "MySettings")
	//float speedUP;
	//플레이어 스피드 다운
	//UPROPERTY(VisibleAnywhere, Category = "MySettings")
	//float speedDown;
	
	//FLinearColor IsMyColor = FLinearColor(1.,0.0f,0.0f,1.0f);
	
	//UFUNCTION(BlueprintCallable, Category = "MySettings")
	//void GetMaterialColorAtLocation();
	
	//UFUNCTION()
	//void OnPlayerOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult & SweepResult);

	//UFUNCTION()
	//void OnPlayerOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
	
	//FColor PixelColorCheck;
protected:
	
	//SlideMode
	//void SlideMovementMode();

	//ClimbingMode
	//void ClimbingMode();

	//컬러판정
	//void GetMaterialColor(int sceneCaptureRotator);

	//Move키입력확인
	//void StartMove();
	//void StopMove();
	

	
};
