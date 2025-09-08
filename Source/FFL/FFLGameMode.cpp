// Copyright Epic Games, Inc. All Rights Reserved.

#include "FFLGameMode.h"
#include "FFLCharacter.h"
#include "UObject/ConstructorHelpers.h"

AFFLGameMode::AFFLGameMode()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter"));
	if (PlayerPawnBPClass.Class != NULL)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}
}
