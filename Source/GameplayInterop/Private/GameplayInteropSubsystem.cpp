//	Copyright © 2027 Robin Hasenbach
//	SPDX-License-Identifier: Apache-2.0
//
//=============================================================================
//	PLUGIN:		GameplayInterop
//	MODULE:		GameplayInterop
//	FILE:		GameplayInteropSubsystem.cpp
//
//	DESCRIPTION:
//	Implements the GameplayInterop Subsystem and its integration with
//	the Unreal Engine lifecycle.
//=============================================================================

#include "GameplayInteropSubsystem.h"

void UGameplayInteropSubsystem::PostInitialize()
{
	Super::PostInitialize();

	// The World this Modularity Subsystem lives in
	UWorld* World = GetWorld();

	// Check if we are currently in Runtime!
	// We don't need to do this in Editor!!!
	if (World->IsEditorWorld())
	{
		if (!World->IsPlayInEditor())
		{
			return;
		}
	}

	// Check if this is the Server / Host or if at Singleplayer (Standalone)!
	// If this is a Client we don't do this!!!
	ENetMode NetMode = World->GetNetMode();
	if (NetMode == ENetMode::NM_Client)
	{
		return;
	}

	// Delay for one Frame, then spawn Modularity Manager
	GetWorld()->GetTimerManager().SetTimer(
		GameplayInteropManagerSpawnTimerHandle,
		this,
		&UGameplayInteropSubsystem::SpawnGameplayInteropManager,
		0.001f,
		false);
}

void UGameplayInteropSubsystem::SpawnGameplayInteropManager()
{
	// The World this Modularity Subsystem lives in
	UWorld* World = GetWorld();

	// Check if we are currently in Runtime!
	// We don't need to do this in Editor!!!
	if (World->IsEditorWorld())
	{
		if (!World->IsPlayInEditor())
		{
			return;
		}
	}

	// Check if this is the Server / Host or if at Singleplayer (Standalone)!
	// If this is a Client we don't do this!!!
	ENetMode NetMode = World->GetNetMode();
	if (NetMode == ENetMode::NM_Client)
	{
		return;
	}

	// Check if there already exists a Modularity Manager in the World!
	// We don't need to spawn a second one if there's already one existing!
	AActor* GameplayInteropManager = UGameplayStatics::GetActorOfClass(World, AGameplayInteropManager::StaticClass());
	if (GameplayInteropManager)
	{
		return;
	}

	// Spawn a Modularity Manager
	FActorSpawnParameters SpawnInfo;
	SpawnInfo.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	SpawnInfo.Name = "GameplayInterop";
	GameplayInteropManager = World->SpawnActor(AGameplayInteropManager::StaticClass(), &FVector::ZeroVector, &FRotator::ZeroRotator, SpawnInfo);
}
