// Fill out your copyright notice in the Description page of Project Settings.


#include "YJ/Paintable_YJ.h"
#include "Components/SceneCaptureComponent2D.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SceneComponent.h"
#include "Engine/Canvas.h"
#include "Kismet/KismetRenderingLibrary.h"


// Sets default values
APaintable_YJ::APaintable_YJ()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	sceneComponent =CreateDefaultSubobject<USceneComponent>(TEXT("USceneComponent"));
	SetRootComponent(sceneComponent);
	
	staticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	staticMesh->SetupAttachment(RootComponent);
	
	sceneCaptureComponent2D = CreateDefaultSubobject<USceneCaptureComponent2D>(TEXT("sceneCaptureComponent2D"));
	sceneCaptureComponent2D->SetupAttachment(RootComponent);
	sceneCaptureComponent2D->SetRelativeRotation(FRotator(-90,-90,0));
}

// Called when the game starts or when spawned
void APaintable_YJ::BeginPlay()
{
	Super::BeginPlay();
	CRT_DamageMask = UKismetRenderingLibrary::CreateRenderTarget2D(GetWorld(),1024,1024,RTF_RGBA32f);
	UKismetRenderingLibrary::ClearRenderTarget2D(GetWorld(),CRT_DamageMask,FLinearColor(0,0,0,1));
	Unwrap();
}

// Called every frame
void APaintable_YJ::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void APaintable_YJ::Unwrap()
{
	CRT_UnWrap = UKismetRenderingLibrary::CreateRenderTarget2D(GetWorld(),2048,2048,RTF_RGBA32f);
	sceneCaptureComponent2D->SetWorldRotation(FRotator(-90,-90,0));
	
	sceneCaptureComponent2D->TextureTarget = CRT_UnWrap;
	sceneCaptureComponent2D->ShowOnlyComponent(staticMesh);

	//UMaterialInterface* originMat = staticMesh->GetMaterial(0);
	// 여러개의 material 에 색칠을 하려면 하나만 가져오는게 아니라 기존의 모든 material 을가져오기
	for (int i=0 ; i <=staticMesh->GetMaterials().Num() ; i++)
	{
		originMatArray.Add(staticMesh->GetMaterial(i));
		TempMatArray.Add(UMaterialInstanceDynamic::Create(originMatArray[i],this));
	}
	
	//MI_OriginMesh = UMaterialInstanceDynamic::Create(originMat,this);
	
	staticMesh->SetMaterial(0,M_Unwrap);
	
	sceneCaptureComponent2D->CaptureScene();

	// CRT_UnWrap 에 펼친 UV 를 담음
	
	for (int i=0 ; i <originMatArray.Num() ; i++)
	{
		staticMesh->SetMaterial(i,TempMatArray[i]);
		TempMatArray[i]->SetTextureParameterValue(FName(TEXT("DamageTexture")),CRT_DamageMask);
	}
	//
	//MI_OriginMesh->SetTextureParameterValue(FName(TEXT("DamageTexture")),CRT_DamageMask);

	
	MI_PaintTexture = UMaterialInstanceDynamic::Create(M_PaintTexture,this);

	MI_PaintTexture->SetTextureParameterValue(FName(TEXT("UnWrap")),CRT_UnWrap);

	UKismetRenderingLibrary::DrawMaterialToRenderTarget(GetWorld(),CRT_DamageMask,MI_PaintTexture);
}

void APaintable_YJ::BePainted(bool isTeamRed, FVector2D DrawLocation)
{
	//UE_LOG(LogTemp, Warning, TEXT("%s(%d) : press Fire"), *FString(__FUNCTION__), __LINE__);
	UMaterialInterface* brushTexture;
	FVector2D brushLocation;

	//캐릭터의 team이 어떤지에 따라서 적용하는 brsuh를 다르게 하기 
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


