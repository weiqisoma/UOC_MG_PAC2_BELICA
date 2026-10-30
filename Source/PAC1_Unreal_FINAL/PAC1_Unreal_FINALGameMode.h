// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "PAC1_Unreal_FINALGameMode.generated.h"

/**
 *  Simple GameMode for a third person game
 */
UCLASS(abstract)
class APAC1_Unreal_FINALGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	
	/** Constructor */
	APAC1_Unreal_FINALGameMode();
};



