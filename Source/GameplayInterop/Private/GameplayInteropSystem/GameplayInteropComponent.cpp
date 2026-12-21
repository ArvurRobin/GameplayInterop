//	Copyright © 2027 Robin Hasenbach
//	SPDX-License-Identifier: Apache-2.0
//
//=============================================================================
//	PLUGIN:		GameplayInterop
//	MODULE:		GameplayInterop
//	FILE:		GameplayInteropComponent.cpp
//
//	DESCRIPTION:
//	Implements Actor communication and interoperability, including
//	Action handling, Event broadcasting, and interaction with other Actors.
//=============================================================================

#include "GameplayInteropSystem/GameplayInteropComponent.h"

UGameplayInteropComponent::UGameplayInteropComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	PrimaryComponentTick.bTickEvenWhenPaused = false;
	PrimaryComponentTick.bStartWithTickEnabled = false;
	SetIsReplicatedByDefault(true);
	SetAutoActivate(true);
}

void UGameplayInteropComponent::SendAction_Implementation(AActor* ActionSource, FName ActionName, const FPropertiesCollection& Payload)
{
	OnActionReceived.Broadcast(ActionName, Payload, ActionSource);
}

void UGameplayInteropComponent::SendCommonAction_Implementation(AActor* ActionSource, EGameplayInteropCommonActions CommonAction, const FPropertiesCollection& Payload)
{
	OnCommonActionReceived.Broadcast(CommonAction, Payload, ActionSource);
}