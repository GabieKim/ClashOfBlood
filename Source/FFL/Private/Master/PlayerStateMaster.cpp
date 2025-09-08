// Fill out your copyright notice in the Description page of Project Settings.


#include "Master/PlayerStateMaster.h"

#include "Components/WidgetSwitcher.h"
#include "FFL/FFLCharacter.h"
#include "HA/LobbyGameModeBase.h"
#include "HA/LoginGameModeBase.h"
#include "HA/OnlyUpGameMode.h"
#include "HA/MainGameWidget.h"
#include "Master/MainGameStateBase_Master.h"
#include "Master/MGameInstance.h"
#include "Master/PlayerController_Master.h"
#include "Net/UnrealNetwork.h"

/*
void APlayerStateMaster::SetTeam_Implementation(int32 ix)
{
	TeamNum = ix;
	ShowTeam(ix);
}

*/

void APlayerStateMaster::BeginPlay()
{
	Super::BeginPlay();
	
	pc = Cast<APlayerController_Master>(GetPlayerController());
	
	class ALoginGameModeBase* fgm = Cast<ALoginGameModeBase>(GetWorld()->GetAuthGameMode());
	class ALobbyGameModeBase* lgm = Cast<ALobbyGameModeBase>(GetWorld()->GetAuthGameMode());
	class AOnlyUpGameMode* ogm = Cast<AOnlyUpGameMode>(GetWorld()->GetAuthGameMode());

	if(pc && pc->IsLocalController())
	{
		if(fgm)
		{
			pc->playBGM(0);
		}
		else if(lgm)
		{
			pc->playBGM(1);
		}
		else if(ogm)
		{
			pc->playBGM(3);
		}
		FString sessionName = GetGameInstance<UMGameInstance>()->playerName;
		ServerSetNickname(sessionName);
	}
}

void APlayerStateMaster::ShowTeam_Implementation(int32 ix)
{
	if(GetOwningController()->IsLocalController())
	{
		GEngine->AddOnScreenDebugMessage(-1, 10.0f, FColor::Red, FString::Printf(TEXT("Team Num in State: %d"), TeamNum));
		GEngine->AddOnScreenDebugMessage(-1, 10.0f, FColor::Red, FString::Printf(TEXT("idx in State: %d"), ix));
	}
}


void APlayerStateMaster::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(APlayerStateMaster, TeamNum);
	DOREPLIFETIME(APlayerStateMaster, WeaponNameCpp);
}

void APlayerStateMaster::ControlWidget()
{
	// 캐릭터에 있는 위젯을 바꾸는 함수
	// 굳이.. 여기서 했나..? 이상하면 캐릭터로 옮기자
	AFFLCharacter* pl = Cast<AFFLCharacter>(GetPawn());
	pl->gameUI->ws_WidgetSwitcher->SetActiveWidgetIndex(1);
	UE_LOG(LogTemp,Warning,TEXT("Loading UI Success!"));
}

void APlayerStateMaster::ServerSetNickname_Implementation(const FString& name)
{
	SetPlayerName(name);
}
