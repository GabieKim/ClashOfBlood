// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/SpringArmComponent.h"
#include "Master/MGameInstance.h"
#include "LobbyCharacter.generated.h"

struct FInputActionValue;
class UInputAction;
class UInputMappingContext;

UCLASS()
class FFL_API ALobbyCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ALobbyCharacter();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	
	
protected:
	class UMGameInstance* gi;
	
	/** Camera boom positioning the camera behind the character */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FollowCamera;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputMappingContext* DefaultMappingContext;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* JumpAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* MoveAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* LookAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* DanceAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* SitAction;

public:
	
	/** Called for movement input */
	virtual void Move(const FInputActionValue& Value);
	
	/** Called for looking input */
	void Look(const FInputActionValue& Value);

	UPROPERTY(EditAnywhere, Category="Dance Motions")
	TArray<class UAnimMontage*> danceMotions;

	UAnimMontage* myDanceMotion;
	
	UPROPERTY(EditAnywhere, Category="sit Motions")
	TArray<class UAnimMontage*> sitMotions;

	UAnimMontage* mysitMotion;
	
	UAnimInstance* animIns;

	FAnimMontageInstance* sitMontageInstance;
	
	
	UFUNCTION(Server,Unreliable)
	void Dance(const FInputActionValue& Value);

	UFUNCTION(Server,Unreliable)
	void ServerSit(const FInputActionValue& Value);

	UFUNCTION(NetMulticast, Unreliable)
	void MultiSit();

	UPROPERTY(VisibleAnywhere,BlueprintReadWrite,Category="sit Motions")
	AActor* Chair;

	UFUNCTION(Server,Unreliable)
	void ServerStopAnim();

	UFUNCTION(NetMulticast, Unreliable)
	void MultiStopAnim();

	UFUNCTION(Server,Unreliable)
	void SetIgnoreCollision(bool bIgnore);

	UFUNCTION(NetMulticast, Unreliable)
	void MultiSetIgnoreCollision(bool bIgnore);
	
	//씬캡처 부착해서 샵 위젯을 열때만 찍도록 만들기 
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "sceneCapture")
	USceneCaptureComponent2D* sceneCaptureComponent2D;

	UPROPERTY(EditAnywhere, Category = "Mysetting")
	UMaterialInterface* M_ShopItemOn;

	////////////////////////////////////////////////////

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Paintsetting")
	UStaticMeshComponent* hatComponent;
	
	UFUNCTION(NetMulticast, Unreliable)
	void MultiDance();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool isSitting;

	//의자 오버랩 변수
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool isOverlapChair;

	UPROPERTY(Replicated,EditAnywhere, Category = "Coin")
	int32 Coin = 100;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ShopItem")
	TArray<UStaticMesh*> MeshArray;

	UFUNCTION(Server,Reliable,BlueprintCallable)
	void SetCoin(int32 value);

	UFUNCTION(BlueprintCallable)
	void SetCoinToGI();

	UFUNCTION(Server, Reliable)
	void SetGIToCoin();

	UFUNCTION(BlueprintCallable)
	int32 GetCoin();

	// 움직임 제어용 bool변수
	bool bCanMove = true;

	// 서버 함수로 플레이어의 위치를 정하자!!
	UFUNCTION(Server, Reliable)
	void ServerSetPlayerLocation(FVector3d location3d);

	UPROPERTY(Replicated, VisibleAnywhere)
	int32 repSelectHatItemNum = -1;

	UFUNCTION()
	void HandleItemClicked(int32 ItemID);

	UFUNCTION(Server, Reliable)
	void Server_HandleItemClick(int32 ItemID);

	UFUNCTION(NetMulticast, reliable)
	void Multicast_HandleItemClick(int32 ItemID);
		
	// 캐릭터 메쉬 선택용 배열
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MySettings", Replicated)
	TArray<USkeletalMesh*> CharactermeshArray;

	UPROPERTY(EditAnywhere, Category = "MySettings", Replicated)
	TArray<UMaterialInterface*> skletalMeshMatArray;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MySettings", Replicated)
	TArray<TSubclassOf<UAnimInstance>> AnimationBlueprintClasses;
	
	UPROPERTY(EditAnywhere, Category = "MySettings",Replicated)
	int32 SelectedCharacterIndex;

	UFUNCTION(Server,Unreliable)
	void SetCharacterMesh(int32 CharacterIndex);
	
	UFUNCTION(NetMulticast,Unreliable)
	void MulticastSetCharacterMesh(int32 CharacterIndex);

	UPROPERTY(BlueprintReadWrite)
	class UAnimInstanceSR* animins;
	
	
};
