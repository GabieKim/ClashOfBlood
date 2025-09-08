// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MainGameWidget.generated.h"

/**
 * 
 */
UCLASS()
class FFL_API UMainGameWidget : public UUserWidget
{
	GENERATED_BODY()
	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

public:
	UPROPERTY(VisibleAnywhere, meta=(BindWidget), Category="MySettings")
	class UTextBlock* text_howmany;

	UPROPERTY(VisibleAnywhere, meta=(BindWidget), Category="MySettings")
	class UTextBlock* text_whenstart;

	UPROPERTY(VisibleAnywhere, meta=(BindWidget), Category="MySettings")
	class UTextBlock* text_score;
	
	UPROPERTY(VisibleAnywhere, meta=(BindWidget), Category="MySettings")
	class UWidgetSwitcher* ws_WidgetSwitcher;

	UPROPERTY(VisibleAnywhere, meta=(BindWidget), Category="MySettings")
	class UTextBlock* text_CurrentTime;

	// 죽은 (killed) 유저에게 나오는 text
	UPROPERTY(VisibleAnywhere, meta=(BindWidget), Category="MySettings")
	class UTextBlock* text_killerUser;

	UPROPERTY(VisibleAnywhere, meta=(BindWidget), Category="MySettings")
	class UTextBlock* text_die;

	// 죽인 유저 (killer) 유저에게 나오는 text
	UPROPERTY(VisibleAnywhere, meta=(BindWidget), Category="MySettings")
	class UTextBlock* text_killedUser;

	UPROPERTY(VisibleAnywhere, meta=(BindWidget), Category="MySettings")
	class UTextBlock* text_killer;
	
	UPROPERTY(VisibleAnywhere, meta=(BindWidget), Category="MySettings")
	class UTextBlock* text_notify1m;

	UPROPERTY(VisibleAnywhere, meta=(BindWidget), Category="MySettings")
	class UTextBlock* text_Countdown;

	UPROPERTY(VisibleAnywhere, meta=(BindWidgetAnim), Transient, Category = "MySettings")
	class UWidgetAnimation* Die02;
	
	UPROPERTY(VisibleAnywhere, meta=(BindWidgetAnim), Transient, Category = "MySettings")
	class UWidgetAnimation* AnimStart;

	UPROPERTY(VisibleAnywhere, meta=(BindWidgetAnim), Transient, Category = "MySettings")
	class UWidgetAnimation* SpacebarAnim;
	
	UPROPERTY(VisibleAnywhere, meta=(BindWidgetAnim), Transient, Category = "MySettings")
	class UWidgetAnimation* Anim1m;

	UPROPERTY(VisibleAnywhere, meta=(BindWidgetAnim), Transient, Category = "MySettings")
	class UWidgetAnimation* Anim5;

	UPROPERTY(VisibleAnywhere, meta=(BindWidgetAnim), Transient, Category = "MySettings")
	class UWidgetAnimation* End01;
	
	UPROPERTY(VisibleAnywhere, meta=(BindWidget), Category="MySettings")
	class UButton* btn_toLobby;

	UPROPERTY(VisibleAnywhere, meta=(BindWidget), Category="MySettings")
	class UButton* btn_restart;

	UPROPERTY(VisibleAnywhere, meta=(BindWidget), Category="MySettings")
	class UImage* img_die1;
	
	UPROPERTY(VisibleAnywhere, meta=(BindWidget), Category="MySettings")
	class UImage* img_die2;

	UPROPERTY(VisibleAnywhere, meta=(BindWidget), Category="MySettings")
	class UImage* img_die3;
	
	UPROPERTY(VisibleAnywhere, meta=(BindWidget), Category="MySettings")
	class UImage* img_die4;

	UPROPERTY(VisibleAnywhere, meta=(BindWidget), Category="MySettings")
	class UProgressBar* pb_gage;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float percentSuper = 1;

	UPROPERTY(VisibleAnywhere, meta=(BindWidgetAnim), Transient, Category = "MySettings")
	class UWidgetAnimation* Damaged_1;
	UPROPERTY(VisibleAnywhere, meta=(BindWidgetAnim), Transient, Category = "MySettings")
	class UWidgetAnimation* Damaged_2;
	UPROPERTY(VisibleAnywhere, meta=(BindWidgetAnim), Transient, Category = "MySettings")
	class UWidgetAnimation* Damaged_3;

	UPROPERTY(VisibleAnywhere, meta=(BindWidget), Category = "MySettings")
	UImage* img_Damaged_1;
	UPROPERTY(VisibleAnywhere, meta=(BindWidget), Category = "MySettings")
	UImage* img_Damaged_2;
	UPROPERTY(VisibleAnywhere, meta=(BindWidget), Category = "MySettings")
	UImage* img_Damaged_3;
	
	
	UFUNCTION()
	void ShowDamagedUI(int32 life);
	
	UFUNCTION()
	void OnClickedLobby();

	UFUNCTION()
	void OnClickecRestart();
	
	UFUNCTION()
	void ShowDie(bool a);

	UFUNCTION()
	void ShowKiller(bool value); 
	
	UFUNCTION()
	void ShowPlay();

	UFUNCTION()
	void ShowEnd();

	UFUNCTION()
	void CheckTime();

	UFUNCTION()
	void DieExpress(int32 k);
	
	UFUNCTION()
	void DieRemove(int32 k);

protected:
	// 미니맵 키고 끌때 전 화면으로 되돌아가기 위해 getactivewidgetindex를 저장함
	int32 savedIndex = 2;

	UPROPERTY(BlueprintReadOnly)
	class AMainGameStateBase_Master* gs;
	
	class APlayerStateMaster* ps;
	class UMGameInstance* gi;

private:
	bool check1m = true;
	bool check5s = true;
	FTimerHandle cool;

	class AFFLCharacter* player;
};
