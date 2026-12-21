/*
Copyright © 2027 Arvur GmbH / Robin Hasenbach.
*/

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