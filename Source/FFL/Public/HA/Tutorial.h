// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/Image.h"
#include "Tutorial.generated.h"

/**
 * 
 */
UCLASS()
class FFL_API UTutorial : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dialogue")
	TArray<FText> tutorialDialogue;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dialogue")
	TArray<UTexture2D*> tutorialImages;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "MySetting")
	class UTextBlock* text_tutorial;

	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "MySetting")
	class UImage* img_tutorial;

	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "MySetting")
	class UButton* btn_next;

	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "MySetting")
	class UButton* btn_before;

	UPROPERTY( EditAnywhere, meta = (BindWidget), Category = "MySetting")
	class UButton* btn_skip;

	UPROPERTY(EditAnywhere, Category = "MySettings")
	FName newLevel;
	
	int32 idx = 0;
	
	UFUNCTION(BlueprintCallable)
	void OnClickedNext();

	UFUNCTION()
	void OnClickedBefore();

	UFUNCTION()
	void OnClickedSkip();

	
};
