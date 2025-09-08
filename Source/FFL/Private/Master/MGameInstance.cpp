// Fill out your copyright notice in the Description page of Project Settings.


#include "Master/MGameInstance.h"
#include "OnlineSessionSettings.h"
#include "OnlineSubsystem.h"
#include "Interfaces/OnlineIdentityInterface.h"
#include "Online/OnlineSessionNames.h"
#include "Online/CoreOnlineFwd.h"
#include "Kismet/GameplayStatics.h"
#include "HA/LobbyGameModeBase.h"
#include "Private/IPAddressSteam.h"
#include "SR/Character_SR.h" //추후 마스터캐릭으로 변경 예정! 0223사름

void UMGameInstance::Init()
{
	Super::Init();

	if(SteamAPI_Init()) UE_LOG(LogTemp,Warning,TEXT("Steam API Init Success!"));
	
	sessionInterface = IOnlineSubsystem::Get()->GetSessionInterface();
	if(sessionInterface != nullptr)
	{
		// 서버로부터 이벤트 값을 받을 함수를 연결, 바인드
		sessionInterface->OnCreateSessionCompleteDelegates.AddUObject(this,
			&UMGameInstance::OncreatedSession);
		// 델리게이트로 함수 OncreatedSession 와 저거 연결
		sessionInterface->OnFindSessionsCompleteDelegates.AddUObject(this,
			&UMGameInstance::OnFoundSessions);
		// 델리케이트로 조인 성공 여부 확인하기
		sessionInterface->OnJoinSessionCompleteDelegates.AddUObject(this, &UMGameInstance::OnJoinedSession);
		sessionInterface->OnDestroySessionCompleteDelegates.AddUObject(this, &UMGameInstance::OnDestroyedSession);
	}

	SelectedCharacter = 0;
}

void UMGameInstance::CreateMySession(FString roomName, FString password)
{
	// 현재는 프라이빗 매칭에서 세션 만드는 함수다!
	FOnlineSessionSettings sessionSettings;
	sessionSettings.bIsDedicated = false; // 데디케이트 말고 리슨 서버 쓰려고
	sessionSettings.bAllowInvites = true; // 세션 만들때 다른사람에게 초대할 수 있게 할건지
	sessionSettings.bAllowJoinInProgress = true; // 시작하는 도중 다른 플레이어 들어오게 할 것인지
	sessionSettings.bAllowJoinViaPresence = true; // 존재 프리셋 자리비움/존재 이런거로 접속하게 할 것인지
	sessionSettings.bIsLANMatch = IOnlineSubsystem::Get()->GetSubsystemName() == "Null" ? true : false ;
	sessionSettings.bShouldAdvertise = true; // 다른 사람이 세션을 찾으려고 할 때 검색되게 할 것인지, 퍼블릭세션?
	sessionSettings.bUseLobbiesIfAvailable = true; // 로비 사용할 것인지
	sessionSettings.NumPublicConnections = playerRange; // 호스트가 초대할지 아니면 공개적으로 올지 + 최대 플레이어 수
	
	sessionSettings.bUsesPresence = true;

	// 세션 타입 설정
	chosenGameMode = 1;
	FString gamem;
	gamem = FString::FromInt(chosenGameMode);
	
	// 커스텀 설정 값 추가하기
	sessionSettings.Set(FName("RoomName"),roomName,EOnlineDataAdvertisementType::Type::ViaOnlineServiceAndPing);
	sessionSettings.Set(FName("Password"),password,EOnlineDataAdvertisementType::Type::ViaOnlineServiceAndPing);
	sessionSettings.Set(FName("Gamemode"),gamem,EOnlineDataAdvertisementType::ViaOnlineServiceAndPing);
	
	if(isPrivate)
	{
		temp = "Private";
	}
	else
	{
		temp = "Public";
	}
	sessionSettings.Set(FName("isPrivate"),temp,EOnlineDataAdvertisementType::Type::ViaOnlineServiceAndPing);
	
	playerRoomName = FName(*roomName);

	int32 randomSeed;
	randomSeed = FMath::RandRange(0,1000);
	FString mySessionString = FString::Printf(TEXT("%s%d"), *playerName, randomSeed);
	mySessionName = FName(*mySessionString);

	const ULocalPlayer* localPlayer = GetWorld()->GetFirstLocalPlayerFromController();
	sessionInterface->CreateSession(*localPlayer->GetPreferredUniqueNetId(),mySessionName, sessionSettings);
	UE_LOG(LogTemp, Warning, TEXT("Try to Create Session.. "));
	UE_LOG(LogTemp, Warning, TEXT("Current Platform: %s"),*IOnlineSubsystem::Get()->GetSubsystemName().ToString());
}

void UMGameInstance::CreateLobbySession()
{
	// 로비 가는 함수
	FOnlineSessionSettings sessionSettings;
	
	sessionSettings.bIsDedicated = false; // 데디케이트 말고 리슨 서버 쓰려고
	sessionSettings.bAllowInvites = true; // 세션 만들때 다른사람에게 초대할 수 있게 할건지
	sessionSettings.bAllowJoinInProgress = true; // 시작하는 도중 다른 플레이어 들어오게 할 것인지
	sessionSettings.bAllowJoinViaPresence = true; // 존재 프리셋 자리비움/존재 이런거로 접속하게 할 것인지
	sessionSettings.bIsLANMatch = IOnlineSubsystem::Get()->GetSubsystemName() == "Null" ? true : false ;
	
	sessionSettings.bShouldAdvertise = true; // 다른 사람이 세션을 찾으려고 할 때 검색되게 할 것인지, 퍼블릭세션?
	sessionSettings.bUseLobbiesIfAvailable = true; // 로비 사용할 것인지
	sessionSettings.NumPublicConnections = 10; // 호스트가 초대할지 아니면 공개적으로 올지 + 최대 플레이어 수
	sessionSettings.bUsesPresence = true;
	
	// 세션 타입 설정
	FString gameChoose;
	chosenGameMode = 0;
	gameChoose = FString::FromInt(chosenGameMode);
	
	// 커스텀 설정 값 추가하기
	sessionSettings.Set(FName("ForLobby"),gameChoose,EOnlineDataAdvertisementType::Type::ViaOnlineServiceAndPing);
	sessionSettings.Set(FName("Gamemode"),gameChoose,EOnlineDataAdvertisementType::ViaOnlineServiceAndPing);
	
	int32 randomSeed;
	randomSeed = FMath::RandRange(0,1000);
	FString mySessionString = FString::Printf(TEXT("%s%d"), *playerName, randomSeed);
	mySessionName = FName(*mySessionString);
	
	const ULocalPlayer* localPlayer = GetWorld()->GetFirstLocalPlayerFromController();
	UE_LOG(LogTemp, Warning, TEXT("Try to Create Lobby Session.. "));
	UE_LOG(LogTemp, Warning, TEXT("Current Platform: %s"),*IOnlineSubsystem::Get()->GetSubsystemName().ToString());
	
	sessionInterface->CreateSession(*localPlayer->GetPreferredUniqueNetId(),mySessionName, sessionSettings);
}

void UMGameInstance::CreateOnlyUpSession()
{
	// 온리업 가는 함수
	FOnlineSessionSettings sessionSettings;
	
	sessionSettings.bIsDedicated = false; // 데디케이트 말고 리슨 서버 쓰려고
	sessionSettings.bAllowInvites = true; // 세션 만들때 다른사람에게 초대할 수 있게 할건지
	sessionSettings.bAllowJoinInProgress = true; // 시작하는 도중 다른 플레이어 들어오게 할 것인지
	sessionSettings.bAllowJoinViaPresence = true; // 존재 프리셋 자리비움/존재 이런거로 접속하게 할 것인지
	sessionSettings.bIsLANMatch = IOnlineSubsystem::Get()->GetSubsystemName() == "Null" ? true : false ;
	
	sessionSettings.bShouldAdvertise = true; // 다른 사람이 세션을 찾으려고 할 때 검색되게 할 것인지, 퍼블릭세션?
	sessionSettings.bUseLobbiesIfAvailable = true; // 로비 사용할 것인지
	sessionSettings.NumPublicConnections = 10; // 호스트가 초대할지 아니면 공개적으로 올지 + 최대 플레이어 수
	sessionSettings.bUsesPresence = true;
	
	// 세션 타입 설정
	FString gameChoose;
	chosenGameMode = 2;
	gameChoose = FString::FromInt(chosenGameMode);
	
	// 커스텀 설정 값 추가하기
	sessionSettings.Set(FName("ForOnlyUp"),gameChoose,EOnlineDataAdvertisementType::Type::ViaOnlineServiceAndPing);
	sessionSettings.Set(FName("Gamemode"),gameChoose,EOnlineDataAdvertisementType::ViaOnlineServiceAndPing);

	int32 randomSeed;
	randomSeed = FMath::RandRange(0,1000);
	FString mySessionString = FString::Printf(TEXT("%s%d"), *playerName, randomSeed);
	mySessionName = FName(*mySessionString);
	
	const ULocalPlayer* localPlayer = GetWorld()->GetFirstLocalPlayerFromController();
	UE_LOG(LogTemp, Warning, TEXT("Try to Create OnlyUp Session.. "));
	UE_LOG(LogTemp, Warning, TEXT("Current Platform: %s"),*IOnlineSubsystem::Get()->GetSubsystemName().ToString());
	sessionInterface->CreateSession(*localPlayer->GetPreferredUniqueNetId(),mySessionName, sessionSettings);
}


void UMGameInstance::OncreatedSession(FName sessionName, bool bWasSuccessful)
{
	UE_LOG(LogTemp,Warning,TEXT("Session Name: %s"),*sessionName.ToString());
	UE_LOG(LogTemp,Warning,TEXT("Session Create: %s"),bWasSuccessful ? *FString("Success!") : *FString("Failed.."));
	
	isSessionCreate = bWasSuccessful;

	if(bWasSuccessful)
	{
		// GetWorld()->ServerTravel("/Game/Develop/Master/Map/LV_MainMap?Listen", true);
		if(chosenGameMode == 0)
		{
			GetWorld()->ServerTravel("/Game/Develop/Master/Map/Lv_Lobby_May?Listen", true);
		}
		else if(chosenGameMode == 1)
		{
			GetWorld()->ServerTravel("/Game/Develop/Master/Map/LV_InGameMain?Listen", true);
		}
		else if(chosenGameMode == 2)
		{
			GetWorld()->ServerTravel("/Game/Develop/Master/Map/LV_OnlyUp?Listen", true);
		}
		isPrivate = false;
	}
	else
	{
		// 세션도 못만들면 그냥 오픈레벨로.. 멀티X
		if(chosenGameMode == 0)
		{
			UE_LOG(LogTemp, Warning, TEXT("Open Level To Lobby.."));
			UGameplayStatics::OpenLevel(this, "Lv_Lobby_May");
		}
		else if(chosenGameMode == 1)
		{
			// 얜 무조건 멀티여야 하는데 어캄?
			UE_LOG(LogTemp, Warning, TEXT("Open Level To Game.."));
			UGameplayStatics::OpenLevel(this, "LV_InGameMain");
		}
		else if(chosenGameMode == 2)
		{
			UE_LOG(LogTemp, Warning, TEXT("Open Level To OnlyUp.."));
			UGameplayStatics::OpenLevel(this, "LV_OnlyUp");
		}
	}
}

void UMGameInstance::FindMySession(FName eRoomName, FName ePassword)
{
	chosenGameMode = 1;
	// mySessionName = eRoomName; 혹시 안되면 주석풀어
	//세션 검색 조건을 설정하는 sessionSearch 변수
	sessionSearch = MakeShareable(new FOnlineSessionSearch()); // 스팀 함수 FOnline어쩌구
	sessionSearch -> bIsLanQuery = IOnlineSubsystem::Get()->GetSubsystemName() == "Null" ? true : false;
	
	// 응답속도가 빠른것부터 10개 보여주기?
	sessionSearch -> MaxSearchResults = 10;
	
	// true인 세션만 검색이 된다!
	sessionSearch -> QuerySettings.Set(SEARCH_PRESENCE, true, EOnlineComparisonOp::Equals);
	if(isPrivate)
	{
		sessionSearch -> QuerySettings.Set(FName("RoomName"),eRoomName.ToString(),EOnlineComparisonOp::Equals);
		sessionSearch -> QuerySettings.Set(FName("Password"),ePassword.ToString(),EOnlineComparisonOp::Equals);
		temp = "Private";
	}
	else
	{
		FString tempSessionName = "CommonSession";
		sessionSearch -> QuerySettings.Set(FName("RoomName"),tempSessionName,EOnlineComparisonOp::Equals);
		sessionSearch -> QuerySettings.Set(FName("Password"),tempSessionName,EOnlineComparisonOp::Equals);
		temp = "Public";
	}
	sessionSearch -> QuerySettings.Set(FName("isPrivate"),temp,EOnlineComparisonOp::Equals);
	//sessionSearch -> QuerySettings.Set(SETTING_CUSTOMSEARCHINT1,ePassword.ToUnstableInt(),EOnlineComparisonOp::Equals);
	//sessionSearch -> QuerySettings.Set(SETTING_CUSTOMSEARCHINT2, eRoomName.ToUnstableInt(),EOnlineComparisonOp::Equals);
	
	// 서버에 세션 검색 요청
	// sessionSearch는 검색 조건 설정
	const ULocalPlayer* LocalPlayer = GetWorld()->GetFirstLocalPlayerFromController();
	sessionInterface -> FindSessions(*LocalPlayer->GetPreferredUniqueNetId(), sessionSearch.ToSharedRef());
}

void UMGameInstance::FindLobbySession()
{
	chosenGameMode = 0;
	sessionSearch = MakeShareable(new FOnlineSessionSearch()); // 스팀 함수 FOnline어쩌구
	sessionSearch -> bIsLanQuery = IOnlineSubsystem::Get()->GetSubsystemName() == "Null" ? true : false;
	
	// 응답속도가 빠른것부터 10개 보여주기?
	sessionSearch -> MaxSearchResults = 10;
	
	// true인 세션만 검색이 된다!
	sessionSearch -> QuerySettings.Set(SEARCH_PRESENCE, true, EOnlineComparisonOp::Equals);
	
	// 세션 타입 설정
	FString gameChoose;
	gameChoose = FString::FromInt(0);
	
	sessionSearch -> QuerySettings.Set(FName("ForLobby"),gameChoose,EOnlineComparisonOp::Equals);
	sessionSearch -> QuerySettings.Set(FName("Gamemode"),gameChoose,EOnlineComparisonOp::Equals);
	
	const ULocalPlayer* LocalPlayer = GetWorld()->GetFirstLocalPlayerFromController();
	sessionInterface -> FindSessions(*LocalPlayer->GetPreferredUniqueNetId(), sessionSearch.ToSharedRef());
}

void UMGameInstance::FindOnlyUpSession()
{
	chosenGameMode = 2;
	sessionSearch = MakeShareable(new FOnlineSessionSearch()); // 스팀 함수 FOnline어쩌구
	sessionSearch -> bIsLanQuery = IOnlineSubsystem::Get()->GetSubsystemName() == "Null" ? true : false;
	
	// 응답속도가 빠른것부터 10개 보여주기?
	sessionSearch -> MaxSearchResults = 10;
	
	// true인 세션만 검색이 된다!
	sessionSearch -> QuerySettings.Set(SEARCH_PRESENCE, true, EOnlineComparisonOp::Equals);
	
	// 세션 타입 설정
	FString gameChoose;
	gameChoose = FString::FromInt(2);
	
	sessionSearch -> QuerySettings.Set(FName("ForOnlyUp"),gameChoose,EOnlineComparisonOp::Equals);
	sessionSearch -> QuerySettings.Set(FName("Gamemode"),gameChoose,EOnlineComparisonOp::Equals);
	
	const ULocalPlayer* LocalPlayer = GetWorld()->GetFirstLocalPlayerFromController();
	sessionInterface -> FindSessions(*LocalPlayer->GetPreferredUniqueNetId(), sessionSearch.ToSharedRef());
}


void UMGameInstance::OnFoundSessions(bool bWasSuccessful)
{
	// 반환 형태는 구조체의 배열
	TArray<FOnlineSessionSearchResult> results = sessionSearch->SearchResults;
	UE_LOG(LogTemp,Warning,TEXT("Find Results: %s"),bWasSuccessful ? *FString("True") : *FString("Failed"));
	
	if(bWasSuccessful)
	{
		int32 sessionNum = results.Num();
		
		UE_LOG(LogTemp,Warning,TEXT("Session Count: %d"),results.Num());
		if(sessionNum == 0)
		{
			// 방이 없으면 방을 만듦
			if(chosenGameMode == 0)
			{
				CreateLobbySession();
			}
			else if(chosenGameMode == 1)
			{
				if(isPrivate == false)
				{
					UE_LOG(LogTemp,Warning,TEXT("Fail To Find Public Session.. Create Session.."));
					CreateMySession("CommonSession","CommonSession");
				}
				else
				{
					OnNotFound.Broadcast();
				}
			}
			else if(chosenGameMode == 2)
			{
				// 온리업 세션 만드는함수
				CreateOnlyUpSession();
			}
			
			return;
		}

		// 이상하면 이거 지워
		ExitMySession();
		
		for(auto result : results)
		{
			if(chosenGameMode == 0)
			{
				FString foundlobby;
				result.Session.SessionSettings.Get(FName("ForLobby"), foundlobby);
				FString foundpassword;
				result.Session.SessionSettings.Get(FName("Gamemode"), foundpassword);
				
				int32 maxPlayerCount = result.Session.SessionSettings.NumPublicConnections;
				int32 currentPlayerCount = maxPlayerCount - result.Session.NumOpenPublicConnections;
				int32 pingSpeed = result.PingInMs;
				
				// 로그로 확인하기
				UE_LOG(LogTemp,Warning,TEXT("\nForLobby: %s\nGamemode: %s\nPlayer Count: (%d/%d)\nPing: %d ms\n\n")
					,*foundlobby,*foundpassword,currentPlayerCount,maxPlayerCount,pingSpeed);

				const FOnlineSessionSearchResult* realSession = &result;
				sessionInterface->JoinSession(0,mySessionName,result);
				
				return;
			}
			else if(chosenGameMode == 1)
			{
				FString foundroomName;
				result.Session.SessionSettings.Get(FName("RoomName"), foundroomName);
				FString foundpassword;
				result.Session.SessionSettings.Get(FName("Password"), foundpassword);
				FString foundisPrivate;
				result.Session.SessionSettings.Get(FName("isPrivate"), foundisPrivate);
				int32 maxPlayerCount = result.Session.SessionSettings.NumPublicConnections;
				int32 currentPlayerCount = maxPlayerCount - result.Session.NumOpenPublicConnections;
				int32 pingSpeed = result.PingInMs;
			
				// 로그로 확인하기
				UE_LOG(LogTemp,Warning,TEXT("\nRoom Name: %s\nPassword: %s\nPlayer Count: (%d/%d)\nPing: %d ms\nIsPrivate: %s\n\n")
					,*foundroomName,*foundpassword,currentPlayerCount,maxPlayerCount,pingSpeed,*foundisPrivate);
		
				if(foundpassword == playerPassword && foundisPrivate == "Private")
				{
					const FOnlineSessionSearchResult* realSession = &result;
					sessionInterface->JoinSession(0,mySessionName,result);
					OnFound.Broadcast();
					return;
				}
				else if(foundpassword == "CommonSession" && foundisPrivate == "Public")
				{
					const FOnlineSessionSearchResult* realSession = &result;
					sessionInterface->JoinSession(0,mySessionName,*realSession);
					return;
				}
				else
				{
					UE_LOG(LogTemp,Warning,TEXT("Wrong Password !!"));
				}
			}
			else if(chosenGameMode == 2)
			{
				// 온리업 참여
				FString foundroom;
				result.Session.SessionSettings.Get(FName("ForOnlyUp"), foundroom);
				FString foundpassword;
				result.Session.SessionSettings.Get(FName("Gamemode"), foundpassword);
				
				int32 maxPlayerCount = result.Session.SessionSettings.NumPublicConnections;
				int32 currentPlayerCount = maxPlayerCount - result.Session.NumOpenPublicConnections;
				int32 pingSpeed = result.PingInMs;
				
				// 로그로 확인하기
				UE_LOG(LogTemp,Warning,TEXT("\nForOnlyUp: %s\nGamemode: %s\nPlayer Count: (%d/%d)\nPing: %d ms\n\n")
					,*foundroom,*foundpassword,currentPlayerCount,maxPlayerCount,pingSpeed);

				const FOnlineSessionSearchResult* realSession = &result;
				sessionInterface->JoinSession(0,mySessionName,result);
				
				return;
			}
		}
		if(chosenGameMode == 1 && !isPrivate)
		{
			CreateMySession("CommonSession","CommonSession");
			return;
		}
		if(chosenGameMode == 1 && isPrivate)
		{
			OnNotFound.Broadcast();
		}
	}
	else if(chosenGameMode == 0)
	{
		CreateLobbySession();
		// OnBackLobbies.Broadcast();
	}
	else if(chosenGameMode == 2)
	{
		CreateOnlyUpSession();
	}
}

void UMGameInstance::JoinMySession(int32 roomNum)
{
	// 세션에 참가하는 함수
	const ULocalPlayer* LocalPlayer = GetWorld()->GetFirstLocalPlayerFromController();
	if(LocalPlayer)
	{
		UE_LOG(LogTemp,Warning,TEXT("LocalPlayer not null"));
	}
	if(sessionSearch->SearchResults.IsValidIndex(0))
	{
		UE_LOG(LogTemp,Warning,TEXT("SearchResults index not null"));
	}
	if(LocalPlayer->GetPreferredUniqueNetId().IsValid())
	{
		UE_LOG(LogTemp,Warning,TEXT("GetPreferredUniqueNetId not null"));
	}
	if(sessionSearch->SearchResults[0].IsValid())
	{
		UE_LOG(LogTemp,Warning,TEXT("SearchResults not null"));
	}
	
	FNamedOnlineSession* foundSession = sessionInterface->GetNamedSession(mySessionName);
	
	isSessionCreate = true;
}

void UMGameInstance::JoinLobbySession()
{
	// 필..필요한가?
}

void UMGameInstance::OnJoinedSession(FName sessionName, EOnJoinSessionCompleteResult::Type result)
{
	// 세션 접속 시도 후 실행되는 함수
	UE_LOG(LogTemp,Warning,TEXT("OnJoinedSession Start !!"));
	UE_LOG(LogTemp,Warning,TEXT("Joined Session: %s"),*sessionName.ToString());
	APlayerController* pc = GetWorld()->GetFirstPlayerController();
	switch (result)
	{
	case EOnJoinSessionCompleteResult::Success:
		{
			UE_LOG(LogTemp,Warning,TEXT("Join Success!"));
			FString url; // 밑에 getResolved어쩌구 함수에서 값을 받기 위해 선언한다
			sessionInterface->GetResolvedConnectString(sessionName, url, NAME_GamePort); // 특정 세션의 이름을 넣어주면 그것의 ip주소를 반환해줌
			mySessionName = sessionName;
			// 위 명령어 실행 시 Url 번호로 이동한다
			UE_LOG(LogTemp,Warning,TEXT("%s"),*url);
			FString temptemp = sessionName.ToString();
			UE_LOG(LogTemp,Warning,TEXT("Join Session Name: %s"),*temptemp);
			pc -> ClientTravel(url,ETravelType::TRAVEL_Absolute);
			
			break;
		}
		
	case EOnJoinSessionCompleteResult::SessionIsFull:
		UE_LOG(LogTemp,Warning,TEXT("Session is full.."));
		break;
	case EOnJoinSessionCompleteResult::SessionDoesNotExist:
		UE_LOG(LogTemp,Warning,TEXT("Session Does Not Exist.."));
		break;
	case EOnJoinSessionCompleteResult::CouldNotRetrieveAddress:
		UE_LOG(LogTemp,Warning,TEXT("Could Not Retrieve Address.."));
		break;
	case EOnJoinSessionCompleteResult::AlreadyInSession:
		UE_LOG(LogTemp,Warning,TEXT("You are already in this Session.."));
		break;
	case EOnJoinSessionCompleteResult::UnknownError:
		UE_LOG(LogTemp,Warning,TEXT("Unknown Error Occured!"));

		// 이상하면 여기부터 지워
		if(chosenGameMode == 0)
		{
			CreateLobbySession();
		}
		else if(chosenGameMode == 1)
		{
			// 퍼블릭으로 하나 파짐
			isPrivate = false;
			CreateMySession(FString::FromInt(12),FString::FromInt(12));
		}
		else if(chosenGameMode == 2)
		{
			CreateOnlyUpSession();
		}
		// 여기까지 지워
		
		break;		
	default:
		break;
	}
}
void UMGameInstance::ExitMySession()
{
	EOnlineSessionState::Type SessionState = sessionInterface->GetSessionState(NAME_GameSession);
	if (SessionState == EOnlineSessionState::InProgress)
	{
		sessionInterface->DestroySession(mySessionName);
	}
}

void UMGameInstance::OnDestroyedSession(FName sessionName, bool bWasSuccesful)
{
	UE_LOG(LogTemp,Warning,TEXT("Destroy Session: %s"), bWasSuccesful ? *FString("Success") : *FString("Failed.."));
	class ALobbyGameModeBase* gm = GetWorld()->GetAuthGameMode<ALobbyGameModeBase>();
	APlayerController* pc = GetWorld()->GetFirstPlayerController();
	if(!gm && bWasSuccesful)
	{
		pc->SetInputMode(FInputModeGameOnly());
	}
	else if(!bWasSuccesful)
	{
		pc->ClientTravel(TEXT("/Game/Develop/May/LV/Lv_Lobby_May"), ETravelType::TRAVEL_Absolute);
		pc->SetInputMode(FInputModeGameOnly());
	}
}

void UMGameInstance::SaveWeaponInfo(FName weaponName)
{
	WeaponName = weaponName;
}

void UMGameInstance::SetSkeletalMeshToWitch(AFFLCharacter* Player)
{
	if (Player)
	{
		USkeletalMeshComponent* MeshComp = Player->GetMesh();

		if (MeshComp)
		{
			SkeletalMeshNum = 1;
			AnimNum = 1;
			ScaleX = 2.0f;
			ScaleY = 2.0f;
			ScaleZ = 2.0f;

			bIsWitchCpp = true;
			bIsNosCpp = false;
		}
		
	}
}

void UMGameInstance::SetSkeletalMeshToNos(AFFLCharacter* Player)
{
	if (Player)
	{
		USkeletalMeshComponent* MeshComp = Player->GetMesh();
		if (MeshComp)
		{
			SkeletalMeshNum = 3;
			AnimNum = 3;
			ScaleX = 2.0f;
			ScaleY = 2.0f;
			ScaleZ = 2.0f;
		
			bIsWitchCpp = false;
			bIsNosCpp = true;
		}
		
	}
}

struct FPlayerData
{
	FString Name;
	float Score;
	FPlayerData(FString InName, float InScore)
		: Name(InName), Score(InScore)
	{}
};

void UMGameInstance::ReadGameData()
{
	filePath = FPaths::ProjectDir()/TEXT("PlayerData.csv");
	
	if(FPaths::FileExists(filePath))
	{
		FFileHelper::LoadFileToString(csvData,*filePath);
	}
	else
	{
		csvData = TEXT("Name,Score\n");
	}
}

void UMGameInstance::SaveGameData(const FString& name, float time)
{
	ReadGameData();
	csvData += FString::Printf(TEXT("%s,%.2f\n"),*name,time);

	if(FFileHelper::SaveStringToFile(csvData,*filePath))
	{
		UE_LOG(LogTemp,Warning,TEXT("Data Save Success"));
	}
}

void UMGameInstance::SortData()
{
	ReadGameData();
	TArray<FPlayerData> dataArray;
	
	if(FFileHelper::LoadFileToString(csvData,*filePath))
	{
		// 줄마다 데이터 분리
		TArray<FString> Lines;
		csvData.ParseIntoArray(Lines,TEXT("\n"),true);

		if(Lines.Num()==1) return;
		for(int32 i = 1; i<Lines.Num(); i++)
		{
			// 쉼표로 키 분리
			TArray<FString> Parsed;
			Lines[i].ParseIntoArray(Parsed,TEXT(","),true);
			
			if(Parsed.Num() == 2)
			{
				FString Name = Parsed[0];
				float score = FCString::Atof(*Parsed[1]);
				dataArray.Add(FPlayerData(Name,score));
			}
		}
	}
	// dataArray.Sort()
}

void UMGameInstance::SaveSortedData()
{
	
}


int32 UMGameInstance::GetSessionPlayerNum()
{
	FNamedOnlineSession* session = sessionInterface->GetNamedSession(mySessionName);
	if(session)
	{
		// return session->RegisteredPlayers.Num();
		// UE_LOG(LogTemp,Warning,TEXT("GetSessionPlayerNum"));
		return session->SessionSettings.NumPublicConnections - session->NumOpenPublicConnections;
	}

	return 3;
	// sessionInterface->GetSessionSettings(playerRoomName);
	// int count = session->RegisteredPlayers.Num();
	// return count;
}

void UMGameInstance::ToLevel()
{
	GetWorld()->ServerTravel("/Game/Develop/Master/Map/LV_OnlyUp?Listen", true);
}


void UMGameInstance::MultiCastNotifyClientsAboutServerTravel_Implementation()
{
	APlayerController* pc = GetWorld()->GetFirstPlayerController();
	FString url; // 밑에 getResolved어쩌구 함수에서 값을 받기 위해 선언한다
	sessionInterface->GetResolvedConnectString(playerRoomName, url, NAME_GamePort); // 특정 세션의 이름을 넣어주면 그것의 ip주소를 반환해줌
	pc -> ClientTravel(url,ETravelType::TRAVEL_Absolute);
}