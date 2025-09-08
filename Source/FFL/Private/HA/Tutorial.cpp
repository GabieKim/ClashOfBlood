// Fill out your copyright notice in the Description page of Project Settings.


#include "HA/Tutorial.h"

#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"

void UTutorial::NativeConstruct()
{
	Super::NativeConstruct();
	idx = 0;
	text_tutorial->SetText(tutorialDialogue[idx]);
	img_tutorial->SetBrushFromTexture(tutorialImages[idx]);
	// img_tutorial->SetImage
	
	btn_next->OnClicked.AddDynamic(this,&UTutorial::OnClickedNext);
	btn_before->OnClicked.AddDynamic(this,&UTutorial::OnClickedBefore);
	btn_skip->OnClicked.AddDynamic(this, &UTutorial::OnClickedSkip);
}

void UTutorial::OnClickedNext()
{
	if(idx>=tutorialDialogue.Num()-1)
	{
		OnClickedSkip();
		return;
	}
	idx++;
	text_tutorial->SetText(tutorialDialogue[idx]);
	img_tutorial->SetBrushFromTexture(tutorialImages[idx]);
}

void UTutorial::OnClickedBefore()
{
	if(idx<=0) return;
	idx--;
	text_tutorial->SetText(tutorialDialogue[idx]);
	img_tutorial->SetBrushFromTexture(tutorialImages[idx]);
}

void UTutorial::OnClickedSkip()
{
	GetWorld()->GetFirstPlayerController()->SetInputMode(FInputModeGameOnly());
	GetWorld()->GetFirstPlayerController()->SetShowMouseCursor(false);
	UGameplayStatics::OpenLevel(this, newLevel);
	RemoveFromParent();
	
}