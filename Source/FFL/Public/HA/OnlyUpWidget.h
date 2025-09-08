// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "OnlyUpGameState.h"
#include "Blueprint/UserWidget.h"
#include "OnlyUpWidget.generated.h"

/**
 * 
 */
UCLASS()
class FFL_API UOnlyUpWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	AOnlyUpGameState* gs;

public:

	UPROPERTY(VisibleAnywhere,BlueprintReadWrite, meta=(BindWidget), Category="MySettings")
	class UTextBlock* text_Time;

	UPROPERTY(VisibleAnywhere,BlueprintReadWrite, meta=(BindWidget), Category="MySettings")
	class UBorder* border_Start;

	UPROPERTY(VisibleAnywhere,BlueprintReadWrite, meta=(BindWidget), Category="MySettings")
	class UBorder* border_Fail;

	UPROPERTY(VisibleAnywhere,BlueprintReadWrite, meta=(BindWidget), Category="MySettings")
	class UBorder* border_Success;

	UPROPERTY(VisibleAnywhere, meta=(BindWidgetAnim), Transient, Category = "MySettings")
	class UWidgetAnimation* StartAnim;

	UPROPERTY(VisibleAnywhere, meta=(BindWidgetAnim), Transient, Category = "MySettings")
	class UWidgetAnimation* FailAnim;

	UPROPERTY(VisibleAnywhere, meta=(BindWidgetAnim), Transient, Category = "MySettings")
	class UWidgetAnimation* SuccessAnim;
	
	UFUNCTION()
	void ShowNotice(EOnlyUpProgress game);
};
