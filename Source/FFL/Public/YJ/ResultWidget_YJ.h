// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ResultWidget_YJ.generated.h"

/**
 * 
 */
UCLASS()
class FFL_API UResultWidget_YJ : public UUserWidget
{
	GENERATED_BODY()
protected:
	virtual void NativeConstruct() override;
public:	
	UPROPERTY(VisibleAnywhere, meta=(BindWidget), Category="MySettings")
	class UTextBlock* text_RedTeamValue;
	UPROPERTY(VisibleAnywhere, meta=(BindWidget), Category="MySettings")
	class UTextBlock* text_BlueTeamValue;
	
	UPROPERTY(VisibleAnywhere, meta=(BindWidget), Category="MySettings")
	class UProgressBar* PB_RedTeam;
	UPROPERTY(VisibleAnywhere, meta=(BindWidget), Category="MySettings")
	class UProgressBar* PB_BlueTeam; 
	
};
