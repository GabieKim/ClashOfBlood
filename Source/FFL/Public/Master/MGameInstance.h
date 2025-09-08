// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "OnlineSessionSettings.h"
#include "Engine/GameInstance.h"
#include "Interfaces/OnlineSessionInterface.h"
#include "Private/OnlineSessionAsyncLobbySteam.h"
#include "MGameInstance.generated.h"

class AFFLCharacter;
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FFindSession);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FNotFindSession);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FFoundLobbies);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FBackLobbies);

/**
 * 
 */
UCLASS()
class FFL_API UMGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	virtual void Init() override;

	FFindSession OnFound;
	FNotFindSession OnNotFound;
	
	FFoundLobbies OnFoundLobbies;
	FBackLobbies OnBackLobbies;
	
	//세션을 만들거나 출입 같은거 다 하는 기본 클래스
	IOnlineSessionPtr sessionInterface;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 playerRange = 2;

	bool isSessionCreate;
	bool isPrivate;
	
	//세션을 만들거라는 함수
	void CreateMySession(FString roomName, FString password);
	UFUNCTION(BlueprintCallable)
	void CreateLobbySession();

	UFUNCTION(BlueprintCallable)
	void CreateOnlyUpSession();

	// 서버 찾는 함수
	void FindMySession(FName eRoomName, FName ePassword);
	UFUNCTION(BlueprintCallable)
	void FindLobbySession();

	UFUNCTION(BlueprintCallable)
	void FindOnlyUpSession();

	// 서버 참여하는 함수
	void JoinMySession(int32 roomNum);
	void JoinLobbySession();
	//void JoinOnlyUpSession();
	
	void ExitMySession();
	int32 GetSessionPlayerNum();

	UFUNCTION(BlueprintCallable)
	void ToLevel();
	
private:

	FString temp;
	
	//CCallResult<UMGameInstance,
	
	// FindSession 델리게이트 함수를 위한 참조 변수 만들기
	TSharedPtr<FOnlineSessionSearch> sessionSearch;
	
	// 결과를 가지고 오는 함수
	void OncreatedSession(FName sessionName, bool bWasSuccessful);
	void OnFoundSessions(bool bWasSuccessful);
	void OnJoinedSession(FName sessionName, EOnJoinSessionCompleteResult::Type result);
	void OnDestroyedSession(FName sessionName, bool bWasSuccesful);
	
	UFUNCTION(NetMulticast, Reliable)
	void MultiCastNotifyClientsAboutServerTravel();
		
public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	FString playerName = "None";
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 chosenGameMode = 0;
	
	FName playerPassword;
	FName playerRoomName;
	
	FName mySessionName = "CommonSession";
	int32 roomNumber;

public:
	/*Sreum Functions*/
	UFUNCTION(BlueprintCallable)
	void SaveWeaponInfo(FName weaponName);
	UFUNCTION(BlueprintCallable)
	void SetSkeletalMeshToWitch(AFFLCharacter* Player);
	
	UFUNCTION(BlueprintCallable)
	void SetSkeletalMeshToNos(AFFLCharacter* Player);

	/*Sareum Variables*/
	UPROPERTY(BlueprintReadWrite)
	FName WeaponName = "Null";
	
	UPROPERTY(BlueprintReadWrite)
	int32 WeaponIndex = 1;
	
	UPROPERTY(BlueprintReadWrite)
	bool bHasPistol = false;
	UPROPERTY(BlueprintReadWrite)
	bool bHasPaintRoller = false;	

	UPROPERTY(BlueprintReadWrite)
	int32 SkeletalMeshNum = 1;
	UPROPERTY(BlueprintReadWrite)
	int32 AnimNum = 1;

	UPROPERTY(BlueprintReadWrite)
	float ScaleX = 1.f;
	UPROPERTY(BlueprintReadWrite)
	float ScaleY = 1.f;
	UPROPERTY(BlueprintReadWrite)
	float ScaleZ = 1.f;
	
	UPROPERTY(BlueprintReadWrite)
	bool bIsWitchCpp;
	UPROPERTY(BlueprintReadWrite)
	bool bIsNosCpp;
	UPROPERTY(BlueprintReadWrite)
	class AFFLCharacter* PlayerCharacter;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float soundVolume = 0.5;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float mouseMove = 0.5;

	// 데이터 저장하는 함수
	FString filePath;
	FString csvData;
	
	void ReadGameData();
	void SaveGameData(const FString& name, float time);

	// 데이터 정렬
	void SortData();
	void SaveSortedData();
	
	UPROPERTY(BlueprintReadWrite)
	int32 SelectHatItemNum = -1;

	UPROPERTY(BlueprintReadWrite)
	int32 boughtItemOrder = 0;
	
	//기본캐릭선택
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Character")
	int32 SelectedCharacter;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 coin = 123;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	TArray<int32> boughtItemArray;

};
