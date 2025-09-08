// Copyright Epic Games, Inc. All Rights Reserved.

#include "FFLCharacter.h"
#include "Engine/LocalPlayer.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/Controller.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "Components/ProgressBar.h"
#include "HA/TempWidget_HA.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"
#include "YJ/Paintable_YJ.h"
#include "SR/PaintRoller_Sr.h"
#include "SR/GunSr.h"
#include "SR/Weapon_Sr.h"
#include "Components/SceneCaptureComponent2D.h"
#include "Components/WidgetComponent.h"
#include "Engine/TextureRenderTarget2D.h"
#include "YJ/PaintGageWidget_YJ.h"
#include "HA/MainGameWidget.h"
#include "Master/MainGameStateBase_Master.h"
#include "Master/PlayerStateMaster.h"
#include "Net/UnrealNetwork.h"
#include "Math/Vector2D.h"
#include "HA/LobbyGameModeBase.h"
#include "TimerManager.h"
#include "Components/AudioComponent.h"
#include "Engine/Canvas.h"
#include "Kismet/KismetRenderingLibrary.h"
#include "Master/MGameInstance.h"
#include "YJ/NicknameWidget_YJ.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/MeshComponent.h"
#include "HA/SuperSkill.h"
#include "Components/SkinnedMeshComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "YJ/Bullect_YJ.h"
#include "HA/SettingWidget.h"
#include "Rendering/SkeletalMeshRenderData.h"
#include "Components/SkinnedMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Rendering/SkeletalMeshModel.h"
#include "SR/AnimInstanceSR.h"
#include "SR/Weapon_Sr.h"
#include "YJ/PaintBag_YJ.h"

#pragma once

// DEFINE_LOG_CATEGORY(LogTemplateCharacter);

//////////////////////////////////////////////////////////////////////////
// AFFLCharacter

AFFLCharacter::AFFLCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
	
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);
	
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;
	
	GetCharacterMovement()->bOrientRotationToMovement = true; // Character moves in the direction of input...	
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f); // ...at this rotation rate

	GetCharacterMovement()->JumpZVelocity = 700.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;
	
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f; // The camera follows at this distance behind the character	
	CameraBoom->bUsePawnControlRotation = true; // Rotate the arm based on the controller
	
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false; // Camera does not rotate relative to arm

	DeadCamComp = CreateDefaultSubobject<UCameraComponent>(TEXT("DeadCam"));
	DeadCamComp->SetupAttachment(RootComponent);
	DeadCamComp->SetActive(false);

	/*Sareum*/
	MainMapWeapon = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MainMapWeapon"));
	MainMapWeapon->SetupAttachment(RootComponent);
	MainMapWeapon->SetVisibility(false);
	
	//SlideMode_May 
	//slideModeMeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("liquidMode Mesh Component"));
	//slideModeMeshComp->SetupAttachment(RootComponent);
	//slideModeMeshComp->SetVisibility(false);

	slideModeSKMeshComp = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("liquidMode SKMesh Component"));
	slideModeSKMeshComp->SetupAttachment(RootComponent);
	slideModeSKMeshComp->SetVisibility(false);
	
	skeletalMesh = GetMesh();
	playerMoveMovement = GetCharacterMovement();

	sceneCapture = CreateDefaultSubobject<USceneCaptureComponent2D>(TEXT("SceneCaptureComponen"));
	sceneCapture->SetupAttachment(RootComponent);
	sceneCapture->SetRelativeRotation(FRotator(-90, 0, 0));
	sceneCapture->SetRelativeLocation(FVector(0, 0, -40));

	slideModeNia = CreateDefaultSubobject<UNiagaraComponent>(TEXT("NiagaraComponent"));
	slideModeNia->SetupAttachment(slideModeSKMeshComp);

	//변신할때 나이아가라
	slideNiaStartComp = CreateDefaultSubobject<UNiagaraComponent>(TEXT("StartNiagaraComponent"));
	slideNiaStartComp->SetupAttachment(RootComponent);
	slideNiaStartComp->Deactivate();

	//아이템 효과 있을때 나이아가라
	//fast
	fastNiaComp = CreateDefaultSubobject<UNiagaraComponent>(TEXT("fastNiagaraComponent"));
	fastNiaComp->SetupAttachment(RootComponent);
	fastNiaComp->Deactivate();
	//heal
	healNiaComp = CreateDefaultSubobject<UNiagaraComponent>(TEXT("healNiagaraComponent"));
	healNiaComp->SetupAttachment(RootComponent);
	healNiaComp->Deactivate();
	//fills
	fillNiaComp = CreateDefaultSubobject<UNiagaraComponent>(TEXT("fillNiagaraComponent"));
	fillNiaComp->SetupAttachment(RootComponent);
	fillNiaComp->Deactivate();

	// ????? ????
	PaintGageWidgetComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("MasterwidgetComponent"));
	PaintGageWidgetComponent->SetupAttachment(RootComponent);

	nickNameWidgetComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("nickNameWidgetComponent"));
	nickNameWidgetComponent->SetupAttachment(GetMesh());
	
	bReplicates = true;
	SetReplicateMovement(true);

	// skeletal Mesh Paint 
	UnWrap_sceneCaptureComponent2D = CreateDefaultSubobject<USceneCaptureComponent2D>(TEXT("sceneCaptureComponent2D"));
	UnWrap_sceneCaptureComponent2D->SetupAttachment(RootComponent);
	UnWrap_sceneCaptureComponent2D->SetRelativeRotation(FRotator(-90,-90,0));
	UnWrap_sceneCaptureComponent2D->ShowOnlyComponent(GetMesh());

	paintNia= CreateDefaultSubobject<UNiagaraComponent>(TEXT("PaintNiagaraComponent"));
	paintNia->SetupAttachment(RootComponent);
	//???????? ??????? ?????? 
	paintNia->Deactivate();
	
	telpoNiaComp = CreateDefaultSubobject<UNiagaraComponent>(TEXT("TelpoNiagaraComponent"));
	telpoNiaComp->SetupAttachment(RootComponent);
	telpoNiaComp->Deactivate();

	damagedNia = CreateDefaultSubobject<UNiagaraComponent>(TEXT("damagedNiaComponent"));
	damagedNia->SetupAttachment(RootComponent);
	damagedNia->Deactivate();

	paintBagComponent = CreateDefaultSubobject<USceneComponent>(TEXT("PaintBag"));
	paintBagComponent->SetupAttachment(GetMesh());
	
	PaintGageWidgetComponent_3D = CreateDefaultSubobject<UWidgetComponent>(TEXT("PaintGage3DWidgetComponent"));
	PaintGageWidgetComponent_3D->SetupAttachment(paintBagComponent);

	paintBagMseshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("paintBag Mesh Component"));
	paintBagMseshComponent->SetupAttachment(paintBagComponent);

	liquidMseshComponent=CreateDefaultSubobject<UStaticMeshComponent>(TEXT("liquid Mesh Component"));
	liquidMseshComponent->SetupAttachment(paintBagComponent);

	// AudioComponent 초기화
	DrySoundAudioComponent = CreateDefaultSubobject<UAudioComponent>(TEXT("DrySoundAudioComponent"));
	DrySoundAudioComponent->bAutoActivate = false; // 자동 재생 방지
	DrySoundAudioComponent->SetupAttachment(RootComponent);
}


void AFFLCharacter::BeginPlay()
{
	Super::BeginPlay();
	
	superGage = 0;
	
	if (HasAuthority())
	{
		FirstStartPoint();
	}

	pc = GetController<APlayerController>();
	if (pc)
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<
			UEnhancedInputLocalPlayerSubsystem>(pc->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
		}
	}
	
	gs = GetWorld()->GetGameState<AMainGameStateBase_Master>();
	if(gs && pc && pc->IsLocalController())
		gs->onNotifyEnd.AddDynamic(this, &AFFLCharacter::HideUI);
	lobbygm = GetWorld()->GetAuthGameMode<ALobbyGameModeBase>();
	
///////////////////////??? ?????//////////////////////////////////////////////////////////////	
	/* Sareum */
	GI = GetGameInstance<UMGameInstance>();
	AGameStateBase* CurrentGameState = GetWorld()->GetGameState();
		
	if (pc && pc->IsLocalController())
	{
		// UpdateGameInstanceToMasterCharacter(1, 1, 2,2,2,1);
		UpdateGameInstanceToMasterCharacter(GI-> SkeletalMeshNum, GI->AnimNum, 2, 2, 2, GI->WeaponIndex);
		if (CurrentGameState == gs) InitWeaponIndex();
	}

	FTimerHandle ChangeHandler;
	GetWorldTimerManager().SetTimer(ChangeHandler, this, &AFFLCharacter::ChangeTotal, 1.5f, false);
	
/////////////////////////??? ?????///////////////////////////////////////////////////////////////////

	//BeginPlay_May2
	playerCapsuleComp = GetCapsuleComponent();
	
	playerCapsuleComp->OnComponentBeginOverlap.AddDynamic(this, &AFFLCharacter::OnPlayerOverlap);
	playerCapsuleComp->OnComponentEndOverlap.AddDynamic(this, &AFFLCharacter::OnPlayerOverlapEnd);
	slideModeNia->SetVisibility(false);

	//변신할때 나이아가라
	slideNiaStartComp->Deactivate();

	//아이템 나이아가라
	//fast
	//fastNiaComp->SetAsset(fastNia);
	fastNiaComp->Deactivate();
	//heal
	//healNiaComp->SetAsset(healNia);
	healNiaComp->Deactivate();
	//fill
	//fillNiaComp->SetAsset(fillNia);
	fillNiaComp->Deactivate();

	//?÷???? ????? ????
	defaultSpeed = playerMoveMovement->MaxWalkSpeed;
	currentSpeed = defaultSpeed;
	speedUP = defaultSpeed + 500.f;
	speedDown = defaultSpeed - 300.f;
	sceneCaptureInitRotator = sceneCapture->GetRelativeRotation();
	
	playerOriginalCollision = playerCapsuleComp->GetCollisionResponseToChannels();
	
	telpoNiaComp->SetAsset(telpoNia);
	
	//???? ĸ?????, ?÷?????
	TArray<UActorComponent*> ActorComponents;
	this->GetComponents(ActorComponents);
	for (UActorComponent* Component : ActorComponents)
	{
		if (UPrimitiveComponent* PrimitiveComponent = Cast<UPrimitiveComponent>(Component))
		{
			//?????? ?????????? ????
			sceneCapture->HideComponent(PrimitiveComponent);
		}
	}
	sceneCapture->TextureTarget = renderTarget;

	////////////////////////////???????? ???? ?????? ?÷? ???????//////////////////////////////
	
	if (isRedTeam)
	{
		isMyTeamColor = RedColor;
		isOtherTeamColor = BlueColor;
		damagedNia->SetAsset(damagedNia_RedTeam);
		paintNia->SetAsset(paintNia_RedTeam);
		slideModeNia->SetAsset(slideNia_RedTeam);
		liquidMseshComponent->SetMaterial(0,liquid_redTeam);
		slideModeSKMeshComp->SetSkeletalMesh(BatSKMesh_redTeam);
		slideModeSKMeshComp->SetRelativeLocation(FVector(0,0,0));
		slideModeSKMeshComp->SetAnimation(batAnim);
		slideModeSKMeshComp->PlayAnimation(batAnim,true);
	}
	else
	{
		isMyTeamColor = BlueColor;
		isOtherTeamColor = RedColor;
		damagedNia->SetAsset(damagedNia_blueTeam);
		paintNia->SetAsset(paintNia_blueTeam);
		slideModeNia->SetAsset(slideNia_blueTeam);
		liquidMseshComponent->SetMaterial(0,liquid_blueTeam);
		slideModeSKMeshComp->SetSkeletalMesh(GalricSKMesh_blueTeam);
		slideModeSKMeshComp->SetAnimation(garlicAnim);
		slideModeSKMeshComp->PlayAnimation(garlicAnim,true);
	}
	if (pc && pc->IsLocalController())
	{
		//서버 rpc으로  mesh 세팅을 해주기
		Server_Set_Mesh_Nia();
	}
	
	if(slideModeSKMeshComp)
	{
		slideModeSKMeshComp->SetRelativeRotation(FRotator(0, -90, 0));
	}

	////////////////////////////???????? ???? ?????? ?÷? ???????//////////////////////////////

	//????? ????
	paintGageUI = CreateWidget<UPaintGageWidget_YJ>(GetWorld(), paintGageWidget);
	paintGageUI_3D = CreateWidget<UPaintGageWidget_YJ>(GetWorld(), paintGageWidget_3D);
	if (paintGageUI&&paintGageUI_3D)
	{
		PaintGageWidgetComponent->SetWidget(paintGageUI);
		PaintGageWidgetComponent_3D->SetWidget(paintGageUI_3D);
	}
	if (pc && pc->IsLocalController())
	{
		if (gameWidget && gs)
		{
			gameUI = CreateWidget<UMainGameWidget>(GetWorld(), gameWidget);
			if (gameUI)
			{
				gameUI->AddToViewport();
			}
		}
	}
////////////////////////////////?г??? ???? /////////////////////////////////////////////

	nickNameUI = CreateWidget<UNicknameWidget_YJ>(GetWorld(),nickNameWidget);
	if(nickNameUI)
	{
		nickNameWidgetComponent->SetWidget(nickNameUI);
		//nickNameWidgetComponent->SetWidgetClass(nickNameWidget);
	}
	if(pc&&pc->IsLocalController())
	{
		Server_playerNickName(GI->playerName);
	}
	
	FTimerHandle nickNameHandler;
	GetWorldTimerManager().SetTimer(nickNameHandler,this,&AFFLCharacter::SetNickName,1.f,false);
	
///////////////////////////	??ν???? ????///////////////////////////////////////////
	if (pc && pc->IsLocalController())
	{
		crossHairUI = CreateWidget<UUserWidget>(GetWorld(),crossHairWidget);
		if(crossHairUI)
		{
			crossHairUI->AddToViewport();
			crossHairUI->SetVisibility(ESlateVisibility::Hidden);
		}
	}
	
/////////////////////SkeletalPaint/////////////////////////
	CRT_DamageMask = UKismetRenderingLibrary::CreateRenderTarget2D(GetWorld(),1024,1024,RTF_RGBA32f);
	UKismetRenderingLibrary::ClearRenderTarget2D(GetWorld(),CRT_DamageMask,FLinearColor(0,0,0,1));
	//Unwrap();

	// MATERIAL ????? ??????  Unwrap??°?? ?ð??????? ????? ??????? ????????
	// ???? Skeletal mesh?? material?? ?ν?????? ???( ?????? mat) ??? 
	FTimerHandle UnwrapHandler;
	GetWorldTimerManager().SetTimer(UnwrapHandler, this, &AFFLCharacter::Unwrap, 2.f, false);
///////////////////////////////////////////////////////////////////////////////////////

	/*// GetMaterialColorAtLocation ?? ??? ???? -> ????? ????,???? ????? ?????? ??? ????? 
	FTimerHandle GetMaterialColorAtLocationHanler;
	GetWorldTimerManager().SetTimer(GetMaterialColorAtLocationHanler,this,&AFFLCharacter::GetMaterialColorAtLocation,0.2f,true);
	*/
	
	//???????? ??????? ?????? 
	paintNia->Deactivate();

	//paintBagComponent 소켓에 붙이기
	FAttachmentTransformRules AttachmentTransformRule = FAttachmentTransformRules(EAttachmentRule::KeepRelative,
	EAttachmentRule::KeepRelative,EAttachmentRule::KeepRelative,false) ;
	
	paintBagComponent->AttachToComponent(GetMesh(),AttachmentTransformRule,FName("PaintBagSocket"));

	DrySoundAudioComponent->SetSound(drySound);

	lqX = liquidMseshComponent->GetRelativeScale3D().X;
	lqY = liquidMseshComponent->GetRelativeScale3D().Y;
}

void AFFLCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	
	if (GetWorldTimerManager().IsTimerActive(playerTimer))
	{
		timerActivate(DeltaSeconds);
	}
	if (eState == EPState1::Respawn)
	{
		if (pc && pc->IsLocalController())
		{
			SetStartPoint();
			if(gameUI) gameUI->PlayAnimationForward(gameUI->SpacebarAnim);
		}
	}
	else if(eState==EPState1::Live)
	{
		if(gameUI && gameUI->IsPlayingAnimation()) gameUI->StopAnimation(gameUI->SpacebarAnim);
	}
	
	
	DeltaTime = DeltaSeconds;

	paintPercent = paintGage / paintGageDefault;
	
	if (bPainting && bIsPaintGageRemains)
	{
		//paintGage -= DeltaSeconds;
		if(pc&&pc->IsLocalController())
		{
			Server_SetPaintGage(DeltaSeconds);
		}
		//painting ??? ??? ???? paintGage ???? .
		//????? paintGage = 0 ????? ???????????? 0??? paint ??? ????? ?????? , ui ?? ??????? ?????

		if (currentPaintTime >= paintCoolTime)
		{
			coolTimePassed = true;
		}
		else
		{
			coolTimePassed = false;
			currentPaintTime += DeltaSeconds;
		}
	}
	if (paintGage > 0)
	{
		//bIsPaintGageRemains = true;
		if(pc&&pc->IsLocalController())
		{
			ServerPaintGageRemains(true);
		}
		if (paintGageUI)
		{
			paintGageUI->text_PaintLack->SetOpacity(0.f);
		}
		if(paintGageUI_3D)
		{
			paintGageUI_3D->SetVisibility(ESlateVisibility::Hidden);
		}
	}
	else
	{
		//bIsPaintGageRemains = false;
		if(pc&&pc->IsLocalController())
		{
			ServerPaintGageRemains(false);
		}
		runTime += DeltaSeconds;
		float opacity = 0.5 + (0.5 * FMathf::Sin(runTime * 3.14f));
		if (paintGageUI)
		{
			//paintGageUI->text_PaintLack->SetVisibility(ESlateVisibility::Visible);
			paintGageUI->text_PaintLack->SetOpacity(opacity);
		}
		if(paintGageUI_3D && bPlayerVisible)
		{
			paintGageUI_3D->SetVisibility(ESlateVisibility::Visible);
			paintGageUI_3D->text_PaintLack->SetOpacity(opacity);
		}
		if(!bPlayerVisible)
		{
			paintGageUI_3D->SetVisibility(ESlateVisibility::Hidden);
		}
	}

	/*
	if (pc && pc->IsLocalController())
	{
		if (gs && gs->eGame == EGameProgress::Play && eState != EPState1::Dead)
		{
			crossHairUI->SetVisibility(ESlateVisibility::Visible);
		}
		else
		{
			crossHairUI->SetVisibility(ESlateVisibility::Hidden);
		}
	}
	*/
	
	GetMaterialColorAtLocation();
	ClimbingMode();
}

void AFFLCharacter::Server_SetPaintGage_Implementation(float DeltaSeconds)
{
	paintGage -= DeltaSeconds;
	MultiSetLiquidMesh();
}

void AFFLCharacter::Server_playerNickName_Implementation(const FString& nickName)
{
	playerNickName=nickName;
	nickNameUI->text_NickName->SetText(FText::FromString(playerNickName));
	if(isRedTeam)
	{
		nickNameUI->text_NickName->SetColorAndOpacity(FLinearColor::Red);
	}
	else
	{
		nickNameUI->text_NickName->SetColorAndOpacity(FLinearColor::Yellow);	
	}
}
void AFFLCharacter::SetNickName()
{
	if(nickNameUI)
	{
		nickNameUI->text_NickName->SetText(FText::FromString(playerNickName));
		nickNameUI->text_NickWhite->SetText(FText::FromString(playerNickName));
		GetWorld()->GetFirstPlayerController()->GetPawn<AFFLCharacter>()->nickNameUI->SetRenderOpacity(0);
	}
	if(isRedTeam)
	{
		nickNameUI->text_NickName->SetColorAndOpacity(FLinearColor::Red);
		nickNameUI->text_tri->SetColorAndOpacity(FLinearColor::Red);
	}
	else
	{
		nickNameUI->text_NickName->SetColorAndOpacity(FLinearColor::Yellow);
		nickNameUI->text_tri->SetColorAndOpacity(FLinearColor::Yellow);
	}
}


#pragma region Hit,Die
void AFFLCharacter::PlayerHit(int32 _life)
{
	if (gameUI)
	{
		//FTimerHandle DamagedUIHandle;
		FTimerHandle DamagedUIHandle;
		GetWorldTimerManager().SetTimer(DamagedUIHandle, FTimerDelegate::CreateLambda([this]()
		{
			gameUI->ShowDamagedUI(life);
		}), 0.5f, false);
		
	}

	/*
	if(settingUI)
	{
		settingUI->OnClickedEnd();
		//UE_LOG(LogTemp,Warning,TEXT("UI Exist"));
	}
	*/
	
	//???ø? Hit ???????? UI?? ???????? ???
}

//???????? ???? (replicated ?????? ) 
void AFFLCharacter::ServerPlayerHit_Implementation(AFFLCharacter* damagedCharacter,const FString& killerNickname)
{
	if(damagedCharacter->eState == EPState1::Dead) return;
	int32 score = GetPlayerState()->GetScore();
	GetPlayerState()->SetScore(score+20);
	superGage += 10;
	if(superGage >= maxSuperGage) superGage = maxSuperGage;
	
	// UE_LOG(LogTemp, Warning, TEXT("player Hit"));
	if (damagedCharacter->eState == EPState1::Respawn) return;
	
	damagedCharacter->life--;
	
	Multicast_Hit(damagedCharacter);
	
	if (damagedCharacter->life <= 0)
	{
		GetPlayerState()->SetScore(score+50);
		superGage += 30;
		if(superGage >= maxSuperGage) superGage = maxSuperGage;
		//서버에서 실행하는 함수로 damagedCharacter 도 컨트롤러 가있음
		damagedCharacter->SetDie(killerNickname);
		Cilent_killerPlayer(damagedCharacter);
	}
}

void AFFLCharacter::Multicast_Hit_Implementation(AFFLCharacter* damagedCharacter)
{
	if(damagedCharacter->eState != EPState1::Live) return;
	//?????? ????? ?÷?????? life?? ???? ??????????? ?÷??? ????????
	//damagedCharacter 의 팀색깔으로 나이아가라를 실행시키기
	if(damagedNia) damagedCharacter->damagedNia->Activate();
	if(hitAnims.Num()>0) damagedCharacter->PlayAnimMontage(hitAnims[0]);
	damagedCharacter->PlayerHit(damagedCharacter->life);
	//damagedCharacter->gameUI->ShowDamagedUI(damagedCharacter->life);
}

void AFFLCharacter::PlayerDie(const FString& killerNickname)
{
	Server_eState(EPState1::Dead);

	if (pc && pc->IsLocalController())
	{
		crossHairUI->SetVisibility(ESlateVisibility::Hidden);
		// if(settingUI) settingUI->OnClickedEnd();	
		if (gameUI)
		{
			// gameUI->ws_WidgetSwitcher->SetActiveWidgetIndex(2);
			//???? ???????÷???? ?г??? ??????? ???
			gameUI->text_killerUser->SetText(FText::FromString(killerNickname));
			gameUI->ShowDie(true);
			gameUI->StopAnimation(gameUI->Die02);
			gameUI->PlayAnimationForward(gameUI->Die02);
		}

		// ???? Target ????
		// ??? ???? ???? ?? ????? (blend ??¼??)
		DeadCamComp->SetActive(true);
		FollowCamera->SetActive(false);
		
	// 5?? ?? ?÷???? ??????
	GetWorldTimerManager().SetTimer(playerTimer, this, &AFFLCharacter::PlayerRespawn, respawnTime, false);
	}
	
}

void AFFLCharacter::ServerPlayerDie_Implementation()
{
	Server_Playervisible();
}

void AFFLCharacter::Multicast_PlayerDie_Implementation(AFFLCharacter* killedCharacter,const FString& killerNickname)
{
	killedCharacter->damagedNia->Activate();
	killedCharacter->PlayerDie(killerNickname);
	ps = Cast<APlayerStateMaster>(killedCharacter->GetPlayerState());
	AFFLCharacter* ch = Cast<AFFLCharacter>(GetWorld()->GetControllerIterator()->Get()->GetPawn());
	dieNum = ps->TeamNum;
	ch->gameUI->DieExpress(dieNum);
	if(dieAnims.Num()>0) killedCharacter->PlayAnimMontage(dieAnims[0]);
}

void AFFLCharacter::Cilent_killerPlayer_Implementation(AFFLCharacter* damagedCharacter)
{
	const FString killedNickname = damagedCharacter->playerNickName;

	if(gameUI)
	{
		gameUI->text_killedUser->SetText(FText::FromString(killedNickname));
		FTimerHandle KillerVisibleTimer;
		GetWorldTimerManager().SetTimer(KillerVisibleTimer, FTimerDelegate::CreateLambda([this]()
		{
			gameUI->ShowKiller(true);
		}), 0.5f, false);

		FTimerHandle KillerInvisibleTimer;
		GetWorldTimerManager().SetTimer(KillerInvisibleTimer, FTimerDelegate::CreateLambda([this]()
		{
			gameUI->ShowKiller(false);
		}), 3.f, false);
	}
	
}


#pragma endregion

#pragma  region Respawn

void AFFLCharacter::SetDie_Implementation(const FString& killerNickname)
{
	if(eState == EPState1::Dead) return;
	if(!bPlayerVisible) SlideMovementMode();
	eState = EPState1::Dead;
	Multicast_PlayerDie(this,killerNickname);
}

void AFFLCharacter::PlayerRespawn()
{
	if(gameUI)
	{
		gameUI->StopAnimation(gameUI->SpacebarAnim);
		gameUI->StopAnimation(gameUI->Die02);
	}
	
	Server_SetStartPoint();
	
	GetMesh()->SetVisibility(false);
	bUseControllerRotationYaw = true;
	if (pc && pc->IsLocalController())
	{
		// if(settingUI) settingUI->OnClickedEnd();
		// gameUI->ws_WidgetSwitcher->SetActiveWidgetIndex(1);
		if (gameUI)
		{
			gameUI->ShowDie(false);
		}
		if (tempUI)
		{
			tempUI->RemoveFromParent();
		}
		GetController()->SetControlRotation(startRotation);


		DeadCamComp->SetActive(false);
		FollowCamera->SetActive(true);
		gameUI->ShowDamagedUI(3);
		//FollowCamera->SetRelativeRotation(startRotation);
		ServerPlayerRespawn();
	}
}

void AFFLCharacter::ServerPlayerRespawn_Implementation()
{
	eState = EPState1::Respawn;
	SetActorLocation(startLocation);
	life = lifeDefault;
	MultiPlayerRespawn();
}

#pragma endregion

#pragma region SetRestartPosition

void AFFLCharacter::MultiPlayerRespawn_Implementation()
{
	StopAnimMontage(dieAnims[0]);
	AFFLCharacter* ch = Cast<AFFLCharacter>(GetWorld()->GetControllerIterator()->Get()->GetPawn());
	dieNum = Cast<APlayerStateMaster>( GetPlayerState())->TeamNum;
	ch->gameUI->DieRemove(dieNum);
	//ch->gameUI->ShowDamagedUI(ch->life);

	GetMesh()->SetVisibility(false);
	paintBagMseshComponent->SetVisibility(false);
	liquidMseshComponent->SetVisibility(false);
	MainMapWeapon->SetVisibility(false);
}

void AFFLCharacter::SetStartPoint()
{
	if (eState != EPState1::Respawn) return;
	GetMesh()->SetVisibility(false);
	
	// ???? ??????
	FHitResult result;
	FVector startLoc = FollowCamera->GetComponentLocation() + FollowCamera->GetForwardVector() * 300;
	FVector endLoc = startLoc + FollowCamera->GetForwardVector() * 2500;
	// TraceActor?? GameTraceChannel1?? ??????
	FCollisionQueryParams params;
	params.AddIgnoredActor(OwningWeapon);
	params.AddIgnoredActor(this);
	bool bIshit = GetWorld()->LineTraceSingleByChannel(result, startLoc, endLoc, ECC_GameTraceChannel1, params);
	if (bIshit)
	{
		DrawDebugBox(GetWorld(), result.ImpactPoint, FVector(20.0f), FColor::Cyan, false, 0, 0, 10.0f);
		tempLocation = result.ImpactPoint;
	}

	if (isClicked)
	{
		isClicked = false;
		//eState = EPState1::Live; //replicated ??
		Server_eState(EPState1::Live);
		GoToStartPoint(tempLocation + FVector(0, 0, 100));
		ServerTelpoNia();
		// GetMesh()->SetVisibility(true);
		// paintBagMseshComponent->SetVisibility(true);
		// liquidMseshComponent->SetVisibility(true);
		// MainMapWeapon->SetVisibility(true);
	}
}

void AFFLCharacter::Server_SetStartPoint_Implementation()
{
	if(bPlayerVisible == false) SlideMovementMode();
	GetMesh()->SetVisibility(false);
	superGage = 0;
	bIsDead = false;
}

void AFFLCharacter::Server_eState_Implementation(EPState1 value)
{
	eState = value;
	bIsDead = true;
}

void AFFLCharacter::GoToStartPoint(FVector location)
{
	//SetActorLocation(location);
	bUseControllerRotationYaw = false;
	if(gs->eGame == EGameProgress::Play) crossHairUI->SetVisibility(ESlateVisibility::Visible);
	//GetMesh()->SetVisibility(true);
	Server_GoToStartPoint(location);
}

void AFFLCharacter::ServerHeal_Implementation()
{
	life++;
	if(life>=4)
	{
		life = 3;
	}
	Client_Heal();
	Multicast_Heal();
	UE_LOG(LogTemp,Warning,TEXT("Life: %d"),life);
}

void AFFLCharacter::Client_Heal_Implementation()
{
	if(gameUI)
	{
		gameUI->ShowDamagedUI(life);
	}
}

void AFFLCharacter::Multicast_Heal_Implementation()
{
	healNiaComp->Deactivate();
	healNiaComp->Activate();
}

void AFFLCharacter::ServerFast_Implementation()
{
	GetCharacterMovement()->MaxWalkSpeed = 1200;
	bIsFast = false;
	FTimerHandle fastTimer;
	Multicast_Fast();
	GetWorldTimerManager().SetTimer(fastTimer,FTimerDelegate::CreateLambda([this]()
	{
		GetCharacterMovement()->MaxWalkSpeed = 500;
		fastNiaComp->Deactivate();
		bIsFast = true;
	}),8.0f,false);
	
}

void AFFLCharacter::Multicast_Fast_Implementation()
{
	fastNiaComp->Activate();
	FTimerHandle fastTimer;
	GetWorldTimerManager().SetTimer(fastTimer,FTimerDelegate::CreateLambda([this]()
	{
		fastNiaComp->Deactivate();
	}),8.0f,false);
}

void AFFLCharacter::ServerFill_Implementation()
{
	paintGage+= 10.f;
	if(paintGage >=15) paintGage = 15;
	liquidMseshComponent->SetRelativeScale3D(FVector(lqX,lqY,paintPercent*0.2925));
	MultiSetLiquidMesh();
	Multicast_Fill();
}

void AFFLCharacter::Multicast_Fill_Implementation()
{
	fillNiaComp->Deactivate();
	fillNiaComp->Activate();
}

void AFFLCharacter::Server_GoToStartPoint_Implementation(FVector loc)
{
	SetActorLocation(loc);
	GetMesh()->SetVisibility(true);
}
#pragma endregion

void AFFLCharacter::FirstStartPoint_Implementation()
{
	startLocation = GetActorLocation();
	startRotation = GetActorRotation();
}


void AFFLCharacter::timerActivate(float time)
{
	if (tempUI)
	{
		currentTime -= time;
		tempUI->text_RespawnTimer->SetText(FText::AsNumber((int)currentTime));
	}
	if (time <= 0)
	{
		time = 0;
	}
}

void AFFLCharacter::HideUI()
{
	if(crossHairUI) crossHairUI->SetVisibility(ESlateVisibility::Hidden);
}


#pragma region Paint
//paint?????? BP_Paintable_YJ ???? ?????????? paint !

void AFFLCharacter::ServerPaintGageRemains_Implementation(bool val)
{
	bIsPaintGageRemains=val;
}

void AFFLCharacter::Server_SpawnBullect_Implementation(FVector targetLoc, AFFLCharacter* Shooterplayer)
{
	// 무기가 있다면 paintNia 가 무기의 소켓에서 나올수있도록 소켓에 붙이기 
	fireSocketTransform = MainMapWeapon->GetSocketTransform(FName("FirePosition"));
	FRotator rotX = UKismetMathLibrary::MakeRotFromX(targetLoc - fireSocketTransform.GetLocation());
	
	FActorSpawnParameters params;
	params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	if(Shooterplayer->isRedTeam)
	{
		ABullect_YJ* bullect = GetWorld()->SpawnActor<ABullect_YJ>(Bullect_redTeam, fireSocketTransform.GetLocation(), rotX);
		bullect->SetOwner(Shooterplayer);
	}
	else
	{
		ABullect_YJ* bullect = GetWorld()->SpawnActor<ABullect_YJ>(Bullect_BlueTeam, fireSocketTransform.GetLocation(), rotX);
		bullect->SetOwner(Shooterplayer);
	}
	// 스폰을 총구 (총의 소켓 FirePosition ) 에서 나오도록 하기 
	//bullect->ProjectileMovementCom->MoveInterpolationTarget(targetLoc,rot);
}

void AFFLCharacter::Paint()
{
	if(bIsSlideMode || eState != EPState1::Live) return;
	// 아래 한줄 나중에 주석 풀어
	if(gs && gs->eGame != EGameProgress::Play) return;
	
	if(!bIsPaintGageRemains && !DrySoundAudioComponent->IsPlaying())
	{
		// UGameplayStatics::PlaySound2D(GetWorld(),drySound);
		DrySoundAudioComponent->Play();
	}
	
	if (bIsPaintGageRemains && eState == EPState1::Live) // paintGage?? ???????? Paint ????
	{
		//bPainting = true;
		ServerPaint_StartStop(true);
		/*GetWorldTimerManager().SetTimer(fireDelayTimer,paintDelay,false);
		if(GetWorldTimerManager().IsTimerActive(fireDelayTimer))
		{
			return;
		}*/
		if (!coolTimePassed)
		{
			return;
		}
		if(coolTimePassed)
		{
			UGameplayStatics::PlaySound2D(GetWorld(),shotSound,0.5);
			
			FRotator ViewRotation;
			FVector Viewlocation;
			GetController()->GetPlayerViewPoint(Viewlocation, ViewRotation);
			
			//FVector StartLocation = GetActorLocation();
			FVector StartLocation = FollowCamera->GetComponentLocation() + FollowCamera->GetForwardVector()*10;
			
			//FVector EndLocation = Viewlocation + ViewRotation.Vector() * fireTraceDistance;
			FVector EndLocation = StartLocation + FollowCamera->GetForwardVector()* fireTraceDistance;
				
			FHitResult HitResult;
			FCollisionQueryParams CollisionParams;
			//CollisionParams. ???? ???. 
			CollisionParams.AddIgnoredActor(this);
			CollisionParams.bTraceComplex = true;
			CollisionParams.bReturnFaceIndex = true;
			
			GetWorld()->LineTraceSingleByChannel(HitResult, StartLocation, EndLocation, ECC_Visibility,
			                                     CollisionParams);
			// DrawDebugLine(GetWorld(), StartLocation, EndLocation, FColor::Emerald, false, 1, 5, 2.f);
			paintNia->Activate();
			
			if (HitResult.bBlockingHit) //히트대상이 있을때 
			{
				AActor* hitActor = HitResult.GetActor();
				APaintable_YJ* Paintable = Cast<APaintable_YJ>(hitActor);
				AFFLCharacter* DamagedCharacter = Cast<AFFLCharacter>(hitActor);

				//???????? ??????? ????? ??????..
				//paintNia->SetWorldRotation(bullectRotation);
				
				// ???????? projectile ????? ???? ???? ??????? ???????  ????? ???? ???????
				//fireSocketTransform = MainMapWeapon->GetSocketTransform(FName("FirePosition"));
				//FRotator rotX = UKismetMathLibrary::MakeRotFromX(HitResult.Location - fireSocketTransform.GetLocation());
				
				Server_SpawnBullect(HitResult.Location,this);
				
				Server_PlayAttackAnimation(); // Here2
				
				if (Paintable)
				{
					//UE_LOG(LogTemp, Warning, TEXT("%s(%d)hitActor : Paintable"), *FString(__FUNCTION__), __LINE__);
					FVector2D uv;
					UGameplayStatics::FindCollisionUV(HitResult, 0, uv);
				
					//Paintable->BePainted(isRedTeam, uv);
					ServerPaint(Paintable, isRedTeam, uv);
	
				}
				else if (DamagedCharacter)
				{
					//UE_LOG(LogTemp, Warning, TEXT("%s(%d)hitActor :Character "), *FString(__FUNCTION__), __LINE__);

					//???? Rpc???? ?????? 
					FVector2D uv;
					
					//FindCollisionUVOnSkeletalMesh(DamagedCharacter,HitResult,uv);
					UGameplayStatics::FindCollisionUV(HitResult, 0, uv);
					
					if(isRedTeam==DamagedCharacter->isRedTeam)
					{
						Server_SkeletalBePainted(DamagedCharacter,isRedTeam, uv);
					}
					else
					{
						Server_SkeletalBePainted(DamagedCharacter,isRedTeam, uv);
						ServerPlayerHit(DamagedCharacter,this->playerNickName);
					}
				}
				/*else //히트대상이 캐릭터, paintable 둘다 아닐때 
				{
					/*UE_LOG(LogTemp, Warning, TEXT("%s(%d)hitActor :Not Character , Paintable"), *FString(__FUNCTION__),
					       __LINE__);#1#
					return;
				}*/
			}
			else //히트 대상 없을때
			{
				
				Server_SpawnBullect(EndLocation, this);
				Server_PlayAttackAnimation();
			}
			currentPaintTime = 0;
		}
	}
}

void AFFLCharacter::ServerPaint_Implementation(APaintable_YJ* Paintable,bool isTeamRed, FVector2D DrawLocation)
{
	MulticastPaint(Paintable,isTeamRed, DrawLocation);
}


void AFFLCharacter::MulticastPaint_Implementation(APaintable_YJ* Paintable, bool isTeamRed, FVector2D DrawLocation)
{
	Paintable->BePainted(isTeamRed, DrawLocation);
}


void AFFLCharacter::Paint_Stop()
{
	ServerPaint_StartStop(false);
}

void AFFLCharacter::Multi_PlayAttackAnimation_Implementation()
{
	//PlayAnimMontage(); //Sareum Here
	if(GI->WeaponIndex == 0) // PaintRoller
	{
		if(PlayerMeshNum == 1) // Witch
		{
			PlayAnimMontage(attackAnims[0]); // 마녀가 롤러
		}			
		else if(PlayerMeshNum == 3) // Nos
		{
			PlayAnimMontage(attackAnims[1]); // 노스가 롤러
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("PlayAttackAnimation_2_c"));
		}
	}
	else if(GI->WeaponIndex == 1) // Pistol
	{
		if(PlayerMeshNum == 1) // Witch
		{
			PlayAnimMontage(attackAnims[2]); // 마녀가 피스톨
		}			
		else if(PlayerMeshNum == 3) // Nos
		{
			PlayAnimMontage(attackAnims[3]); // 노스가 피스톨
		}
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("PlayAttackAnimation_1c"));
	}
}

void AFFLCharacter::Server_PlayAttackAnimation_Implementation()
{
	Multi_PlayAttackAnimation();
}

void AFFLCharacter::MultiPaint_Implementation(bool a)
{
	if(a)
	{
		bUseControllerRotationYaw = true;
	}
	else
	{
		bUseControllerRotationYaw = false;
	}
}


void AFFLCharacter::ServerPaint_StartStop_Implementation(bool val)
{
	MultiPaint(val);
	bPainting = val;
	if(val)
	{
		superGage += 0.07;
	}
	if(superGage >= maxSuperGage) superGage = maxSuperGage;
}


#pragma endregion

#pragma region Skeletal_Paint

void AFFLCharacter::SkeletalBePainted(bool isTeamRed, FVector2D DrawLocation)
{
	//UE_LOG(LogTemp, Warning, TEXT("%s(%d) : press Fire"), *FString(__FUNCTION__), __LINE__);
	UMaterialInterface* brushTexture;
	FVector2D brushLocation;

	//ĳ?????? team?? ?????? ???? ??????? brsuh?? ????? ??? 
	isTeamRed? brushTexture = M_Brush_TeamRed :brushTexture = M_Brush_NotTeamRed;
	
	//UKismetRenderingLibrary::DrawMaterialToRenderTarget(GetWorld(),CRT_DamageMask,MI_PaintTexture);
	
	UCanvas* Canvas;
	FVector2D size;
	FDrawToRenderTargetContext context;
	UKismetRenderingLibrary::BeginDrawCanvasToRenderTarget(GetWorld(),CRT_DamageMask,Canvas,size,context);
	
	brushLocation.X = (size.X*DrawLocation.X)-brushSize*0.5f;
	brushLocation.Y = (size.Y*DrawLocation.Y)-brushSize*0.5f;
	Canvas->K2_DrawMaterial(brushTexture,brushLocation,FVector2D(brushSize),FVector2D(0,0),FVector2D(1,1));
	UKismetRenderingLibrary::EndDrawCanvasToRenderTarget(GetWorld(),context);
}

void AFFLCharacter::Unwrap()
{
	CRT_UnWrap = UKismetRenderingLibrary::CreateRenderTarget2D(GetWorld(),2048,2048,RTF_RGBA32f);
	UnWrap_sceneCaptureComponent2D->SetWorldRotation(FRotator(-90,-90,0));
	
	UnWrap_sceneCaptureComponent2D->TextureTarget = CRT_UnWrap;
	
	//UMaterialInterface* originMat = staticMesh->GetMaterial(0);
	// ???????? material ?? ????? ????? ????? ???????°? ???? ?????? ??? material ??????????
	for (int i=0 ; i <=GetMesh()->GetMaterials().Num() ; i++)
	{
		originMatArray.Add(GetMesh()->GetMaterial(i));
		TempMatArray.Add(UMaterialInstanceDynamic::Create(originMatArray[i],this));
	}
	
	//MI_OriginMesh = UMaterialInstanceDynamic::Create(originMat,this);
	
	GetMesh()->SetMaterial(0,M_Unwrap);
	
	UnWrap_sceneCaptureComponent2D->CaptureScene();

	// CRT_UnWrap ?? ??? UV ?? ????
	
	for (int i=0 ; i <originMatArray.Num() ; i++)
	{
		GetMesh()->SetMaterial(i,TempMatArray[i]);
		TempMatArray[i]->SetTextureParameterValue(FName(TEXT("DamageTexture")),CRT_DamageMask);
	}
	//
	//MI_OriginMesh->SetTextureParameterValue(FName(TEXT("DamageTexture")),CRT_DamageMask);

	
	MI_PaintTexture = UMaterialInstanceDynamic::Create(M_PaintTexture,this);

	MI_PaintTexture->SetTextureParameterValue(FName(TEXT("UnWrap")),CRT_UnWrap);

	UKismetRenderingLibrary::DrawMaterialToRenderTarget(GetWorld(),CRT_DamageMask,MI_PaintTexture);
}

bool AFFLCharacter::FindCollisionUVOnSkeletalMesh(AFFLCharacter* cha,const FHitResult& Hit, FVector2D& UV)
{
	UPrimitiveComponent* HitPrimComp = Hit.Component.Get();
	USkeletalMeshComponent* SkMeshComponent = Cast<USkeletalMeshComponent>(HitPrimComp);
	SkMeshComponent = cha->skeletalMesh;
	if(SkMeshComponent==NULL){ UE_LOG(LogTemp, Warning, TEXT("SKmesh==NULL"), *FString(__FUNCTION__), __LINE__); return false;}
	
	FSkeletalMeshRenderData* RenderData = SkMeshComponent->GetSkeletalMeshRenderData();
	if(RenderData==NULL) {UE_LOG(LogTemp, Warning, TEXT("RenderData==NULL"), *FString(__FUNCTION__), __LINE__); return false;}

	
	FSkeletalMeshLODRenderData& LODData = RenderData->LODRenderData[0];
	FRawStaticIndexBuffer16or32Interface* Indices = RenderData->LODRenderData[0].MultiSizeIndexContainer.GetIndexBuffer();
	UE_LOG(LogTemp, Warning, TEXT("Indices.NUM:  %d"), *FString(__FUNCTION__), __LINE__, Indices->Num());

	//왜 Indices은 조금씩 달라지고 Hit.FaceIndex의 값은 큰지 모르겠다
	
	if(Hit.FaceIndex * 3 + 2 > Indices->Num() || Hit.FaceIndex * 3 < 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("Hit.FaceIndex:  %d"), *FString(__FUNCTION__), __LINE__,Hit.FaceIndex);
		return false;
	}

	const int32 Index0 = Indices->Get(Hit.FaceIndex * 3 + 0);
	const int32 Index1 = Indices->Get(Hit.FaceIndex * 3 + 1);
	const int32 Index2 = Indices->Get(Hit.FaceIndex * 3 + 2);

	const FVector3f Pos0 = SkMeshComponent->GetSkinnedVertexPosition(SkMeshComponent, Index0, LODData, RenderData->LODRenderData[0].SkinWeightVertexBuffer);
	const FVector3f Pos1 = SkMeshComponent->GetSkinnedVertexPosition(SkMeshComponent, Index1, LODData, RenderData->LODRenderData[0].SkinWeightVertexBuffer);
	const FVector3f Pos2 = SkMeshComponent->GetSkinnedVertexPosition(SkMeshComponent, Index2, LODData, RenderData->LODRenderData[0].SkinWeightVertexBuffer);

	const FVector2D UV0 = SkMeshComponent->GetVertexUV(Index0, 0);
	const FVector2D UV1 = SkMeshComponent->GetVertexUV(Index1, 0);
	const FVector2D UV2 = SkMeshComponent->GetVertexUV(Index2, 0);

	const FVector LocalHitPos = SkMeshComponent->GetComponentToWorld().InverseTransformPosition(Hit.Location);
	const FVector BaryCoords = FMath::ComputeBaryCentric2D(LocalHitPos, FVector(Pos0), FVector(Pos1), FVector(Pos2));

	UV = (BaryCoords.X * UV0) + (BaryCoords.Y * UV1) + (BaryCoords.Z * UV2);
	UE_LOG(LogTemp, Warning, TEXT("U: %f ,V: %f"), *FString(__FUNCTION__), __LINE__,UV.X,UV.Y);
	return true;
}

void AFFLCharacter::SuperCool_Implementation()
{
	
}
/*
void AFFLCharacter::ShowSetting()
{
	if (settingWidget && GetController() && GetController()->IsLocalController())
	{
		settingUI = CreateWidget<USettingWidget>(GetWorld(), settingWidget);
		if (settingUI)
		{
			settingUI->player = this;
			settingUI->pc = pc;
			if(gs) settingUI->gs = gs;
			settingUI->OpenSetting();
		}
	}
}
*/

void AFFLCharacter::ServerTelpoNia_Implementation()
{
	bUseControllerRotationYaw = false;
	MultiTelpoNia();
}

void AFFLCharacter::MultiTelpoNia_Implementation()
{
	telpoNiaComp->Activate();
	GetMesh()->SetVisibility(true);
	MainMapWeapon->SetVisibility(true);
	paintBagMseshComponent->SetVisibility(true);
	liquidMseshComponent->SetVisibility(true);
}


void AFFLCharacter::SuperSkill_Implementation()
{
	if(superGage != maxSuperGage || eState != EPState1::Live) return;
	superGage = 0;
	// UE_LOG(LogTemp,Warning,TEXT("SuperSkill"));
	FActorSpawnParameters params;
	params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	ASuperSkill* superskill = GetWorld()->SpawnActor<ASuperSkill>(super_bp,GetActorLocation(),GetActorRotation(),params);
	
	if(superskill)
	{
		superskill->SetOwner(this);
		superskill->bIsRedTeam = isRedTeam;
	}
}

void AFFLCharacter::Server_SkeletalBePainted_Implementation(AFFLCharacter* DamagedCharacter, bool isTeamRed,
                                                            FVector2D DrawLocation)
{
	Multicast_SkeletalBePainted(DamagedCharacter,isTeamRed,DrawLocation);
}
void AFFLCharacter::Multicast_SkeletalBePainted_Implementation(AFFLCharacter* DamagedCharacter, bool isTeamRed,
	FVector2D DrawLocation)
{
	DamagedCharacter->SkeletalBePainted(isTeamRed,DrawLocation);
}


#pragma endregion


void AFFLCharacter::SpawnWeaponMaster_Implementation(FName NewWeaponName)
{
	SpawnWeaponToClient(NewWeaponName);
}
 
void AFFLCharacter::SpawnWeaponToClient(FName NewWeaponName)
{	
	if (NewWeaponName == FName("Pistol"))
	{
		CurrentWeaponSocketTransform = GetMesh()->GetBoneTransform(FName("PistolR"),
																	ERelativeTransformSpace::RTS_World);

		SpawnedWeapon = GetWorld()->SpawnActor<AGunSr>(AGunSr::StaticClass(), CurrentWeaponSocketTransform);
	}
	else if (NewWeaponName == FName("PaintRoller"))
	{
		CurrentWeaponSocketTransform = GetMesh()->GetBoneTransform(FName("RollerR"),
																	   ERelativeTransformSpace::RTS_World);

		SpawnedWeapon = GetWorld()->SpawnActor<APaintRoller_Sr>(APaintRoller_Sr::StaticClass(), CurrentWeaponSocketTransform);
	}
	

	SetOwningWeapon(SpawnedWeapon);
}

/* Sareum */
void AFFLCharacter::ChangeSkeletalMesh()
{
	GetMesh()->SetSkeletalMeshAsset(meshArray[PlayerMeshNum]);

	if (PlayerMeshNum == 0) // 부두
	{
		GetMesh()->SetMaterial(0, skletalMeshMatArray[0]);
		
	}
	else if (PlayerMeshNum == 1) // 마녀캐릭
	{
		if(isRedTeam) // 마녀캐릭이고 뱀파이어팀
		{
		GetMesh()->SetMaterial(0, skletalMeshMatArray[1]);
		GetMesh()->SetMaterial(1, skletalMeshMatArray[2]);
		}
		else // 마녀캐릭이고 인간팀
		{
			GetMesh()->SetMaterial(0, skletalMeshMatArray[3]);
			GetMesh()->SetMaterial(1, skletalMeshMatArray[4]);
		}
	}
	/*else if (PlayerMeshNum == 2) // 뱀파이어팀_마녀
	{
		GetMesh()->SetMaterial(0, skletalMeshMatArray[8]);
		GetMesh()->SetMaterial(1, skletalMeshMatArray[9]);
	}*/
	else if (PlayerMeshNum == 3) // 노스캐릭
	{
		if (isRedTeam) // 노스캐릭이고 뱀파이어팀
		{
			GetMesh()->SetMaterial(0, skletalMeshMatArray[5]);
		}
		else // 노스캐릭이고 인간팀
		{
			GetMesh()->SetMaterial(0, skletalMeshMatArray[6]);
		}
	}
	/*else if (PlayerMeshNum == 4) // 뱀파이어팀_노스
	{
		GetMesh()->SetMaterial(0, skletalMeshMatArray[13]);
		GetMesh()->SetMaterial(1, skletalMeshMatArray[14]);
		GetMesh()->SetMaterial(2, skletalMeshMatArray[15]);
	}*/
		
}

void AFFLCharacter::ChangeAnimInstanceClass()
{
	GetMesh()->SetAnimInstanceClass(AnimationBlueprintClasses[PlayerAnimNum]);
	animins= Cast<UAnimInstanceSR>(GetMesh()->GetAnimInstance());
}

void AFFLCharacter::ChangeMeshScale()
{
	GetMesh()->SetRelativeScale3D(PlayerScale);
}

void AFFLCharacter::ChangeTotal()
{
	ChangeSkeletalMesh();
	ChangeAnimInstanceClass();
	ChangeMeshScale();
	
	InitWeaponIndex();
}

void AFFLCharacter::InitWeaponIndex()
{
	if(!gs) return;
	
	FName NewWeaponSocket;

	if(PlayerWeaponIndex == 0)
	{
		NewWeaponSocket = "RollerR";
		ChangeWeapon(PlayerWeaponIndex, NewWeaponSocket);
	}
	else if(PlayerWeaponIndex == 1)
	{
		NewWeaponSocket = "PistolR";
		ChangeWeapon(PlayerWeaponIndex, NewWeaponSocket);
	}
}

void AFFLCharacter::ChangeWeapon(int32 MeshIdx, FName WeaponSocket)
{	
	MainMapWeapon->SetStaticMesh(MainMapWeaponMeshAry[MeshIdx]);
	MainMapWeapon->SetVisibility(true);
	
	CurrentWeaponSocketTransform = GetMesh()->GetBoneTransform(FName(WeaponSocket));	
	MainMapWeapon->AttachToComponent(GetMesh(), FAttachmentTransformRules::SnapToTargetIncludingScale, WeaponSocket);
}

void AFFLCharacter::CheckWeaponAtMainMap()
{
	int32 NewMeshIndex;
	FName NewWeaponSocket;	
		
	if(GI->WeaponName == "PaintRoller")
	{
		NewMeshIndex = 0;
		NewWeaponSocket = "RollerR";
		ChangeWeapon(NewMeshIndex, NewWeaponSocket);
	}
	else if(GI->WeaponName == "Pistol")
	{
		NewMeshIndex = 1;
		NewWeaponSocket = "PistolR";
		ChangeWeapon(NewMeshIndex, NewWeaponSocket);
	}
	// else // 아무것도 없다면 롤러 나오게
	// {
	// 	NewMeshIndex = 0;
	// 	NewWeaponSocket = "RollerR";
	// 	ChangeWeapon(NewMeshIndex, NewWeaponSocket);
	// }
}

void AFFLCharacter::Server_SetbMoveCompleted_Implementation(bool val)
{
	bMoveCompleted =val;
}


void AFFLCharacter::UpdateGameInstanceToMasterCharacter_Implementation(int32 SkeletalMeshNum, int32 AnimNum, float ScaleX, float ScaleY, float ScaleZ, int32 WeaponIndex)
{
	PlayerMeshNum = SkeletalMeshNum;
	PlayerAnimNum =AnimNum;
	PlayerScale = FVector(ScaleX, ScaleY,ScaleZ);
	
	PlayerWeaponIndex = WeaponIndex;	
	ChangeTotal();
}

void AFFLCharacter::Server_SetFlyingMode_Implementation(bool value)
{
	bFlyingMode = value;
}

void AFFLCharacter::Server_bMyTeamColor_Implementation(bool value)
{
	bMyTeamColor = value;
}

//???? ???_May
void AFFLCharacter::OnPlayerOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
                                    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
                                    const FHitResult& SweepResult)
{
	if (OtherActor && OtherActor->ActorHasTag(FName("Wall")))
	{
		bWall = true;
	}
}

void AFFLCharacter::OnPlayerOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
                                       UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (OtherActor)
	{
		if (OtherActor->ActorHasTag(FName("Wall")))
		{
			bWall = false;
			bWallCompleted = true;
		}
	}
}

void AFFLCharacter::GetMaterialColorAtLocation()
{
	if (eState != EPState1::Live) return;
	//if (!(pc && pc->IsLocalController())) return;

	//GetMaterialColor(-90);

	if (pc && pc->IsLocalController())
	{
		if (!bClimbingMode)
		{
			GetMaterialColor(-90);
		}
		if (bClimbingMode)
		{
			GetMaterialColor(0);
		}
	}
	
}

void AFFLCharacter::SlideMovementMode()
{
	if(eState != EPState1::Live) return;
	
	if (bPlayerVisible) //플레이어가 보이는 상태이면
	{
		//안보이도록 만들기 
		Server_PlayerInvisible(); 
		PaintGageWidgetComponent->SetVisibility(true);
		//나의 페인트 2D위젯만 보이도록 하기 (나한테만)
		if (OwningWeapon)
		{
			// ???? ?????
			OwningWeapon->SetActorHiddenInGame(true);
		}
		if(bWall)
		{
			if (pc&&pc->IsLocalController())
			{
				GetMaterialColor(-90);
			}
		}
	}
	
	//플레이어가 안보이는 상태 ( 특수모드이면  )
	else if (!bPlayerVisible)
	{
		//플레이어(사람이 ) 보이도록 해라
		PaintGageWidgetComponent->SetVisibility(false);
		if(playerMoveMovement->MaxWalkSpeed!=defaultSpeed)
		{
		 playerMoveMovement->MaxWalkSpeed = defaultSpeed;
		}
		Server_Playervisible();

		if (OwningWeapon)
		{
			// ???? ???????
			OwningWeapon->SetActorHiddenInGame(false);
		}
	}
}


void AFFLCharacter::Server_PlayerInvisible_Implementation()
{
	bIsSlideMode = true;
	// 자신의 페인트 2d 위젯만 보이도록 하기

	Multicast_PlayerInvisible();
}

void AFFLCharacter::Multicast_PlayerInvisible_Implementation()
{
	
	//사람과 무기는 안보이도록 만들기
	skeletalMesh->SetVisibility(false);
	MainMapWeapon->SetVisibility(false);
	//페인트통도 안보이게 
	paintBagMseshComponent->SetVisibility(false);
	liquidMseshComponent->SetVisibility(false);
	
	//매희 추가 변신 나이아가라
	slideNiaStartComp->Deactivate();
	slideNiaStartComp->Activate();
	
	//slideModeMeshComp ON
	slideModeSKMeshComp->SetVisibility(true);

	//변신 메쉬에 캡슐 콜리전 맞추기
	playerCapsuleComp->SetCollisionResponseToChannel(ECC_GameTraceChannel6, ECR_Overlap);
	playerCapsuleComp->SetCapsuleSize(42.f, 48.f, true);
	//ĸ?????? ????????
	FTransform NewRelativeTransform = playerCapsuleComp->GetRelativeTransform();
	NewRelativeTransform.AddToTranslation(FVector(0.f, 0.f, -47.f));
	playerCapsuleComp->SetRelativeTransform(NewRelativeTransform);

	//ĳ???? ?????? ???????? ????
	bPlayerVisible = false;
	//bIsSlideMode = true;
}


void AFFLCharacter::Server_Playervisible_Implementation() //특수모드-> 사람으로 돌리기
{
	bIsSlideMode = false;
	//playerMoveMovement->MaxWalkSpeed = defaultSpeed;
	Multicast_Playervisible();
}

void AFFLCharacter::Multicast_Playervisible_Implementation() //특수모드에서 사람으로
{
	
	skeletalMesh->SetVisibility(true);
	MainMapWeapon->SetVisibility(true);
	
	paintBagMseshComponent->SetVisibility(true);
	liquidMseshComponent->SetVisibility(true);
	
	//SkeletalMesh->?????????? ????
	playerCapsuleComp->SetCollisionResponseToChannels(playerOriginalCollision);
	// SetRelativeTransform?? ?????? ???ο? ??????? ????? ????
	playerCapsuleComp->SetCapsuleSize(42.f, 96.f, true);
	
	//???? ??? OFF
	slideModeSKMeshComp->SetVisibility(false);
	slideModeNia->SetVisibility(false);

	//매희 추가 변신 나이아가라
	slideNiaStartComp->Deactivate();
	slideNiaStartComp->Activate();
	
	//ĳ???? ???????? ON 
	bPlayerVisible = true;
	
	//playerMoveMovement->MaxWalkSpeed = defaultSpeed;
	//bIsSlideMode = false;
}

void AFFLCharacter::ClimbingMode()
{
	if (pc && pc->IsLocalController())
	{
		//???? ???, ?????????, ????? ????
		if (bWall && bIsSlideMode && bMove)
		{
			if (!bClimbingMode)
			{
				slideModeSKMeshComp->SetRelativeRotation(FRotator(90, 0, 0));
			}
			if (!bClimbingMode) Server_ClimbingMode(true);
		}
		else
		{
			//??ĸ?? ???? ???? ?????
			sceneCapture->SetRelativeRotation(FRotator(-90, 0, 0));
			slideModeSKMeshComp->SetRelativeRotation(FRotator(0, -90, 0));
		}
		//????? ?????? ???????? ????
		if (bMoveCompleted)
		{
			if (bIsSlideMode && bWallCompleted)
			{
				if (GetCharacterMovement()->IsFalling())
				{
					// ĳ????? ??? ???? ??????
					FVector MoveDirection = -GetActorForwardVector();
					AddMovementInput(MoveDirection, 500 * DeltaTime);
					bWallCompleted = false;
				}
			}
		}
	}
}

void AFFLCharacter::Server_ClimbingMode_Implementation(bool value)
{
	bClimbingMode = value;
}

void AFFLCharacter::Server_SlideMeshvisible_Implementation()
{
	
	Multicast_SlideMeshvisible();
}

void AFFLCharacter::Multicast_SlideMeshvisible_Implementation()
{
	if (bIsSlideMode)
	{
			
		if (bMyTeamColor)
		{
			
			slideModeSKMeshComp->SetVisibility(false);
			if (bMove)
			{
				slideModeNia->SetVisibility(true);
			}
			else
			{
				slideModeNia->SetVisibility(false);
			}
		}
		else // ??????÷? , ???? ??? ??
		{
			slideModeSKMeshComp->SetVisibility(true);
			slideModeNia->SetVisibility(false);
		}
	}
}

void AFFLCharacter::ServerSetSpeed(float speed)
{
	if(GetCharacterMovement()->MaxWalkSpeed != speed) GetCharacterMovement()->MaxWalkSpeed = speed;
}

void AFFLCharacter::GetMaterialColor(int sceneCaptureRotator)
{
	sceneCapture->SetRelativeRotation(FRotator(sceneCaptureRotator, 0, 0));
	sceneCapture->CaptureScene();

	// 측정할 컬러값을 가져옴
	TArray<FLinearColor> ColorBuffer;
	FTextureRenderTarget2DResource* TextureResource = static_cast<FTextureRenderTarget2DResource*>(renderTarget
		->GameThread_GetRenderTargetResource());

	// ???? ?????? ??? ???? ?б?
	TextureResource->ReadLinearColorPixels(ColorBuffer);

	// ???? ????? ?ε????? ???
	int32 PixelX = renderTarget->SizeX / 2;
	int32 PixelY = renderTarget->SizeY / 2;

	// 텍스처의 중점 구하기 
	FLinearColor PixelColor = ColorBuffer[ColorBuffer.Num()/2];
	
	//FLinearColor LinearPixelColor = PixelColor.ReinterpretAsLinear();

	//슬라이드 모드 인경우 나의팀색깔 / 다른팀색깔 / 레벨위 으로 구분하기

	if (bIsSlideMode) // 슬라이드 모드 인데 
	{
		if (FMath::IsNearlyEqual(PixelColor.R, isMyTeamColor.R, 0.3f) &&
			FMath::IsNearlyEqual(PixelColor.G, isMyTeamColor.G, 0.3f) &&
			FMath::IsNearlyEqual(PixelColor.B, isMyTeamColor.B, 0.3f))
		{
			if (playerMoveMovement->MaxWalkSpeed != speedUP)
			{
				playerMoveMovement->MaxWalkSpeed = speedUP;
			}

			Server_PaintGage_OnMyTeamColor();
			Server_bMyTeamColor(true);
			// 나의 팀색깔 위 + 슬라이드 모드 인경우

			Server_SlideMeshvisible();
		}
		// 슬라이드 모드이고 다른 팀 컬러 위에 있을 때
		else if (FMath::IsNearlyEqual(PixelColor.R, isOtherTeamColor.R, 0.3f) &&
			FMath::IsNearlyEqual(PixelColor.G, isOtherTeamColor.G, 0.3f) &&
			FMath::IsNearlyEqual(PixelColor.B, isOtherTeamColor.B, 0.3f))
		{
			if (playerMoveMovement->MaxWalkSpeed != speedDown)
			{
				playerMoveMovement->MaxWalkSpeed = speedDown;
			}
			Server_PaintGage_OnOtherTeamColor();
			Server_bMyTeamColor(false);
			Server_SlideMeshvisible();
		}
		else //나의 팀색깔 위가 아닌 경우 + 슬라이드 모드
		{
			if (playerMoveMovement->MaxWalkSpeed != defaultSpeed)
			{
				playerMoveMovement->MaxWalkSpeed = defaultSpeed;
			}
			Server_bMyTeamColor(false);
			Server_SlideMeshvisible();
	
		}
	}
	else // 슬라이드모드가 아닌경우
	{
		
		if (playerMoveMovement->MaxWalkSpeed != defaultSpeed)
		{
			playerMoveMovement->MaxWalkSpeed = defaultSpeed;
		}
		Server_ClimbingMode(false);
		//if(bClimbingMode) Server_ClimbingMode(false);
	}
	
	/*//나의 팀색깔 위인 경우
	if (FMath::IsNearlyEqual(PixelColor.R, isMyTeamColor.R, 0.3f) &&
		FMath::IsNearlyEqual(PixelColor.G, isMyTeamColor.G, 0.3f) &&
		FMath::IsNearlyEqual(PixelColor.B, isMyTeamColor.B, 0.3f))
	{
		Server_bMyTeamColor(true);
		// 나의 팀색깔 위 + 슬라이드 모드 인경우
		
		if (bMyTeamColor && bIsSlideMode)
		{
			Server_SlideMeshvisible();
			if (playerMoveMovement->MaxWalkSpeed != speedUP)
			{
				playerMoveMovement->MaxWalkSpeed = speedUP;
			}
			
			Server_PaintGage_OnMyTeamColor();
		
		}
	}
	else  // 나의 팀색깔 위가 아닌 경우 
	{
		if (bIsSlideMode) // 슬라이드 모드 인데 
		{
			
			// 슬라이드 모드이고 다른 팀 컬러 위에 있을 때
			if (FMath::IsNearlyEqual(PixelColor.R, isOtherTeamColor.R, 0.3f) &&
				FMath::IsNearlyEqual(PixelColor.G, isOtherTeamColor.G, 0.3f) &&
				FMath::IsNearlyEqual(PixelColor.B, isOtherTeamColor.B, 0.3f))
			{
				if(playerMoveMovement->MaxWalkSpeed != speedDown)
				{
					playerMoveMovement->MaxWalkSpeed = speedDown;
				}
				Server_SlideMeshvisible();
				Server_PaintGage_OnOtherTeamColor();
			}
			else //나의 팀색깔 위가 아닌 경우 + 슬라이드 모드
			{
				if(playerMoveMovement->MaxWalkSpeed!=defaultSpeed)
				{
					playerMoveMovement->MaxWalkSpeed = defaultSpeed;
				}
				Server_SlideMeshvisible();
			}
		}
		// 나의 팀색깔 위가 아닌 경우 + 슬라이드 모드가 아닌경우
		if(playerMoveMovement->MaxWalkSpeed!=defaultSpeed)
		{
			playerMoveMovement->MaxWalkSpeed = defaultSpeed;
		}
		Server_ClimbingMode(false);
		Server_bMyTeamColor(false);
	}*/
}

void AFFLCharacter::Server_PaintGage_OnMyTeamColor_Implementation()
{
	if (paintGage >= 15)
	{
		paintGage = 15;
	}
	else if (paintGage < 15)
	{
		paintGage += 5.f * DeltaTime;
	}
	MultiSetLiquidMesh();
}

void AFFLCharacter::Server_PaintGage_OnOtherTeamColor_Implementation()
{
	if (paintGage < 0.0f)
	{
		paintGage = 0.0f;
	}
	else if (paintGage <= 16)
	{
		paintGage -= 3.f * DeltaTime; // ???? ?????? ????
	}
	MultiSetLiquidMesh();
}

void AFFLCharacter::StartMove()
{
	Server_SetbMove(true);
	if (bMoveCompleted)
	{
		Server_SetbMoveCompleted(false);
	}
}

void AFFLCharacter::StopMove()
{

	Server_SetbMove(false);
	Server_SetbMoveCompleted(true);
	Server_SetFlyingMode(false);
	playerMoveMovement->bOrientRotationToMovement = true;
	//캐릭터의 이동방향을 움직이는 방향에 맞춰주는 함수 
	Server_SetMovementMode(MOVE_Walking);
}

void AFFLCharacter::MultiSetLiquidMesh_Implementation()
{
	if (paintGageUI)
	{
		paintGageUI->pb_paintGage->SetPercent(paintPercent);
		paintGageUI_3D->pb_paintGage->SetPercent(paintPercent);
	}
	
	liquidMseshComponent->SetRelativeScale3D(FVector(lqX,lqY,paintPercent*0.2925));
}

void AFFLCharacter::SetLiquidMesh_Implementation()
{
	MultiSetLiquidMesh();
}


void AFFLCharacter::Server_SetbMove_Implementation(bool val)
{
	bMove=val;
}


//////////////////////////////////////////////////////////////////////////
// Input

void AFFLCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AFFLCharacter::Move);

		// Looking
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AFFLCharacter::Look);

		EnhancedInputComponent->BindAction(PaintAction, ETriggerEvent::Triggered, this, &AFFLCharacter::Paint);
		EnhancedInputComponent->BindAction(PaintAction, ETriggerEvent::Completed, this, &AFFLCharacter::Paint_Stop);

		//input_May
		EnhancedInputComponent->BindAction(SlipModeAction, ETriggerEvent::Started, this,
		                                   &AFFLCharacter::SlideMovementMode);
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Started, this, &AFFLCharacter::StartMove);
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Completed, this, &AFFLCharacter::StopMove);
		EnhancedInputComponent->BindAction(SuperAction, ETriggerEvent::Started, this, &AFFLCharacter::SuperSkill);
		//EnhancedInputComponent->BindAction(SettingAction, ETriggerEvent::Started, this, &AFFLCharacter::ShowSetting);
	}
	else
	{
		// UE_LOG(LogTemplateCharacter, Error, TEXT("'%s' Failed to find an Enhanced Input component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}

void AFFLCharacter::Move(const FInputActionValue& Value)
{
	if(eState != EPState1::Live) return;
	if(bIsSlideMode)
	{
		ClimbingMode();
	}
	
	if (bMove && bMyTeamColor && bClimbingMode)
	{
		//Move ????? ?????? ?????
		if (!bMoveCompleted)
		{
			if (!bFlyingMode)
			{
				Server_SetMovementMode(MOVE_Flying);
				Server_SetFlyingMode(true);
			}
			playerMoveMovement->bOrientRotationToMovement = false;
			FVector UpDirection = GetActorUpVector();
			FVector RightDirection = GetActorRightVector();

			FVector2D MovementVector = Value.Get<FVector2D>();

			AddMovementInput(UpDirection, MovementVector.Y);
			AddMovementInput(RightDirection, MovementVector.X);
		}
	}
	//??????? ??????.
	else
	{
		if (bFlyingMode)
		{
			Server_SetMovementMode(MOVE_Walking);
			Server_SetFlyingMode(false);
		}
		playerMoveMovement->bOrientRotationToMovement = true;
		if (eState != EPState1::Live) return;
		// input is a Vector2D
		FVector2D MovementVector = Value.Get<FVector2D>();

		if (Controller != nullptr)
		{
			// find out which way is forward
			const FRotator Rotation = Controller->GetControlRotation();
			const FRotator YawRotation(0, Rotation.Yaw, 0);

			// get forward vector
			const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

			// get right vector 
			const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

			// add movement 
			AddMovementInput(ForwardDirection, MovementVector.Y);
			AddMovementInput(RightDirection, MovementVector.X);
		}
	}
}

void AFFLCharacter::Server_SetMovementMode_Implementation(EMovementMode mode)
{
	GetCharacterMovement()->SetMovementMode(mode);
}


void AFFLCharacter::Look(const FInputActionValue& Value)
{
	if (eState == EPState1::Dead || eState == EPState1::Widget || !GI) return;
	// input is a Vector2D
	FVector2D LookAxisVector = Value.Get<FVector2D>() * GI->mouseMove;

	if (Controller != nullptr)
	{
		// add yaw and pitch input to controller
		AddControllerYawInput(LookAxisVector.X);
		AddControllerPitchInput(LookAxisVector.Y);
	}
}

void AFFLCharacter::Server_Set_Mesh_Nia_Implementation()
{
	if (isRedTeam)
	{
		slideModeSKMeshComp->SetSkeletalMesh(BatSKMesh_redTeam);
		slideModeSKMeshComp->SetAnimation(batAnim);
		damagedNia->SetAsset(damagedNia_RedTeam);
		paintNia->SetAsset(paintNia_RedTeam);
		slideModeNia->SetAsset(slideNia_RedTeam);
		liquidMseshComponent->SetMaterial(0,liquid_redTeam);
		slideModeSKMeshComp->SetRelativeLocation(FVector(0,0,0));
		slideModeSKMeshComp->PlayAnimation(batAnim,true);
	}
	else
	{
		slideModeSKMeshComp->SetSkeletalMesh(GalricSKMesh_blueTeam);
		slideModeSKMeshComp->SetAnimation(garlicAnim);
		damagedNia->SetAsset(damagedNia_blueTeam);
		paintNia->SetAsset(paintNia_blueTeam);
		slideModeNia->SetAsset(slideNia_blueTeam);
		liquidMseshComponent->SetMaterial(0,liquid_blueTeam);
		slideModeSKMeshComp->PlayAnimation(garlicAnim,true);
	}
	
	slideNiaStartComp->SetAsset(slideNiaStart);
	//아이템 나이아가라
	//fast
	fastNiaComp->SetAsset(fastNia);
	//heal
	healNiaComp->SetAsset(healNia);
	//fill
	fillNiaComp->SetAsset(fillNia);

}

void AFFLCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	// 게임 진행중 실시간으로 동기화 해야하는것
	DOREPLIFETIME(AFFLCharacter, eState);
	DOREPLIFETIME(AFFLCharacter, life);
	DOREPLIFETIME(AFFLCharacter, paintGage);
	DOREPLIFETIME(AFFLCharacter, bIsPaintGageRemains);
	DOREPLIFETIME(AFFLCharacter, bPainting);
	DOREPLIFETIME(AFFLCharacter, bClimbingMode);
	DOREPLIFETIME(AFFLCharacter, bMove);
	DOREPLIFETIME(AFFLCharacter, bFlyingMode);
	DOREPLIFETIME(AFFLCharacter, bIsSlideMode);
	DOREPLIFETIME(AFFLCharacter, superGage);
	DOREPLIFETIME(AFFLCharacter, bPlayerVisible);
	DOREPLIFETIME(AFFLCharacter, bIsDead);
	DOREPLIFETIME(AFFLCharacter, bMoveCompleted);
	DOREPLIFETIME(AFFLCharacter, bMyTeamColor);
	// 게임 시작 후 바뀔 일 없는것
	// 좀 고쳐야함!!
	DOREPLIFETIME(AFFLCharacter, playerNickName);
	DOREPLIFETIME(AFFLCharacter, PlayerWeaponIndex);
	DOREPLIFETIME(AFFLCharacter, PlayerScale);
	DOREPLIFETIME(AFFLCharacter, PlayerMeshNum);
	DOREPLIFETIME(AFFLCharacter, PlayerAnimNum);
	DOREPLIFETIME_CONDITION(AFFLCharacter, isRedTeam, COND_InitialOnly);

	// DOREPLIFETIME_CONDITION(AFFLCharacter, WeaponName, COND_InitialOnly);
	DOREPLIFETIME_CONDITION(AFFLCharacter, CurrentWeaponSocketTransform, COND_InitialOnly);
	
	DOREPLIFETIME_CONDITION(AFFLCharacter, isMyTeamColor, COND_InitialOnly);	
	DOREPLIFETIME_CONDITION(AFFLCharacter, isOtherTeamColor, COND_InitialOnly);
	

	DOREPLIFETIME_CONDITION(AFFLCharacter, startLocation, COND_InitialOnly);
	DOREPLIFETIME_CONDITION(AFFLCharacter, startRotation, COND_InitialOnly);
}