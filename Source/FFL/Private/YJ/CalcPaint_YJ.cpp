// Fill out your copyright notice in the Description page of Project Settings.


#include "YJ/CalcPaint_YJ.h"


#include "EngineUtils.h"
#include "Components/SceneCaptureComponent2D.h"
#include "TextureResource.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "Engine/TextureRenderTarget2D.h"
#include "FFL/FFLCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "Master/PlayerController_Master.h"
#include "Templates/SubclassOf.h"
#include "YJ/HUD_YJ.h"
#include "YJ/PlayerController_YJ.h"
#include "YJ/ResultWidget_YJ.h"


// Sets default values
ACalcPaint_YJ::ACalcPaint_YJ()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	sceneComponent =CreateDefaultSubobject<USceneComponent>(TEXT("USceneComponent"));
	SetRootComponent(sceneComponent);
	sceneCaptureComponent2D = CreateDefaultSubobject<USceneCaptureComponent2D>(TEXT("sceneCaptureComponent2D"));
	sceneCaptureComponent2D->SetupAttachment(RootComponent);
}

// Called when the game starts or when spawned
void ACalcPaint_YJ::BeginPlay()
{
	Super::BeginPlay();
	sceneCaptureComponent2D->TextureTarget = calcRenderTarget;

	//sceneCaptureComponent2D �� �÷��̾���� ������ �ʵ��� �����ϱ�
	for (TActorIterator<AFFLCharacter> player(GetWorld()); player; ++player)
	{
		sceneCaptureComponent2D->HideActorComponents(*player,true);
	}
	pc = Cast<APlayerController_YJ>(UGameplayStatics::GetPlayerController(GetWorld(),0));
	APlayerController_Master* pcM = Cast<APlayerController_Master>(UGameplayStatics::GetPlayerController(GetWorld(),0));
	
	if(pc)
	{
		hUD_YJ = Cast<AHUD_YJ>(pc->GetHUD());
		if(hUD_YJ)
		{
			resultWidget =hUD_YJ->resultUI;
			if(resultWidget)
			{
				resultWidget->text_RedTeamValue->SetText(FText::AsNumber(RedTeamRate));
				resultWidget->text_BlueTeamValue->SetText(FText::AsNumber(BlueTeamRate));
			}
		}
	}
	if(pcM)
	{
		hUD_YJ = Cast<AHUD_YJ>(pcM->GetHUD());
		if(hUD_YJ)
		{
			resultWidget =hUD_YJ->resultUI;
			if(resultWidget)
			{
				resultWidget->text_RedTeamValue->SetText(FText::AsNumber(RedTeamRate));
				resultWidget->text_BlueTeamValue->SetText(FText::AsNumber(BlueTeamRate));
			}
		}
	}
	
	hUD_YJ->onCalcPaintDele.AddDynamic(this,&ACalcPaint_YJ::CalcTexture);
	hUD_YJ->onCaptureDele.AddDynamic(this,&ACalcPaint_YJ::Capture);
}

// Called every frame
void ACalcPaint_YJ::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if(startBTeamLerp)
	{
		UpdateBteamInfo(DeltaTime);
		
		if(resultWidget->PB_BlueTeam->GetPercent()==BlueTeamRate)
		{
			startBTeamLerp=false;
		}
	}
	if(startRTeamLerp)
	{
		UpdateRteamInfo(DeltaTime);
		
		if(resultWidget->PB_RedTeam->GetPercent()==RedTeamRate)
		{
			startRTeamLerp=false;
		}
	}
	
}

void ACalcPaint_YJ::CalcTexture()
{
	// ī�޶�� ĸó�� �Ѵ�
	sceneCaptureComponent2D->CaptureScene();

	FTextureRenderTarget2DResource*  TextureResource = (FTextureRenderTarget2DResource*)calcRenderTarget->GetResource();
	TArray<FFloat16Color> ColorBuffer16;
	
	TArray<FLinearColor> ColorBufferLinearColors;
	
	if(TextureResource->ReadLinearColorPixels(ColorBufferLinearColors))
	{
		UE_LOG(LogTemp, Warning, TEXT("ReadLinearColorPixels success"));
		
		int redTeamcoverageNum = 0;
		int blueTeamcoverageNum = 0;
		
		for (int i =0; i < ColorBufferLinearColors.Num(); i++)
		{
			FLinearColor temp = ColorBufferLinearColors[i];
			
			if(FMath::IsNearlyEqual(temp.R, RedColor.R, 0.3f) &&
		FMath::IsNearlyEqual(temp.G, RedColor.G, 0.3f) &&
		FMath::IsNearlyEqual(temp.B, RedColor.B, 0.3f))
			{
				redTeamcoverageNum++;
			}
			if(FMath::IsNearlyEqual(temp.R, BlueColor.R, 0.3f) &&
		FMath::IsNearlyEqual(temp.G, BlueColor.G, 0.3f) &&
		FMath::IsNearlyEqual(temp.B, BlueColor.B, 0.3f))
			{
				blueTeamcoverageNum++;
			}
		}
		float total = redTeamcoverageNum + blueTeamcoverageNum;
		//RedTeamRate = (float)redTeamcoverageNum / ColorBufferLinearColors.Num();
		RedTeamRate = (float)redTeamcoverageNum / total;
		//BlueTeamRate = (float)blueTeamcoverageNum / ColorBufferLinearColors.Num();
		BlueTeamRate = (float)blueTeamcoverageNum / total;
		
		
		//FString text_RedTeamValue = FString::Printf( TEXT("%f:%"),RedTeamRate);
		//resultWidget->text_RedTeamValue->SetText(FText::FromString(text_RedTeamValue));
			
		//resultWidget->text_RedTeamValue->SetText(FText::AsNumber(RedTeamRate));
		
		//resultWidget->text_BlueTeamValue->SetText(FText::AsNumber(BlueTeamRate));
		
		/*GEngine->AddOnScreenDebugMessage(1, 60.f, FColor::Red, FString::Printf(TEXT("RedTeamRate: %f"),RedTeamRate));
		
		GEngine->AddOnScreenDebugMessage(2, 60.f, FColor::Blue, FString::Printf(TEXT("BlueTeamRate: %f"),BlueTeamRate));*/
		//resultWidget->PB_BlueTeam->SetPercent(BlueTeamRate);
		//resultWidget->PB_RedTeam->SetPercent(RedTeamRate);
		startBTeamLerp=true;
		startRTeamLerp=true;

		//�̱��� ������ �����ϱ�
		WinnerTeamIsRed();
	}

	/*// ReadFloat16Pixels ������� �÷��б�
	if (TextureResource->ReadFloat16Pixels(ColorBuffer16))
	{
		UE_LOG(LogTemp, Warning, TEXT("ReadFloat16Pixels success"));
		
		int redTeamcoverageNum = 0;
		int blueTeamcoverageNum = 0;

		for (int i = 0; i < ColorBuffer16.Num(); i++)
		{
			FFloat16 r = ColorBuffer16[i].R;
			FFloat16 g = ColorBuffer16[i].G;
			if (r > 0.95 && g<0.5)
			{
				redTeamcoverageNum++;
			}
			if (g > 0.8)
			{
				blueTeamcoverageNum++;
			}
		}
		
		float total = redTeamcoverageNum + blueTeamcoverageNum;
		RedTeamRate = (float)redTeamcoverageNum / ColorBuffer16.Num();
		//RedTeamRate = (float)redTeamcoverageNum / total;
		BlueTeamRate = (float)blueTeamcoverageNum / ColorBuffer16.Num();
		//BlueTeamRate = (float)blueTeamcoverageNum / total;
		
		resultWidget->text_RedTeamValue->SetText(FText::AsNumber(RedTeamRate*100));
		resultWidget->text_BlueTeamValue->SetText(FText::AsNumber(BlueTeamRate*100));
		/*GEngine->AddOnScreenDebugMessage(1, 60.f, FColor::Red, FString::Printf(TEXT("RedTeamRate: %f"),RedTeamRate));
		
		GEngine->AddOnScreenDebugMessage(2, 60.f, FColor::Blue, FString::Printf(TEXT("BlueTeamRate: %f"),BlueTeamRate));#1#
		//resultWidget->PB_BlueTeam->SetPercent(BlueTeamRate);
		//resultWidget->PB_RedTeam->SetPercent(RedTeamRate);
		startBTeamLerp=true;
		startRTeamLerp=true;

		//�̱��� ������ �����ϱ�
		WinnerTeamIsRed();
		
	}*/
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("ReadFloat16Pixels fails"));
	}
}

void ACalcPaint_YJ::UpdateRteamInfo(float DeltaTime)
{
	float red = FMath::FInterpTo(resultWidget->PB_RedTeam->GetPercent(),RedTeamRate,DeltaTime,1);
	resultWidget->PB_RedTeam->SetPercent(red);
	
	float redRate = FMath::FInterpTo(FCString::Atof(*resultWidget->text_RedTeamValue->GetText().ToString()),RedTeamRate*100,DeltaTime,1);

	redRate = round(redRate*10)/10.0f;
	
	resultWidget->text_RedTeamValue->SetText(FText::AsNumber(redRate));
	
}

void ACalcPaint_YJ::UpdateBteamInfo(float DeltaTime)
{
	float blue = FMath::FInterpTo(resultWidget->PB_BlueTeam->GetPercent(),BlueTeamRate,DeltaTime,1);
	
	resultWidget->PB_BlueTeam->SetPercent(blue);

	float blueRate = FMath::FInterpTo(FCString::Atof(*resultWidget->text_BlueTeamValue->GetText().ToString()),
	BlueTeamRate*100,DeltaTime,1);

	blueRate = round(blueRate*10)/10.0f;
	
	resultWidget->text_BlueTeamValue->SetText(FText::AsNumber(blueRate));
	FString blueRate_ = resultWidget->text_BlueTeamValue->GetText().ToString();
	
}

bool ACalcPaint_YJ::WinnerTeamIsRed()
{
	if(RedTeamRate>BlueTeamRate)
	{
		return true;
	}
	else
	{
		return false;
	}
}

void ACalcPaint_YJ::Capture()
{
	sceneCaptureComponent2D->CaptureScene();
}


