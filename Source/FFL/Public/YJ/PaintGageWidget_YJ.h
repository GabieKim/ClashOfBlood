// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PaintGageWidget_YJ.generated.h"

/**
 * 
 */
UCLASS()
class FFL_API UPaintGageWidget_YJ : public UUserWidget
{
	GENERATED_BODY()
protected:
	virtual void NativeConstruct() override;
public:	
	UPROPERTY(VisibleAnywhere, meta=(BindWidget), Category="MySettings")
	class UProgressBar* pb_paintGage;

	UPROPERTY(VisibleAnywhere, meta = (BindWidget), Category = "MySettings")
	class UTextBlock* text_PaintLack;
	
};
