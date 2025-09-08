// Fill out your copyright notice in the Description page of Project Settings.


#include "SR/SelectTotalSr.h"
#include "SR/CharacterChoiceSr.h"
#include "SR/WeaponWidget_Sr.h"

#include "SR/WeaponPopupSr.h"

#include "Components/WidgetSwitcher.h"

#include "../FFLCharacter.h"
#include "Master/PlayerStateMaster.h"
#include "Master/PlayerController_Master.h"

#include "Kismet/GameplayStatics.h"
#include "Blueprint/UserWidget.h"


void USelectTotalSr::NativeConstruct()
{
	Super::NativeConstruct();

	if (MasterCharacter && PlayerStateMaster)
	{
		Init();
		InitVisibility();		
	}
}

void USelectTotalSr::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
}

void USelectTotalSr::Init()
{
	if (MasterCharacter)
	{
		MasterCharacter->PlayerStateMaster = PlayerStateMaster;
		MasterCharacter->SelectTotalWidget = this;
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("USelectTotalSr_Init :: MasterCharacter == nullptr"));
	}	
}

void USelectTotalSr::InitVisibility()
{
	WidgetSwitcher->SetActiveWidgetIndex(1);
	WeaponTotalWidgetUI->SetVisibility(ESlateVisibility::Hidden);
}

void USelectTotalSr::CreateWeaponTotalWidget()
{
	if (MasterCharacter && WeaponTotalWidgetUI)
	{
		WeaponTotalWidgetUI = CreateWidget<UWeaponWidget_Sr>(GetWorld());

		if (WeaponTotalWidgetUI)
		{
			WeaponTotalWidgetUI->AddToViewport();
		}
	}

	/*APlayerController* MyPlayerController = UGameplayStatics::GetPlayerController(this, 0);
	MyPlayerController->SetViewTargetWithBlend(this, 1.f);
	MyPlayerController->SetInputMode(FInputModeUIOnly());

	MyPlayerController->SetShowMouseCursor(true);*/
}

void USelectTotalSr::AfterSelectCharacterVisibility()
{
	CharacterChoiceWidgetUI->SetVisibility(ESlateVisibility::Hidden);	
	WidgetSwitcher->SetActiveWidgetIndex(2);

}

void USelectTotalSr::OnClickedSelectButton()
{
	AfterSelectCharacterVisibility();
	CreateWeaponTotalWidget();
}
