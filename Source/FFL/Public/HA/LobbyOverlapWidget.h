// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "LobbyOverlapWidget.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnEndBtnClick);

/**
 * 
 */
UCLASS()
class FFL_API ULobbyOverlapWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

public:

	UPROPERTY(BlueprintAssignable)
	FOnEndBtnClick OnEndBtnClick;
	
	UPROPERTY(VisibleAnywhere, meta=(BindWidget), Category="MySettings")
	class UWidgetSwitcher* ws_widgetSwitcher;
	
	UPROPERTY(VisibleAnywhere, meta=(BindWidget), Category="MySettings")
	class UButton* btn_random;

	UPROPERTY(VisibleAnywhere, meta=(BindWidget), Category="MySettings")
	class UButton* btn_private;

	UPROPERTY(VisibleAnywhere, meta=(BindWidget), Category="MySettings")
	class UButton* btn_endMakingRoom;

	UPROPERTY(VisibleAnywhere, meta=(BindWidget), Category="MySettings")
	class UButton* btn_endJoinRoom;
	
	UPROPERTY(VisibleAnywhere, meta=(BindWidget), Category="MySettings")
	class UButton* btn_startJoinRoom;

	UPROPERTY(VisibleAnywhere, meta=(BindWidget), Category="MySettings")
	class UEditableText* eText_roomName;

	UPROPERTY(VisibleAnywhere, meta=(BindWidget), Category="MySettings")
	class UEditableText* eText_password;
	
	UPROPERTY(VisibleAnywhere, meta=(BindWidget), Category="MySettings")
	class UTextBlock* text_currentPlayerNum;

	UPROPERTY(VisibleAnywhere, meta=(BindWidget), Category="MySettings")
	class UTextBlock* text_nick;
	
	UPROPERTY(VisibleAnywhere, meta=(BindWidget), Category="MySettings")
	class UButton* btn_end;

	UPROPERTY(VisibleAnywhere, meta=(BindWidget), Category="MySettings")
	class UCheckBox* cb_1vs1;
	
	UFUNCTION()
	void ShowOverlapWidget();

	UFUNCTION()
	void ToWaiting();

private:
	class AFFLCharacter* player;
	class ACharacter* commonPlayer;
	class ALobbyCharacter* lplayer;
	
	class UMGameInstance* gi;
	class ALobbyGameStateBase* gs;
	APlayerController* pc;
	int32 playerChoseMode;

	UFUNCTION()
	void OnClickedRandom();

	UFUNCTION()
	void OnClickedPrivate();
	
	UFUNCTION()
	void OnClickedEndMaking();

	UFUNCTION()
	void OnClickedEndJoining();

	UFUNCTION()
	void OnClickedStartJoinRoom();

	UFUNCTION()
	void OnClickedEnd();

	UFUNCTION()
	void SetBtnEnable();
};
