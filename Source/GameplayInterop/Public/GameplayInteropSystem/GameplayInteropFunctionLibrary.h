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

	#pragma region Common Action Payload

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Common Actions|Payload", meta = (DisplayName = "Make Common Action Payload - Damage"))
	static FPropertiesCollection MakeCommonActionPayload_Damage(UPARAM(DisplayName = "Damage Amount") double Amount);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Common Actions|Payload", meta = (DisplayName = "Break Common Action Payload - Damage"))
	static void BreakCommonActionPayload_Damage(const FPropertiesCollection& Payload, UPARAM(DisplayName = "Success") bool& Success, UPARAM(DisplayName = "Damage Amount") double& Amount);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Common Actions|Payload", meta = (DisplayName = "Make Common Action Payload - Heal"))
	static FPropertiesCollection MakeCommonActionPayload_Heal(UPARAM(DisplayName = "Heal Amount") double Amount);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Common Actions|Payload", meta = (DisplayName = "Break Common Action Payload - Heal"))
	static void BreakCommonActionPayload_Heal(const FPropertiesCollection& Payload, UPARAM(DisplayName = "Success") bool& Success, UPARAM(DisplayName = "Heal Amount") double& Amount);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Common Actions|Payload", meta = (DisplayName = "Make Common Action Payload - Repair"))
	static FPropertiesCollection MakeCommonActionPayload_Repair(UPARAM(DisplayName = "Repair Amount") double Amount);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Common Actions|Payload", meta = (DisplayName = "Break Common Action Payload - Repair"))
	static void BreakCommonActionPayload_Repair(const FPropertiesCollection& Payload, UPARAM(DisplayName = "Success") bool& Success, UPARAM(DisplayName = "Repair Amount") double& Amount);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Common Actions|Payload", meta = (DisplayName = "Make Common Action Payload - Set Holding Style"))
	static FPropertiesCollection MakeCommonActionPayload_SetHoldingStyle(UPARAM(DisplayName = "Holding Style") const FString& HoldingStyle);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Common Actions|Payload", meta = (DisplayName = "Break Common Action Payload - Set Holding Style"))
	static void BreakCommonActionPayload_SetHoldingStyle(const FPropertiesCollection& Payload, UPARAM(DisplayName = "Success") bool& Success, UPARAM(DisplayName = "Holding Style") FString& HoldingStyle);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Common Actions|Payload", meta = (DisplayName = "Make Common Action Payload - Set Target Location"))
	static FPropertiesCollection MakeCommonActionPayload_SetTargetLocation(UPARAM(DisplayName = "Target Location") const FVector& Location);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Common Actions|Payload", meta = (DisplayName = "Break Common Action Payload - Set Target Location"))
	static void BreakCommonActionPayload_SetTargetLocation(const FPropertiesCollection& Payload, UPARAM(DisplayName = "Success") bool& Success, UPARAM(DisplayName = "Target Location") FVector& Location);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Common Actions|Payload", meta = (DisplayName = "Make Common Action Payload - Set Origin Location"))
	static FPropertiesCollection MakeCommonActionPayload_SetOriginLocation(UPARAM(DisplayName = "Origin Location") const FVector& Location);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Common Actions|Payload", meta = (DisplayName = "Break Common Action Payload - Set Origin Location"))
	static void BreakCommonActionPayload_SetOriginLocation(const FPropertiesCollection& Payload, UPARAM(DisplayName = "Success") bool& Success, UPARAM(DisplayName = "Origin Location") FVector& Location);


	#pragma endregion

	#pragma region Payload

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static FPropertiesCollection& AddPayloadBool(UPARAM(ref) FPropertiesCollection& Payload, FName Name, bool Value);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static FPropertiesCollection& AddPayloadBoolArray(UPARAM(ref) FPropertiesCollection& Payload, FName Name, TArray<bool> Values);

	#pragma endregion
};