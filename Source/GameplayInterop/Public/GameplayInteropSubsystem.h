//	Copyright © 2027 Robin Hasenbach
//	SPDX-License-Identifier: Apache-2.0
//
//=============================================================================
//	PLUGIN:		GameplayInterop
//	MODULE:		GameplayInterop
//	FILE:		GameplayInteropSubsystem.h
//
//	DESCRIPTION:
//	Defines the GameplayInterop Subsystem responsible for managing
//	plugin functionality within its associated Unreal Engine lifecycle.
//=============================================================================

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "GameplayInteropManager.h"
#include "Kismet/GameplayStatics.h"
#include "GameplayInteropSubsystem.generated.h"

/**
 * 
 */
UCLASS()
class GAMEPLAYINTEROP_API UGameplayInteropSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()
	
	public:
		FTimerHandle GameplayInteropManagerSpawnTimerHandle;

	public:
		virtual void PostInitialize() override;

	protected:
		void SpawnGameplayInteropManager();
};
