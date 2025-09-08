// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CharacterChoiceUI.generated.h"

/**
 * 
 */
UCLASS()
class FFL_API UCharacterChoiceUI : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;

public:
	/**
	 * 
	 */
	UPROPERTY(VisibleAnywhere, meta=(BindWidget),Category="MySettings")
	class UButton* btn_Nos;

	UPROPERTY(VisibleAnywhere, meta=(BindWidget),Category="MySettings")
	class UButton* btn_Witch;
	
	UPROPERTY(VisibleAnywhere, meta=(BindWidget),Category="MySettings")
	class UButton* btn_Choice;

	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "MySetting")
	class UTextBlock* text_Choice;


	UFUNCTION()
	void OnClickedNosButton();

	UFUNCTION()
	void OnClickedWitchButton();

	UFUNCTION()
	void OnClickedChoiceButton();

	UFUNCTION(BlueprintCallable, Category = "Character")
	void SelectCharacter(int32 CharacterIndex);
	
	UPROPERTY(EditAnywhere, meta=(AllowPrivateAccess), Category="MySettings")
	FName newLevel;
	
private:
	class UMGameInstance* gi;

};
