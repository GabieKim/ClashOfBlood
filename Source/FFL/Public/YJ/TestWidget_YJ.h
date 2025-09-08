// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TestWidget_YJ.generated.h"

/**
 * 
 */
UCLASS()
class FFL_API UTestWidget_YJ : public UUserWidget
{
	GENERATED_BODY()
public:	
	UPROPERTY(VisibleAnywhere, meta = (BindWidget), Category = "MySettings")
	class UTextBlock* text_Timer;
};
