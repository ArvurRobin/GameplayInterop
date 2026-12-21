//	Copyright © 2027 Robin Hasenbach
//	SPDX-License-Identifier: Apache-2.0
//
//=============================================================================
//	PLUGIN:		GameplayInterop
//	MODULE:		GameplayInterop
//	FILE:		GameplayInteropFunctionLibrary.h
//
//	DESCRIPTION:
//	Component providing Actors with Gameplay Interop functionality,
//	allowing them to discover, communicate, and interact with other Actors.
//=============================================================================

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "../GameplayInteropGeneralStructs.h"
#include "GameplayInteropFunctionLibrary.generated.h"

class AActor;
class UActorComponent;
class UGameplayInteropComponent;
class AGameplayInteropPlayerHandle;
class UMaterialInterface;
class UNiagaraSystem;
class UObject;
class USkeletalMesh;
class USoundBase;
class UStaticMesh;
class UTexture2D;

UCLASS()
class GAMEPLAYINTEROP_API UGameplayInteropFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	#pragma region Component Helpers

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Component")
	static bool HasGameplayInteropComponent(const AActor* Actor);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Component")
	static UGameplayInteropComponent* GetGameplayInteropComponent(const AActor* Actor);

	#pragma endregion

	#pragma region Common Actions Helpers

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Common Actions")
	static bool GetCommonActionName(const EGameplayInteropCommonActions CommonAction, FName& Name);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Common Actions")
	static bool GetCommonActionFromName(const FName ActionName, EGameplayInteropCommonActions& CommonAction);

	#pragma endregion

	#pragma region Send Action

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Actions|Send")
	static bool SendAction(AActor* Target, AActor* ActionSource, FName ActionName, const FPropertiesCollection& Payload, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Actions|Send")
	static bool SendCommonAction(AActor* Target, AActor* ActionSource, EGameplayInteropCommonActions Action, const FPropertiesCollection& Payload, bool bReliable, FString& Message);

	#pragma endregion

	#pragma region Payload

	#pragma endregion
};