// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "RepairGameMode.generated.h"

/**
 *  Simple GameMode for a third person game
 */
UCLASS(abstract)
class ARepairGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:

	/** Constructor */
	ARepairGameMode();
};



