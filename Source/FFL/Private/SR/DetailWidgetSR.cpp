// Fill out your copyright notice in the Description page of Project Settings.


#include "SR/DetailWidgetSR.h"
#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"

#include "Master/MGameInstance.h"
#include "../FFLCharacter.h"

void UDetailWidgetSR::NativeConstruct()
{
	Super::NativeConstruct();

	GI = GetGameInstance<UMGameInstance>();

	/* Button Bind To Function */
	Btn_Select->OnClicked.AddDynamic(this, &UDetailWidgetSR::OnclickedSelectButton);	
}

void UDetailWidgetSR::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
}

void UDetailWidgetSR::OnclickedSelectButton()
{
	GI = Cast<UMGameInstance>(GI);

	if (GI != nullptr)
	{
		AFFLCharacter* Player = Cast<AFFLCharacter>(GetOwningPlayerPawn());
		if (Player)
		{	
			Player->SpawnWeaponMaster(GI->WeaponName);
		}
	}
}
