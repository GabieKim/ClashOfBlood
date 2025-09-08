// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Logging/LogMacros.h"
#include "NiagaraComponent.h"
#include "Rendering/SkeletalMeshLODModel.h"
#include "FFLCharacter.generated.h"

UENUM()
enum class EPState1 : uint8
{
	Respawn,
	Widget,
	Live,
	Dead // 죽은 상태
};

UENUM()
enum class EChracterMesh : uint8
{
	Voodoo,
	WitchHuman,
	WitchVampire,
	NosHuman,
	NosVampire
};

class USpringArmComponent;
class UCameraComponent;
class UInputMappingContext;
class UInputAction;
struct FInputActionValue;
// DECLARE_LOG_CATEGORY_EXTERN(LogTemplateCharacter, Log, All);

UCLASS(config=Game)
class AFFLCharacter : public ACharacter
{
	GENERATED_BODY()
protected:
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
	UInputAction* PaintAction;

	//InputActionSlipMode_May
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* SlipModeAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* SuperAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* SettingAction;
	
public:
	AFFLCharacter();

protected:

	/** Called for movement input */
	virtual void Move(const FInputActionValue& Value);
	UFUNCTION(Server,Unreliable)
	void Server_SetMovementMode(EMovementMode mode);
	
	/** Called for looking input */
	void Look(const FInputActionValue& Value);
			

protected:
	// APawn interface
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
	// To add mapping context
	virtual void BeginPlay();
	virtual void Tick(float DeltaSeconds) override;

public:
	/** Returns CameraBoom subobject **/
	FORCEINLINE class USpringArmComponent* GetCameraBoom() const { return CameraBoom; }
	/** Returns FollowCamera subobject **/
	FORCEINLINE class UCameraComponent* GetFollowCamera() const { return FollowCamera; }

	UPROPERTY(EditAnywhere)
	USoundBase* shotSound;

	UPROPERTY(EditAnywhere)
	USoundBase* drySound;

	UPROPERTY()
	UAudioComponent* DrySoundAudioComponent;

public:
	// 죽음 관련 변수 함수
	UPROPERTY(EditAnywhere, Category = "MySettings")
	class UCameraComponent* DeadCamComp;

	// 플레이어 라이프
	UPROPERTY(Replicated,BlueprintReadWrite, VisibleAnywhere, Category = "playerState")
	int32 life = 3;
	UPROPERTY(VisibleAnywhere, Category = "playerState")
	int32 lifeDefault = life;
	UPROPERTY(Replicated, EditAnywhere, BlueprintReadWrite, Category = "PlayerState")
	EPState1 eState = EPState1::Live;

	UPROPERTY(Replicated, EditAnywhere, BlueprintReadWrite, Category = "PlayerState")
	FVector startLocation = FVector(22, 2777, 1440);

	UPROPERTY(Replicated, EditAnywhere, Category = "PlayerState")
	FRotator startRotation = FRotator(0, 0, 0);

	UPROPERTY(EditAnywhere, Category = "PlayerState")
	FVector tempLocation = FVector(22, 2777, 1440);

	UPROPERTY(EditAnywhere, Category = "MySettings")
	TSubclassOf<class UTempWidget_HA> tempWidget;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	class UTempWidget_HA* tempUI;

	// 캐릭터 메쉬 선택용 배열
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MySettings")
	TArray<USkeletalMesh*> meshArray;
	
	// 마우스 클릭 확인용 bool 변수
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool isClicked = false;

	UPROPERTY(EditAnywhere,Category = "MySettings")
	TSubclassOf<class UMainGameWidget> gameWidget;

	UPROPERTY(BlueprintReadOnly)
	UMainGameWidget* gameUI;

	UPROPERTY(EditAnywhere, Category = "MySettings")
	TArray<UAnimMontage*> dieAnims;

	UPROPERTY(EditAnywhere, Category = "MySettings")
	TArray<UAnimMontage*> hitAnims;
	
	UPROPERTY(EditAnywhere, Category = "MySettings")
	TArray<UAnimMontage*> attackAnims;

	UPROPERTY(Replicated)
	bool bIsDead;
	
	// 맞을 때 실행
	UFUNCTION(BlueprintCallable)
	void PlayerHit(int32 _life);

	UFUNCTION(Server,Reliable, BlueprintCallable)
	void ServerPlayerHit(AFFLCharacter* damagedCharacter, const FString& killerNickname);

	UFUNCTION(Client,Reliable, BlueprintCallable)
	void Cilent_killerPlayer(AFFLCharacter* damagedCharacter);
	
	UFUNCTION(NetMulticast,Reliable, BlueprintCallable)
	void Multicast_Hit(AFFLCharacter* damagedCharacter);
	
	// 죽을 때 실행
	UFUNCTION(BlueprintCallable)
	void PlayerDie(const FString& killerNickname);

	UFUNCTION(Server,Reliable)
	void ServerPlayerDie();

	UFUNCTION(NetMulticast,Reliable)
	void Multicast_PlayerDie(AFFLCharacter* killedCharacter, const FString& killerNickname);

	UFUNCTION(Server, Reliable, BlueprintCallable)
	void SetDie(const FString& killerNickname);
	
	UFUNCTION(BlueprintCallable)
	void PlayerRespawn();				

	UFUNCTION(Server,Reliable)
	void ServerPlayerRespawn();

	UFUNCTION(NetMulticast, Reliable)
	void MultiPlayerRespawn();
	
	UFUNCTION(BlueprintCallable)
	void SetStartPoint();		
	UFUNCTION(Server,Unreliable)
	void Server_SetStartPoint();
	
	UFUNCTION(Server,Unreliable)
	void Server_eState(EPState1 value);
	
	UFUNCTION(BlueprintCallable)
	void GoToStartPoint(FVector location);		
	UFUNCTION(Server,Unreliable)
	void Server_GoToStartPoint(FVector loc);
	
	UFUNCTION(Server, Reliable)
	void FirstStartPoint();

	UFUNCTION(Server, Reliable)
	void ServerFill();

	UFUNCTION(NetMulticast, UnReliable)
	void Multicast_Fill();

	UFUNCTION(Server, Reliable, BlueprintCallable)
	void ServerFast();

	bool bIsFast;

	UFUNCTION(NetMulticast, UnReliable)
	void Multicast_Fast();

	UFUNCTION(Server, Reliable)
	void ServerHeal();

	UFUNCTION(Client, Reliable)
	void Client_Heal();

	UFUNCTION(NetMulticast, UnReliable)
	void Multicast_Heal();
public:
	/* Sareum Variables */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sareum")
	class AWeapon_Sr* SpawnedWeapon;
	UPROPERTY(EditAnywhere, meta = (AllowPrivateAccess = "true"), Category = "Sareum")
	TArray<FString> PlayerMeshes;

	UPROPERTY(EditAnywhere, Category = "Sareum")
	TArray<UMaterialInterface*> skletalMeshMatArray;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sareum")
	EChracterMesh EMeshNum = EChracterMesh::Voodoo;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sareum")
	class UMGameInstance* GI;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sareum")
	class APlayerStateMaster* PlayerStateMaster;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sareum")
	class USelectTotalSr* SelectTotalWidget;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sareum")
	TArray<TSubclassOf<UAnimInstance>> AnimationBlueprintClasses;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sareum")
	class UStaticMeshComponent* MainMapWeapon;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sareum")
	TArray<UStaticMesh*> MainMapWeaponMeshAry;
	
	/* Sareum Replicated Variabels */
	UPROPERTY(replicated, BlueprintReadWrite)
	int32 PlayerMeshNum;
	UPROPERTY(replicated, BlueprintReadWrite)
	int32 PlayerAnimNum;

	/*
	UPROPERTY(replicated, BlueprintReadWrite)
	float PlayerScaleX = 1.f;
	UPROPERTY(replicated, BlueprintReadWrite)
	float PlayerScaleY = 1.f;
	UPROPERTY(replicated, BlueprintReadWrite)
	float PlayerScaleZ = 1.f;
	*/
	
	UPROPERTY(replicated, BlueprintReadWrite)
	FVector PlayerScale = FVector(1.f,1.f,1.f);
	
	FName WeaponName;
	UPROPERTY(replicated, BlueprintReadWrite)
	int32 PlayerWeaponIndex;
	UPROPERTY(replicated, BlueprintReadWrite)
	FTransform CurrentWeaponSocketTransform;
	
	/* Sareum Inline */
	FORCEINLINE class AWeapon_Sr* GetOwningWeapon() { return OwningWeapon; }
	FORCEINLINE void SetOwningWeapon(class AWeapon_Sr* Weapon) { OwningWeapon = Weapon; }
	
	/* Sareum Functions */
	UFUNCTION(Server, Reliable, BlueprintCallable)
	void SpawnWeaponMaster(FName NewWeaponName);
	UFUNCTION(BlueprintCallable)
	void SpawnWeaponToClient(FName NewWeaponName);
		
	UFUNCTION(BlueprintCallable)
	void ChangeSkeletalMesh();
	UFUNCTION(BlueprintCallable)
	void ChangeAnimInstanceClass();
	UFUNCTION(BlueprintCallable)
	void ChangeMeshScale();

	UFUNCTION(BlueprintCallable)
	void ChangeTotal();
	UFUNCTION(BlueprintCallable)
	void InitWeaponIndex();
	UFUNCTION(Server, Reliable, BlueprintCallable)
	void UpdateGameInstanceToMasterCharacter(int32 SkeletalMeshNum, int32 AnimNum, float ScaleX, float ScaleY, float ScaleZ, int32 WeaponIndex);

	UFUNCTION(BlueprintCallable)
	void ChangeWeapon(int32 MeshIdx, FName WeaponSocket);

	UFUNCTION(BlueprintCallable)
	void CheckWeaponAtMainMap();
	
	
public:
	float lqX;
	float lqY;
	
	UFUNCTION(Server,Unreliable,BlueprintCallable)
	void SetLiquidMesh();

	UFUNCTION(NetMulticast, Unreliable)
	void MultiSetLiquidMesh();
	
	class APlayerStateMaster* ps;
	UPROPERTY(BlueprintReadWrite)
	int32 dieNum;

	UPROPERTY(BlueprintReadWrite)
	class UAnimInstanceSR* animins;
	
	/*매희 코드*/
	float DeltaTime;
	//플레이어의 Visible상태
	UPROPERTY(Replicated, BlueprintReadOnly)
	bool bPlayerVisible = true;
	
	bool bServerControl = true;
	
	//SlideMode 변수
	UPROPERTY(Replicated, VisibleAnywhere, BlueprintReadOnly, Category= "MySettings")
	bool bIsSlideMode = false;
	
	//UPROPERTY(EditAnywhere, Category = "MySettings")
	//class UStaticMeshComponent* slideModeMeshComp;

	//slidemode mesh 스켈레탈로 변경
	UPROPERTY(EditAnywhere, Category = "MySettings")
	class USkeletalMeshComponent* slideModeSKMeshComp;

	UPROPERTY(EditAnywhere, Category = "MySettings")
	class UAnimationAsset* garlicAnim;
	
	UPROPERTY(EditAnywhere, Category = "MySettings")
	class UAnimationAsset* batAnim;
	
	//벽 체크
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category= "MySettings")
	bool bWall = false;
	//클라이밍체크
	UPROPERTY(Replicated, BlueprintReadOnly, Category= "MySettings")
	bool bClimbingMode = false;
	//Flying모드 체크
	UPROPERTY(Replicated, BlueprintReadOnly, Category= "MySettings")
	bool bFlyingMode = false;
	UFUNCTION(Server,Unreliable)
	void Server_SetFlyingMode(bool value);
	//move입력 체크
	UPROPERTY(Replicated, BlueprintReadOnly, Category= "MySettings")
	bool bMove = false;

	UFUNCTION(Server,Unreliable)
	void Server_SetbMove(bool val);
	//move입력 취소 체크
	
	UPROPERTY(Replicated, BlueprintReadOnly, Category= "MySettings")
	bool bMoveCompleted = true;
	
	UFUNCTION(Server,Unreliable)
	void Server_SetbMoveCompleted(bool val);
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category= "MySettings")
	bool bWallCompleted = false;
	

	//스켈레탈 콜리전 속성 저장 변수
	FCollisionResponseContainer playerOriginalCollision;
	
	//플레이어 정보 저장 변수
	UPROPERTY()
	UCapsuleComponent* playerCapsuleComp;
	UPROPERTY()
	UCharacterMovementComponent* playerMoveMovement;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MySettings")
	USkeletalMeshComponent* skeletalMesh;
	
	//나이아가라 저장
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MySettings")
	class UNiagaraComponent* slideModeNia;
	
	//플레이어 기본 스피드
	UPROPERTY(VisibleAnywhere, Category = "MySettings")
	float defaultSpeed;
	//플레이어 현재 스피드
	UPROPERTY(VisibleAnywhere, Category = "MySettings")
	float currentSpeed;
	//플레이어 스피드 업
	UPROPERTY(VisibleAnywhere, Category = "MySettings")
	float speedUP;
	//플레이어 스피드 다운
	UPROPERTY(VisibleAnywhere, Category = "MySettings")
	float speedDown;
	
	
	//컬러 체크
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MySettings")
	UTextureRenderTarget2D* renderTarget;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category= "MySettings")
	USceneCaptureComponent2D* sceneCapture;

	//다른팀 컬러 설정!
	UPROPERTY(Replicated ,EditAnywhere, BlueprintReadWrite, Category = "MySettings")
	FLinearColor isOtherTeamColor;

	//팀관련변수
	UPROPERTY(Replicated,EditAnywhere, BlueprintReadWrite, Category = Mysetting)
	bool isRedTeam =false;
	
	//우리팀 컬러 설정!
	UPROPERTY(Replicated, EditAnywhere, BlueprintReadWrite, Category = "MySettings")
	FLinearColor isMyTeamColor;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MySettings")
	FLinearColor RedColor = FLinearColor(1.,0.023f,0.023f,1.0f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MySettings")
	FLinearColor BlueColor = FLinearColor(0.73f,0.98f,0.12f,1.0f);
	
	//다른팀 컬러 체크
	bool bOtherColor = false;
	
	UPROPERTY(Replicated, VisibleAnywhere, BlueprintReadOnly, Category= "MySettings")
	bool bMyTeamColor;

	UFUNCTION(Server,Reliable)
	void Server_bMyTeamColor(bool value);
	
	//SceneCapture InitialFRotator
	UPROPERTY(VisibleAnywhere, Category = "MySettings")
	FRotator sceneCaptureInitRotator;
	
	//함수
	UFUNCTION()
	void OnPlayerOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult & SweepResult);
	UFUNCTION()
	void OnPlayerOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
	//컬러체크
	UFUNCTION(BlueprintCallable, Category = "MySettings")
	void GetMaterialColorAtLocation();
	
protected:
	/*매희 코드*/
	//SlideMode
	void SlideMovementMode();
	UFUNCTION(Server,Unreliable)
	void Server_PlayerInvisible();
	UFUNCTION(NetMulticast,Unreliable)
	void Multicast_PlayerInvisible();
	
	UFUNCTION(Server,Unreliable)
	void Server_Playervisible();
	UFUNCTION(NetMulticast,Unreliable)
	void Multicast_Playervisible();

	UFUNCTION(Server,Unreliable)
	void Server_SlideMeshvisible();
	UFUNCTION(NetMulticast,Unreliable)
	void Multicast_SlideMeshvisible();


	
	UFUNCTION(Server,reliable)
	void Server_PaintGage_OnMyTeamColor();
	UFUNCTION(Server,reliable)
	void Server_PaintGage_OnOtherTeamColor();
	
	//ClimbingMode
	void ClimbingMode();
	UFUNCTION(Server,Unreliable)
	void Server_ClimbingMode(bool value);
	void ServerSetSpeed(float speed);

	//컬러판정
	void GetMaterialColor(int sceneCaptureRotator);

	//Move키입력확인
	void StartMove();
	void StopMove();

private:
	class AWeapon_Sr* OwningWeapon;
	class AMainGameStateBase_Master* gs;
	class ALobbyGameModeBase* lobbygm;
	

protected:
	//////////////////////// YJ 추가 ////////////////////////////////////////////////	
	
	//paint발사 거리 설정
	UPROPERTY(EditAnywhere, Category = Mysetting)
	int fireTraceDistance = 1800;
	UPROPERTY(ReplicatedUsing=SetLiquidMesh, BlueprintReadWrite, Category = Mysetting)
	float paintGage = 15;
	UFUNCTION(Server,Unreliable)
	void Server_SetPaintGage(float DeltaSeconds);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Paintsetting")
	float paintPercent;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Paintsetting")
	class UWidgetComponent* PaintGageWidgetComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Paintsetting")
	TSubclassOf<class UPaintGageWidget_YJ> paintGageWidget;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Paintsetting")
	class UPaintGageWidget_YJ* paintGageUI;


	// 페인트 백 설정
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Paintsetting")
	USceneComponent* paintBagComponent;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Paintsetting")
	UStaticMeshComponent* paintBagMseshComponent;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Paintsetting")
	UStaticMeshComponent* liquidMseshComponent;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Paintsetting")
	UMaterialInterface* liquid_redTeam;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Paintsetting")
	UMaterialInterface* liquid_blueTeam;
	
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Paintsetting")
	class UWidgetComponent* PaintGageWidgetComponent_3D;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Paintsetting")
	TSubclassOf<class UPaintGageWidget_YJ> paintGageWidget_3D;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Paintsetting")
	class UPaintGageWidget_YJ* paintGageUI_3D;
	
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Paintsetting")
	float paintGageDefault = paintGage;
	UPROPERTY(Replicated, BlueprintReadWrite, Category = "Paintsetting")
	bool bIsPaintGageRemains;
	UFUNCTION(Server,Unreliable)
	virtual void ServerPaintGageRemains(bool val);

	
	UPROPERTY(Replicated, BlueprintReadWrite, Category = "Paintsetting")
	bool bPainting;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Paintsetting")
	float paintingTime;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Paintsetting")
	float currentPaintTime;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Paintsetting")
	bool coolTimePassed;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Paintsetting")
	float paintCoolTime=0.25f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Paintsetting")
	float runTime=0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Mysetting)
	TSubclassOf<class ABullect_YJ> Bullect_redTeam;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Mysetting)
	TSubclassOf<class ABullect_YJ> Bullect_BlueTeam;
	
	UFUNCTION(Server,Unreliable)
	void Server_SpawnBullect(FVector targetLoc, AFFLCharacter* Shooterplayer);
	
	UPROPERTY(VisibleAnywhere)
	FTransform fireSocketTransform;
	
/////////////paint 발사부분 ////////////////////////////////////////
	UFUNCTION()
	virtual void Paint();
	
	UFUNCTION(Server,reliable)
	virtual void ServerPaint(APaintable_YJ* Paintable,bool isTeamRed, FVector2D DrawLocation);
	
	UFUNCTION(NetMulticast,reliable)
	virtual void MulticastPaint(class APaintable_YJ* Paintable, bool isTeamRed, FVector2D DrawLocation);
	
	UFUNCTION()
	virtual void Paint_Stop();
	UFUNCTION(Server,Unreliable)
	virtual void ServerPaint_StartStop(bool val);

	UFUNCTION(NetMulticast,Reliable)
	void MultiPaint(bool a);

	UFUNCTION(Server,reliable)
	void Server_PlayAttackAnimation();

	UFUNCTION(NetMulticast,reliable)
	void Multi_PlayAttackAnimation();
	
	//////////////////////// YJ 추가 ////////////////////////////////////////////////		
	protected:
	UPROPERTY(VisibleAnywhere)
	float respawnTime = 4.0f;

	float currentTime = 0;
	FTimerHandle playerTimer;
	APlayerController* pc;

	void timerActivate(float time);

	UFUNCTION()
	void HideUI();

	/////////////////// 닉네임 위젯 추가 /////////////////////////////
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Mysetting)
	class UWidgetComponent* nickNameWidgetComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Mysetting)
	TSubclassOf<class UNicknameWidget_YJ> nickNameWidget;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="MySettings")
	class UNicknameWidget_YJ* nickNameUI;
	
	UPROPERTY(Replicated,BlueprintReadWrite, Category = Mysetting)
	FString playerNickName;
	UFUNCTION()
	void SetNickName();
	UFUNCTION(Server,Unreliable)
	void Server_playerNickName(const FString& nickName);

	/////////////////// 크로스헤어 위젯 /////////////////////////////
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Mysetting)
	TSubclassOf<class UUserWidget> crossHairWidget;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="MySettings")
	class UUserWidget* crossHairUI;
	
	/////////////////skeletal MeshPaint ///////////////////////
	UPROPERTY(EditAnywhere, Category = "MySettings")
	class USceneCaptureComponent2D* UnWrap_sceneCaptureComponent2D;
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
	float brushSize=500.f;
	UPROPERTY(EditAnywhere, Category = "Mysetting")
	UMaterialInterface* M_Brush_TeamRed;
	UPROPERTY(EditAnywhere, Category = "Mysetting")
	UMaterialInterface* M_Brush_NotTeamRed;
	
	UFUNCTION(BlueprintCallable)
	void SkeletalBePainted(bool isTeamRed,FVector2D DrawLocation);

	UFUNCTION()
	void Unwrap();

	UFUNCTION(BlueprintCallable)
	bool FindCollisionUVOnSkeletalMesh(AFFLCharacter* cha,const struct FHitResult& Hit,  FVector2D& UV);
	
	
	UFUNCTION(Server,Unreliable)
	virtual void Server_SkeletalBePainted(AFFLCharacter* DamagedCharacter,bool isTeamRed, FVector2D DrawLocation);
	
	UFUNCTION(NetMulticast,Unreliable)
	virtual void Multicast_SkeletalBePainted(class AFFLCharacter* DamagedCharacter, bool isTeamRed, FVector2D DrawLocation);

	// 궁극기용
	UPROPERTY(EditAnywhere, Category = "MySettings")
	TSubclassOf<class ASuperSkill> super_bp;

	/*
	UPROPERTY(EditAnywhere, Category = "MySettings")
	TSubclassOf<class USettingWidget> settingWidget;
	USettingWidget* settingUI;
	*/
	
	UPROPERTY(EditAnywhere, Category = "MySettings")
	bool isSuperReady = false;
	
	UFUNCTION(Server, Reliable)
	void SuperCool();
	
	UFUNCTION(Server, Unreliable)
	void SuperSkill();

	/*
	UFUNCTION()
	void ShowSetting();
	*/
	
	//발사용 나이아가라 
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NiaMatColorSettings")
	class UNiagaraComponent* paintNia;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NiaMatColorSettings")
	UNiagaraSystem* paintNia_RedTeam;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NiaMatColorSettings")
	UNiagaraSystem* paintNia_blueTeam;
	
	//damage용 나이아가라
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NiaMatColorSettings")
	class UNiagaraComponent* damagedNia;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NiaMatColorSettings")
	UNiagaraSystem* damagedNia_RedTeam;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NiaMatColorSettings")
	UNiagaraSystem* damagedNia_blueTeam;

	//슬라이드 나이아가라
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NiaMatColorSettings")
	UNiagaraSystem* slideNia_RedTeam;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NiaMatColorSettings")
	UNiagaraSystem* slideNia_blueTeam;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NiaMatColorSettings")
	class UNiagaraComponent* telpoNiaComp;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NiaMatColorSettings")
	UNiagaraSystem* telpoNia;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MySettings")
	class UNiagaraComponent* slideNiaStartComp;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NiaMatColorSettings")
	UNiagaraSystem* slideNiaStart;

	//아이템용 나이아가라
	
	//fast
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MySettings")
	class UNiagaraComponent* fastNiaComp;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NiaMatColorSettings")
	UNiagaraSystem* fastNia;
	
	//heal
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MySettings")
	class UNiagaraComponent* healNiaComp;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NiaMatColorSettings")
	UNiagaraSystem* healNia;
	
	//fill
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MySettings")
	class UNiagaraComponent* fillNiaComp;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NiaMatColorSettings")
	UNiagaraSystem* fillNia;
	
	//특수모드용 slideModeMeshComp에 들어갈mesh
	//UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MySettings")
	//UStaticMesh* BatStaticMesh_redTeam;
	//UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MySettings")
	//UStaticMesh* GalricStaticMesh_blueTeam;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MySettings")
	USkeletalMesh* BatSKMesh_redTeam;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MySettings")
	USkeletalMesh* GalricSKMesh_blueTeam;
	
	UFUNCTION(Server,Unreliable)
	void Server_Set_Mesh_Nia();
	
public:
	//텔레포트 나이아가라
	UFUNCTION(Server, Reliable)
	void ServerTelpoNia();
	
	UFUNCTION(NetMulticast, Reliable)
	void MultiTelpoNia();
	
	UPROPERTY(Replicated, BlueprintReadWrite)
	float superGage = 0;

	UPROPERTY(BlueprintReadOnly)
	float maxSuperGage = 100;
	
};	