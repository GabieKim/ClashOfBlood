// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "LoginWidget.generated.h"

/**
 * 
 */
UCLASS()
class FFL_API ULoginWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	
public:

	UPROPERTY(VisibleAnywhere, meta=(BindWidget), Category="MySettings")
	class UEditableText* eText_nickName;

	UPROPERTY(VisibleAnywhere, meta=(BindWidget), Category="MySettings")
	class UButton* btn_setNickname;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta=(BindWidget), Category="MySettings")
	class UCheckBox* cb_SetMuteLow;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta=(BindWidget), Category="MySettings")
    class UCheckBox* cb_gameFast;

	UPROPERTY(VisibleAnywhere, meta=(BindWidget), Category="MySettings")
	class UTextBlock* text_gamestart;

	UPROPERTY(EditAnywhere, Category="Start Message")
	TArray<FText> messages;
	
	UPROPERTY(BlueprintReadOnly)
	class UMGameInstance* gi;

private:
	UPROPERTY(EditAnywhere, meta=(AllowPrivateAccess), Category="MySettings")
	FName newLevel;
	
	UFUNCTION(BlueprintCallable)
	void OnClickedNickBtn();

	UFUNCTION(BlueprintCallable)
	void OnCheckedBox(bool bIsTrue);

	bool toGameFast;
	
};
