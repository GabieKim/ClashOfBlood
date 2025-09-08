// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/CircularThrobber.h"
#include "SettingWidget.generated.h"

/**
 * 
 */
UCLASS()
class FFL_API USettingWidget : public UUserWidget
{
	GENERATED_BODY()

	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

public:
	/* Button */
	UPROPERTY(VisibleAnywhere,BlueprintReadWrite, meta=(BindWidget), Category="MySettings")
	class UButton* btn_Key;
	UPROPERTY(VisibleAnywhere,BlueprintReadWrite, meta=(BindWidget), Category="MySettings")
	class UButton* btn_Settings;
	UPROPERTY(VisibleAnywhere,BlueprintReadWrite, meta=(BindWidget), Category="MySettings")
	class UButton* btn_minimap;
	UPROPERTY(VisibleAnywhere,BlueprintReadWrite, meta=(BindWidget), Category="MySettings")
	class UButton* btn_end;
	UPROPERTY(VisibleAnywhere,BlueprintReadWrite, meta=(BindWidget), Category="MySettings")
	class UButton* btn_exit;

	UPROPERTY(VisibleAnywhere,BlueprintReadWrite, meta=(BindWidget), Category="MySettings")
	class UTextBlock* text_btnLobby;

	UPROPERTY(EditAnywhere)
	TArray<FText> words;

	/* ETC */
	UPROPERTY(VisibleAnywhere,BlueprintReadWrite, meta=(BindWidget), Category="MySettings")
	class UWidgetSwitcher* ws_ws;

	/* May_Button */
	UPROPERTY(VisibleAnywhere,BlueprintReadWrite, meta=(BindWidget), Category="MySettings")
	class UButton* btn_LobbymapChar;
	UPROPERTY(VisibleAnywhere,BlueprintReadWrite, meta=(BindWidget), Category="MySettings")
	class UButton* btn_LobbymapGame;
	UPROPERTY(VisibleAnywhere,BlueprintReadWrite, meta=(BindWidget), Category="MySettings")
	class UButton* btn_LobbymapSquare;
	UPROPERTY(VisibleAnywhere,BlueprintReadWrite, meta=(BindWidget), Category="MySettings")
	class UButton* btn_lobby;
	UPROPERTY(VisibleAnywhere,BlueprintReadWrite, meta=(BindWidget), Category="MySettings")
	class UCircularThrobber* throb_Loading;
	UPROPERTY(VisibleAnywhere,BlueprintReadWrite, meta=(BindWidget), Category="MySettings")
	class UButton* btn_tutorial;

	/* Canvas Panel */
	UPROPERTY(VisibleAnywhere,BlueprintReadWrite, meta=(BindWidget), Category="MySettings")
	class UCanvasPanel* Lobbyminimap;
	UPROPERTY(VisibleAnywhere,BlueprintReadWrite, meta=(BindWidget), Category="MySettings")
	class UCanvasPanel* InGameminimap;
	UPROPERTY(VisibleAnywhere,BlueprintReadWrite, meta=(BindWidget), Category="MySettings")
	class UCanvasPanel* OnlyUpMap;

	UPROPERTY(VisibleAnywhere,BlueprintReadWrite, meta=(BindWidget), Category="MySettings")
	class UButton* btn_reUp;

	UPROPERTY(VisibleAnywhere,BlueprintReadWrite, meta=(BindWidget), Category="MySettings")
	class UTextBlock* text_Players;

	UPROPERTY(VisibleAnywhere,BlueprintReadWrite, meta=(BindWidget), Category="MySettings")
	class UTextBlock* text_BestPlayers;

	class AOnlyUpGameState* ogs;
	
	UFUNCTION()
	void OnClickedReUp();
	void ShowPlayersName();

	/* WidgetAnim */
	UPROPERTY(VisibleAnywhere,BlueprintReadWrite, meta=(BindWidgetAnim), Transient, Category = "MySettings")
	class UWidgetAnimation* MinimapAnim_Down;
	UPROPERTY(VisibleAnywhere,BlueprintReadWrite, meta=(BindWidgetAnim), Transient, Category = "MySettings")
	class UWidgetAnimation* MinimapAnim_Up;
	UPROPERTY(VisibleAnywhere,BlueprintReadWrite, meta=(BindWidgetAnim), Transient, Category = "MySettings")
	class UWidgetAnimation* SettingsAnim_Down;
	UPROPERTY(VisibleAnywhere,BlueprintReadWrite, meta=(BindWidgetAnim), Transient, Category = "MySettings")
	class UWidgetAnimation* SettingsAnim_Up;
	UPROPERTY(VisibleAnywhere,BlueprintReadWrite, meta=(BindWidgetAnim), Transient, Category = "MySettings")
	class UWidgetAnimation* KeyAnim_Down;
	UPROPERTY(VisibleAnywhere,BlueprintReadWrite, meta=(BindWidgetAnim), Transient, Category = "MySettings")
	class UWidgetAnimation* KeyAnim_Up;

	/* ETC2 */
	UPROPERTY(VisibleAnywhere,BlueprintReadWrite, meta=(BindWidgetAnim), Transient, Category = "MySettings")
	bool bminimapAnimup = true;
	UPROPERTY(VisibleAnywhere,BlueprintReadWrite, meta=(BindWidgetAnim), Transient, Category = "MySettings")
	bool bsettingsAnimup;
	UPROPERTY(VisibleAnywhere,BlueprintReadWrite, meta=(BindWidgetAnim), Transient, Category = "MySettings")
	bool bKeyAnimup;

	/* Slider */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (BindWidget), Category = "MySetting")
	class USlider* SL_BGM;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (BindWidget), Category = "MySetting")
	class USlider* SL_EffectSound;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (BindWidget), Category = "MySetting")
	class USlider* SL_SystemSound;
	
public:
	const FVector lotChar = FVector(1768.099445,-502.515845,325.586388);
	const FVector lotGame = FVector(-2626.347843,2228.193319,-3.535859);
	const FVector lotSquare = FVector(2762.453353,10930.874553,10.516813);

	UPROPERTY(EditAnywhere, Category="Telepote Rotator")
	FRotator rotChar = FRotator(0,0,0);
	UPROPERTY(EditAnywhere, Category="Telepote Rotator")
	FRotator rotGame = FRotator(0,0,0);
	UPROPERTY(EditAnywhere, Category="Telepote Rotator")
	FRotator rotSquare = FRotator(0,0,0);
	
	UPROPERTY(EditAnywhere, Category="MySetting")
	FName newLevel;
	
public:
	UFUNCTION()
	void OnClickedKey();	
	UFUNCTION()
	void OnClickedChar();	
	UFUNCTION()
	void OnClickedGame();
	UFUNCTION()
	void OnClickedSquare();
	UFUNCTION()
	void OnClickedLobby();
	UFUNCTION()
	void OnClickedTutorial();
	UFUNCTION()
	void OnClickedSettings();
	UFUNCTION()
	void OnClickedMinimap();
	UFUNCTION(BlueprintCallable)
	void OnClickedEnd();
	UFUNCTION()
	void OnClickedExit();
	UFUNCTION()
	void OnFindLobbyFailed();

	UFUNCTION(BlueprintCallable)
	void OpenSetting();

	UFUNCTION(BlueprintCallable)
	void OpenSettingLobby();
	
	/* Volume Func */
	UFUNCTION(BlueprintCallable)
	void BindPlayerController(APlayerController_Master* _PlayerController);
	
	UFUNCTION(BlueprintCallable)
	void MusicVolumeChanged(float _NewVolume);
	
public:
	UPROPERTY()
	class AFFLCharacter* player;

	UPROPERTY()
	class ACharacter* commonPlayer;

	UPROPERTY()
	class ALobbyCharacter* lplayer;
	
	UPROPERTY()
	class APlayerController* pc;
	UPROPERTY()
	class APlayerController_Master* MasterPc;
	UPROPERTY()
	class AMainGameStateBase_Master* gs;

private:
	class UMGameInstance* gi;
};
