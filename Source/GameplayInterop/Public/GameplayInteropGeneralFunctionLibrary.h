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

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Units")
	static EGameplayInteropUnitsOfMeasurement_Ratio GetDefaultUnitOfMeasurementForRatio();

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Units")
	static EGameplayInteropUnitsOfMeasurement_Time GetDefaultUnitOfMeasurementForTime();

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Units")
	static EGameplayInteropUnitsOfMeasurement_DistanceAndLength GetDefaultUnitOfMeasurementForDistanceAndLength();

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Units")
	static EGameplayInteropUnitsOfMeasurement_VelocityAndSpeed GetDefaultUnitOfMeasurementForVelocityAndSpeed();

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Units")
	static EGameplayInteropUnitsOfMeasurement_Acceleration GetDefaultUnitOfMeasurementForAcceleration();

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Units")
	static EGameplayInteropUnitsOfMeasurement_Angles GetDefaultUnitOfMeasurementForAngles();

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Units")
	static EGameplayInteropUnitsOfMeasurement_AngularVelocity GetDefaultUnitOfMeasurementForAngularVelocity();

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Units")
	static EGameplayInteropUnitsOfMeasurement_LuminousFlux GetDefaultUnitOfMeasurementForLuminousFlux();

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Units")
	static EGameplayInteropUnitsOfMeasurement_LuminousIntensity GetDefaultUnitOfMeasurementForLuminousIntensity();

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Units")
	static EGameplayInteropUnitsOfMeasurement_Illuminance GetDefaultUnitOfMeasurementForIlluminance();

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Units")
	static EGameplayInteropUnitsOfMeasurement_Luminance GetDefaultUnitOfMeasurementForLuminance();

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Units")
	static EGameplayInteropUnitsOfMeasurement_Temperature GetDefaultUnitOfMeasurementForTemperature();

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Units")
	static EGameplayInteropUnitsOfMeasurement_Mass GetDefaultUnitOfMeasurementForMass();

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Units")
	static EGameplayInteropUnitsOfMeasurement_Density GetDefaultUnitOfMeasurementForDensity();

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Units")
	static EGameplayInteropUnitsOfMeasurement_Pressure GetDefaultUnitOfMeasurementForPressure();

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Units")
	static EGameplayInteropUnitsOfMeasurement_DigitalInformation GetDefaultUnitOfMeasurementForDigitalInformation();

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Units")
	static EGameplayInteropUnitsOfMeasurement_Frequency GetDefaultUnitOfMeasurementForFrequency();

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Units")
	static EGameplayInteropUnitsOfMeasurement_ElectricalCurrent GetDefaultUnitOfMeasurementForElectricalCurrent();

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Units")
	static EGameplayInteropUnitsOfMeasurement_ElectricalVoltage GetDefaultUnitOfMeasurementForElectricalVoltage();

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Units")
	static EGameplayInteropUnitsOfMeasurement_ElectricalResistance GetDefaultUnitOfMeasurementForElectricalResistance();

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Units")
	static EGameplayInteropUnitsOfMeasurement_ElectricalPower GetDefaultUnitOfMeasurementForElectricalPower();

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Units")
	static EGameplayInteropUnitsOfMeasurement_ElectricalCharge GetDefaultUnitOfMeasurementForElectricalCharge();

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Units")
	static EGameplayInteropUnitsOfMeasurement_ElectricalEnergy GetDefaultUnitOfMeasurementForElectricalEnergy();

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Units")
	static EGameplayInteropUnitsOfMeasurement_ElectricalPowerConsumption GetDefaultUnitOfMeasurementForElectricalPowerConsumption();

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Units")
	static EGameplayInteropUnitsOfMeasurementType GetUnitOfMeasurementType(EGameplayInteropUnitsOfMeasurement Unit);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Units")
	static EGameplayInteropUnitsOfMeasurement_Ratio GetUnitOfMeasurementForRatio(EGameplayInteropUnitsOfMeasurement Unit);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Units")
	static EGameplayInteropUnitsOfMeasurement_Time GetUnitOfMeasurementForTime(EGameplayInteropUnitsOfMeasurement Unit);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Units")
	static EGameplayInteropUnitsOfMeasurement_DistanceAndLength GetUnitOfMeasurementForDistanceAndLength(EGameplayInteropUnitsOfMeasurement Unit);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Units")
	static EGameplayInteropUnitsOfMeasurement_VelocityAndSpeed GetUnitOfMeasurementForVelocityAndSpeed(EGameplayInteropUnitsOfMeasurement Unit);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Units")
	static EGameplayInteropUnitsOfMeasurement_Acceleration GetUnitOfMeasurementForAcceleration(EGameplayInteropUnitsOfMeasurement Unit);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Units")
	static EGameplayInteropUnitsOfMeasurement_Angles GetUnitOfMeasurementForAngles(EGameplayInteropUnitsOfMeasurement Unit);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Units")
	static EGameplayInteropUnitsOfMeasurement_AngularVelocity GetUnitOfMeasurementForAngularVelocity(EGameplayInteropUnitsOfMeasurement Unit);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Units")
	static EGameplayInteropUnitsOfMeasurement_LuminousFlux GetUnitOfMeasurementForLuminousFlux(EGameplayInteropUnitsOfMeasurement Unit);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Units")
	static EGameplayInteropUnitsOfMeasurement_LuminousIntensity GetUnitOfMeasurementForLuminousIntensity(EGameplayInteropUnitsOfMeasurement Unit);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Units")
	static EGameplayInteropUnitsOfMeasurement_Illuminance GetUnitOfMeasurementForIlluminance(EGameplayInteropUnitsOfMeasurement Unit);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Units")
	static EGameplayInteropUnitsOfMeasurement_Luminance GetUnitOfMeasurementForLuminance(EGameplayInteropUnitsOfMeasurement Unit);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Units")
	static EGameplayInteropUnitsOfMeasurement_Temperature GetUnitOfMeasurementForTemperature(EGameplayInteropUnitsOfMeasurement Unit);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Units")
	static EGameplayInteropUnitsOfMeasurement_Mass GetUnitOfMeasurementForMass(EGameplayInteropUnitsOfMeasurement Unit);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Units")
	static EGameplayInteropUnitsOfMeasurement_Density GetUnitOfMeasurementForDensity(EGameplayInteropUnitsOfMeasurement Unit);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Units")
	static EGameplayInteropUnitsOfMeasurement_Pressure GetUnitOfMeasurementForPressure(EGameplayInteropUnitsOfMeasurement Unit);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Units")
	static EGameplayInteropUnitsOfMeasurement_DigitalInformation GetUnitOfMeasurementForDigitalInformation(EGameplayInteropUnitsOfMeasurement Unit);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Units")
	static EGameplayInteropUnitsOfMeasurement_Frequency GetUnitOfMeasurementForFrequency(EGameplayInteropUnitsOfMeasurement Unit);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Units")
	static EGameplayInteropUnitsOfMeasurement_ElectricalCurrent GetUnitOfMeasurementForElectricalCurrent(EGameplayInteropUnitsOfMeasurement Unit);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Units")
	static EGameplayInteropUnitsOfMeasurement_ElectricalVoltage GetUnitOfMeasurementForElectricalVoltage(EGameplayInteropUnitsOfMeasurement Unit);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Units")
	static EGameplayInteropUnitsOfMeasurement_ElectricalResistance GetUnitOfMeasurementForElectricalResistance(EGameplayInteropUnitsOfMeasurement Unit);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Units")
	static EGameplayInteropUnitsOfMeasurement_ElectricalPower GetUnitOfMeasurementForElectricalPower(EGameplayInteropUnitsOfMeasurement Unit);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Units")
	static EGameplayInteropUnitsOfMeasurement_ElectricalCharge GetUnitOfMeasurementForElectricalCharge(EGameplayInteropUnitsOfMeasurement Unit);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Units")
	static EGameplayInteropUnitsOfMeasurement_ElectricalEnergy GetUnitOfMeasurementForElectricalEnergy(EGameplayInteropUnitsOfMeasurement Unit);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Units")
	static EGameplayInteropUnitsOfMeasurement_ElectricalPowerConsumption GetUnitOfMeasurementForElectricalPowerConsumption(EGameplayInteropUnitsOfMeasurement Unit);

	#pragma endregion

	UFUNCTION(meta = (WorldContext = "WorldContextObject"))
	static AGameplayInteropManager* GetGameplayInteropManager(UObject* WorldContextObject);

	static AGameplayInteropPlayerHandle* FindPlayerHandle(AActor* Target, FString& OutMessage);
};