// Fill out your copyright notice in the Description page of Project Settings.


#include "SR/weapon3DSr.h"
#include "Blueprint/UserWidget.h"
#include "Components/Image.h"
#include "Master/MGameInstance.h"

void Uweapon3DSr::NativeConstruct()
{
	Super::NativeConstruct();
	
	GI = GetGameInstance<UMGameInstance>();

	//InitVisibility(); -> 제대로 작동 안해서 BP로 작업 0320
}

void Uweapon3DSr::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
}

void Uweapon3DSr::InitVisibility()
{
	GI = Cast<UMGameInstance>(GI);

	if (GI != nullptr)
	{
		UE_LOG(LogTemp,Warning, TEXT("GI != nullptr"));
			
		if(GI->bIsWitchCpp)
		{
			UE_LOG(LogTemp,Warning, TEXT("Witch"));
			Img_Idle->SetVisibility(ESlateVisibility::Visible);
	
			Img_0->SetVisibility(ESlateVisibility::Hidden);
			Img_1->SetVisibility(ESlateVisibility::Hidden);
			Img_2->SetVisibility(ESlateVisibility::Hidden);

			Img_NosIdle->SetVisibility(ESlateVisibility::Hidden);	
			Img_NosPistol->SetVisibility(ESlateVisibility::Hidden);
			Img_NosRolling->SetVisibility(ESlateVisibility::Hidden);
		}
		else if(GI->bIsNosCpp)
		{
			UE_LOG(LogTemp,Warning, TEXT("Nos"));
			Img_NosIdle->SetVisibility(ESlateVisibility::Visible);
	
			Img_Idle->SetVisibility(ESlateVisibility::Hidden);
			Img_0->SetVisibility(ESlateVisibility::Hidden);
			Img_1->SetVisibility(ESlateVisibility::Hidden);
			Img_2->SetVisibility(ESlateVisibility::Hidden);

			Img_NosIdle->SetVisibility(ESlateVisibility::Hidden);	
			Img_NosPistol->SetVisibility(ESlateVisibility::Hidden);
			Img_NosRolling->SetVisibility(ESlateVisibility::Hidden);
		}
	}	
}

