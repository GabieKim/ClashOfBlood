// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CharacterChoiceSr.generated.h"

/**
 * 
 */
UCLASS()
class FFL_API UCharacterChoiceSr : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
	
public:
	/* Button */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (BindWidget), Category = "Button")
	  class UButton* Btn_LogoAndBack;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (BindWidget), Category = "Button")
	class UButton* Btn_Select;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (BindWidget), Category = "Button")
	class UButton* Btn_Cancel;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (BindWidget), Category = "Button")
	class UButton* Btn_Witch;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (BindWidget), Category = "Button")
	class UButton* Btn_Nosferatu;


	/* Image */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (BindWidget), Category = "Image")
	class UImage* Img_Character0;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (BindWidget), Category = "Image")
	class UImage* Img_Character1;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (BindWidget), Category = "Image")
	class UImage* Img_Voodoo3DIdle;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (BindWidget), Category = "Image")
	class UImage* Img_Witch3DIdle;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (BindWidget), Category = "Image")
	class UImage* Img_Nos3DIdle;


	/* TextBlock */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (BindWidget), Category = "Text")
	class UTextBlock* Txt_Info;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (BindWidget), Category = "Text")
	class UTextBlock* Txt_CharacterName0;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (BindWidget), Category = "Text")
	class UTextBlock* Txt_CharacterName1;

	/* ETC */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (BindWidget), Category = "ETC")
	class UVerticalBox* VBox_Animation;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (BindWidget), Category = "ETC")
	class UVerticalBox* VBox_Custom;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (BindWidget), Category = "ETC")
	class UWidgetSwitcher* WS_Choice;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MySetting")
	class AWeaponPopupSr* OwnerActor;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MySetting")
	class AFFLCharacter* MasterCharacter;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MySetting")
	class APlayerStateMaster* PlayerStateMaster;
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "MySettings")
	class UMGameInstance* GI;
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "MySettings")
	class APlayerController* Pc;
	
public:
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "MySettings")
	bool bIsWitchCpp;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "MySettings")
	bool bIsNosCpp;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "MySettings")
	bool bIsVoodooCpp;
	
public:
	UFUNCTION(BlueprintCallable)
	void InitVisibility();
	UFUNCTION(BlueprintCallable)
	void SelectSkeletalMesh(FString SelectedItem);
	UFUNCTION(BlueprintCallable)
	void OnClickedWitchButton();
	UFUNCTION(BlueprintCallable)
	void OnClickedNosButton();
	UFUNCTION(BlueprintCallable)
	void Show3DImage();
	UFUNCTION(BlueprintCallable)
	void OnclickedSelectButton();
	UFUNCTION(BlueprintCallable)
	void OnclickedCancleButton();
	UFUNCTION(BlueprintCallable)
	void OnclickedLogoButton();

public:
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "MySetting")
	class UCharacterChoiceSr* MyWidget;
};
