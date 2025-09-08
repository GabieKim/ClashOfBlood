// Fill out your copyright notice in the Description page of Project Settings.


#include "HA/LobbyCharacter.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "Blueprint/UserWidget.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Components/SceneCaptureComponent2D.h"
#include "Components/WidgetComponent.h"
#include "HA/SettingWidget.h"
#include "Net/UnrealNetwork.h"
#include "Engine/Engine.h"
#include "Kismet/GameplayStatics.h"
#include "YJ/HUD_YJ.h"
#include "YJ/ShopWidget.h"
#include "Master/PlayerController_Master.h"
#include "SR/AnimInstanceSR.h"
#include "YJ/InventoryWidget.h"
#include "Kismet/KismetRenderingLibrary.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Components/Image.h"

// Sets default values
ALobbyCharacter::ALobbyCharacter()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	GetCharacterMovement()->bOrientRotationToMovement = true; // Character moves in the direction of input...	
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f); // ...at this rotation rate

	GetCharacterMovement()->JumpZVelocity = 600.f;
	GetCharacterMovement()->AirControl = 0.25f;
	GetCharacterMovement()->MaxWalkSpeed = 600.f;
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

	// 씬 캡처 설정
	sceneCaptureComponent2D = CreateDefaultSubobject<USceneCaptureComponent2D>(TEXT("SceneCaptureComponent2D"));
	sceneCaptureComponent2D->SetupAttachment(RootComponent);


	hatComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("HatMesh"));
	hatComponent->SetupAttachment(GetMesh());
	FAttachmentTransformRules AttachmentTransformRule = FAttachmentTransformRules(EAttachmentRule::KeepRelative,
		EAttachmentRule::KeepRelative, EAttachmentRule::KeepRelative, false);

	hatComponent->AttachToComponent(GetMesh(), AttachmentTransformRule, FName("HatSocket"));
}

// Called when the game starts or when spawned
void ALobbyCharacter::BeginPlay()
{
	Super::BeginPlay();

	gi = GetGameInstance<UMGameInstance>();
	if (gi) SetGIToCoin();
	APlayerController* pc = GetController<APlayerController>();

	if (pc)
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<
			UEnhancedInputLocalPlayerSubsystem>(pc->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
		}
	}


	if (HasAuthority())
	{
		if (gi)
		{
			SelectedCharacterIndex = gi->SelectedCharacter;

			SetCharacterMesh(SelectedCharacterIndex);
		}
	}

	// 이거 스켈레탈 매쉬별로 설정해!!
	if (danceMotions.Num() > 0) myDanceMotion = danceMotions[0];

	if (sitMotions.Num() > 0) mysitMotion = sitMotions[0];
	//if(sitMotions.Num()>1) mysitMotion = sitMotions[1];

	
	animIns = GetMesh()->GetAnimInstance();

	Chair = nullptr;
	APlayerController_Master* PCM = Cast<APlayerController_Master>(GetController());

	UTextureRenderTarget2D* CRT_ShopItemOn = UKismetRenderingLibrary::CreateRenderTarget2D(GetWorld(), 500, 800, RTF_RGBA32f);

	sceneCaptureComponent2D->TextureTarget = CRT_ShopItemOn;
	sceneCaptureComponent2D->ShowOnlyActorComponents(this, true);
	sceneCaptureComponent2D->bCaptureEveryFrame = false;

	//만들어진 CRT_ShopItemOn 으로 샵 위젯의 MAT 설정해주기
	UMaterialInstanceDynamic* MI_ShopItemOn_Local = UMaterialInstanceDynamic::Create(M_ShopItemOn, this);

	MI_ShopItemOn_Local->SetTextureParameterValue(FName(TEXT("CRT_ShopItemOn")), CRT_ShopItemOn);

	if (PCM)
	{
		if (PCM->GetHUD())
		{
			AHUD_YJ* MyHUD = Cast<AHUD_YJ>(PCM->GetHUD());

			if (MyHUD && MyHUD->ShopWidgetUI)
			{
				MyHUD->ShopWidgetUI->OnItemClicked.AddDynamic(this, &ALobbyCharacter::HandleItemClicked);
				MyHUD->ShopWidgetUI->Img_Character->SetBrushFromMaterial(MI_ShopItemOn_Local);
			}
			if (MyHUD && MyHUD->InventoryWidgetUI)
			{
				MyHUD->InventoryWidgetUI->OnItemClicked.AddDynamic(this, &ALobbyCharacter::HandleItemClicked);
				MyHUD->InventoryWidgetUI->Img_Character->SetBrushFromMaterial(MI_ShopItemOn_Local);
			}
		}
	}

	
	



	Chair = nullptr;
	isSitting = false;
	SetIgnoreCollision(false);

	if (gi->SelectHatItemNum == -1)
	{
		return;
	}
	else
	{
		hatComponent->SetStaticMesh(MeshArray[gi->SelectHatItemNum]);
	}
}

// Called every frame
void ALobbyCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ALobbyCharacter::Move(const FInputActionValue& Value)
{
	if (!bCanMove) return;

	//Dance,sit 모션stop 동기화
	ServerStopAnim();


	if (Controller != nullptr)
	{
		FVector2D MovementVector = Value.Get<FVector2D>();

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

void ALobbyCharacter::Look(const FInputActionValue& Value)
{
	if(!gi) return;
	FVector2D LookAxisVector = Value.Get<FVector2D>() * gi->mouseMove;

	if (Controller != nullptr)
	{
		// add yaw and pitch input to controller
		AddControllerYawInput(LookAxisVector.X);
		AddControllerPitchInput(LookAxisVector.Y);
	}
}


void ALobbyCharacter::ServerSit_Implementation(const FInputActionValue& Value)
{
	if (mysitMotion && !isSitting && isOverlapChair)
	{
		SetIgnoreCollision(true);
		MultiSit();
	}
}

void ALobbyCharacter::MultiSit_Implementation()
{
	if (Chair)
	{
		isSitting = true;
		PlayAnimMontage(mysitMotion);
		APlayerController* pc = GetController<APlayerController>();
		if (pc && pc->IsLocalPlayerController())
		{
			UWidgetComponent* SitWidget = Cast<UWidgetComponent>(
				Chair->GetDefaultSubobjectByName(TEXT("SitWidget1")));
			SitWidget->SetVisibility(false);
		}

		USceneComponent* SitPosition = Cast<USceneComponent>(Chair->GetDefaultSubobjectByName(TEXT("SitPosition")));
		if (SitPosition)
		{
			FVector SitLocation = SitPosition->GetComponentLocation();
			FRotator SitRotation = SitPosition->GetComponentRotation();
			SetActorLocation(SitLocation);
			SetActorRotation(SitRotation);

			GEngine->AddOnScreenDebugMessage(-2, 5.0f, FColor::Red,
			                                 FString::Printf(
				                                 TEXT("isSitting: %s"),
				                                 isSitting ? TEXT("True") : TEXT("False")));
		}
	}
}

void ALobbyCharacter::SetIgnoreCollision_Implementation(bool bIgnore)
{
	MultiSetIgnoreCollision(bIgnore);
}

void ALobbyCharacter::MultiSetIgnoreCollision_Implementation(bool bIgnore)
{
	if (Chair)
	{
		UCapsuleComponent* CharacterCapsule = GetCapsuleComponent();
		UPrimitiveComponent* ChairCollision = Cast<UPrimitiveComponent>(
			Chair->GetComponentByClass(UPrimitiveComponent::StaticClass()));

		if (CharacterCapsule && ChairCollision)
		{
			ECollisionResponse NewResponse = bIgnore ? ECR_Ignore : ECR_Block;
			CharacterCapsule->SetCollisionResponseToChannel(ECC_GameTraceChannel5, NewResponse);
			ChairCollision->SetCollisionResponseToChannel(ECC_GameTraceChannel6, NewResponse);
		}
	}
}

void ALobbyCharacter::Dance_Implementation(const FInputActionValue& Value)
{
	if (myDanceMotion)
	{
		MultiDance();
	}
}

void ALobbyCharacter::MultiDance_Implementation()
{
	PlayAnimMontage(myDanceMotion);
}

// Called to bind functionality to input
void ALobbyCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ALobbyCharacter::Move);

		// Looking
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ALobbyCharacter::Look);

		// Dancing
		EnhancedInputComponent->BindAction(DanceAction, ETriggerEvent::Started, this, &ALobbyCharacter::Dance);

		// sit
		EnhancedInputComponent->BindAction(SitAction, ETriggerEvent::Started, this, &ALobbyCharacter::ServerSit);
	}
}

void ALobbyCharacter::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	SetCoinToGI();
}

void ALobbyCharacter::ServerStopAnim_Implementation()
{
	MultiStopAnim();
	if (isSitting)
	{
		isSitting = false;
		GEngine->AddOnScreenDebugMessage(-2, 5.0f, FColor::Red,
		                                 FString::Printf(
			                                 TEXT("isSitting: %s"),
			                                 isSitting ? TEXT("True") : TEXT("False")));
		SetIgnoreCollision(false);
	}
}

void ALobbyCharacter::MultiStopAnim_Implementation()
{
	if (Chair)
	{
		APlayerController* pc = GetController<APlayerController>();
		if (pc && pc->IsLocalPlayerController())
		{
			UWidgetComponent* SitWidget = Cast<UWidgetComponent>(Chair->GetDefaultSubobjectByName(TEXT("SitWidget1")));
			if (SitWidget)
			{
				SitWidget->SetVisibility(true);
			}
		}
	}

	if (animIns && animIns->Montage_IsPlaying(myDanceMotion))
	{
		StopAnimMontage(myDanceMotion);
	}

	if (animIns && animIns->Montage_IsPlaying(mysitMotion))
	{
		StopAnimMontage(mysitMotion);
	}
}

void ALobbyCharacter::SetCoin_Implementation(int32 value)
{
	if (HasAuthority())
	{
		Coin += value;
		// SetCoinToGI();
	}
}

void ALobbyCharacter::SetCoinToGI()
{
	if (gi)
	{
		gi->coin = Coin;
	}
}

void ALobbyCharacter::SetGIToCoin_Implementation()
{
	Coin = gi->coin;
}

int32 ALobbyCharacter::GetCoin()
{
	return Coin;
}

void ALobbyCharacter::ServerSetPlayerLocation_Implementation(FVector3d location3d)
{
	// UE_LOG(LogTemp,Warning,TEXT("TP GOOD"));
	SetActorLocation(location3d);
}


void ALobbyCharacter::HandleItemClicked(int32 ItemID)
{
	Server_HandleItemClick(ItemID);
}

void ALobbyCharacter::Server_HandleItemClick_Implementation(int32 ItemID)
{
	Multicast_HandleItemClick(ItemID);
}

void ALobbyCharacter::Multicast_HandleItemClick_Implementation(int32 ItemID)
{
	hatComponent->SetStaticMesh(MeshArray[ItemID]);
}

void ALobbyCharacter::SetCharacterMesh_Implementation(int32 CharacterIndex)
{
	MulticastSetCharacterMesh(CharacterIndex);
}

void ALobbyCharacter::MulticastSetCharacterMesh_Implementation(int32 CharacterIndex)
{
	if (CharactermeshArray.IsValidIndex(CharacterIndex))
	{
		GetMesh()->SetSkeletalMesh(CharactermeshArray[CharacterIndex]);
	}

	if (skletalMeshMatArray.IsValidIndex(CharacterIndex))
	{
		GetMesh()->SetMaterial(0, skletalMeshMatArray[CharacterIndex]);
	}

	if (AnimationBlueprintClasses.IsValidIndex(CharacterIndex))
	{
		GetMesh()->SetAnimInstanceClass(AnimationBlueprintClasses[CharacterIndex]);
		animins = Cast<UAnimInstanceSR>(GetMesh()->GetAnimInstance());
	}
}

void ALobbyCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps); //부모에서 오버라이드 된 것들을 실행
	DOREPLIFETIME(ALobbyCharacter, repSelectHatItemNum);
	DOREPLIFETIME(ALobbyCharacter, Coin);
	//로비 캐릭터 선택
	DOREPLIFETIME(ALobbyCharacter, CharactermeshArray);
	DOREPLIFETIME(ALobbyCharacter, skletalMeshMatArray);
	DOREPLIFETIME(ALobbyCharacter, AnimationBlueprintClasses);
	DOREPLIFETIME(ALobbyCharacter, SelectedCharacterIndex);
}
