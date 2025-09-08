// Fill out your copyright notice in the Description page of Project Settings.


#include "May/Character_May.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "FFL/FFLCharacter.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/SceneCaptureComponent2D.h"//윤주 안썼나?
#include "Engine/TextureRenderTarget2D.h"//윤주 안썼나?
#include "Engine/World.h"


ACharacter_May::ACharacter_May()
{
	PrimaryActorTick.bCanEverTick = true;

	//slideModeMeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("liquidMode Mesh Component"));
	//slideModeMeshComp->SetupAttachment(RootComponent);
	//slideModeMeshComp->SetVisibility(false);

	//skeletalMesh = GetMesh();
	//playerMoveMovement = GetCharacterMovement();

	//플레이어 Visiblelity 켜짐꺼짐
	//bPlayerVisible = true;
	//다른 팀 물감위에 있는지
	//bOtherColor = false;
	//bWall = false;

	//sceneCapture = CreateDefaultSubobject<USceneCaptureComponent2D>(TEXT("SceneCaptureComponen"));
	//sceneCapture->SetupAttachment(RootComponent);
	//sceneCapture->SetRelativeRotation(FRotator(-90, 0, 0));
	//sceneCapture->SetRelativeLocation(FVector(0, 0, -38));
}

//void ACharacter_May::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
//{
	//Super::SetupPlayerInputComponent(PlayerInputComponent);

	//if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	//{
		//EnhancedInputComponent->BindAction(SlipModeAction, ETriggerEvent::Started, this,&ACharacter_May::SlideMovementMode);
		//EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Started, this, &ACharacter_May::StartMove);
		//EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Completed, this, &ACharacter_May::StopMove);
	//}
//}

void ACharacter_May::BeginPlay()
{
	Super::BeginPlay();

	//GetCapsuleComponent()->OnComponentBeginOverlap.AddDynamic(this, &ACharacter_May::OnPlayerOverlap);
	//GetCapsuleComponent()->OnComponentEndOverlap.AddDynamic(this, &ACharacter_May::OnPlayerOverlapEnd);

	//defaultSpeed = playerMoveMovement->MaxWalkSpeed;
	//currentSpeed = defaultSpeed;
	//speedUP = defaultSpeed + 300.f;
	//speedDown = defaultSpeed - 300.f;
	//initialMovementMode = GetCharacterMovement()->MovementMode;
	//sceneCaptureInitRotator = sceneCapture->GetRelativeRotation();

	//playerCapsuleComp = GetCapsuleComponent();
	//playerOriginalCollision = playerCapsuleComp->GetCollisionResponseToChannels();
	//paintgagecheck = paintGage;
	//paintGage=0;
	//렌더 캡쳐이용, 컬러판정
	//TArray<UActorComponent*> ActorComponents;
	//this->GetComponents(ActorComponents);
	//for (UActorComponent* Component : ActorComponents)
	//{
	//	if (UPrimitiveComponent* PrimitiveComponent = Cast<UPrimitiveComponent>(Component))
	//	{
			//자기자신 렌더링에서 제외
	//		sceneCapture->HideComponent(PrimitiveComponent);
	//	}
	//}
	//sceneCapture->TextureTarget = renderTarget;
}

void ACharacter_May::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	//스피드 확인용 변수
	//currentSpeed = playerMoveMovement->MaxWalkSpeed;
	//DeltaTime = DeltaSeconds;

	//컬러판정
	//GetMaterialColorAtLocation();
	//클라이밍 모드
	//ClimbingMode();
	//GEngine->AddOnScreenDebugMessage(6, 60.f, FColor::Blue,FString::Printf(TEXT("paintGage: %f"), paintGage));
	//GEngine->AddOnScreenDebugMessage(4, 60.f, FColor::Blue,FString::Printf(TEXT("PixelColor: %s"), *PixelColor.ToString()));
	
}

/*void ACharacter_May::Move(const FInputActionValue& Value)
{
	//SlideMode일 때 ClimbingMode움직임
	if (bMove && bWall && bIsSlideMode && bMyTeamColor&&bClimbingMode)
	{
		//Move 입력이 끝나지 않았다면
		if (!bMoveCompleted)
		{
			if (!bFlyingMode)
			{
				GetCharacterMovement()->SetMovementMode(MOVE_Flying);
				bFlyingMode = true;
			}
			playerMoveMovement->bOrientRotationToMovement = false;
			FVector UpDirection = GetActorUpVector();
			FVector RightDirection = GetActorRightVector();

			FVector2D MovementVector = Value.Get<FVector2D>();

			AddMovementInput(UpDirection, MovementVector.Y);
			AddMovementInput(RightDirection, MovementVector.X);

			GEngine->AddOnScreenDebugMessage(4, 60.f, FColor::Blue, TEXT("MoveAlongWall"));
		}
	}

	//일반적인 움직임.
	else
	{
		if (bFlyingMode)
		{
			GetCharacterMovement()->SetMovementMode(initialMovementMode);
			bFlyingMode = false;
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
}*/

//컬러판정 함수
/*void ACharacter_May::GetMaterialColorAtLocation()
{
	// 현재 월드를 얻어옴
	UWorld* World = GetWorld();
	if (World)
	{
		// 플레이어 컨트롤러를 얻어옴
		APlayerController* PlayerController = World->GetFirstPlayerController();

		if (PlayerController)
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
}*/


/*void ACharacter_May::OnPlayerOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
                                     UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
                                     const FHitResult& SweepResult)
{
	if (OtherActor && OtherActor->ActorHasTag(FName("Wall")))
	{
		bWall = true;
	}
}

void ACharacter_May::OnPlayerOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
                                        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (OtherActor)
	{
		if (OtherActor->ActorHasTag(FName("Wall")))
		{
			bWall = false;
		}
	}
}*/
//SlideMode
/*void ACharacter_May::SlideMovementMode()
{
	//만약 bPlayerVisible가 켜져 있다면  
	if (bPlayerVisible)
	{
		//플레이어 메쉬 끄고
		skeletalMesh->SetVisibility(false);
		//박쥐 메쉬 ON
		slideModeMeshComp->SetVisibility(true);
		//철망 뚫고내려가게 철망 오버랩 끄기
		playerCapsuleComp->SetCollisionResponseToChannel(ECC_GameTraceChannel6, ECR_Overlap);
		playerCapsuleComp->SetCapsuleSize(42.f, 48.f, true);
		//캡슐컴프 사이즈변경
		FTransform NewRelativeTransform = playerCapsuleComp->GetRelativeTransform();
		NewRelativeTransform.AddToTranslation(FVector(0.f, 0.f, -47.f));
		playerCapsuleComp->SetRelativeTransform(NewRelativeTransform);

		//캐릭터 비지블 꺼져있다고 변경
		bPlayerVisible = false;
		bIsSlideMode = true;
	}

	//만약 꺼져 있으면
	else if (!bPlayerVisible)
	{
		//이동 속도 디폴트값으로
		currentSpeed = defaultSpeed;
		playerMoveMovement->MaxWalkSpeed = defaultSpeed;
		//플레이어 메쉬 켜고
		skeletalMesh->SetVisibility(true);
		//SkeletalMesh->원래값으로 변경
		playerCapsuleComp->SetCollisionResponseToChannels(playerOriginalCollision);

		// SetRelativeTransform을 사용하여 새로운 상대적인 변환을 적용
		playerCapsuleComp->SetCapsuleSize(42.f, 96.f, true);

		//박쥐 메쉬 ON
		slideModeMeshComp->SetVisibility(false);
		//다른팀한테 안보이는거 해제
		//물감 충전 X

		//캐릭터 보여지게 ON 
		bPlayerVisible = true;
		bIsSlideMode = false;
	}
}*/
//ClimbingMode
/*void ACharacter_May::ClimbingMode()
{
	//벽에 닿고, 슬라이드모드, 입력이 있다면
	if (bWall && bIsSlideMode && bMove)
	{
		bClimbingMode = true;
	}
	else
	{
		//씬캡쳐 카메라 방향 아래로
		sceneCapture->SetRelativeRotation(FRotator(-90, 0, 0));
	}
	//콜리전 밖으로 떨어지기 위해
	if (bMoveCompleted)
	{
		if (GetCharacterMovement()->IsFalling())
		{
			// 캐릭터를 뒤로 조금 움직임
			FVector MoveDirection = -GetActorForwardVector();
			AddMovementInput(MoveDirection, 500 * DeltaTime);
		}
	}
}*/

//컬러 추출
/*void ACharacter_May::GetMaterialColor(int sceneCaptureRotator)
{
	GEngine->AddOnScreenDebugMessage(5, 60.f, FColor::Red, TEXT("GetMaterialColor"));
	sceneCapture->SetRelativeRotation(FRotator(sceneCaptureRotator, 0, 0));
	sceneCapture->CaptureScene();

	// 렌더 타겟에서 픽셀 색상을 읽어오기 위한 변수 초기화
	TArray<FColor> ColorBuffer;
	FTextureRenderTarget2DResource* TextureResource = static_cast<FTextureRenderTarget2DResource*>(renderTarget
		->GameThread_GetRenderTargetResource());

	// 렌더 타겟에서 픽셀 색상 읽기
	TextureResource->ReadPixels(ColorBuffer);

	// 텍스처 좌표를 인덱스로 변환
	int32 PixelX = renderTarget->SizeX / 2;
	int32 PixelY = renderTarget->SizeY / 2;

	// ColorBuffer에서 픽셀 색상을 얻기
	FColor PixelColor = ColorBuffer[PixelY * renderTarget->SizeX + PixelX];

	// PixelColor를 사용하여 원하는 작업 수행
	GEngine->AddOnScreenDebugMessage(4, 60.f, FColor::Blue,
	                                 FString::Printf(TEXT("PixelColor: %s"), *PixelColor.ToString()));

	FLinearColor LinearPixelColor = PixelColor.ReinterpretAsLinear();
	if (FMath::IsNearlyEqual(LinearPixelColor.R, isMyColor.R, 0.3f) &&
		FMath::IsNearlyEqual(LinearPixelColor.G, isMyColor.G, 0.3f) &&
		FMath::IsNearlyEqual(LinearPixelColor.B, isMyColor.B, 0.3f) &&
		FMath::IsNearlyEqual(LinearPixelColor.A, isMyColor.A, 1.f))
	{
		// 두 색상이 동일
		GEngine->AddOnScreenDebugMessage(3, 60.f, FColor::Blue, TEXT("The colors are the same."));
		bMyTeamColor = true;
		// 만약 같은 팀 물감 위에 있다면 && SlideMode 실행중이면
		if (bMyTeamColor && bIsSlideMode)
		{
			
			//속도 빠르게
			playerMoveMovement->MaxWalkSpeed = speedUP;
			//물감 충전량 업
			if(paintGage > 15)
			{
				paintGage = 15;
			}
			else if (paintGage < 15)
			{
				paintGage += 1.f * DeltaTime; // 물감 충전량 증가
			}
			//+HP
		}
	}

	else
	{
		if (bIsSlideMode)
		{
			if (!bMyTeamColor)
			{
				//속도 느리게
				playerMoveMovement->MaxWalkSpeed = speedDown;
				
				if(paintGage < 0.0f)
				{
					paintGage = 0.0f;
				}
				else if (paintGage < 15)
				{
					paintGage -= 1.f* DeltaTime; // 물감 충전량 감소
				}
					//-HP 데미지 주기
				
			}
		}
		// 두 색상이 다름
		
		bClimbingMode = false;
		GEngine->AddOnScreenDebugMessage(3, 60.f, FColor::Red, TEXT("The colors are different."));
		bMyTeamColor = false;
	}
}*/

/*void ACharacter_May::StartMove()
{
	bMove = true;
	if (bMoveCompleted)
	{
		bMoveCompleted = false;
	}
}*/

/*void ACharacter_May::StopMove()
{
	bMove = false;
	bWall = false;
	if (!bMoveCompleted)
	{
		bMoveCompleted = true;
	}
	bFlyingMode = false;
	playerMoveMovement->bOrientRotationToMovement = true;
	GetCharacterMovement()->SetMovementMode(initialMovementMode);
}*/

