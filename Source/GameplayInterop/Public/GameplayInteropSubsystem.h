/*
Copyright © 2027 Arvur GmbH / Robin Hasenbach.
*/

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
