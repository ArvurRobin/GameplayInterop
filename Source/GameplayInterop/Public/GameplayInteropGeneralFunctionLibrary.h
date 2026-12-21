//	Copyright © 2027 Robin Hasenbach
//	SPDX-License-Identifier: Apache-2.0
//
//=============================================================================
//	PLUGIN:		GameplayInterop
//	MODULE:		GameplayInterop
//	FILE:		GameplayInteropGeneralFunctionLibrary.h
//
//	DESCRIPTION:
//	Function Library providing general-purpose utility functions shared
//	throughout the GameplayInterop Plugin.
//=============================================================================

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "GameplayInteropSystem/GameplayInteropFunctionLibrary.h"
#include "GameplayInteropSystem/GameplayInteropComponent.h"
#include "GameplayInteropGeneralFunctionLibrary.generated.h"

UCLASS()
class GAMEPLAYINTEROP_API UGameplayInteropGeneralFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	#pragma region Units & Boolean Type Info

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Units")
	static FUnitOfMeasurementInfo GetInfoForUnitOfMeasurement(TEnumAsByte<EGameplayInteropUnitsOfMeasurement> Unit);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Units")
	static TArray<TEnumAsByte<EGameplayInteropUnitsOfMeasurement>> GetUnitsOfMeasurementForType(TEnumAsByte<EGameplayInteropUnitsOfMeasurementType> Type);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Units")
	static FBooleanTypeInfo GetInfoForBooleanType(TEnumAsByte<EGameplayInteropBooleanType> Type);

	#pragma endregion

	UFUNCTION(meta = (WorldContext = "WorldContextObject"))
	static AGameplayInteropManager* GetGameplayInteropManager(UObject* WorldContextObject);

	static AGameplayInteropPlayerHandle* FindPlayerHandle(AActor* Target, FString& OutMessage);
};