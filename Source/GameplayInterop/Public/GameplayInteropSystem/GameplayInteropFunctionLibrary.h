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

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Common Actions|Payload", meta = (DisplayName = "Make Common Action Payload - Drop At"))
	static FPropertiesCollection MakeCommonActionPayload_DropAt(UPARAM(DisplayName = "Location") const FVector& Location, UPARAM(DisplayName = "Rotation") const FRotator& Rotation);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Common Actions|Payload", meta = (DisplayName = "Break Common Action Payload - Drop At"))
	static void BreakCommonActionPayload_DropAt(const FPropertiesCollection& Payload, UPARAM(DisplayName = "Success") bool& Success, UPARAM(DisplayName = "Location") FVector& Location, UPARAM(DisplayName = "Rotation") FRotator& Rotation);


	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Common Actions|Payload", meta = (DisplayName = "Make Common Action Payload - Picked Up By"))
	static FPropertiesCollection MakeCommonActionPayload_PickedUpBy(UPARAM(DisplayName = "Actor") AActor* Actor);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Common Actions|Payload", meta = (DisplayName = "Break Common Action Payload - Picked Up By"))
	static void BreakCommonActionPayload_PickedUpBy(const FPropertiesCollection& Payload, UPARAM(DisplayName = "Success") bool& Success, UPARAM(DisplayName = "Actor") AActor*& Actor);


	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Common Actions|Payload", meta = (DisplayName = "Make Common Action Payload - Transfer To"))
	static FPropertiesCollection MakeCommonActionPayload_TransferTo(UPARAM(DisplayName = "Actor") AActor* Actor);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Common Actions|Payload", meta = (DisplayName = "Break Common Action Payload - Transfer To"))
	static void BreakCommonActionPayload_TransferTo(const FPropertiesCollection& Payload, UPARAM(DisplayName = "Success") bool& Success, UPARAM(DisplayName = "Actor") AActor*& Actor);


	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Common Actions|Payload", meta = (DisplayName = "Make Common Action Payload - Start Follow"))
	static FPropertiesCollection MakeCommonActionPayload_StartFollow(UPARAM(DisplayName = "Actor") AActor* Actor);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Common Actions|Payload", meta = (DisplayName = "Break Common Action Payload - Start Follow"))
	static void BreakCommonActionPayload_StartFollow(const FPropertiesCollection& Payload, UPARAM(DisplayName = "Success") bool& Success, UPARAM(DisplayName = "Actor") AActor*& Actor);

	#pragma endregion

	#pragma region Payload

	// Bool
	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static FPropertiesCollection& AddPayloadBool(UPARAM(ref) FPropertiesCollection& Payload, FName Name, bool Value);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static FPropertiesCollection& AddPayloadBoolArray(UPARAM(ref) FPropertiesCollection& Payload, FName Name, TArray<bool> Values);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static void GetPayloadBool(const FPropertiesCollection& Payload, FName Name, UPARAM(DisplayName = "Found") bool& Found, UPARAM(DisplayName = "Value") bool& Value);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static void GetPayloadBoolArray(const FPropertiesCollection& Payload, FName Name, UPARAM(DisplayName = "Found") bool& Found, UPARAM(DisplayName = "Values") TArray<bool>& Values);

	// Byte
	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static FPropertiesCollection& AddPayloadByte(UPARAM(ref) FPropertiesCollection& Payload, FName Name, uint8 Value);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static FPropertiesCollection& AddPayloadByteArray(UPARAM(ref) FPropertiesCollection& Payload, FName Name, const TArray<uint8>& Values);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static void GetPayloadByte(const FPropertiesCollection& Payload, FName Name, UPARAM(DisplayName = "Found") bool& Found, UPARAM(DisplayName = "Value") uint8& Value);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static void GetPayloadByteArray(const FPropertiesCollection& Payload, FName Name, UPARAM(DisplayName = "Found") bool& Found, UPARAM(DisplayName = "Values") TArray<uint8>& Values);

	// Integer
	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static FPropertiesCollection& AddPayloadInteger(UPARAM(ref) FPropertiesCollection& Payload, FName Name, int32 Value);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static FPropertiesCollection& AddPayloadIntegerArray(UPARAM(ref) FPropertiesCollection& Payload, FName Name, const TArray<int32>& Values);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static void GetPayloadInteger(const FPropertiesCollection& Payload, FName Name, UPARAM(DisplayName = "Found") bool& Found, UPARAM(DisplayName = "Value") int32& Value);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static void GetPayloadIntegerArray(const FPropertiesCollection& Payload, FName Name, UPARAM(DisplayName = "Found") bool& Found, UPARAM(DisplayName = "Values") TArray<int32>& Values);

	// Integer64
	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static FPropertiesCollection& AddPayloadInteger64(UPARAM(ref) FPropertiesCollection& Payload, FName Name, int64 Value);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static FPropertiesCollection& AddPayloadInteger64Array(UPARAM(ref) FPropertiesCollection& Payload, FName Name, const TArray<int64>& Values);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static void GetPayloadInteger64(const FPropertiesCollection& Payload, FName Name, UPARAM(DisplayName = "Found") bool& Found, UPARAM(DisplayName = "Value") int64& Value);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static void GetPayloadInteger64Array(const FPropertiesCollection& Payload, FName Name, UPARAM(DisplayName = "Found") bool& Found, UPARAM(DisplayName = "Values") TArray<int64>& Values);

	// Float
	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static FPropertiesCollection& AddPayloadFloat(UPARAM(ref) FPropertiesCollection& Payload, FName Name, double Value);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static FPropertiesCollection& AddPayloadFloatArray(UPARAM(ref) FPropertiesCollection& Payload, FName Name, const TArray<double>& Values);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static void GetPayloadFloat(const FPropertiesCollection& Payload, FName Name, UPARAM(DisplayName = "Found") bool& Found, UPARAM(DisplayName = "Value") double& Value);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static void GetPayloadFloatArray(const FPropertiesCollection& Payload, FName Name, UPARAM(DisplayName = "Found") bool& Found, UPARAM(DisplayName = "Values") TArray<double>& Values);

	// String
	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static FPropertiesCollection& AddPayloadString(UPARAM(ref) FPropertiesCollection& Payload, FName Name, const FString& Value);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static FPropertiesCollection& AddPayloadStringArray(UPARAM(ref) FPropertiesCollection& Payload, FName Name, const TArray<FString>& Values);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static void GetPayloadString(const FPropertiesCollection& Payload, FName Name, UPARAM(DisplayName = "Found") bool& Found, UPARAM(DisplayName = "Value") FString& Value);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static void GetPayloadStringArray(const FPropertiesCollection& Payload, FName Name, UPARAM(DisplayName = "Found") bool& Found, UPARAM(DisplayName = "Values") TArray<FString>& Values);

	// Vector
	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static FPropertiesCollection& AddPayloadVector(UPARAM(ref) FPropertiesCollection& Payload, FName Name, const FVector& Value);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static FPropertiesCollection& AddPayloadVectorArray(UPARAM(ref) FPropertiesCollection& Payload, FName Name, const TArray<FVector>& Values);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static void GetPayloadVector(const FPropertiesCollection& Payload, FName Name, UPARAM(DisplayName = "Found") bool& Found, UPARAM(DisplayName = "Value") FVector& Value);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static void GetPayloadVectorArray(const FPropertiesCollection& Payload, FName Name, UPARAM(DisplayName = "Found") bool& Found, UPARAM(DisplayName = "Values") TArray<FVector>& Values);

	// Rotator
	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static FPropertiesCollection& AddPayloadRotator(UPARAM(ref) FPropertiesCollection& Payload, FName Name, const FRotator& Value);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static FPropertiesCollection& AddPayloadRotatorArray(UPARAM(ref) FPropertiesCollection& Payload, FName Name, const TArray<FRotator>& Values);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static void GetPayloadRotator(const FPropertiesCollection& Payload, FName Name, UPARAM(DisplayName = "Found") bool& Found, UPARAM(DisplayName = "Value") FRotator& Value);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static void GetPayloadRotatorArray(const FPropertiesCollection& Payload, FName Name, UPARAM(DisplayName = "Found") bool& Found, UPARAM(DisplayName = "Values") TArray<FRotator>& Values);

	// Transform
	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static FPropertiesCollection& AddPayloadTransform(UPARAM(ref) FPropertiesCollection& Payload, FName Name, const FTransform& Value);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static FPropertiesCollection& AddPayloadTransformArray(UPARAM(ref) FPropertiesCollection& Payload, FName Name, const TArray<FTransform>& Values);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static void GetPayloadTransform(const FPropertiesCollection& Payload, FName Name, UPARAM(DisplayName = "Found") bool& Found, UPARAM(DisplayName = "Value") FTransform& Value);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static void GetPayloadTransformArray(const FPropertiesCollection& Payload, FName Name, UPARAM(DisplayName = "Found") bool& Found, UPARAM(DisplayName = "Values") TArray<FTransform>& Values);

	// Vector2D
	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static FPropertiesCollection& AddPayloadVector2D(UPARAM(ref) FPropertiesCollection& Payload, FName Name, const FVector2D& Value);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static FPropertiesCollection& AddPayloadVector2DArray(UPARAM(ref) FPropertiesCollection& Payload, FName Name, const TArray<FVector2D>& Values);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static void GetPayloadVector2D(const FPropertiesCollection& Payload, FName Name, UPARAM(DisplayName = "Found") bool& Found, UPARAM(DisplayName = "Value") FVector2D& Value);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static void GetPayloadVector2DArray(const FPropertiesCollection& Payload, FName Name, UPARAM(DisplayName = "Found") bool& Found, UPARAM(DisplayName = "Values") TArray<FVector2D>& Values);

	// Linear Color
	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static FPropertiesCollection& AddPayloadLinearColor(UPARAM(ref) FPropertiesCollection& Payload, FName Name, const FLinearColor& Value);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static FPropertiesCollection& AddPayloadLinearColorArray(UPARAM(ref) FPropertiesCollection& Payload, FName Name, const TArray<FLinearColor>& Values);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static void GetPayloadLinearColor(const FPropertiesCollection& Payload, FName Name, UPARAM(DisplayName = "Found") bool& Found, UPARAM(DisplayName = "Value") FLinearColor& Value);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static void GetPayloadLinearColorArray(const FPropertiesCollection& Payload, FName Name, UPARAM(DisplayName = "Found") bool& Found, UPARAM(DisplayName = "Values") TArray<FLinearColor>& Values);

	// Actor Object Reference
	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static FPropertiesCollection& AddPayloadActorObjectReference(UPARAM(ref) FPropertiesCollection& Payload, FName Name, AActor* Value);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static FPropertiesCollection& AddPayloadActorObjectReferenceArray(UPARAM(ref) FPropertiesCollection& Payload, FName Name, const TArray<AActor*>& Values);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static void GetPayloadActorObjectReference(const FPropertiesCollection& Payload, FName Name, UPARAM(DisplayName = "Found") bool& Found, UPARAM(DisplayName = "Value") AActor*& Value);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static void GetPayloadActorObjectReferenceArray(const FPropertiesCollection& Payload, FName Name, UPARAM(DisplayName = "Found") bool& Found, UPARAM(DisplayName = "Values") TArray<AActor*>& Values);

	// Actor Class Reference
	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static FPropertiesCollection& AddPayloadActorClassReference(UPARAM(ref) FPropertiesCollection& Payload, FName Name, TSubclassOf<AActor> Value);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static FPropertiesCollection& AddPayloadActorClassReferenceArray(UPARAM(ref) FPropertiesCollection& Payload, FName Name, const TArray<TSubclassOf<AActor>>& Values);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static void GetPayloadActorClassReference(const FPropertiesCollection& Payload, FName Name, UPARAM(DisplayName = "Found") bool& Found, UPARAM(DisplayName = "Value") TSubclassOf<AActor>& Value);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static void GetPayloadActorClassReferenceArray(const FPropertiesCollection& Payload, FName Name, UPARAM(DisplayName = "Found") bool& Found, UPARAM(DisplayName = "Values") TArray<TSubclassOf<AActor>>& Values);

	// Object Reference
	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static FPropertiesCollection& AddPayloadObjectReference(UPARAM(ref) FPropertiesCollection& Payload, FName Name, UObject* Value);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static FPropertiesCollection& AddPayloadObjectReferenceArray(UPARAM(ref) FPropertiesCollection& Payload, FName Name, const TArray<UObject*>& Values);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static void GetPayloadObjectReference(const FPropertiesCollection& Payload, FName Name, UPARAM(DisplayName = "Found") bool& Found, UPARAM(DisplayName = "Value") UObject*& Value);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static void GetPayloadObjectReferenceArray(const FPropertiesCollection& Payload, FName Name, UPARAM(DisplayName = "Found") bool& Found, UPARAM(DisplayName = "Values") TArray<UObject*>& Values);

	// Object Class Reference
	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static FPropertiesCollection& AddPayloadObjectClassReference(UPARAM(ref) FPropertiesCollection& Payload, FName Name, TSubclassOf<UObject> Value);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static FPropertiesCollection& AddPayloadObjectClassReferenceArray(UPARAM(ref) FPropertiesCollection& Payload, FName Name, const TArray<TSubclassOf<UObject>>& Values);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static void GetPayloadObjectClassReference(const FPropertiesCollection& Payload, FName Name, UPARAM(DisplayName = "Found") bool& Found, UPARAM(DisplayName = "Value") TSubclassOf<UObject>& Value);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static void GetPayloadObjectClassReferenceArray(const FPropertiesCollection& Payload, FName Name, UPARAM(DisplayName = "Found") bool& Found, UPARAM(DisplayName = "Values") TArray<TSubclassOf<UObject>>& Values);

	// Actor Component Object Reference
	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static FPropertiesCollection& AddPayloadActorComponentObjectReference(UPARAM(ref) FPropertiesCollection& Payload, FName Name, UActorComponent* Value);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static FPropertiesCollection& AddPayloadActorComponentObjectReferenceArray(UPARAM(ref) FPropertiesCollection& Payload, FName Name, const TArray<UActorComponent*>& Values);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static void GetPayloadActorComponentObjectReference(const FPropertiesCollection& Payload, FName Name, UPARAM(DisplayName = "Found") bool& Found, UPARAM(DisplayName = "Value") UActorComponent*& Value);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static void GetPayloadActorComponentObjectReferenceArray(const FPropertiesCollection& Payload, FName Name, UPARAM(DisplayName = "Found") bool& Found, UPARAM(DisplayName = "Values") TArray<UActorComponent*>& Values);

	// Actor Component Class Reference
	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static FPropertiesCollection& AddPayloadActorComponentClassReference(UPARAM(ref) FPropertiesCollection& Payload, FName Name, TSubclassOf<UActorComponent> Value);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static FPropertiesCollection& AddPayloadActorComponentClassReferenceArray(UPARAM(ref) FPropertiesCollection& Payload, FName Name, const TArray<TSubclassOf<UActorComponent>>& Values);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static void GetPayloadActorComponentClassReference(const FPropertiesCollection& Payload, FName Name, UPARAM(DisplayName = "Found") bool& Found, UPARAM(DisplayName = "Value") TSubclassOf<UActorComponent>& Value);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static void GetPayloadActorComponentClassReferenceArray(const FPropertiesCollection& Payload, FName Name, UPARAM(DisplayName = "Found") bool& Found, UPARAM(DisplayName = "Values") TArray<TSubclassOf<UActorComponent>>& Values);

	// Texture2D Reference
	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static FPropertiesCollection& AddPayloadTexture2DReference(UPARAM(ref) FPropertiesCollection& Payload, FName Name, UTexture2D* Value);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static FPropertiesCollection& AddPayloadTexture2DReferenceArray(UPARAM(ref) FPropertiesCollection& Payload, FName Name, const TArray<UTexture2D*>& Values);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static void GetPayloadTexture2DReference(const FPropertiesCollection& Payload, FName Name, UPARAM(DisplayName = "Found") bool& Found, UPARAM(DisplayName = "Value") UTexture2D*& Value);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static void GetPayloadTexture2DReferenceArray(const FPropertiesCollection& Payload, FName Name, UPARAM(DisplayName = "Found") bool& Found, UPARAM(DisplayName = "Values") TArray<UTexture2D*>& Values);

	// Material Reference
	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static FPropertiesCollection& AddPayloadMaterialReference(UPARAM(ref) FPropertiesCollection& Payload, FName Name, UMaterialInterface* Value);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static FPropertiesCollection& AddPayloadMaterialReferenceArray(UPARAM(ref) FPropertiesCollection& Payload, FName Name, const TArray<UMaterialInterface*>& Values);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static void GetPayloadMaterialReference(const FPropertiesCollection& Payload, FName Name, UPARAM(DisplayName = "Found") bool& Found, UPARAM(DisplayName = "Value") UMaterialInterface*& Value);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static void GetPayloadMaterialReferenceArray(const FPropertiesCollection& Payload, FName Name, UPARAM(DisplayName = "Found") bool& Found, UPARAM(DisplayName = "Values") TArray<UMaterialInterface*>& Values);

	// Static Mesh Reference
	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static FPropertiesCollection& AddPayloadStaticMeshReference(UPARAM(ref) FPropertiesCollection& Payload, FName Name, UStaticMesh* Value);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static FPropertiesCollection& AddPayloadStaticMeshReferenceArray(UPARAM(ref) FPropertiesCollection& Payload, FName Name, const TArray<UStaticMesh*>& Values);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static void GetPayloadStaticMeshReference(const FPropertiesCollection& Payload, FName Name, UPARAM(DisplayName = "Found") bool& Found, UPARAM(DisplayName = "Value") UStaticMesh*& Value);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static void GetPayloadStaticMeshReferenceArray(const FPropertiesCollection& Payload, FName Name, UPARAM(DisplayName = "Found") bool& Found, UPARAM(DisplayName = "Values") TArray<UStaticMesh*>& Values);

	// Skeletal Mesh Reference
	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static FPropertiesCollection& AddPayloadSkeletalMeshReference(UPARAM(ref) FPropertiesCollection& Payload, FName Name, USkeletalMesh* Value);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static FPropertiesCollection& AddPayloadSkeletalMeshReferenceArray(UPARAM(ref) FPropertiesCollection& Payload, FName Name, const TArray<USkeletalMesh*>& Values);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static void GetPayloadSkeletalMeshReference(const FPropertiesCollection& Payload, FName Name, UPARAM(DisplayName = "Found") bool& Found, UPARAM(DisplayName = "Value") USkeletalMesh*& Value);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static void GetPayloadSkeletalMeshReferenceArray(const FPropertiesCollection& Payload, FName Name, UPARAM(DisplayName = "Found") bool& Found, UPARAM(DisplayName = "Values") TArray<USkeletalMesh*>& Values);

	// Sound Reference
	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static FPropertiesCollection& AddPayloadSoundReference(UPARAM(ref) FPropertiesCollection& Payload, FName Name, USoundBase* Value);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static FPropertiesCollection& AddPayloadSoundReferenceArray(UPARAM(ref) FPropertiesCollection& Payload, FName Name, const TArray<USoundBase*>& Values);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static void GetPayloadSoundReference(const FPropertiesCollection& Payload, FName Name, UPARAM(DisplayName = "Found") bool& Found, UPARAM(DisplayName = "Value") USoundBase*& Value);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static void GetPayloadSoundReferenceArray(const FPropertiesCollection& Payload, FName Name, UPARAM(DisplayName = "Found") bool& Found, UPARAM(DisplayName = "Values") TArray<USoundBase*>& Values);

	// Niagara System Reference
	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static FPropertiesCollection& AddPayloadNiagaraSystemReference(UPARAM(ref) FPropertiesCollection& Payload, FName Name, UNiagaraSystem* Value);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static FPropertiesCollection& AddPayloadNiagaraSystemReferenceArray(UPARAM(ref) FPropertiesCollection& Payload, FName Name, const TArray<UNiagaraSystem*>& Values);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static void GetPayloadNiagaraSystemReference(const FPropertiesCollection& Payload, FName Name, UPARAM(DisplayName = "Found") bool& Found, UPARAM(DisplayName = "Value") UNiagaraSystem*& Value);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Actions|Payload")
	static void GetPayloadNiagaraSystemReferenceArray(const FPropertiesCollection& Payload, FName Name, UPARAM(DisplayName = "Found") bool& Found, UPARAM(DisplayName = "Values") TArray<UNiagaraSystem*>& Values);
	#pragma endregion

	#pragma region Send Query

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Queries|Send")
	static bool SendQuery(AActor* Target, AActor* QuerySource, FName QueryName, const FPropertiesCollection& Payload, FPropertiesCollection& QueryResult, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Queries|Send")
	static bool SendCommonQuery(AActor* Target, AActor* QuerySource, EGameplayInteropCommonQueries CommonQuery, const FPropertiesCollection& Payload, FPropertiesCollection& QueryResult, FString& Message);

	#pragma endregion
};