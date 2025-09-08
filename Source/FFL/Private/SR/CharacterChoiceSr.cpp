// Fill out your copyright notice in the Description page of Project Settings.


#include "SR/CharacterChoiceSr.h"

#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Components/Widget.h"
#include "Components/VerticalBox.h"
#include "Components/WidgetSwitcher.h"

#include "Master/MGameInstance.h"
#include "../FFLCharacter.h"

#include "SR/SelectTotalSr.h"

#include "Kismet/GameplayStatics.h"
#include "SR/WeaponPopupSr.h"

void UCharacterChoiceSr::NativeConstruct()
{
	Super::NativeConstruct();

	GI = GetGameInstance<UMGameInstance>();

	if (!MasterCharacter) MasterCharacter = GetOwningPlayerPawn<AFFLCharacter>();
	if (!Pc) Pc = GetWorld()->GetFirstPlayerController();
	
	/*Button Bind To Function*/
	Btn_Witch->OnClicked.AddDynamic(this, &UCharacterChoiceSr::OnClickedWitchButton);
	Btn_Nosferatu->OnClicked.AddDynamic(this, &UCharacterChoiceSr::OnClickedNosButton);

	Btn_Select->OnClicked.AddDynamic(this, &UCharacterChoiceSr::OnclickedSelectButton);	
	Btn_Cancel->OnClicked.AddDynamic(this, &UCharacterChoiceSr::OnclickedCancleButton);
	
	InitVisibility();
}

void UCharacterChoiceSr::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
}

void UCharacterChoiceSr::InitVisibility()
{
	/* Hidden Image */
	Img_Nos3DIdle->SetVisibility(ESlateVisibility::Hidden);
	Img_Witch3DIdle->SetVisibility(ESlateVisibility::Hidden);

	/* Hidden Btn */
	Btn_Select->SetVisibility(ESlateVisibility::Hidden);
	Btn_Cancel->SetVisibility(ESlateVisibility::Hidden);

	/* Hidden ETC */
	VBox_Animation->SetVisibility(ESlateVisibility::Hidden);
	VBox_Custom->SetVisibility(ESlateVisibility::Hidden);

}

void UCharacterChoiceSr::SelectSkeletalMesh(FString SelectedItem)
{
	if (GI)
	{
		if (SelectedItem.Contains(FString("SK_voodoo"))) // Contains는 포함하고 있다
		{
			GI->SkeletalMeshNum = 0;
		}
		else if (SelectedItem.Contains(FString("SK_witch_doll"))) // 매희상 꺼 아님-> 베타 때 수정
		{
			GI->SkeletalMeshNum = 1;
		}
		else if (SelectedItem.Contains(FString("SK_witch_doll_old"))) // 매희상 꺼 아님-> 베타 때 수정
		{
			GI->SkeletalMeshNum = 2;
		}
		else if (SelectedItem.Contains(FString("Nos_02_Nomal"))) // 노스 사람 ->매희상 껀데 IK_Rig으로 추가 수정 필요.. 베타 때 수정 예정
		{
			GI->SkeletalMeshNum = 3;
		}
		else if (SelectedItem.Contains(FString("SK_Nosferatu_doll"))) // 노스 뱀파이이어 매희상 꺼 아님->  베타 때 수정
		{
			GI->SkeletalMeshNum = 4;
		}

		//UE_LOG(LogTemp, Warning, TEXT("User Selected Mesh: %s"), *SelectedItem);
	}
}

void UCharacterChoiceSr::OnClickedWitchButton()
{
	bIsWitchCpp = true;
	bIsNosCpp = false;

	GI->bIsWitchCpp = true;
	GI->bIsNosCpp = false;

	Show3DImage();
}

void UCharacterChoiceSr::OnClickedNosButton()
{
	bIsWitchCpp = false;
	bIsNosCpp = true;

	GI->bIsWitchCpp = false;
	GI->bIsNosCpp = true;
	
	Show3DImage();
}

void UCharacterChoiceSr::Show3DImage()
{
	Btn_Select->SetVisibility(ESlateVisibility::Visible);
	Btn_Cancel->SetVisibility(ESlateVisibility::Visible);

	Txt_Info->SetVisibility(ESlateVisibility::Hidden);
	Img_Voodoo3DIdle->SetVisibility(ESlateVisibility::Hidden);

	if (bIsWitchCpp)
	{
		Img_Witch3DIdle->SetVisibility(ESlateVisibility::Visible);
		Img_Nos3DIdle->SetVisibility(ESlateVisibility::Hidden);
	}
	else if(bIsNosCpp)
	{
		Img_Witch3DIdle->SetVisibility(ESlateVisibility::Hidden);
		Img_Nos3DIdle->SetVisibility(ESlateVisibility::Visible);
	}

	//VBox_Custom->SetVisibility(ESlateVisibility::Visible);
	//VBox_Animation->SetVisibility(ESlateVisibility::Visible);
}

void UCharacterChoiceSr::OnclickedSelectButton()
{	
	GI = Cast<UMGameInstance>(GI);

	if (GI != nullptr)
	{
		AFFLCharacter* Player = Cast<AFFLCharacter>(GetOwningPlayerPawn());

		if (Player)
		{
			if (bIsWitchCpp) GI->SetSkeletalMeshToWitch(Player);
			else GI->SetSkeletalMeshToNos(Player);

			Player->UpdateGameInstanceToMasterCharacter(GI->SkeletalMeshNum, GI->AnimNum, GI->ScaleX, GI->ScaleY, GI->ScaleZ, GI->WeaponIndex);

			WS_Choice->SetActiveWidgetIndex(1);		
		}
	}	
}

void UCharacterChoiceSr::OnclickedCancleButton()
{
	if (bIsWitchCpp || bIsNosCpp)
	{
		Img_Witch3DIdle->SetVisibility(ESlateVisibility::Hidden);
		Img_Nos3DIdle->SetVisibility(ESlateVisibility::Hidden);
	}
	
	bIsVoodooCpp = true;
	
	bIsWitchCpp = false;
	bIsNosCpp = false;

	if(bIsVoodooCpp)
	{
		Img_Voodoo3DIdle->SetVisibility(ESlateVisibility::Visible);
		Txt_Info->SetVisibility(ESlateVisibility::Visible);
	}
}

void UCharacterChoiceSr::OnclickedLogoButton()
{
	RemoveFromParent();
	OwnerActor->CancelAction();
}








