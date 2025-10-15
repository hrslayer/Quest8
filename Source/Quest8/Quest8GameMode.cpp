// Copyright Epic Games, Inc. All Rights Reserved.

#include "Quest8GameMode.h"
#include "Quest8Character.h"
#include "UObject/ConstructorHelpers.h"

AQuest8GameMode::AQuest8GameMode()
	: Super()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnClassFinder(TEXT("/Game/FirstPerson/Blueprints/BP_FirstPersonCharacter"));
	DefaultPawnClass = PlayerPawnClassFinder.Class;

}
