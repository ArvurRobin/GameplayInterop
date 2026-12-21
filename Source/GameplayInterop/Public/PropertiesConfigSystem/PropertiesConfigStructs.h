//	Copyright © 2027 Robin Hasenbach
//	SPDX-License-Identifier: Apache-2.0
//
//=============================================================================
//	PLUGIN:		GameplayInterop
//	MODULE:		GameplayInterop
//	FILE:		PropertiesConfigStructs.h
//
//	DESCRIPTION:
//	Contains data structures defining Property Configurations,
//	including their values, metadata, and configuration options.
//=============================================================================

#pragma once

#include "CoreMinimal.h"
#include "GameplayInteropEnums.h"
#include "PropertiesSystem/PropertiesStructs.h"
#include "NiagaraSystem.h"
#include "GameplayInteropUnitUtilities.h"
#include "PropertiesConfigStructs.generated.h"

USTRUCT(BlueprintType, Category = "GameplayInterop|Config", meta = (DisplayName = "Property Config Info"))
struct FPropertyConfigInfo
{
    GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
	FString Category = "";
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
	uint8 SortingIndex = 0;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    FText Description = FText();

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    FText Tooltip = FText();

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    bool IsReadOnly = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    TMap<FName, FString> Metadata;

    FPropertyConfigInfo()
    {
		Category = "";
		SortingIndex = 0;
        Description = FText();
        Tooltip = FText();
        IsReadOnly = false;
        Metadata = TMap<FName, FString>();
    }

    FPropertyConfigInfo(const FString& category, const uint8 sortingIndex, const FText& description, const FText& tooltip, bool isReadOnly, const TMap<FName, FString>& metadata)
    {
		Category = category;
		SortingIndex = sortingIndex;
        Description = description;
        Tooltip = tooltip;
        IsReadOnly = isReadOnly;
        Metadata = metadata;
    }
};

USTRUCT(BlueprintType, Category = "GameplayInterop|Config", meta = (DisplayName = "Bool Config"))
struct FPropertyConfig_Bool
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    bool IsArray = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (EditCondition = "!IsArray", EditConditionHides))
    bool Value = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (EditCondition = "IsArray", EditConditionHides))
    TArray<bool> Values = TArray<bool>();

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    TEnumAsByte<EGameplayInteropBooleanType> Type = EGameplayInteropBooleanType::TrueFalse;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    FPropertyConfigInfo Info = FPropertyConfigInfo();

    FPropertyConfig_Bool()
    {
        IsArray = false;
        Values = TArray<bool>();
        Value = false;
        Type = EGameplayInteropBooleanType::TrueFalse;
        Info = FPropertyConfigInfo();
    }

    FPropertyConfig_Bool(bool value, TEnumAsByte<EGameplayInteropBooleanType> type, const FPropertyConfigInfo& info)
    {
        IsArray = false;
        Value = value;
        Type = type;
        Info = info;
    }

    FPropertyConfig_Bool(const TArray<bool>& values, TEnumAsByte<EGameplayInteropBooleanType> type, const FPropertyConfigInfo& info)
    {
        IsArray = true;
        Values = values;
        Type = type;
        Info = info;
    }
};

USTRUCT(BlueprintType, Category = "GameplayInterop|Config", meta = (DisplayName = "Byte Config"))
struct FPropertyConfig_Byte
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    bool IsArray = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (EditCondition = "!IsArray", EditConditionHides))
    uint8 Value = 0;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (EditCondition = "IsArray", EditConditionHides))
    TArray<uint8> Values = TArray<uint8>();

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement Type"))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurementType> UnitType = EGameplayInteropUnitsOfMeasurementType::Unspecified;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::Ratio", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_Ratio> UnitRatio = EGameplayInteropUnitsOfMeasurement_Ratio::Percentage;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::Time", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_Time> UnitTime = EGameplayInteropUnitsOfMeasurement_Time::Seconds;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::DistanceAndLength", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_DistanceAndLength> UnitDistanceAndLength = EGameplayInteropUnitsOfMeasurement_DistanceAndLength::Meters;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::VelocityAndSpeed", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_VelocityAndSpeed> UnitVelocityAndSpeed = EGameplayInteropUnitsOfMeasurement_VelocityAndSpeed::MetersPerSecond;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::Acceleration", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_Acceleration> UnitAcceleration = EGameplayInteropUnitsOfMeasurement_Acceleration::MetersPerSecondSquared;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::Angles", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_Angles> UnitAngles = EGameplayInteropUnitsOfMeasurement_Angles::Degrees;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::AngularVelocity", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_AngularVelocity> UnitAngularVelocity = EGameplayInteropUnitsOfMeasurement_AngularVelocity::DegreesPerSecond;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::LuminousFlux", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_LuminousFlux> UnitLuminousFlux = EGameplayInteropUnitsOfMeasurement_LuminousFlux::Lumens;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::LuminousIntensity", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_LuminousIntensity> UnitLuminousIntensity = EGameplayInteropUnitsOfMeasurement_LuminousIntensity::Candela;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::Illuminance", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_Illuminance> UnitIlluminance = EGameplayInteropUnitsOfMeasurement_Illuminance::Lux;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::Luminance", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_Luminance> UnitLuminance = EGameplayInteropUnitsOfMeasurement_Luminance::CandelaPerMeterSquared;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::Temperature", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_Temperature> UnitTemperature = EGameplayInteropUnitsOfMeasurement_Temperature::Celsius;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::Mass", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_Mass> UnitMass = EGameplayInteropUnitsOfMeasurement_Mass::Kilograms;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::Density", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_Density> UnitDensity = EGameplayInteropUnitsOfMeasurement_Density::KilogramsPerCubicMeter;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::Pressure", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_Pressure> UnitPressure = EGameplayInteropUnitsOfMeasurement_Pressure::Pascals;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::DigitalInformation", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_DigitalInformation> UnitDigitalInformation = EGameplayInteropUnitsOfMeasurement_DigitalInformation::ByteUnit;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::Frequency", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_Frequency> UnitFrequency = EGameplayInteropUnitsOfMeasurement_Frequency::Hertz;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::ElectricalCurrent", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_ElectricalCurrent> UnitElectricalCurrent = EGameplayInteropUnitsOfMeasurement_ElectricalCurrent::Amperes;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::ElectricalVoltage", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_ElectricalVoltage> UnitElectricalVoltage = EGameplayInteropUnitsOfMeasurement_ElectricalVoltage::Volts;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::ElectricalResistance", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_ElectricalResistance> UnitElectricalResistance = EGameplayInteropUnitsOfMeasurement_ElectricalResistance::Ohms;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::ElectricalPower", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_ElectricalPower> UnitElectricalPower = EGameplayInteropUnitsOfMeasurement_ElectricalPower::Watts;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::ElectricalCharge", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_ElectricalCharge> UnitElectricalCharge = EGameplayInteropUnitsOfMeasurement_ElectricalCharge::Coloumb;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::ElectricalEnergy", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_ElectricalEnergy> UnitElectricalEnergy = EGameplayInteropUnitsOfMeasurement_ElectricalEnergy::Joules;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::ElectricalPowerConsumption", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_ElectricalPowerConsumption> UnitElectricalPowerConsumption = EGameplayInteropUnitsOfMeasurement_ElectricalPowerConsumption::KilowattsPerHour;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    bool ClampMinimum = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (EditCondition = "ClampMinimum"))
    uint8 MinimumValue = MIN_uint8;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    bool ClampMaximum = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (EditCondition = "ClampMaximum"))
    uint8 MaximumValue = MAX_uint8;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    bool UseAsEnum = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (EditCondition = "UseAsEnum"))
    TMap<uint8, FString> EnumOptions = TMap<uint8, FString>();

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    FPropertyConfigInfo Info = FPropertyConfigInfo();

    FPropertyConfig_Byte()
    {
        IsArray = false;
        Values = TArray<uint8>();
        Value = 0;
		
        UnitType = EGameplayInteropUnitsOfMeasurementType::Unspecified;
        UnitRatio = GameplayInteropUnits::GetDefaultUnitForRatio();
        UnitTime = GameplayInteropUnits::GetDefaultUnitForTime();
        UnitDistanceAndLength = GameplayInteropUnits::GetDefaultUnitForDistanceAndLength();
        UnitVelocityAndSpeed = GameplayInteropUnits::GetDefaultUnitForVelocityAndSpeed();
        UnitAcceleration = GameplayInteropUnits::GetDefaultUnitForAcceleration();
        UnitAngles = GameplayInteropUnits::GetDefaultUnitForAngles();
        UnitAngularVelocity = GameplayInteropUnits::GetDefaultUnitForAngularVelocity();
        UnitLuminousFlux = GameplayInteropUnits::GetDefaultUnitForLuminousFlux();
        UnitLuminousIntensity = GameplayInteropUnits::GetDefaultUnitForLuminousIntensity();
        UnitIlluminance = GameplayInteropUnits::GetDefaultUnitForIlluminance();
        UnitLuminance = GameplayInteropUnits::GetDefaultUnitForLuminance();
        UnitTemperature = GameplayInteropUnits::GetDefaultUnitForTemperature();
        UnitMass = GameplayInteropUnits::GetDefaultUnitForMass();
        UnitDensity = GameplayInteropUnits::GetDefaultUnitForDensity();
        UnitPressure = GameplayInteropUnits::GetDefaultUnitForPressure();
        UnitDigitalInformation = GameplayInteropUnits::GetDefaultUnitForDigitalInformation();
        UnitFrequency = GameplayInteropUnits::GetDefaultUnitForFrequency();
        UnitElectricalCurrent = GameplayInteropUnits::GetDefaultUnitForElectricalCurrent();
        UnitElectricalVoltage = GameplayInteropUnits::GetDefaultUnitForElectricalVoltage();
        UnitElectricalResistance = GameplayInteropUnits::GetDefaultUnitForElectricalResistance();
        UnitElectricalPower = GameplayInteropUnits::GetDefaultUnitForElectricalPower();
        UnitElectricalCharge = GameplayInteropUnits::GetDefaultUnitForElectricalCharge();
        UnitElectricalEnergy = GameplayInteropUnits::GetDefaultUnitForElectricalEnergy();
        UnitElectricalPowerConsumption = GameplayInteropUnits::GetDefaultUnitForElectricalPowerConsumption();
		
        ClampMinimum = false;
        MinimumValue = MIN_uint8;
        ClampMaximum = false;
        MaximumValue = MAX_uint8;
        UseAsEnum = false;
        EnumOptions = TMap<uint8, FString>();
        Info = FPropertyConfigInfo();
    }

    FPropertyConfig_Byte(uint8 value, TEnumAsByte<EGameplayInteropUnitsOfMeasurement> unit, bool clampMinimum, uint8 minimumValue, bool clampMaximum, uint8 maximumValue, bool useAsEnum, const TMap<uint8, FString>& enumOptions, const FPropertyConfigInfo& info)
    {
        IsArray = false;
        Value = value;
		
        UnitType = GameplayInteropUnits::GetUnitType(unit);
		UnitRatio = GameplayInteropUnits::GetUnitForRatio(unit);
		UnitTime = GameplayInteropUnits::GetUnitForTime(unit);
		UnitDistanceAndLength = GameplayInteropUnits::GetUnitForDistanceAndLength(unit);
		UnitVelocityAndSpeed = GameplayInteropUnits::GetUnitForVelocityAndSpeed(unit);
		UnitAcceleration = GameplayInteropUnits::GetUnitForAcceleration(unit);
		UnitAngles = GameplayInteropUnits::GetUnitForAngles(unit);
		UnitAngularVelocity = GameplayInteropUnits::GetUnitForAngularVelocity(unit);
		UnitLuminousFlux = GameplayInteropUnits::GetUnitForLuminousFlux(unit);
		UnitLuminousIntensity = GameplayInteropUnits::GetUnitForLuminousIntensity(unit);
		UnitIlluminance = GameplayInteropUnits::GetUnitForIlluminance(unit);
		UnitLuminance = GameplayInteropUnits::GetUnitForLuminance(unit);
		UnitTemperature = GameplayInteropUnits::GetUnitForTemperature(unit);
		UnitMass = GameplayInteropUnits::GetUnitForMass(unit);
		UnitDensity = GameplayInteropUnits::GetUnitForDensity(unit);
		UnitPressure = GameplayInteropUnits::GetUnitForPressure(unit);
		UnitDigitalInformation = GameplayInteropUnits::GetUnitForDigitalInformation(unit);
		UnitFrequency = GameplayInteropUnits::GetUnitForFrequency(unit);
		UnitElectricalCurrent = GameplayInteropUnits::GetUnitForElectricalCurrent(unit);
		UnitElectricalVoltage = GameplayInteropUnits::GetUnitForElectricalVoltage(unit);
		UnitElectricalResistance = GameplayInteropUnits::GetUnitForElectricalResistance(unit);
		UnitElectricalPower = GameplayInteropUnits::GetUnitForElectricalPower(unit);
		UnitElectricalCharge = GameplayInteropUnits::GetUnitForElectricalCharge(unit);
		UnitElectricalEnergy = GameplayInteropUnits::GetUnitForElectricalEnergy(unit);
		UnitElectricalPowerConsumption = GameplayInteropUnits::GetUnitForElectricalPowerConsumption(unit);
		
        ClampMinimum = clampMinimum;
        MinimumValue = minimumValue;
        ClampMaximum = clampMaximum;
        MaximumValue = maximumValue;
        UseAsEnum = useAsEnum;
        EnumOptions = enumOptions;
        Info = info;
    }

    FPropertyConfig_Byte(const TArray<uint8>& values, TEnumAsByte<EGameplayInteropUnitsOfMeasurement> unit, bool clampMinimum, uint8 minimumValue, bool clampMaximum, uint8 maximumValue, bool useAsEnum, TMap<uint8, FString> enumOptions, const FPropertyConfigInfo& info)
    {
        IsArray = true;
        Values = values;
		
        UnitType = GameplayInteropUnits::GetUnitType(unit);
		UnitRatio = GameplayInteropUnits::GetUnitForRatio(unit);
		UnitTime = GameplayInteropUnits::GetUnitForTime(unit);
		UnitDistanceAndLength = GameplayInteropUnits::GetUnitForDistanceAndLength(unit);
		UnitVelocityAndSpeed = GameplayInteropUnits::GetUnitForVelocityAndSpeed(unit);
		UnitAcceleration = GameplayInteropUnits::GetUnitForAcceleration(unit);
		UnitAngles = GameplayInteropUnits::GetUnitForAngles(unit);
		UnitAngularVelocity = GameplayInteropUnits::GetUnitForAngularVelocity(unit);
		UnitLuminousFlux = GameplayInteropUnits::GetUnitForLuminousFlux(unit);
		UnitLuminousIntensity = GameplayInteropUnits::GetUnitForLuminousIntensity(unit);
		UnitIlluminance = GameplayInteropUnits::GetUnitForIlluminance(unit);
		UnitLuminance = GameplayInteropUnits::GetUnitForLuminance(unit);
		UnitTemperature = GameplayInteropUnits::GetUnitForTemperature(unit);
		UnitMass = GameplayInteropUnits::GetUnitForMass(unit);
		UnitDensity = GameplayInteropUnits::GetUnitForDensity(unit);
		UnitPressure = GameplayInteropUnits::GetUnitForPressure(unit);
		UnitDigitalInformation = GameplayInteropUnits::GetUnitForDigitalInformation(unit);
		UnitFrequency = GameplayInteropUnits::GetUnitForFrequency(unit);
		UnitElectricalCurrent = GameplayInteropUnits::GetUnitForElectricalCurrent(unit);
		UnitElectricalVoltage = GameplayInteropUnits::GetUnitForElectricalVoltage(unit);
		UnitElectricalResistance = GameplayInteropUnits::GetUnitForElectricalResistance(unit);
		UnitElectricalPower = GameplayInteropUnits::GetUnitForElectricalPower(unit);
		UnitElectricalCharge = GameplayInteropUnits::GetUnitForElectricalCharge(unit);
		UnitElectricalEnergy = GameplayInteropUnits::GetUnitForElectricalEnergy(unit);
		UnitElectricalPowerConsumption = GameplayInteropUnits::GetUnitForElectricalPowerConsumption(unit);
		
        ClampMinimum = clampMinimum;
        MinimumValue = minimumValue;
        ClampMaximum = clampMaximum;
        MaximumValue = maximumValue;
        UseAsEnum = useAsEnum;
        EnumOptions = enumOptions;
        Info = info;
    }
};

USTRUCT(BlueprintType, Category = "GameplayInterop|Config", meta = (DisplayName = "Integer Config"))
struct FPropertyConfig_Integer
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    bool IsArray = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (EditCondition = "!IsArray", EditConditionHides))
    int32 Value = 0;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (EditCondition = "IsArray", EditConditionHides))
    TArray<int32> Values = TArray<int32>();
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement Type"))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurementType> UnitType = EGameplayInteropUnitsOfMeasurementType::Unspecified;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::Ratio", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_Ratio> UnitRatio = EGameplayInteropUnitsOfMeasurement_Ratio::Percentage;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::Time", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_Time> UnitTime = EGameplayInteropUnitsOfMeasurement_Time::Seconds;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::DistanceAndLength", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_DistanceAndLength> UnitDistanceAndLength = EGameplayInteropUnitsOfMeasurement_DistanceAndLength::Meters;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::VelocityAndSpeed", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_VelocityAndSpeed> UnitVelocityAndSpeed = EGameplayInteropUnitsOfMeasurement_VelocityAndSpeed::MetersPerSecond;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::Acceleration", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_Acceleration> UnitAcceleration = EGameplayInteropUnitsOfMeasurement_Acceleration::MetersPerSecondSquared;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::Angles", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_Angles> UnitAngles = EGameplayInteropUnitsOfMeasurement_Angles::Degrees;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::AngularVelocity", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_AngularVelocity> UnitAngularVelocity = EGameplayInteropUnitsOfMeasurement_AngularVelocity::DegreesPerSecond;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::LuminousFlux", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_LuminousFlux> UnitLuminousFlux = EGameplayInteropUnitsOfMeasurement_LuminousFlux::Lumens;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::LuminousIntensity", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_LuminousIntensity> UnitLuminousIntensity = EGameplayInteropUnitsOfMeasurement_LuminousIntensity::Candela;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::Illuminance", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_Illuminance> UnitIlluminance = EGameplayInteropUnitsOfMeasurement_Illuminance::Lux;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::Luminance", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_Luminance> UnitLuminance = EGameplayInteropUnitsOfMeasurement_Luminance::CandelaPerMeterSquared;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::Temperature", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_Temperature> UnitTemperature = EGameplayInteropUnitsOfMeasurement_Temperature::Celsius;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::Mass", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_Mass> UnitMass = EGameplayInteropUnitsOfMeasurement_Mass::Kilograms;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::Density", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_Density> UnitDensity = EGameplayInteropUnitsOfMeasurement_Density::KilogramsPerCubicMeter;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::Pressure", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_Pressure> UnitPressure = EGameplayInteropUnitsOfMeasurement_Pressure::Pascals;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::DigitalInformation", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_DigitalInformation> UnitDigitalInformation = EGameplayInteropUnitsOfMeasurement_DigitalInformation::ByteUnit;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::Frequency", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_Frequency> UnitFrequency = EGameplayInteropUnitsOfMeasurement_Frequency::Hertz;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::ElectricalCurrent", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_ElectricalCurrent> UnitElectricalCurrent = EGameplayInteropUnitsOfMeasurement_ElectricalCurrent::Amperes;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::ElectricalVoltage", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_ElectricalVoltage> UnitElectricalVoltage = EGameplayInteropUnitsOfMeasurement_ElectricalVoltage::Volts;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::ElectricalResistance", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_ElectricalResistance> UnitElectricalResistance = EGameplayInteropUnitsOfMeasurement_ElectricalResistance::Ohms;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::ElectricalPower", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_ElectricalPower> UnitElectricalPower = EGameplayInteropUnitsOfMeasurement_ElectricalPower::Watts;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::ElectricalCharge", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_ElectricalCharge> UnitElectricalCharge = EGameplayInteropUnitsOfMeasurement_ElectricalCharge::Coloumb;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::ElectricalEnergy", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_ElectricalEnergy> UnitElectricalEnergy = EGameplayInteropUnitsOfMeasurement_ElectricalEnergy::Joules;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::ElectricalPowerConsumption", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_ElectricalPowerConsumption> UnitElectricalPowerConsumption = EGameplayInteropUnitsOfMeasurement_ElectricalPowerConsumption::KilowattsPerHour;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    bool ClampMinimum = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (EditCondition = "ClampMinimum"))
    int32 MinimumValue = MIN_int32;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    bool ClampMaximum = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (EditCondition = "ClampMaximum"))
    int32 MaximumValue = MAX_int32;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    FPropertyConfigInfo Info = FPropertyConfigInfo();

    FPropertyConfig_Integer()
    {
        IsArray = false;
        Values = TArray<int32>();
        Value = 0;

        UnitType = EGameplayInteropUnitsOfMeasurementType::Unspecified;
        UnitRatio = GameplayInteropUnits::GetDefaultUnitForRatio();
        UnitTime = GameplayInteropUnits::GetDefaultUnitForTime();
        UnitDistanceAndLength = GameplayInteropUnits::GetDefaultUnitForDistanceAndLength();
        UnitVelocityAndSpeed = GameplayInteropUnits::GetDefaultUnitForVelocityAndSpeed();
        UnitAcceleration = GameplayInteropUnits::GetDefaultUnitForAcceleration();
        UnitAngles = GameplayInteropUnits::GetDefaultUnitForAngles();
        UnitAngularVelocity = GameplayInteropUnits::GetDefaultUnitForAngularVelocity();
        UnitLuminousFlux = GameplayInteropUnits::GetDefaultUnitForLuminousFlux();
        UnitLuminousIntensity = GameplayInteropUnits::GetDefaultUnitForLuminousIntensity();
        UnitIlluminance = GameplayInteropUnits::GetDefaultUnitForIlluminance();
        UnitLuminance = GameplayInteropUnits::GetDefaultUnitForLuminance();
        UnitTemperature = GameplayInteropUnits::GetDefaultUnitForTemperature();
        UnitMass = GameplayInteropUnits::GetDefaultUnitForMass();
        UnitDensity = GameplayInteropUnits::GetDefaultUnitForDensity();
        UnitPressure = GameplayInteropUnits::GetDefaultUnitForPressure();
        UnitDigitalInformation = GameplayInteropUnits::GetDefaultUnitForDigitalInformation();
        UnitFrequency = GameplayInteropUnits::GetDefaultUnitForFrequency();
        UnitElectricalCurrent = GameplayInteropUnits::GetDefaultUnitForElectricalCurrent();
        UnitElectricalVoltage = GameplayInteropUnits::GetDefaultUnitForElectricalVoltage();
        UnitElectricalResistance = GameplayInteropUnits::GetDefaultUnitForElectricalResistance();
        UnitElectricalPower = GameplayInteropUnits::GetDefaultUnitForElectricalPower();
        UnitElectricalCharge = GameplayInteropUnits::GetDefaultUnitForElectricalCharge();
        UnitElectricalEnergy = GameplayInteropUnits::GetDefaultUnitForElectricalEnergy();
        UnitElectricalPowerConsumption = GameplayInteropUnits::GetDefaultUnitForElectricalPowerConsumption();

        ClampMinimum = false;
        MinimumValue = MIN_int32;
        ClampMaximum = false;
        MaximumValue = MAX_int32;
        Info = FPropertyConfigInfo();
    }

    FPropertyConfig_Integer(int32 value, TEnumAsByte<EGameplayInteropUnitsOfMeasurement> unit, bool clampMinimum, int32 minimumValue, bool clampMaximum, int32 maximumValue, const FPropertyConfigInfo& info)
    {
        IsArray = false;
        Value = value;

        UnitType = GameplayInteropUnits::GetUnitType(unit);
		UnitRatio = GameplayInteropUnits::GetUnitForRatio(unit);
		UnitTime = GameplayInteropUnits::GetUnitForTime(unit);
		UnitDistanceAndLength = GameplayInteropUnits::GetUnitForDistanceAndLength(unit);
		UnitVelocityAndSpeed = GameplayInteropUnits::GetUnitForVelocityAndSpeed(unit);
		UnitAcceleration = GameplayInteropUnits::GetUnitForAcceleration(unit);
		UnitAngles = GameplayInteropUnits::GetUnitForAngles(unit);
		UnitAngularVelocity = GameplayInteropUnits::GetUnitForAngularVelocity(unit);
		UnitLuminousFlux = GameplayInteropUnits::GetUnitForLuminousFlux(unit);
		UnitLuminousIntensity = GameplayInteropUnits::GetUnitForLuminousIntensity(unit);
		UnitIlluminance = GameplayInteropUnits::GetUnitForIlluminance(unit);
		UnitLuminance = GameplayInteropUnits::GetUnitForLuminance(unit);
		UnitTemperature = GameplayInteropUnits::GetUnitForTemperature(unit);
		UnitMass = GameplayInteropUnits::GetUnitForMass(unit);
		UnitDensity = GameplayInteropUnits::GetUnitForDensity(unit);
		UnitPressure = GameplayInteropUnits::GetUnitForPressure(unit);
		UnitDigitalInformation = GameplayInteropUnits::GetUnitForDigitalInformation(unit);
		UnitFrequency = GameplayInteropUnits::GetUnitForFrequency(unit);
		UnitElectricalCurrent = GameplayInteropUnits::GetUnitForElectricalCurrent(unit);
		UnitElectricalVoltage = GameplayInteropUnits::GetUnitForElectricalVoltage(unit);
		UnitElectricalResistance = GameplayInteropUnits::GetUnitForElectricalResistance(unit);
		UnitElectricalPower = GameplayInteropUnits::GetUnitForElectricalPower(unit);
		UnitElectricalCharge = GameplayInteropUnits::GetUnitForElectricalCharge(unit);
		UnitElectricalEnergy = GameplayInteropUnits::GetUnitForElectricalEnergy(unit);
		UnitElectricalPowerConsumption = GameplayInteropUnits::GetUnitForElectricalPowerConsumption(unit);

        ClampMinimum = clampMinimum;
        MinimumValue = minimumValue;
        ClampMaximum = clampMaximum;
        MaximumValue = maximumValue;
        Info = info;
    }

    FPropertyConfig_Integer(const TArray<int32>& values, TEnumAsByte<EGameplayInteropUnitsOfMeasurement> unit, bool clampMinimum, int32 minimumValue, bool clampMaximum, int32 maximumValue, const FPropertyConfigInfo& info)
    {
        IsArray = true;
        Values = values;

        UnitType = GameplayInteropUnits::GetUnitType(unit);
		UnitRatio = GameplayInteropUnits::GetUnitForRatio(unit);
		UnitTime = GameplayInteropUnits::GetUnitForTime(unit);
		UnitDistanceAndLength = GameplayInteropUnits::GetUnitForDistanceAndLength(unit);
		UnitVelocityAndSpeed = GameplayInteropUnits::GetUnitForVelocityAndSpeed(unit);
		UnitAcceleration = GameplayInteropUnits::GetUnitForAcceleration(unit);
		UnitAngles = GameplayInteropUnits::GetUnitForAngles(unit);
		UnitAngularVelocity = GameplayInteropUnits::GetUnitForAngularVelocity(unit);
		UnitLuminousFlux = GameplayInteropUnits::GetUnitForLuminousFlux(unit);
		UnitLuminousIntensity = GameplayInteropUnits::GetUnitForLuminousIntensity(unit);
		UnitIlluminance = GameplayInteropUnits::GetUnitForIlluminance(unit);
		UnitLuminance = GameplayInteropUnits::GetUnitForLuminance(unit);
		UnitTemperature = GameplayInteropUnits::GetUnitForTemperature(unit);
		UnitMass = GameplayInteropUnits::GetUnitForMass(unit);
		UnitDensity = GameplayInteropUnits::GetUnitForDensity(unit);
		UnitPressure = GameplayInteropUnits::GetUnitForPressure(unit);
		UnitDigitalInformation = GameplayInteropUnits::GetUnitForDigitalInformation(unit);
		UnitFrequency = GameplayInteropUnits::GetUnitForFrequency(unit);
		UnitElectricalCurrent = GameplayInteropUnits::GetUnitForElectricalCurrent(unit);
		UnitElectricalVoltage = GameplayInteropUnits::GetUnitForElectricalVoltage(unit);
		UnitElectricalResistance = GameplayInteropUnits::GetUnitForElectricalResistance(unit);
		UnitElectricalPower = GameplayInteropUnits::GetUnitForElectricalPower(unit);
		UnitElectricalCharge = GameplayInteropUnits::GetUnitForElectricalCharge(unit);
		UnitElectricalEnergy = GameplayInteropUnits::GetUnitForElectricalEnergy(unit);
		UnitElectricalPowerConsumption = GameplayInteropUnits::GetUnitForElectricalPowerConsumption(unit);

        ClampMinimum = clampMinimum;
        MinimumValue = minimumValue;
        ClampMaximum = clampMaximum;
        MaximumValue = maximumValue;
        Info = info;
    }
};

USTRUCT(BlueprintType, Category = "GameplayInterop|Config", meta = (DisplayName = "Integer64 Config"))
struct FPropertyConfig_Integer64
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    bool IsArray = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (EditCondition = "!IsArray", EditConditionHides))
    int64 Value = 0;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (EditCondition = "IsArray", EditConditionHides))
    TArray<int64> Values = TArray<int64>();
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement Type"))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurementType> UnitType = EGameplayInteropUnitsOfMeasurementType::Unspecified;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::Ratio", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_Ratio> UnitRatio = EGameplayInteropUnitsOfMeasurement_Ratio::Percentage;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::Time", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_Time> UnitTime = EGameplayInteropUnitsOfMeasurement_Time::Seconds;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::DistanceAndLength", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_DistanceAndLength> UnitDistanceAndLength = EGameplayInteropUnitsOfMeasurement_DistanceAndLength::Meters;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::VelocityAndSpeed", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_VelocityAndSpeed> UnitVelocityAndSpeed = EGameplayInteropUnitsOfMeasurement_VelocityAndSpeed::MetersPerSecond;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::Acceleration", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_Acceleration> UnitAcceleration = EGameplayInteropUnitsOfMeasurement_Acceleration::MetersPerSecondSquared;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::Angles", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_Angles> UnitAngles = EGameplayInteropUnitsOfMeasurement_Angles::Degrees;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::AngularVelocity", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_AngularVelocity> UnitAngularVelocity = EGameplayInteropUnitsOfMeasurement_AngularVelocity::DegreesPerSecond;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::LuminousFlux", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_LuminousFlux> UnitLuminousFlux = EGameplayInteropUnitsOfMeasurement_LuminousFlux::Lumens;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::LuminousIntensity", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_LuminousIntensity> UnitLuminousIntensity = EGameplayInteropUnitsOfMeasurement_LuminousIntensity::Candela;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::Illuminance", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_Illuminance> UnitIlluminance = EGameplayInteropUnitsOfMeasurement_Illuminance::Lux;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::Luminance", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_Luminance> UnitLuminance = EGameplayInteropUnitsOfMeasurement_Luminance::CandelaPerMeterSquared;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::Temperature", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_Temperature> UnitTemperature = EGameplayInteropUnitsOfMeasurement_Temperature::Celsius;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::Mass", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_Mass> UnitMass = EGameplayInteropUnitsOfMeasurement_Mass::Kilograms;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::Density", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_Density> UnitDensity = EGameplayInteropUnitsOfMeasurement_Density::KilogramsPerCubicMeter;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::Pressure", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_Pressure> UnitPressure = EGameplayInteropUnitsOfMeasurement_Pressure::Pascals;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::DigitalInformation", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_DigitalInformation> UnitDigitalInformation = EGameplayInteropUnitsOfMeasurement_DigitalInformation::ByteUnit;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::Frequency", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_Frequency> UnitFrequency = EGameplayInteropUnitsOfMeasurement_Frequency::Hertz;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::ElectricalCurrent", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_ElectricalCurrent> UnitElectricalCurrent = EGameplayInteropUnitsOfMeasurement_ElectricalCurrent::Amperes;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::ElectricalVoltage", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_ElectricalVoltage> UnitElectricalVoltage = EGameplayInteropUnitsOfMeasurement_ElectricalVoltage::Volts;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::ElectricalResistance", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_ElectricalResistance> UnitElectricalResistance = EGameplayInteropUnitsOfMeasurement_ElectricalResistance::Ohms;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::ElectricalPower", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_ElectricalPower> UnitElectricalPower = EGameplayInteropUnitsOfMeasurement_ElectricalPower::Watts;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::ElectricalCharge", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_ElectricalCharge> UnitElectricalCharge = EGameplayInteropUnitsOfMeasurement_ElectricalCharge::Coloumb;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::ElectricalEnergy", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_ElectricalEnergy> UnitElectricalEnergy = EGameplayInteropUnitsOfMeasurement_ElectricalEnergy::Joules;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::ElectricalPowerConsumption", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_ElectricalPowerConsumption> UnitElectricalPowerConsumption = EGameplayInteropUnitsOfMeasurement_ElectricalPowerConsumption::KilowattsPerHour;
    
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    bool ClampMinimum = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (EditCondition = "ClampMinimum"))
    int64 MinimumValue = MIN_int64;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    bool ClampMaximum = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (EditCondition = "ClampMaximum"))
    int64 MaximumValue = MAX_int64;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    FPropertyConfigInfo Info = FPropertyConfigInfo();

    FPropertyConfig_Integer64()
    {
        IsArray = false;
        Values = TArray<int64>();
        Value = 0;

        UnitType = EGameplayInteropUnitsOfMeasurementType::Unspecified;
        UnitRatio = GameplayInteropUnits::GetDefaultUnitForRatio();
        UnitTime = GameplayInteropUnits::GetDefaultUnitForTime();
        UnitDistanceAndLength = GameplayInteropUnits::GetDefaultUnitForDistanceAndLength();
        UnitVelocityAndSpeed = GameplayInteropUnits::GetDefaultUnitForVelocityAndSpeed();
        UnitAcceleration = GameplayInteropUnits::GetDefaultUnitForAcceleration();
        UnitAngles = GameplayInteropUnits::GetDefaultUnitForAngles();
        UnitAngularVelocity = GameplayInteropUnits::GetDefaultUnitForAngularVelocity();
        UnitLuminousFlux = GameplayInteropUnits::GetDefaultUnitForLuminousFlux();
        UnitLuminousIntensity = GameplayInteropUnits::GetDefaultUnitForLuminousIntensity();
        UnitIlluminance = GameplayInteropUnits::GetDefaultUnitForIlluminance();
        UnitLuminance = GameplayInteropUnits::GetDefaultUnitForLuminance();
        UnitTemperature = GameplayInteropUnits::GetDefaultUnitForTemperature();
        UnitMass = GameplayInteropUnits::GetDefaultUnitForMass();
        UnitDensity = GameplayInteropUnits::GetDefaultUnitForDensity();
        UnitPressure = GameplayInteropUnits::GetDefaultUnitForPressure();
        UnitDigitalInformation = GameplayInteropUnits::GetDefaultUnitForDigitalInformation();
        UnitFrequency = GameplayInteropUnits::GetDefaultUnitForFrequency();
        UnitElectricalCurrent = GameplayInteropUnits::GetDefaultUnitForElectricalCurrent();
        UnitElectricalVoltage = GameplayInteropUnits::GetDefaultUnitForElectricalVoltage();
        UnitElectricalResistance = GameplayInteropUnits::GetDefaultUnitForElectricalResistance();
        UnitElectricalPower = GameplayInteropUnits::GetDefaultUnitForElectricalPower();
        UnitElectricalCharge = GameplayInteropUnits::GetDefaultUnitForElectricalCharge();
        UnitElectricalEnergy = GameplayInteropUnits::GetDefaultUnitForElectricalEnergy();
        UnitElectricalPowerConsumption = GameplayInteropUnits::GetDefaultUnitForElectricalPowerConsumption();

        ClampMinimum = false;
        MinimumValue = MIN_int64;
        ClampMaximum = false;
        MaximumValue = MAX_int64;
        Info = FPropertyConfigInfo();
    }

    FPropertyConfig_Integer64(int64 value, TEnumAsByte<EGameplayInteropUnitsOfMeasurement> unit, bool clampMinimum, int64 minimumValue, bool clampMaximum, int64 maximumValue, const FPropertyConfigInfo& info)
    {
        IsArray = false;
        Value = value;

        UnitType = GameplayInteropUnits::GetUnitType(unit);
		UnitRatio = GameplayInteropUnits::GetUnitForRatio(unit);
		UnitTime = GameplayInteropUnits::GetUnitForTime(unit);
		UnitDistanceAndLength = GameplayInteropUnits::GetUnitForDistanceAndLength(unit);
		UnitVelocityAndSpeed = GameplayInteropUnits::GetUnitForVelocityAndSpeed(unit);
		UnitAcceleration = GameplayInteropUnits::GetUnitForAcceleration(unit);
		UnitAngles = GameplayInteropUnits::GetUnitForAngles(unit);
		UnitAngularVelocity = GameplayInteropUnits::GetUnitForAngularVelocity(unit);
		UnitLuminousFlux = GameplayInteropUnits::GetUnitForLuminousFlux(unit);
		UnitLuminousIntensity = GameplayInteropUnits::GetUnitForLuminousIntensity(unit);
		UnitIlluminance = GameplayInteropUnits::GetUnitForIlluminance(unit);
		UnitLuminance = GameplayInteropUnits::GetUnitForLuminance(unit);
		UnitTemperature = GameplayInteropUnits::GetUnitForTemperature(unit);
		UnitMass = GameplayInteropUnits::GetUnitForMass(unit);
		UnitDensity = GameplayInteropUnits::GetUnitForDensity(unit);
		UnitPressure = GameplayInteropUnits::GetUnitForPressure(unit);
		UnitDigitalInformation = GameplayInteropUnits::GetUnitForDigitalInformation(unit);
		UnitFrequency = GameplayInteropUnits::GetUnitForFrequency(unit);
		UnitElectricalCurrent = GameplayInteropUnits::GetUnitForElectricalCurrent(unit);
		UnitElectricalVoltage = GameplayInteropUnits::GetUnitForElectricalVoltage(unit);
		UnitElectricalResistance = GameplayInteropUnits::GetUnitForElectricalResistance(unit);
		UnitElectricalPower = GameplayInteropUnits::GetUnitForElectricalPower(unit);
		UnitElectricalCharge = GameplayInteropUnits::GetUnitForElectricalCharge(unit);
		UnitElectricalEnergy = GameplayInteropUnits::GetUnitForElectricalEnergy(unit);
		UnitElectricalPowerConsumption = GameplayInteropUnits::GetUnitForElectricalPowerConsumption(unit);

        ClampMinimum = clampMinimum;
        MinimumValue = minimumValue;
        ClampMaximum = clampMaximum;
        MaximumValue = maximumValue;
        Info = info;
    }

    FPropertyConfig_Integer64(const TArray<int64>& values, TEnumAsByte<EGameplayInteropUnitsOfMeasurement> unit, bool clampMinimum, int64 minimumValue, bool clampMaximum, int64 maximumValue, const FPropertyConfigInfo& info)
    {
        IsArray = true;
        Values = values;

        UnitType = GameplayInteropUnits::GetUnitType(unit);
		UnitRatio = GameplayInteropUnits::GetUnitForRatio(unit);
		UnitTime = GameplayInteropUnits::GetUnitForTime(unit);
		UnitDistanceAndLength = GameplayInteropUnits::GetUnitForDistanceAndLength(unit);
		UnitVelocityAndSpeed = GameplayInteropUnits::GetUnitForVelocityAndSpeed(unit);
		UnitAcceleration = GameplayInteropUnits::GetUnitForAcceleration(unit);
		UnitAngles = GameplayInteropUnits::GetUnitForAngles(unit);
		UnitAngularVelocity = GameplayInteropUnits::GetUnitForAngularVelocity(unit);
		UnitLuminousFlux = GameplayInteropUnits::GetUnitForLuminousFlux(unit);
		UnitLuminousIntensity = GameplayInteropUnits::GetUnitForLuminousIntensity(unit);
		UnitIlluminance = GameplayInteropUnits::GetUnitForIlluminance(unit);
		UnitLuminance = GameplayInteropUnits::GetUnitForLuminance(unit);
		UnitTemperature = GameplayInteropUnits::GetUnitForTemperature(unit);
		UnitMass = GameplayInteropUnits::GetUnitForMass(unit);
		UnitDensity = GameplayInteropUnits::GetUnitForDensity(unit);
		UnitPressure = GameplayInteropUnits::GetUnitForPressure(unit);
		UnitDigitalInformation = GameplayInteropUnits::GetUnitForDigitalInformation(unit);
		UnitFrequency = GameplayInteropUnits::GetUnitForFrequency(unit);
		UnitElectricalCurrent = GameplayInteropUnits::GetUnitForElectricalCurrent(unit);
		UnitElectricalVoltage = GameplayInteropUnits::GetUnitForElectricalVoltage(unit);
		UnitElectricalResistance = GameplayInteropUnits::GetUnitForElectricalResistance(unit);
		UnitElectricalPower = GameplayInteropUnits::GetUnitForElectricalPower(unit);
		UnitElectricalCharge = GameplayInteropUnits::GetUnitForElectricalCharge(unit);
		UnitElectricalEnergy = GameplayInteropUnits::GetUnitForElectricalEnergy(unit);
		UnitElectricalPowerConsumption = GameplayInteropUnits::GetUnitForElectricalPowerConsumption(unit);

        ClampMinimum = clampMinimum;
        MinimumValue = minimumValue;
        ClampMaximum = clampMaximum;
        MaximumValue = maximumValue;
        Info = info;
    }
};

USTRUCT(BlueprintType, Category = "GameplayInterop|Config", meta = (DisplayName = "Float Config"))
struct FPropertyConfig_Float
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    bool IsArray = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (EditCondition = "!IsArray", EditConditionHides))
    double Value = 0.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (EditCondition = "IsArray", EditConditionHides))
    TArray<double> Values = TArray<double>();

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement Type"))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurementType> UnitType = EGameplayInteropUnitsOfMeasurementType::Unspecified;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::Ratio", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_Ratio> UnitRatio = EGameplayInteropUnitsOfMeasurement_Ratio::Percentage;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::Time", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_Time> UnitTime = EGameplayInteropUnitsOfMeasurement_Time::Seconds;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::DistanceAndLength", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_DistanceAndLength> UnitDistanceAndLength = EGameplayInteropUnitsOfMeasurement_DistanceAndLength::Meters;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::VelocityAndSpeed", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_VelocityAndSpeed> UnitVelocityAndSpeed = EGameplayInteropUnitsOfMeasurement_VelocityAndSpeed::MetersPerSecond;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::Acceleration", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_Acceleration> UnitAcceleration = EGameplayInteropUnitsOfMeasurement_Acceleration::MetersPerSecondSquared;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::Angles", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_Angles> UnitAngles = EGameplayInteropUnitsOfMeasurement_Angles::Degrees;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::AngularVelocity", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_AngularVelocity> UnitAngularVelocity = EGameplayInteropUnitsOfMeasurement_AngularVelocity::DegreesPerSecond;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::LuminousFlux", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_LuminousFlux> UnitLuminousFlux = EGameplayInteropUnitsOfMeasurement_LuminousFlux::Lumens;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::LuminousIntensity", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_LuminousIntensity> UnitLuminousIntensity = EGameplayInteropUnitsOfMeasurement_LuminousIntensity::Candela;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::Illuminance", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_Illuminance> UnitIlluminance = EGameplayInteropUnitsOfMeasurement_Illuminance::Lux;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::Luminance", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_Luminance> UnitLuminance = EGameplayInteropUnitsOfMeasurement_Luminance::CandelaPerMeterSquared;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::Temperature", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_Temperature> UnitTemperature = EGameplayInteropUnitsOfMeasurement_Temperature::Celsius;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::Mass", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_Mass> UnitMass = EGameplayInteropUnitsOfMeasurement_Mass::Kilograms;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::Density", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_Density> UnitDensity = EGameplayInteropUnitsOfMeasurement_Density::KilogramsPerCubicMeter;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::Pressure", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_Pressure> UnitPressure = EGameplayInteropUnitsOfMeasurement_Pressure::Pascals;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::DigitalInformation", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_DigitalInformation> UnitDigitalInformation = EGameplayInteropUnitsOfMeasurement_DigitalInformation::ByteUnit;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::Frequency", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_Frequency> UnitFrequency = EGameplayInteropUnitsOfMeasurement_Frequency::Hertz;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::ElectricalCurrent", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_ElectricalCurrent> UnitElectricalCurrent = EGameplayInteropUnitsOfMeasurement_ElectricalCurrent::Amperes;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::ElectricalVoltage", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_ElectricalVoltage> UnitElectricalVoltage = EGameplayInteropUnitsOfMeasurement_ElectricalVoltage::Volts;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::ElectricalResistance", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_ElectricalResistance> UnitElectricalResistance = EGameplayInteropUnitsOfMeasurement_ElectricalResistance::Ohms;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::ElectricalPower", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_ElectricalPower> UnitElectricalPower = EGameplayInteropUnitsOfMeasurement_ElectricalPower::Watts;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::ElectricalCharge", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_ElectricalCharge> UnitElectricalCharge = EGameplayInteropUnitsOfMeasurement_ElectricalCharge::Coloumb;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::ElectricalEnergy", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_ElectricalEnergy> UnitElectricalEnergy = EGameplayInteropUnitsOfMeasurement_ElectricalEnergy::Joules;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::ElectricalPowerConsumption", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_ElectricalPowerConsumption> UnitElectricalPowerConsumption = EGameplayInteropUnitsOfMeasurement_ElectricalPowerConsumption::KilowattsPerHour;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    bool ClampMinimum = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (EditCondition = "ClampMinimum"))
    double MinimumValue = -100.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    bool ClampMaximum = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (EditCondition = "ClampMaximum"))
    double MaximumValue = 100.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    FPropertyConfigInfo Info = FPropertyConfigInfo();

    FPropertyConfig_Float()
    {
        IsArray = false;
        Values = TArray<double>();
        Value = 0.0;

        UnitType = EGameplayInteropUnitsOfMeasurementType::Unspecified;
        UnitRatio = GameplayInteropUnits::GetDefaultUnitForRatio();
        UnitTime = GameplayInteropUnits::GetDefaultUnitForTime();
        UnitDistanceAndLength = GameplayInteropUnits::GetDefaultUnitForDistanceAndLength();
        UnitVelocityAndSpeed = GameplayInteropUnits::GetDefaultUnitForVelocityAndSpeed();
        UnitAcceleration = GameplayInteropUnits::GetDefaultUnitForAcceleration();
        UnitAngles = GameplayInteropUnits::GetDefaultUnitForAngles();
        UnitAngularVelocity = GameplayInteropUnits::GetDefaultUnitForAngularVelocity();
        UnitLuminousFlux = GameplayInteropUnits::GetDefaultUnitForLuminousFlux();
        UnitLuminousIntensity = GameplayInteropUnits::GetDefaultUnitForLuminousIntensity();
        UnitIlluminance = GameplayInteropUnits::GetDefaultUnitForIlluminance();
        UnitLuminance = GameplayInteropUnits::GetDefaultUnitForLuminance();
        UnitTemperature = GameplayInteropUnits::GetDefaultUnitForTemperature();
        UnitMass = GameplayInteropUnits::GetDefaultUnitForMass();
        UnitDensity = GameplayInteropUnits::GetDefaultUnitForDensity();
        UnitPressure = GameplayInteropUnits::GetDefaultUnitForPressure();
        UnitDigitalInformation = GameplayInteropUnits::GetDefaultUnitForDigitalInformation();
        UnitFrequency = GameplayInteropUnits::GetDefaultUnitForFrequency();
        UnitElectricalCurrent = GameplayInteropUnits::GetDefaultUnitForElectricalCurrent();
        UnitElectricalVoltage = GameplayInteropUnits::GetDefaultUnitForElectricalVoltage();
        UnitElectricalResistance = GameplayInteropUnits::GetDefaultUnitForElectricalResistance();
        UnitElectricalPower = GameplayInteropUnits::GetDefaultUnitForElectricalPower();
        UnitElectricalCharge = GameplayInteropUnits::GetDefaultUnitForElectricalCharge();
        UnitElectricalEnergy = GameplayInteropUnits::GetDefaultUnitForElectricalEnergy();
        UnitElectricalPowerConsumption = GameplayInteropUnits::GetDefaultUnitForElectricalPowerConsumption();

        ClampMinimum = false;
        MinimumValue = -100.0;
        ClampMaximum = false;
        MaximumValue = 100.0;
        Info = FPropertyConfigInfo();
    }

    FPropertyConfig_Float(double value, TEnumAsByte<EGameplayInteropUnitsOfMeasurement> unit, bool clampMinimum, double minimumValue, bool clampMaximum, double maximumValue, const FPropertyConfigInfo& info)
    {
        IsArray = false;
        Value = value;

        UnitType = GameplayInteropUnits::GetUnitType(unit);
		UnitRatio = GameplayInteropUnits::GetUnitForRatio(unit);
		UnitTime = GameplayInteropUnits::GetUnitForTime(unit);
		UnitDistanceAndLength = GameplayInteropUnits::GetUnitForDistanceAndLength(unit);
		UnitVelocityAndSpeed = GameplayInteropUnits::GetUnitForVelocityAndSpeed(unit);
		UnitAcceleration = GameplayInteropUnits::GetUnitForAcceleration(unit);
		UnitAngles = GameplayInteropUnits::GetUnitForAngles(unit);
		UnitAngularVelocity = GameplayInteropUnits::GetUnitForAngularVelocity(unit);
		UnitLuminousFlux = GameplayInteropUnits::GetUnitForLuminousFlux(unit);
		UnitLuminousIntensity = GameplayInteropUnits::GetUnitForLuminousIntensity(unit);
		UnitIlluminance = GameplayInteropUnits::GetUnitForIlluminance(unit);
		UnitLuminance = GameplayInteropUnits::GetUnitForLuminance(unit);
		UnitTemperature = GameplayInteropUnits::GetUnitForTemperature(unit);
		UnitMass = GameplayInteropUnits::GetUnitForMass(unit);
		UnitDensity = GameplayInteropUnits::GetUnitForDensity(unit);
		UnitPressure = GameplayInteropUnits::GetUnitForPressure(unit);
		UnitDigitalInformation = GameplayInteropUnits::GetUnitForDigitalInformation(unit);
		UnitFrequency = GameplayInteropUnits::GetUnitForFrequency(unit);
		UnitElectricalCurrent = GameplayInteropUnits::GetUnitForElectricalCurrent(unit);
		UnitElectricalVoltage = GameplayInteropUnits::GetUnitForElectricalVoltage(unit);
		UnitElectricalResistance = GameplayInteropUnits::GetUnitForElectricalResistance(unit);
		UnitElectricalPower = GameplayInteropUnits::GetUnitForElectricalPower(unit);
		UnitElectricalCharge = GameplayInteropUnits::GetUnitForElectricalCharge(unit);
		UnitElectricalEnergy = GameplayInteropUnits::GetUnitForElectricalEnergy(unit);
		UnitElectricalPowerConsumption = GameplayInteropUnits::GetUnitForElectricalPowerConsumption(unit);

        ClampMinimum = clampMinimum;
        MinimumValue = minimumValue;
        ClampMaximum = clampMaximum;
        MaximumValue = maximumValue;
        Info = info;
    }

    FPropertyConfig_Float(const TArray<double>& values, TEnumAsByte<EGameplayInteropUnitsOfMeasurement> unit, bool clampMinimum, double minimumValue, bool clampMaximum, double maximumValue, const FPropertyConfigInfo& info)
    {
        IsArray = true;
        Values = values;

        UnitType = GameplayInteropUnits::GetUnitType(unit);
		UnitRatio = GameplayInteropUnits::GetUnitForRatio(unit);
		UnitTime = GameplayInteropUnits::GetUnitForTime(unit);
		UnitDistanceAndLength = GameplayInteropUnits::GetUnitForDistanceAndLength(unit);
		UnitVelocityAndSpeed = GameplayInteropUnits::GetUnitForVelocityAndSpeed(unit);
		UnitAcceleration = GameplayInteropUnits::GetUnitForAcceleration(unit);
		UnitAngles = GameplayInteropUnits::GetUnitForAngles(unit);
		UnitAngularVelocity = GameplayInteropUnits::GetUnitForAngularVelocity(unit);
		UnitLuminousFlux = GameplayInteropUnits::GetUnitForLuminousFlux(unit);
		UnitLuminousIntensity = GameplayInteropUnits::GetUnitForLuminousIntensity(unit);
		UnitIlluminance = GameplayInteropUnits::GetUnitForIlluminance(unit);
		UnitLuminance = GameplayInteropUnits::GetUnitForLuminance(unit);
		UnitTemperature = GameplayInteropUnits::GetUnitForTemperature(unit);
		UnitMass = GameplayInteropUnits::GetUnitForMass(unit);
		UnitDensity = GameplayInteropUnits::GetUnitForDensity(unit);
		UnitPressure = GameplayInteropUnits::GetUnitForPressure(unit);
		UnitDigitalInformation = GameplayInteropUnits::GetUnitForDigitalInformation(unit);
		UnitFrequency = GameplayInteropUnits::GetUnitForFrequency(unit);
		UnitElectricalCurrent = GameplayInteropUnits::GetUnitForElectricalCurrent(unit);
		UnitElectricalVoltage = GameplayInteropUnits::GetUnitForElectricalVoltage(unit);
		UnitElectricalResistance = GameplayInteropUnits::GetUnitForElectricalResistance(unit);
		UnitElectricalPower = GameplayInteropUnits::GetUnitForElectricalPower(unit);
		UnitElectricalCharge = GameplayInteropUnits::GetUnitForElectricalCharge(unit);
		UnitElectricalEnergy = GameplayInteropUnits::GetUnitForElectricalEnergy(unit);
		UnitElectricalPowerConsumption = GameplayInteropUnits::GetUnitForElectricalPowerConsumption(unit);

        ClampMinimum = clampMinimum;
        MinimumValue = minimumValue;
        ClampMaximum = clampMaximum;
        MaximumValue = maximumValue;
        Info = info;
    }
};

USTRUCT(BlueprintType, Category = "GameplayInterop|Config", meta = (DisplayName = "String Config"))
struct FPropertyConfig_String
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    bool IsArray = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (EditCondition = "!IsArray", EditConditionHides))
    FString Value = "";

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (EditCondition = "IsArray", EditConditionHides))
    TArray<FString> Values = TArray<FString>();

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    bool AllowUppercaseLetters = true;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    bool AllowLowercaseLetters = true;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    bool AllowNumerics = true;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    bool AllowSpaces = true;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    bool AllowDots = true;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    bool AllowCommas = true;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    bool AllowQuestionMarks = true;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    bool AllowExclamationMarks = true;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    bool AllowOtherSpecialCharacters = true;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    bool LimitToAvailableOptions = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (EditCondition = "LimitToAvailableOptions"))
    TSet<FString> AvailableOptions = TSet<FString>();

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    FPropertyConfigInfo Info = FPropertyConfigInfo();

    FPropertyConfig_String()
    {
        IsArray = false;
        Values = TArray<FString>();
        Value = "";
        AllowUppercaseLetters = true;
        AllowLowercaseLetters = true;
        AllowNumerics = true;
        AllowSpaces = true;
        AllowDots = true;
        AllowCommas = true;
        AllowQuestionMarks = true;
        AllowExclamationMarks = true;
        AllowOtherSpecialCharacters = true;
        LimitToAvailableOptions = false;
        AvailableOptions = TSet<FString>();
        Info = FPropertyConfigInfo();
    }

    FPropertyConfig_String(const FString& value, bool allowUppercase, bool allowLowercase, bool allowNumerics, bool allowSpaces, bool allowDots, bool allowCommas, bool allowQuestionMarks, bool allowExclamationMarks, bool allowOtherSpecialChars, bool limitToAvailableOptions, const TSet<FString>& availableOptions, const FPropertyConfigInfo& info)
    {
        IsArray = false;
        Value = value;
        AllowUppercaseLetters = allowUppercase;
        AllowLowercaseLetters = allowLowercase;
        AllowNumerics = allowNumerics;
        AllowSpaces = allowSpaces;
        AllowDots = allowDots;
        AllowCommas = allowCommas;
        AllowQuestionMarks = allowQuestionMarks;
        AllowExclamationMarks = allowExclamationMarks;
        AllowOtherSpecialCharacters = allowOtherSpecialChars;
        LimitToAvailableOptions = limitToAvailableOptions;
        AvailableOptions = availableOptions;
        Info = info;
    }

    FPropertyConfig_String(const TArray<FString>& values, bool allowUppercase, bool allowLowercase, bool allowNumerics, bool allowSpaces, bool allowDots, bool allowCommas, bool allowQuestionMarks, bool allowExclamationMarks, bool allowOtherSpecialChars, bool limitToAvailableOptions, const TSet<FString>& availableOptions, const FPropertyConfigInfo& info)
    {
        IsArray = true;
        Values = values;
        AllowUppercaseLetters = allowUppercase;
        AllowLowercaseLetters = allowLowercase;
        AllowNumerics = allowNumerics;
        AllowSpaces = allowSpaces;
        AllowDots = allowDots;
        AllowCommas = allowCommas;
        AllowQuestionMarks = allowQuestionMarks;
        AllowExclamationMarks = allowExclamationMarks;
        AllowOtherSpecialCharacters = allowOtherSpecialChars;
        LimitToAvailableOptions = limitToAvailableOptions;
        AvailableOptions = availableOptions;
        Info = info;
    }
};

USTRUCT(BlueprintType, Category = "GameplayInterop|Config", meta = (DisplayName = "Vector Config"))
struct FPropertyConfig_Vector
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    bool IsArray = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (EditCondition = "!IsArray", EditConditionHides))
    FVector Value = FVector();

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (EditCondition = "IsArray", EditConditionHides))
    TArray<FVector> Values = TArray<FVector>();

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    FPropertyConfigInfo Info = FPropertyConfigInfo();

    FPropertyConfig_Vector()
    {
        IsArray = false;
        Values = TArray<FVector>();
        Value = FVector();
        Info = FPropertyConfigInfo();
    }

    FPropertyConfig_Vector(const FVector& value, const FPropertyConfigInfo& info)
    {
        IsArray = false;
        Value = value;
        Info = info;
    }
	
    FPropertyConfig_Vector(const TArray<FVector>& values, const FPropertyConfigInfo& info)
    {
        IsArray = true;
        Values = values;
        Info = info;
    }
};

USTRUCT(BlueprintType, Category = "GameplayInterop|Config", meta = (DisplayName = "Rotator Config"))
struct FPropertyConfig_Rotator
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    bool IsArray = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (EditCondition = "!IsArray", EditConditionHides))
    FRotator Value = FRotator();

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (EditCondition = "IsArray", EditConditionHides))
    TArray<FRotator> Values = TArray<FRotator>();

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    FPropertyConfigInfo Info = FPropertyConfigInfo();

    FPropertyConfig_Rotator()
    {
        IsArray = false;
        Values = TArray<FRotator>();
        Value = FRotator();
        Info = FPropertyConfigInfo();
    }

    FPropertyConfig_Rotator(const FRotator& value, const FPropertyConfigInfo& info)
    {
        IsArray = false;
        Value = value;
        Info = info;
    }

    FPropertyConfig_Rotator(const TArray<FRotator>& values, const FPropertyConfigInfo& info)
    {
        IsArray = true;
        Values = values;
        Info = info;
    }
};

USTRUCT(BlueprintType, Category = "GameplayInterop|Config", meta = (DisplayName = "Transform Config"))
struct FPropertyConfig_Transform
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    bool IsArray = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (EditCondition = "!IsArray", EditConditionHides))
    FTransform Value = FTransform();

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (EditCondition = "IsArray", EditConditionHides))
    TArray<FTransform> Values = TArray<FTransform>();

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    FPropertyConfigInfo Info = FPropertyConfigInfo();

    FPropertyConfig_Transform()
    {
        IsArray = false;
        Values = TArray<FTransform>();
        Value = FTransform();
        Info = FPropertyConfigInfo();
    }

    FPropertyConfig_Transform(const FTransform& value, const FPropertyConfigInfo& info)
    {
        IsArray = false;
        Value = value;
        Info = info;
    }

    FPropertyConfig_Transform(const TArray<FTransform>& values, const FPropertyConfigInfo& info)
    {
        IsArray = true;
        Values = values;
        Info = info;
    }
};

USTRUCT(BlueprintType, Category = "GameplayInterop|Config", meta = (DisplayName = "Vector2D Config"))
struct FPropertyConfig_Vector2D
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    bool IsArray = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (EditCondition = "!IsArray", EditConditionHides))
    FVector2D Value = FVector2D();

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (EditCondition = "IsArray", EditConditionHides))
    TArray<FVector2D> Values = TArray<FVector2D>();

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    FPropertyConfigInfo Info = FPropertyConfigInfo();

    FPropertyConfig_Vector2D()
    {
        IsArray = false;
        Values = TArray<FVector2D>();
        Value = FVector2D();
        Info = FPropertyConfigInfo();
    }

    FPropertyConfig_Vector2D(const FVector2D& value, const FPropertyConfigInfo& info)
    {
        IsArray = false;
        Value = value;
        Info = info;
    }

    FPropertyConfig_Vector2D(const TArray<FVector2D>& values, const FPropertyConfigInfo& info)
    {
        IsArray = true;
        Values = values;
        Info = info;
    }
};

USTRUCT(BlueprintType, Category = "GameplayInterop|Config", meta = (DisplayName = "LinearColor Config"))
struct FPropertyConfig_LinearColor
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    bool IsArray = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (EditCondition = "!IsArray", EditConditionHides))
    FLinearColor Value = FLinearColor();

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (EditCondition = "IsArray", EditConditionHides))
    TArray<FLinearColor> Values = TArray<FLinearColor>();

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    FPropertyConfigInfo Info = FPropertyConfigInfo();

    FPropertyConfig_LinearColor()
    {
        IsArray = false;
        Values = TArray<FLinearColor>();
        Value = FLinearColor();
        Info = FPropertyConfigInfo();
    }

    FPropertyConfig_LinearColor(const FLinearColor& value, const FPropertyConfigInfo& info)
    {
        IsArray = false;
        Value = value;
        Info = info;
    }

    FPropertyConfig_LinearColor(const TArray<FLinearColor>& values, const FPropertyConfigInfo& info)
    {
        IsArray = true;
        Values = values;
        Info = info;
    }
};

USTRUCT(BlueprintType, Category = "GameplayInterop|Config", meta = (DisplayName = "Actor Object Reference Config"))
struct FPropertyConfig_ActorObjectReference
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    bool IsArray = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (EditCondition = "!IsArray", EditConditionHides))
    TObjectPtr<AActor> Value = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (EditCondition = "IsArray", EditConditionHides))
    TArray<AActor*> Values = TArray<AActor*>();

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    FPropertyConfigInfo Info = FPropertyConfigInfo();

    FPropertyConfig_ActorObjectReference()
    {
        IsArray = false;
        Values = TArray<AActor*>();
        Value = nullptr;
        Info = FPropertyConfigInfo();
    }

    FPropertyConfig_ActorObjectReference(AActor* value, const FPropertyConfigInfo& info)
    {
        IsArray = false;
        Value = value;
        Info = info;
    }

    FPropertyConfig_ActorObjectReference(const TArray<AActor*>& values, const FPropertyConfigInfo& info)
    {
        IsArray = true;
        Values = values;
        Info = info;
    }
};

USTRUCT(BlueprintType, Category = "GameplayInterop|Config", meta = (DisplayName = "Actor Class Reference Config"))
struct FPropertyConfig_ActorClassReference
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    bool IsArray = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (EditCondition = "!IsArray", EditConditionHides))
    TSubclassOf<AActor> Value = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (EditCondition = "IsArray", EditConditionHides))
    TArray<TSubclassOf<AActor>> Values = TArray<TSubclassOf<AActor>>();

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    TSoftClassPtr<AActor> BaseClass;

    //UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    //bool StoreConfigAsString = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    FPropertyConfigInfo Info = FPropertyConfigInfo();

    FPropertyConfig_ActorClassReference()
    {
        IsArray = false;
        Values = TArray<TSubclassOf<AActor>>();
        Value = nullptr;
        BaseClass = nullptr;
        //StoreConfigAsString = false;
        Info = FPropertyConfigInfo();
    }

    FPropertyConfig_ActorClassReference(const TSubclassOf<AActor>& value, const TSoftClassPtr<AActor>& baseClass, const FPropertyConfigInfo& info)
    {
        IsArray = false;
        Value = value;
        BaseClass = baseClass;
        Info = info;
    }

    /*
    FPropertyConfig_ActorClassReference(const TSubclassOf<AActor>& value, const TSoftClassPtr<AActor>& baseClass, bool storeConfigAsString, const FPropertyConfigInfo& info)
    {
        Value = value;
        BaseClass = baseClass;
        StoreConfigAsString = storeConfigAsString;
        Info = info;
    }
    */

    FPropertyConfig_ActorClassReference(const TArray<TSubclassOf<AActor>>& values, const TSoftClassPtr<AActor>& baseClass, const FPropertyConfigInfo& info)
    {
        IsArray = true;
        Values = values;
        BaseClass = baseClass;
        Info = info;
    }
};

USTRUCT(BlueprintType, Category = "GameplayInterop|Config", meta = (DisplayName = "Object Class Reference Config"))
struct FPropertyConfig_ObjectClassReference
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    bool IsArray = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (EditCondition = "!IsArray", EditConditionHides))
    TSubclassOf<UObject> Value = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (EditCondition = "IsArray", EditConditionHides))
    TArray<TSubclassOf<UObject>> Values = TArray<TSubclassOf<UObject>>();

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    FPropertyConfigInfo Info = FPropertyConfigInfo();

    FPropertyConfig_ObjectClassReference()
    {
        IsArray = false;
        Values = TArray<TSubclassOf<UObject>>();
        Value = nullptr;
        Info = FPropertyConfigInfo();
    }

    FPropertyConfig_ObjectClassReference(const TSubclassOf<UObject>& value, const FPropertyConfigInfo& info)
    {
        IsArray = false;
        Value = value;
        Info = info;
    }

    FPropertyConfig_ObjectClassReference(const TArray<TSubclassOf<UObject>>& values, const FPropertyConfigInfo& info)
    {
        IsArray = true;
        Values = values;
        Info = info;
    }
};

USTRUCT(BlueprintType, Category = "GameplayInterop|Config", meta = (DisplayName = "Actor Component Class Reference Config"))
struct FPropertyConfig_ActorComponentClassReference
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    bool IsArray = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (EditCondition = "!IsArray", EditConditionHides))
    TSubclassOf<UActorComponent> Value = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (EditCondition = "IsArray", EditConditionHides))
    TArray<TSubclassOf<UActorComponent>> Values = TArray<TSubclassOf<UActorComponent>>();

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    FPropertyConfigInfo Info = FPropertyConfigInfo();

    FPropertyConfig_ActorComponentClassReference()
    {
        IsArray = false;
        Values = TArray<TSubclassOf<UActorComponent>>();
        Value = nullptr;
        Info = FPropertyConfigInfo();
    }

    FPropertyConfig_ActorComponentClassReference(const TSubclassOf<UActorComponent>& value, const FPropertyConfigInfo& info)
    {
        IsArray = false;
        Value = value;
        Info = info;
    }

    FPropertyConfig_ActorComponentClassReference(const TArray<TSubclassOf<UActorComponent>>& values, const FPropertyConfigInfo& info)
    {
        IsArray = true;
        Values = values;
        Info = info;
    }
};

USTRUCT(BlueprintType, Category = "GameplayInterop|Config", meta = (DisplayName = "Texture2D Reference Config"))
struct FPropertyConfig_Texture2DReference
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    bool IsArray = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (EditCondition = "!IsArray", EditConditionHides))
    TObjectPtr<UTexture2D> Value = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (EditCondition = "IsArray", EditConditionHides))
    TArray<TObjectPtr<UTexture2D>> Values = TArray<TObjectPtr<UTexture2D>>();

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    FPropertyConfigInfo Info = FPropertyConfigInfo();

    FPropertyConfig_Texture2DReference()
    {
        IsArray = false;
        Values = TArray<TObjectPtr<UTexture2D>>();
        Value = nullptr;
        Info = FPropertyConfigInfo();
    }

    FPropertyConfig_Texture2DReference(UTexture2D* value, const FPropertyConfigInfo& info)
    {
        IsArray = false;
        Value = value;
        Info = info;
    }

    FPropertyConfig_Texture2DReference(const TArray<UTexture2D*>& values, const FPropertyConfigInfo& info)
    {
        IsArray = true;
        Values = values;
        Info = info;
    }
};

USTRUCT(BlueprintType, Category = "GameplayInterop|Config", meta = (DisplayName = "Material Reference Config"))
struct FPropertyConfig_MaterialReference
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    bool IsArray = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (EditCondition = "!IsArray", EditConditionHides))
    TObjectPtr<UMaterialInterface> Value = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (EditCondition = "IsArray", EditConditionHides))
    TArray<TObjectPtr<UMaterialInterface>> Values = TArray<TObjectPtr<UMaterialInterface>>();

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    FPropertyConfigInfo Info = FPropertyConfigInfo();

    FPropertyConfig_MaterialReference()
    {
        IsArray = false;
        Values = TArray<TObjectPtr<UMaterialInterface>>();
        Value = nullptr;
        Info = FPropertyConfigInfo();
    }

    FPropertyConfig_MaterialReference(UMaterialInterface* value, const FPropertyConfigInfo& info)
    {
        IsArray = false;
        Value = value;
        Info = info;
    }

    FPropertyConfig_MaterialReference(const TArray<UMaterialInterface*>& values, const FPropertyConfigInfo& info)
    {
        IsArray = true;
        Values = values;
        Info = info;
    }
};

USTRUCT(BlueprintType, Category = "GameplayInterop|Config", meta = (DisplayName = "Static Mesh Reference Config"))
struct FPropertyConfig_StaticMeshReference
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    bool IsArray = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (EditCondition = "!IsArray", EditConditionHides))
    TObjectPtr<UStaticMesh> Value = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (EditCondition = "IsArray", EditConditionHides))
    TArray<TObjectPtr<UStaticMesh>> Values = TArray<TObjectPtr<UStaticMesh>>();

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    FPropertyConfigInfo Info = FPropertyConfigInfo();

    FPropertyConfig_StaticMeshReference()
    {
        IsArray = false;
        Values = TArray<TObjectPtr<UStaticMesh>>();
        Value = nullptr;
        Info = FPropertyConfigInfo();
    }

    FPropertyConfig_StaticMeshReference(UStaticMesh* value, const FPropertyConfigInfo& info)
    {
        IsArray = false;
        Value = value;
        Info = info;
    }

    FPropertyConfig_StaticMeshReference(const TArray<UStaticMesh*>& values, const FPropertyConfigInfo& info)
    {
        IsArray = true;
        Values = values;
        Info = info;
    }
};

USTRUCT(BlueprintType, Category = "GameplayInterop|Config", meta = (DisplayName = "Skeletal Mesh Reference Config"))
struct FPropertyConfig_SkeletalMeshReference
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    bool IsArray = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (EditCondition = "!IsArray", EditConditionHides))
    TObjectPtr<USkeletalMesh> Value = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (EditCondition = "IsArray", EditConditionHides))
    TArray<TObjectPtr<USkeletalMesh>> Values = TArray<TObjectPtr<USkeletalMesh>>();

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    FPropertyConfigInfo Info = FPropertyConfigInfo();

    FPropertyConfig_SkeletalMeshReference()
    {
        IsArray = false;
        Values = TArray<TObjectPtr<USkeletalMesh>>();
        Value = nullptr;
        Info = FPropertyConfigInfo();
    }

    FPropertyConfig_SkeletalMeshReference(USkeletalMesh* value, const FPropertyConfigInfo& info)
    {
        IsArray = false;
        Value = value;
        Info = info;
    }

    FPropertyConfig_SkeletalMeshReference(const TArray<USkeletalMesh*>& values, const FPropertyConfigInfo& info)
    {
        IsArray = true;
        Values = values;
        Info = info;
    }
};

USTRUCT(BlueprintType, Category = "GameplayInterop|Config", meta = (DisplayName = "Sound Reference Config"))
struct FPropertyConfig_SoundReference
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    bool IsArray = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (EditCondition = "!IsArray", EditConditionHides))
    TObjectPtr<USoundBase> Value = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (EditCondition = "IsArray", EditConditionHides))
    TArray<TObjectPtr<USoundBase>> Values = TArray<TObjectPtr<USoundBase>>();

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    FPropertyConfigInfo Info = FPropertyConfigInfo();

    FPropertyConfig_SoundReference()
    {
        IsArray = false;
        Values = TArray<TObjectPtr<USoundBase>>();
        Value = nullptr;
        Info = FPropertyConfigInfo();
    }

    FPropertyConfig_SoundReference(const TObjectPtr<USoundBase>& value, const FPropertyConfigInfo& info)
    {
        IsArray = false;
        Value = value;
        Info = info;
    }

    FPropertyConfig_SoundReference(const TArray<USoundBase*>& values, const FPropertyConfigInfo& info)
    {
        IsArray = true;
        Values = values;
        Info = info;
    }
};

USTRUCT(BlueprintType, Category = "GameplayInterop|Config", meta = (DisplayName = "Niagara System Reference Config"))
struct FPropertyConfig_NiagaraSystemReference
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    bool IsArray = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (EditCondition = "!IsArray", EditConditionHides))
    TObjectPtr<UNiagaraSystem> Value = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (EditCondition = "IsArray", EditConditionHides))
    TArray<TObjectPtr<UNiagaraSystem>> Values = TArray<TObjectPtr<UNiagaraSystem>>();

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config")
    FPropertyConfigInfo Info = FPropertyConfigInfo();

    FPropertyConfig_NiagaraSystemReference()
    {
        IsArray = false;
        Values = TArray<TObjectPtr<UNiagaraSystem>>();
        Value = nullptr;
        Info = FPropertyConfigInfo();
    }

    FPropertyConfig_NiagaraSystemReference(const TObjectPtr<UNiagaraSystem>& value, const FPropertyConfigInfo& info)
    {
        IsArray = false;
        Value = value;
        Info = info;
    }

    FPropertyConfig_NiagaraSystemReference(const TArray<UNiagaraSystem*>& values, const FPropertyConfigInfo& info)
    {
        IsArray = true;
        Values = values;
        Info = info;
    }
};

USTRUCT(BlueprintType, Category = "GameplayInterop|Communication", meta = (DisplayName = "Interop Communication Rule"))
struct FInteropCommunicationRule
{
    /*Example:
	One Actor calls an Action to deal Damage on another Actor.
	
	SourceClassPath           = "/SomeContentPath/BP_ActorClassSendingDamageCommand.BP_ActorClassSendingDamageCommand"
	SourceName                = "DealDamage"
	SourceType                = Float
	TargetClassPath           = "/SomeOtherContentPath/BP_ActorClassReceivingDamageCommand.BP_ActorClassReceivingDamageCommand"
	TargetName                = "ApplyDamage"
	TargetType                = Integer
	ValueMultiplier           = 1.0f
	
	This will be used to map the Action "DealDamage" with a float value coming from the Source to the Action "ApplyDamage" of the Target that's expecting an integer.
    */

    GENERATED_BODY()

    // The Path to the Class of the Actor that's sending some Communication
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Communication")
    FString SourceClassPath;

    // The Name sent from the Source
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Communication")
    FName SourceName;

    // The DataType sent from the Source
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Communication")
    TEnumAsByte<EGameplayInteropCommunicationType> SourceType;

    // The Path to the Class of the Actor that's receiving some Communication
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Communication")
    FString TargetClassPath;

    // The Name expected at the Target
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Communication")
    FName TargetName;

    // The DataType expected at the Target
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Communication")
    TEnumAsByte<EGameplayInteropCommunicationType> TargetType;

    // Multiplier used for numeric values
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Communication")
    double ValueMultiplier;

    FInteropCommunicationRule()
    {
        SourceClassPath = "";
        SourceName = "";
        SourceType = EGameplayInteropCommunicationType::Command;
        TargetClassPath = "";
        TargetName = "";
        TargetType = EGameplayInteropCommunicationType::Command;
        ValueMultiplier = 1.0f;
    }

    FInteropCommunicationRule(const FString& sourceClassPath, const FName& sourceName, TEnumAsByte<EGameplayInteropCommunicationType> sourceType, const FString& targetClassPath, const FName& targetName, TEnumAsByte<EGameplayInteropCommunicationType> targetType, double valueMultiplier)
    {
        SourceClassPath = sourceClassPath;
        SourceName = sourceName;
        SourceType = sourceType;
        TargetClassPath = targetClassPath;
        TargetName = targetName;
        TargetType = targetType;
        ValueMultiplier = valueMultiplier;
    }
};

USTRUCT(BlueprintType, Category = "GameplayInterop|Communication", meta = (DisplayName = "Interop Communication Rule (Class References)"))
struct FInteropCommunicationRuleClassReferences
{
    /*Example:
	One Actor calls an Action to deal Damage on another Actor.
	
	SourceClassPath           = "/SomeContentPath/BP_ActorClassSendingDamageCommand.BP_ActorClassSendingDamageCommand"
	SourceName                = "DealDamage"
	SourceType                = Float
	TargetClassPath           = "/SomeOtherContentPath/BP_ActorClassReceivingDamageCommand.BP_ActorClassReceivingDamageCommand"
	TargetName                = "ApplyDamage"
	TargetType                = Integer
	ValueMultiplier           = 1.0f
	
	This will be used to map the Action "DealDamage" with a float value coming from the Source to the Action "ApplyDamage" of the Target that's expecting an integer.
    */

    GENERATED_BODY()

    // The Class of the Actor that's sending some Communication
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Communication")
    TSoftClassPtr<AActor> SourceClass;

    // The Name sent from the Source
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Communication")
    FName SourceName;

    // The DataType sent from the Source
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Communication")
    TEnumAsByte<EGameplayInteropCommunicationType> SourceType;

    // The Class of the Actor that's receiving some Communication
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Communication")
    TSoftClassPtr<AActor> TargetClass;

    // The Name expected at the Target
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Communication")
    FName TargetName;

    // The DataType expected at the Target
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Communication")
    TEnumAsByte<EGameplayInteropCommunicationType> TargetType;

    // Multiplier used for numeric values
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Communication")
    double ValueMultiplier;

    FInteropCommunicationRuleClassReferences()
    {
        SourceClass = nullptr;
        SourceName = "";
        SourceType = EGameplayInteropCommunicationType::Command;
        TargetClass = nullptr;
        TargetName = "";
        TargetType = EGameplayInteropCommunicationType::Command;
        ValueMultiplier = 1.0f;
    }

    FInteropCommunicationRuleClassReferences(const TSoftClassPtr<AActor>& sourceClass, const FName& sourceName, TEnumAsByte<EGameplayInteropCommunicationType> sourceType, const TSoftClassPtr<AActor>& targetClass, const FName& targetName, TEnumAsByte<EGameplayInteropCommunicationType> targetType, double valueMultiplier)
    {
        SourceClass = sourceClass;
        SourceName = sourceName;
        SourceType = sourceType;
        TargetClass = targetClass;
        TargetName = targetName;
        TargetType = targetType;
        ValueMultiplier = valueMultiplier;
    }
};

USTRUCT(BlueprintType, Category = "GameplayInterop|Communication", meta = (DisplayName = "Interop Communication Mapping"))
struct FInteropCommunicationMapping
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Communication")
    FName Name;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Communication")
    TEnumAsByte<EGameplayInteropCommunicationType> Type;

    // Multiplier used for numeric values
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Communication")
    double ValueMultiplier;

    FInteropCommunicationMapping()
    {
        Name = "";
        Type = EGameplayInteropCommunicationType::Command;
        ValueMultiplier = 1.0f;
    }

    FInteropCommunicationMapping(const FName& name, TEnumAsByte<EGameplayInteropCommunicationType> type, double valueMultiplier)
    {
        Name = name;
        Type = type;
        ValueMultiplier = valueMultiplier;
    }
};

USTRUCT(BlueprintType, Category = "GameplayInterop|Config", meta = (DisplayName = "Property Config Collection"))
struct FPropertyConfigCollection
{
    GENERATED_BODY()

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Configs", meta = (DisplayName = "Bools"))
    TMap<FName, FPropertyConfig_Bool> Bools = TMap<FName, FPropertyConfig_Bool>();

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Configs", meta = (DisplayName = "Bytes"))
    TMap<FName, FPropertyConfig_Byte> Bytes = TMap<FName, FPropertyConfig_Byte>();

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Configs", meta = (DisplayName = "Integers"))
    TMap<FName, FPropertyConfig_Integer> Integers = TMap<FName, FPropertyConfig_Integer>();

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Configs", meta = (DisplayName = "Integer64s"))
    TMap<FName, FPropertyConfig_Integer64> Integer64s = TMap<FName, FPropertyConfig_Integer64>();

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Configs", meta = (DisplayName = "Floats"))
    TMap<FName, FPropertyConfig_Float> Floats = TMap<FName, FPropertyConfig_Float>();

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Configs", meta = (DisplayName = "Strings"))
    TMap<FName, FPropertyConfig_String> Strings = TMap<FName, FPropertyConfig_String>();

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Configs", meta = (DisplayName = "Vectors"))
    TMap<FName, FPropertyConfig_Vector> Vectors = TMap<FName, FPropertyConfig_Vector>();

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Configs", meta = (DisplayName = "Rotators"))
    TMap<FName, FPropertyConfig_Rotator> Rotators = TMap<FName, FPropertyConfig_Rotator>();

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Configs", meta = (DisplayName = "Transforms"))
    TMap<FName, FPropertyConfig_Transform> Transforms = TMap<FName, FPropertyConfig_Transform>();

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Configs", meta = (DisplayName = "Vector2Ds"))
    TMap<FName, FPropertyConfig_Vector2D> Vector2Ds = TMap<FName, FPropertyConfig_Vector2D>();

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Configs", meta = (DisplayName = "Linear Colors"))
    TMap<FName, FPropertyConfig_LinearColor> LinearColors = TMap<FName, FPropertyConfig_LinearColor>();

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Configs", meta = (DisplayName = "Actor Object References"))
    TMap<FName, FPropertyConfig_ActorObjectReference> ActorObjectReferences = TMap<FName, FPropertyConfig_ActorObjectReference>();

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Configs", meta = (DisplayName = "Actor Class References"))
    TMap<FName, FPropertyConfig_ActorClassReference> ActorClassReferences = TMap<FName, FPropertyConfig_ActorClassReference>();

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Configs", meta = (DisplayName = "Object Class References"))
    TMap<FName, FPropertyConfig_ObjectClassReference> ObjectClassReferences = TMap<FName, FPropertyConfig_ObjectClassReference>();

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Configs", meta = (DisplayName = "Actor Component Class References"))
    TMap<FName, FPropertyConfig_ActorComponentClassReference> ActorComponentClassReferences = TMap<FName, FPropertyConfig_ActorComponentClassReference>();

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Configs", meta = (DisplayName = "Texture2D References"))
    TMap<FName, FPropertyConfig_Texture2DReference> Texture2DReferences = TMap<FName, FPropertyConfig_Texture2DReference>();

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Configs", meta = (DisplayName = "Material References"))
    TMap<FName, FPropertyConfig_MaterialReference> MaterialReferences = TMap<FName, FPropertyConfig_MaterialReference>();

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Configs", meta = (DisplayName = "Static Mesh References"))
    TMap<FName, FPropertyConfig_StaticMeshReference> StaticMeshReferences = TMap<FName, FPropertyConfig_StaticMeshReference>();

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Configs", meta = (DisplayName = "Skeletal Mesh References"))
    TMap<FName, FPropertyConfig_SkeletalMeshReference> SkeletalMeshReferences = TMap<FName, FPropertyConfig_SkeletalMeshReference>();

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Configs", meta = (DisplayName = "Sound References"))
    TMap<FName, FPropertyConfig_SoundReference> SoundReferences = TMap<FName, FPropertyConfig_SoundReference>();

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Configs", meta = (DisplayName = "Niagara System References"))
    TMap<FName, FPropertyConfig_NiagaraSystemReference> NiagaraSystemReferences = TMap<FName, FPropertyConfig_NiagaraSystemReference>();
};

USTRUCT(BlueprintType, Category = "GameplayInterop|Config", meta = (DisplayName = "Property Config Entry", ToolTip = "Used for serialization of a property configuration."))
struct FPropertyConfigEntry
{
    GENERATED_BODY()

    // Generic Info
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Property Info"))
    FPropertyInfo PropertyInfo;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Config Info"))
    FPropertyConfigInfo ConfigInfo;

    // Serialized string values (single element for non-arrays, multiple elements for arrays)
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Values"))
    TArray<FString> Values = TArray<FString>();

    // Bools
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Bool Type"))
    TEnumAsByte<EGameplayInteropBooleanType> BoolType = EGameplayInteropBooleanType::TrueFalse;

    // Bytes
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Use Byte as Enum"))
    bool bUseAsEnum = false;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Enum Options"))
    TArray<FString> EnumOptions = TArray<FString>();

    // Numeric Types
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement Type"))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurementType> UnitType = EGameplayInteropUnitsOfMeasurementType::Unspecified;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::Ratio", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_Ratio> UnitRatio = EGameplayInteropUnitsOfMeasurement_Ratio::Percentage;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::Time", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_Time> UnitTime = EGameplayInteropUnitsOfMeasurement_Time::Seconds;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::DistanceAndLength", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_DistanceAndLength> UnitDistanceAndLength = EGameplayInteropUnitsOfMeasurement_DistanceAndLength::Meters;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::VelocityAndSpeed", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_VelocityAndSpeed> UnitVelocityAndSpeed = EGameplayInteropUnitsOfMeasurement_VelocityAndSpeed::MetersPerSecond;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::Acceleration", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_Acceleration> UnitAcceleration = EGameplayInteropUnitsOfMeasurement_Acceleration::MetersPerSecondSquared;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::Angles", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_Angles> UnitAngles = EGameplayInteropUnitsOfMeasurement_Angles::Degrees;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::AngularVelocity", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_AngularVelocity> UnitAngularVelocity = EGameplayInteropUnitsOfMeasurement_AngularVelocity::DegreesPerSecond;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::LuminousFlux", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_LuminousFlux> UnitLuminousFlux = EGameplayInteropUnitsOfMeasurement_LuminousFlux::Lumens;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::LuminousIntensity", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_LuminousIntensity> UnitLuminousIntensity = EGameplayInteropUnitsOfMeasurement_LuminousIntensity::Candela;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::Illuminance", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_Illuminance> UnitIlluminance = EGameplayInteropUnitsOfMeasurement_Illuminance::Lux;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::Luminance", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_Luminance> UnitLuminance = EGameplayInteropUnitsOfMeasurement_Luminance::CandelaPerMeterSquared;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::Temperature", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_Temperature> UnitTemperature = EGameplayInteropUnitsOfMeasurement_Temperature::Celsius;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::Mass", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_Mass> UnitMass = EGameplayInteropUnitsOfMeasurement_Mass::Kilograms;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::Density", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_Density> UnitDensity = EGameplayInteropUnitsOfMeasurement_Density::KilogramsPerCubicMeter;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::Pressure", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_Pressure> UnitPressure = EGameplayInteropUnitsOfMeasurement_Pressure::Pascals;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::DigitalInformation", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_DigitalInformation> UnitDigitalInformation = EGameplayInteropUnitsOfMeasurement_DigitalInformation::ByteUnit;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::Frequency", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_Frequency> UnitFrequency = EGameplayInteropUnitsOfMeasurement_Frequency::Hertz;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::ElectricalCurrent", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_ElectricalCurrent> UnitElectricalCurrent = EGameplayInteropUnitsOfMeasurement_ElectricalCurrent::Amperes;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::ElectricalVoltage", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_ElectricalVoltage> UnitElectricalVoltage = EGameplayInteropUnitsOfMeasurement_ElectricalVoltage::Volts;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::ElectricalResistance", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_ElectricalResistance> UnitElectricalResistance = EGameplayInteropUnitsOfMeasurement_ElectricalResistance::Ohms;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::ElectricalPower", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_ElectricalPower> UnitElectricalPower = EGameplayInteropUnitsOfMeasurement_ElectricalPower::Watts;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::ElectricalCharge", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_ElectricalCharge> UnitElectricalCharge = EGameplayInteropUnitsOfMeasurement_ElectricalCharge::Coloumb;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::ElectricalEnergy", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_ElectricalEnergy> UnitElectricalEnergy = EGameplayInteropUnitsOfMeasurement_ElectricalEnergy::Joules;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Unit of Measurement", EditCondition = "UnitType == EGameplayInteropUnitsOfMeasurementType::ElectricalPowerConsumption", EditConditionHides))
    TEnumAsByte<EGameplayInteropUnitsOfMeasurement_ElectricalPowerConsumption> UnitElectricalPowerConsumption = EGameplayInteropUnitsOfMeasurement_ElectricalPowerConsumption::KilowattsPerHour;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Clamp Minimum"))
    bool bClampMin = false;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Minimum Value"))
    FString MinimumValue = "";

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Clamp Maximum"))
    bool bClampMax = false;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Maximum Value"))
    FString MaximumValue = "";

    // Strings
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Allow Uppercase Letters"))
    bool AllowUppercaseLetters = true;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Allow Lowercase Letters"))
    bool AllowLowercaseLetters = true;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Allow Numerics"))
    bool AllowNumerics = true;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Allow Spaces"))
    bool AllowSpaces = true;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Allow Dots"))
    bool AllowDots = true;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Allow Commas"))
    bool AllowCommas = true;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Allow Question Marks"))
    bool AllowQuestionMarks = true;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Allow Exclamation Marks"))
    bool AllowExclamationMarks = true;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Allow Other Special Characters"))
    bool AllowOtherSpecialCharacters = true;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Limit to Available Options"))
    bool LimitToAvailableOptions = false;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Config", meta = (DisplayName = "Available Options"))
    TSet<FString> AvailableOptions = TSet<FString>();
};