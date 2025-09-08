// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "NewTutorialWidget.generated.h"

/**
 * 
 */
UCLASS()
class FFL_API UNewTutorialWidget : public UUserWidget
{
	GENERATED_BODY()

	virtual void NativeConstruct() override;
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dialogue")
	TArray<FText> tutorialDialogue;

	UPROPERTY(BlueprintReadWrite)
	int32 dialogNum;

	UPROPERTY(BlueprintReadWrite)
	class AFFLCharacter* tutorialPlayer;

	UPROPERTY(BlueprintReadWrite)
	class APlayerController_Master* tutorialController;

	UPROPERTY(BlueprintReadWrite)
	class AMainGameStateBase_Master* tutorialGM;
	
	UFUNCTION(BlueprintCallable)
	void SetMessage();
};
