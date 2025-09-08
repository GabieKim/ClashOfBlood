// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Master/MasterInterface.h"
#include "SelectTotalSr.generated.h"

/**
 * 
 */

UCLASS()
class FFL_API USelectTotalSr : public UUserWidget, public IMasterInterface
{
	GENERATED_BODY()	

protected:
	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;


public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MySetting")
	class AWeaponPopupSr* OwnerActor;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MySetting")
	class AFFLCharacter* MasterCharacter;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MySetting")
	class APlayerStateMaster* PlayerStateMaster;


public:
	/* Widget */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (BindWidget), Category = "Widget")
	class UWidgetSwitcher* WidgetSwitcher;

	UPROPERTY(BlueprintReadWrite, Category = "Widget")
	TSubclassOf<class UWeaponWidget_Sr> WeaponTotalWidget;
	UPROPERTY(BlueprintReadWrite, Category = "Widget")
	UWeaponWidget_Sr* WeaponTotalWidgetUI;

	UPROPERTY(BlueprintReadWrite, Category = "Widget")
	TSubclassOf<class UCharacterChoiceSr> CharacterChoiceWidget;
	UPROPERTY(BlueprintReadWrite, Category = "Widget")
	UCharacterChoiceSr* CharacterChoiceWidgetUI;

public:
	UFUNCTION(BlueprintCallable)
	void Init();

	UFUNCTION(BlueprintCallable)
	void InitVisibility();

	UFUNCTION(BlueprintCallable)
	void CreateWeaponTotalWidget();

	UFUNCTION(BlueprintCallable)
	void AfterSelectCharacterVisibility();

public:
	/* InterFace Function */
	virtual void OnClickedSelectButton() override;
};
