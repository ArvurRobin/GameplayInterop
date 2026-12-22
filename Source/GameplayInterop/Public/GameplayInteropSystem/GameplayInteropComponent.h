//	Copyright © 2027 Robin Hasenbach
//	SPDX-License-Identifier: Apache-2.0
//
//=============================================================================
//	PLUGIN:		GameplayInterop
//	MODULE:		GameplayInterop
//	FILE:		GameplayInteropComponent.h
//
//	DESCRIPTION:
//	Component providing Actors with Gameplay Interop functionality,
//	allowing them to discover, communicate, and interact with other Actors.
//=============================================================================

#pragma once

#include "CoreMinimal.h"
#include "Net/UnrealNetwork.h"
#include "Components/ActorComponent.h"
#include "GameplayInteropStructs.h"
#include "../GameplayInteropGeneralStructs.h"
#include "../PropertiesSystem/PropertiesStructs.h"
#include "GameplayInteropFunctionLibrary.h"
#include "GameplayInteropComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGameplayInteropReceiveActionDelegate, FName, ActionName, FPropertiesCollection, Payload, AActor*, ActionSource);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGameplayInteropReceiveCommonActionDelegate, EGameplayInteropCommonActions, CommonAction, FPropertiesCollection, Payload, AActor*, ActionSource);

UCLASS(BlueprintType, DisplayName = "Gameplay Interop Component", ClassGroup = ("GameplayInterop"), meta = (BlueprintSpawnableComponent, Tooltip = "Component for modular Communication between Actors. Add to Actor and react to incoming Actions or send Actions to others!"))
class GAMEPLAYINTEROP_API UGameplayInteropComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UGameplayInteropComponent();

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Actions")
	FGameplayInteropReceiveCommonActionDelegate OnCommonActionReceived;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Actions")
	FGameplayInteropReceiveActionDelegate OnActionReceived;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "GameplayInterop|Actions", meta = (DisplayName = "Expected Incoming Common Actions"))
	TSet<EGameplayInteropCommonActions> IncomingCommonActions;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "GameplayInterop|Actions", meta = (DisplayName = "Expected Incoming Actions"))
	TSet<FName> IncomingActions;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "GameplayInterop|Actions", meta = (DisplayName = "Registered Outgoing Common Actions"))
	TSet<EGameplayInteropCommonActions> OutgoingCommonActions;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "GameplayInterop|Actions", meta = (DisplayName = "Registered Outgoing Actions"))
	TSet<FName> OutgoingActions;

public:
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Actions")
	void SendAction(AActor* ActionSource, FName ActionName, const FPropertiesCollection& Payload);

	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Actions")
	void SendCommonAction(AActor* ActionSource, EGameplayInteropCommonActions CommonAction, const FPropertiesCollection& Payload);

public:
	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Queries")
	void SendQuery(AActor* QuerySource, FName QueryName, const FPropertiesCollection& Payload, bool& QuerySuccess, FPropertiesCollection& QueryResult);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Queries")
	void SendCommonQuery(AActor* QuerySource, EGameplayInteropCommonQueries CommonQuery, const FPropertiesCollection& Payload, bool& QuerySuccess, FPropertiesCollection& QueryResult);
};