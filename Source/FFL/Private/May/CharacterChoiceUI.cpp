// Fill out your copyright notice in the Description page of Project Settings.


#include "May/CharacterChoiceUI.h"
#include "Master/MGameInstance.h"
#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"
#include "Components/TextBlock.h"

void UCharacterChoiceUI::NativeConstruct()
{
	Super::NativeConstruct();

	gi = GetGameInstance<UMGameInstance>();
	
	//Bind
	btn_Nos->OnClicked.AddDynamic(this,&UCharacterChoiceUI::OnClickedNosButton);
	btn_Witch->OnClicked.AddDynamic(this,&UCharacterChoiceUI::OnClickedWitchButton);
	btn_Choice->OnClicked.AddDynamic(this,&UCharacterChoiceUI::OnClickedChoiceButton);
}

void UCharacterChoiceUI::OnClickedNosButton()
{
	//플레이어 메쉬 노스로 인스턴스에 저장?
	SelectCharacter(0);
	//인스턴스에서 그럼 로비에서 시작할 때 넣어줘야 하눈건가
}

void UCharacterChoiceUI::OnClickedWitchButton()
{
	//플레이어 메쉬 위치로 인스턴스에 저장?
	SelectCharacter(1);

}


void UCharacterChoiceUI::OnClickedChoiceButton()
{
	//로비로 레벨 이동
	UGameplayStatics::OpenLevel(this, newLevel);
	
}

void UCharacterChoiceUI::SelectCharacter(int32 CharacterIndex)
{
	if(gi == UGameplayStatics::GetGameInstance(this))
	{
		UMGameInstance* Mygi = Cast<UMGameInstance>(gi);
		if(Mygi)
		{
			Mygi->SelectedCharacter = CharacterIndex;
		}
	}
}
