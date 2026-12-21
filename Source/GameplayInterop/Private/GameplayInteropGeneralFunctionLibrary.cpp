//	Copyright © 2027 Robin Hasenbach
//	SPDX-License-Identifier: Apache-2.0
//
//=============================================================================
//	PLUGIN:		GameplayInterop
//	MODULE:		GameplayInterop
//	FILE:		GameplayInteropGeneralFunctionLibrary.cpp
//
//	DESCRIPTION:
//	Implements general-purpose utility functions shared throughout the
//	GameplayInterop Plugin.
//=============================================================================

#pragma once

#include "GameplayInteropGeneralFunctionLibrary.h"
#include "GameFramework/PlayerState.h"
#include "GameplayInteropPlayerHandle.h"
#include "GameplayInteropUnitUtilities.h"
#include "Kismet/GameplayStatics.h"

FUnitOfMeasurementInfo UGameplayInteropGeneralFunctionLibrary::GetInfoForUnitOfMeasurement(TEnumAsByte<EGameplayInteropUnitsOfMeasurement> Unit)
{
	switch (Unit)
	{
	case EGameplayInteropUnitsOfMeasurement::UnitUnspecified:
		return FUnitOfMeasurementInfo(EGameplayInteropUnitsOfMeasurementType::Unspecified, TEXT("Unspecified"), TEXT(""), TEXT(""));
	case EGameplayInteropUnitsOfMeasurement::UnitPercentage:
		return FUnitOfMeasurementInfo(EGameplayInteropUnitsOfMeasurementType::Ratio, TEXT("Percentage"), TEXT("%"), TEXT("%"));
	case EGameplayInteropUnitsOfMeasurement::UnitNanoseconds:
		return FUnitOfMeasurementInfo(EGameplayInteropUnitsOfMeasurementType::Time, TEXT("Nanoseconds"), TEXT("ns"), TEXT("ns"));
	case EGameplayInteropUnitsOfMeasurement::UnitMicroseconds:
		return FUnitOfMeasurementInfo(EGameplayInteropUnitsOfMeasurementType::Time, TEXT("Microseconds"), TEXT("µs"), TEXT("µs"));
	case EGameplayInteropUnitsOfMeasurement::UnitMilliseconds:
		return FUnitOfMeasurementInfo(EGameplayInteropUnitsOfMeasurementType::Time, TEXT("Milliseconds"), TEXT("ms"), TEXT("ms"));
	case EGameplayInteropUnitsOfMeasurement::UnitSeconds:
		return FUnitOfMeasurementInfo(EGameplayInteropUnitsOfMeasurementType::Time, TEXT("Seconds"), TEXT("s"), TEXT("s"));
	case EGameplayInteropUnitsOfMeasurement::UnitMinutes:
		return FUnitOfMeasurementInfo(EGameplayInteropUnitsOfMeasurementType::Time, TEXT("Minutes"), TEXT("min"), TEXT("min"));
	case EGameplayInteropUnitsOfMeasurement::UnitHours:
		return FUnitOfMeasurementInfo(EGameplayInteropUnitsOfMeasurementType::Time, TEXT("Hours"), TEXT("h"), TEXT("h"));
	case EGameplayInteropUnitsOfMeasurement::UnitDays:
		return FUnitOfMeasurementInfo(EGameplayInteropUnitsOfMeasurementType::Time, TEXT("Days"), TEXT("d"), TEXT("d"));
	case EGameplayInteropUnitsOfMeasurement::UnitMonths:
		return FUnitOfMeasurementInfo(EGameplayInteropUnitsOfMeasurementType::Time, TEXT("Months"), TEXT("mo"), TEXT("mo"));
	case EGameplayInteropUnitsOfMeasurement::UnitYears:
		return FUnitOfMeasurementInfo(EGameplayInteropUnitsOfMeasurementType::Time, TEXT("Years"), TEXT("yr"), TEXT("yr"));
	default:
		return FUnitOfMeasurementInfo();
	}
}

TArray<TEnumAsByte<EGameplayInteropUnitsOfMeasurement>> UGameplayInteropGeneralFunctionLibrary::GetUnitsOfMeasurementForType(TEnumAsByte<EGameplayInteropUnitsOfMeasurementType> Type)
{
	TArray<TEnumAsByte<EGameplayInteropUnitsOfMeasurement>> ResultUnits;

	switch (Type)
	{
	default:
	case EGameplayInteropUnitsOfMeasurementType::Unspecified:
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitUnspecified);
		break;

	case EGameplayInteropUnitsOfMeasurementType::Ratio:
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitPercentage);
		break;

	case EGameplayInteropUnitsOfMeasurementType::Time:
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitNanoseconds);
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitMicroseconds);
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitMilliseconds);
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitSeconds);
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitMinutes);
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitHours);
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitDays);
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitMonths);
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitYears);
		break;

	case EGameplayInteropUnitsOfMeasurementType::DistanceAndLength:
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitMicrometers);
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitMillimeters);
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitCentimeters);
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitMeters);
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitKilometers);
		break;

	case EGameplayInteropUnitsOfMeasurementType::VelocityAndSpeed:
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitCentimetersPerSecond);
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitMetersPerSecond);
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitKilometersPerSecond);
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitKilometersPerHour);
		break;

	case EGameplayInteropUnitsOfMeasurementType::Acceleration:
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitCentimetersPerSecondSquared);
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitMetersPerSecondSquared);
		break;

	case EGameplayInteropUnitsOfMeasurementType::Angles:
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitDegrees);
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitRadians);
		break;

	case EGameplayInteropUnitsOfMeasurementType::AngularVelocity:
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitDegreesPerSecond);
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitRadiansPerSecond);
		break;

	case EGameplayInteropUnitsOfMeasurementType::LuminousFlux:
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitLumens);
		break;

	case EGameplayInteropUnitsOfMeasurementType::LuminousIntensity:
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitCandela);
		break;

	case EGameplayInteropUnitsOfMeasurementType::Illuminance:
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitLux);
		break;

	case EGameplayInteropUnitsOfMeasurementType::Luminance:
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitCandelaPerMeterSquared);
		break;

	case EGameplayInteropUnitsOfMeasurementType::Temperature:
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitCelsius);
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitKelvin);
		break;

	case EGameplayInteropUnitsOfMeasurementType::Mass:
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitMicrograms);
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitMilligrams);
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitGrams);
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitKilograms);
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitMetricTons);
		break;

	case EGameplayInteropUnitsOfMeasurementType::Density:
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitGramsPerCubicCentimeter);
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitGramsPerCubicMeter);
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitKilogramsPerCubicCentimeter);
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitKilogramsPerCubicMeter);
		break;

	case EGameplayInteropUnitsOfMeasurementType::Pressure:
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitPascals);
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitKiloPascals);
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitMegaPascals);
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitGigaPascals);
		break;

	case EGameplayInteropUnitsOfMeasurementType::DigitalInformation:
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitByteUnit);
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitKilobyte);
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitMegabyte);
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitGigabyte);
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitTerabyte);
		break;

	case EGameplayInteropUnitsOfMeasurementType::Frequency:
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitHertz);
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitKilohertz);
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitMegahertz);
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitGigahertz);
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitRevolutionsPerMinute);
		break;

	case EGameplayInteropUnitsOfMeasurementType::ElectricalCurrent:
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitMilliamperes);
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitAmperes);
		break;

	case EGameplayInteropUnitsOfMeasurementType::ElectricalVoltage:
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitMillivolts);
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitVolts);
		break;

	case EGameplayInteropUnitsOfMeasurementType::ElectricalResistance:
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitOhms);
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitKiloohms);
		break;

	case EGameplayInteropUnitsOfMeasurementType::ElectricalPower:
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitWatts);
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitKilowatts);
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitMegawatts);
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitGigawatts);
		break;

	case EGameplayInteropUnitsOfMeasurementType::ElectricalCharge:
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitColoumb);
		break;

	case EGameplayInteropUnitsOfMeasurementType::ElectricalEnergy:
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitJoules);
		break;

	case EGameplayInteropUnitsOfMeasurementType::ElectricalPowerConsumption:
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::UnitKilowattsPerHour);
		break;
	}

	return ResultUnits;
}

FBooleanTypeInfo UGameplayInteropGeneralFunctionLibrary::GetInfoForBooleanType(TEnumAsByte<EGameplayInteropBooleanType> Type)
{
	switch (Type)
	{
	case EGameplayInteropBooleanType::TrueFalse:
		return FBooleanTypeInfo(TEXT("True"), TEXT("False"));
	case EGameplayInteropBooleanType::OnOff:
		return FBooleanTypeInfo(TEXT("On"), TEXT("Off"));
	case EGameplayInteropBooleanType::YesNo:
		return FBooleanTypeInfo(TEXT("Yes"), TEXT("No"));
	case EGameplayInteropBooleanType::OneZero:
		return FBooleanTypeInfo(TEXT("1"), TEXT("0"));
	case EGameplayInteropBooleanType::PositiveNegative:
		return FBooleanTypeInfo(TEXT("Positive"), TEXT("Negative"));
	default:
		return FBooleanTypeInfo();
	}
}

EGameplayInteropUnitsOfMeasurement_Ratio UGameplayInteropGeneralFunctionLibrary::GetDefaultUnitOfMeasurementForRatio()
{
	return GameplayInteropUnits::GetDefaultUnitForRatio();
}

EGameplayInteropUnitsOfMeasurement_Time UGameplayInteropGeneralFunctionLibrary::GetDefaultUnitOfMeasurementForTime()
{
	return GameplayInteropUnits::GetDefaultUnitForTime();
}

EGameplayInteropUnitsOfMeasurement_DistanceAndLength UGameplayInteropGeneralFunctionLibrary::GetDefaultUnitOfMeasurementForDistanceAndLength()
{
	return GameplayInteropUnits::GetDefaultUnitForDistanceAndLength();
}

EGameplayInteropUnitsOfMeasurement_VelocityAndSpeed UGameplayInteropGeneralFunctionLibrary::GetDefaultUnitOfMeasurementForVelocityAndSpeed()
{
	return GameplayInteropUnits::GetDefaultUnitForVelocityAndSpeed();
}

EGameplayInteropUnitsOfMeasurement_Acceleration UGameplayInteropGeneralFunctionLibrary::GetDefaultUnitOfMeasurementForAcceleration()
{
	return GameplayInteropUnits::GetDefaultUnitForAcceleration();
}

EGameplayInteropUnitsOfMeasurement_Angles UGameplayInteropGeneralFunctionLibrary::GetDefaultUnitOfMeasurementForAngles()
{
	return GameplayInteropUnits::GetDefaultUnitForAngles();
}

EGameplayInteropUnitsOfMeasurement_AngularVelocity UGameplayInteropGeneralFunctionLibrary::GetDefaultUnitOfMeasurementForAngularVelocity()
{
	return GameplayInteropUnits::GetDefaultUnitForAngularVelocity();
}

EGameplayInteropUnitsOfMeasurement_LuminousFlux UGameplayInteropGeneralFunctionLibrary::GetDefaultUnitOfMeasurementForLuminousFlux()
{
	return GameplayInteropUnits::GetDefaultUnitForLuminousFlux();
}

EGameplayInteropUnitsOfMeasurement_LuminousIntensity UGameplayInteropGeneralFunctionLibrary::GetDefaultUnitOfMeasurementForLuminousIntensity()
{
	return GameplayInteropUnits::GetDefaultUnitForLuminousIntensity();
}

EGameplayInteropUnitsOfMeasurement_Illuminance UGameplayInteropGeneralFunctionLibrary::GetDefaultUnitOfMeasurementForIlluminance()
{
	return GameplayInteropUnits::GetDefaultUnitForIlluminance();
}

EGameplayInteropUnitsOfMeasurement_Luminance UGameplayInteropGeneralFunctionLibrary::GetDefaultUnitOfMeasurementForLuminance()
{
	return GameplayInteropUnits::GetDefaultUnitForLuminance();
}

EGameplayInteropUnitsOfMeasurement_Temperature UGameplayInteropGeneralFunctionLibrary::GetDefaultUnitOfMeasurementForTemperature()
{
	return GameplayInteropUnits::GetDefaultUnitForTemperature();
}

EGameplayInteropUnitsOfMeasurement_Mass UGameplayInteropGeneralFunctionLibrary::GetDefaultUnitOfMeasurementForMass()
{
	return GameplayInteropUnits::GetDefaultUnitForMass();
}

EGameplayInteropUnitsOfMeasurement_Density UGameplayInteropGeneralFunctionLibrary::GetDefaultUnitOfMeasurementForDensity()
{
	return GameplayInteropUnits::GetDefaultUnitForDensity();
}

EGameplayInteropUnitsOfMeasurement_Pressure UGameplayInteropGeneralFunctionLibrary::GetDefaultUnitOfMeasurementForPressure()
{
	return GameplayInteropUnits::GetDefaultUnitForPressure();
}

EGameplayInteropUnitsOfMeasurement_DigitalInformation UGameplayInteropGeneralFunctionLibrary::GetDefaultUnitOfMeasurementForDigitalInformation()
{
	return GameplayInteropUnits::GetDefaultUnitForDigitalInformation();
}

EGameplayInteropUnitsOfMeasurement_Frequency UGameplayInteropGeneralFunctionLibrary::GetDefaultUnitOfMeasurementForFrequency()
{
	return GameplayInteropUnits::GetDefaultUnitForFrequency();
}

EGameplayInteropUnitsOfMeasurement_ElectricalCurrent UGameplayInteropGeneralFunctionLibrary::GetDefaultUnitOfMeasurementForElectricalCurrent()
{
	return GameplayInteropUnits::GetDefaultUnitForElectricalCurrent();
}

EGameplayInteropUnitsOfMeasurement_ElectricalVoltage UGameplayInteropGeneralFunctionLibrary::GetDefaultUnitOfMeasurementForElectricalVoltage()
{
	return GameplayInteropUnits::GetDefaultUnitForElectricalVoltage();
}

EGameplayInteropUnitsOfMeasurement_ElectricalResistance UGameplayInteropGeneralFunctionLibrary::GetDefaultUnitOfMeasurementForElectricalResistance()
{
	return GameplayInteropUnits::GetDefaultUnitForElectricalResistance();
}

EGameplayInteropUnitsOfMeasurement_ElectricalPower UGameplayInteropGeneralFunctionLibrary::GetDefaultUnitOfMeasurementForElectricalPower()
{
	return GameplayInteropUnits::GetDefaultUnitForElectricalPower();
}

EGameplayInteropUnitsOfMeasurement_ElectricalCharge UGameplayInteropGeneralFunctionLibrary::GetDefaultUnitOfMeasurementForElectricalCharge()
{
	return GameplayInteropUnits::GetDefaultUnitForElectricalCharge();
}

EGameplayInteropUnitsOfMeasurement_ElectricalEnergy UGameplayInteropGeneralFunctionLibrary::GetDefaultUnitOfMeasurementForElectricalEnergy()
{
	return GameplayInteropUnits::GetDefaultUnitForElectricalEnergy();
}

EGameplayInteropUnitsOfMeasurement_ElectricalPowerConsumption UGameplayInteropGeneralFunctionLibrary::GetDefaultUnitOfMeasurementForElectricalPowerConsumption()
{
	return GameplayInteropUnits::GetDefaultUnitForElectricalPowerConsumption();
}

EGameplayInteropUnitsOfMeasurementType UGameplayInteropGeneralFunctionLibrary::GetUnitOfMeasurementType(EGameplayInteropUnitsOfMeasurement Unit)
{
	return GameplayInteropUnits::GetUnitType(Unit);
}

EGameplayInteropUnitsOfMeasurement_Ratio UGameplayInteropGeneralFunctionLibrary::GetUnitOfMeasurementForRatio(EGameplayInteropUnitsOfMeasurement Unit)
{
	switch (Unit)
	{
	case EGameplayInteropUnitsOfMeasurement::UnitPercentage:
		return EGameplayInteropUnitsOfMeasurement_Ratio::Percentage;

	default:
		return GetDefaultUnitOfMeasurementForRatio();
	}
}

EGameplayInteropUnitsOfMeasurement_Time UGameplayInteropGeneralFunctionLibrary::GetUnitOfMeasurementForTime(EGameplayInteropUnitsOfMeasurement Unit)
{
	switch (Unit)
	{
	case EGameplayInteropUnitsOfMeasurement::UnitNanoseconds:
		return EGameplayInteropUnitsOfMeasurement_Time::Nanoseconds;

	case EGameplayInteropUnitsOfMeasurement::UnitMicroseconds:
		return EGameplayInteropUnitsOfMeasurement_Time::Microseconds;

	case EGameplayInteropUnitsOfMeasurement::UnitMilliseconds:
		return EGameplayInteropUnitsOfMeasurement_Time::Milliseconds;

	case EGameplayInteropUnitsOfMeasurement::UnitSeconds:
		return EGameplayInteropUnitsOfMeasurement_Time::Seconds;

	case EGameplayInteropUnitsOfMeasurement::UnitMinutes:
		return EGameplayInteropUnitsOfMeasurement_Time::Minutes;

	case EGameplayInteropUnitsOfMeasurement::UnitHours:
		return EGameplayInteropUnitsOfMeasurement_Time::Hours;

	case EGameplayInteropUnitsOfMeasurement::UnitDays:
		return EGameplayInteropUnitsOfMeasurement_Time::Days;

	case EGameplayInteropUnitsOfMeasurement::UnitMonths:
		return EGameplayInteropUnitsOfMeasurement_Time::Months;

	case EGameplayInteropUnitsOfMeasurement::UnitYears:
		return EGameplayInteropUnitsOfMeasurement_Time::Years;

	default:
		return GetDefaultUnitOfMeasurementForTime();
	}
}

EGameplayInteropUnitsOfMeasurement_DistanceAndLength UGameplayInteropGeneralFunctionLibrary::GetUnitOfMeasurementForDistanceAndLength(EGameplayInteropUnitsOfMeasurement Unit)
{
	switch (Unit)
	{
	case EGameplayInteropUnitsOfMeasurement::UnitMicrometers:
		return EGameplayInteropUnitsOfMeasurement_DistanceAndLength::Micrometers;

	case EGameplayInteropUnitsOfMeasurement::UnitMillimeters:
		return EGameplayInteropUnitsOfMeasurement_DistanceAndLength::Millimeters;

	case EGameplayInteropUnitsOfMeasurement::UnitCentimeters:
		return EGameplayInteropUnitsOfMeasurement_DistanceAndLength::Centimeters;

	case EGameplayInteropUnitsOfMeasurement::UnitMeters:
		return EGameplayInteropUnitsOfMeasurement_DistanceAndLength::Meters;

	case EGameplayInteropUnitsOfMeasurement::UnitKilometers:
		return EGameplayInteropUnitsOfMeasurement_DistanceAndLength::Kilometers;

	default:
		return GetDefaultUnitOfMeasurementForDistanceAndLength();
	}
}

EGameplayInteropUnitsOfMeasurement_VelocityAndSpeed UGameplayInteropGeneralFunctionLibrary::GetUnitOfMeasurementForVelocityAndSpeed(EGameplayInteropUnitsOfMeasurement Unit)
{
	switch (Unit)
	{
	case EGameplayInteropUnitsOfMeasurement::UnitCentimetersPerSecond:
		return EGameplayInteropUnitsOfMeasurement_VelocityAndSpeed::CentimetersPerSecond;

	case EGameplayInteropUnitsOfMeasurement::UnitMetersPerSecond:
		return EGameplayInteropUnitsOfMeasurement_VelocityAndSpeed::MetersPerSecond;

	case EGameplayInteropUnitsOfMeasurement::UnitKilometersPerSecond:
		return EGameplayInteropUnitsOfMeasurement_VelocityAndSpeed::KilometersPerSecond;

	case EGameplayInteropUnitsOfMeasurement::UnitKilometersPerHour:
		return EGameplayInteropUnitsOfMeasurement_VelocityAndSpeed::KilometersPerHour;

	default:
		return GetDefaultUnitOfMeasurementForVelocityAndSpeed();
	}
}

EGameplayInteropUnitsOfMeasurement_Acceleration UGameplayInteropGeneralFunctionLibrary::GetUnitOfMeasurementForAcceleration(EGameplayInteropUnitsOfMeasurement Unit)
{
	switch (Unit)
	{
	case EGameplayInteropUnitsOfMeasurement::UnitCentimetersPerSecondSquared:
		return EGameplayInteropUnitsOfMeasurement_Acceleration::CentimetersPerSecondSquared;

	case EGameplayInteropUnitsOfMeasurement::UnitMetersPerSecondSquared:
		return EGameplayInteropUnitsOfMeasurement_Acceleration::MetersPerSecondSquared;

	default:
		return GetDefaultUnitOfMeasurementForAcceleration();
	}
}

EGameplayInteropUnitsOfMeasurement_Angles UGameplayInteropGeneralFunctionLibrary::GetUnitOfMeasurementForAngles(EGameplayInteropUnitsOfMeasurement Unit)
{
	switch (Unit)
	{
	case EGameplayInteropUnitsOfMeasurement::UnitDegrees:
		return EGameplayInteropUnitsOfMeasurement_Angles::Degrees;

	case EGameplayInteropUnitsOfMeasurement::UnitRadians:
		return EGameplayInteropUnitsOfMeasurement_Angles::Radians;

	default:
		return GetDefaultUnitOfMeasurementForAngles();
	}
}

EGameplayInteropUnitsOfMeasurement_AngularVelocity UGameplayInteropGeneralFunctionLibrary::GetUnitOfMeasurementForAngularVelocity(EGameplayInteropUnitsOfMeasurement Unit)
{
	switch (Unit)
	{
	case EGameplayInteropUnitsOfMeasurement::UnitDegreesPerSecond:
		return EGameplayInteropUnitsOfMeasurement_AngularVelocity::DegreesPerSecond;

	case EGameplayInteropUnitsOfMeasurement::UnitRadiansPerSecond:
		return EGameplayInteropUnitsOfMeasurement_AngularVelocity::RadiansPerSecond;

	default:
		return GetDefaultUnitOfMeasurementForAngularVelocity();
	}
}

EGameplayInteropUnitsOfMeasurement_LuminousFlux UGameplayInteropGeneralFunctionLibrary::GetUnitOfMeasurementForLuminousFlux(EGameplayInteropUnitsOfMeasurement Unit)
{
	switch (Unit)
	{
	case EGameplayInteropUnitsOfMeasurement::UnitLumens:
		return EGameplayInteropUnitsOfMeasurement_LuminousFlux::Lumens;

	default:
		return GetDefaultUnitOfMeasurementForLuminousFlux();
	}
}

EGameplayInteropUnitsOfMeasurement_LuminousIntensity UGameplayInteropGeneralFunctionLibrary::GetUnitOfMeasurementForLuminousIntensity(EGameplayInteropUnitsOfMeasurement Unit)
{
	switch (Unit)
	{
	case EGameplayInteropUnitsOfMeasurement::UnitCandela:
		return EGameplayInteropUnitsOfMeasurement_LuminousIntensity::Candela;

	default:
		return GetDefaultUnitOfMeasurementForLuminousIntensity();
	}
}

EGameplayInteropUnitsOfMeasurement_Illuminance UGameplayInteropGeneralFunctionLibrary::GetUnitOfMeasurementForIlluminance(EGameplayInteropUnitsOfMeasurement Unit)
{
	switch (Unit)
	{
	case EGameplayInteropUnitsOfMeasurement::UnitLux:
		return EGameplayInteropUnitsOfMeasurement_Illuminance::Lux;

	default:
		return GetDefaultUnitOfMeasurementForIlluminance();
	}
}

EGameplayInteropUnitsOfMeasurement_Luminance UGameplayInteropGeneralFunctionLibrary::GetUnitOfMeasurementForLuminance(EGameplayInteropUnitsOfMeasurement Unit)
{
	switch (Unit)
	{
	case EGameplayInteropUnitsOfMeasurement::UnitCandelaPerMeterSquared:
		return EGameplayInteropUnitsOfMeasurement_Luminance::CandelaPerMeterSquared;

	default:
		return GetDefaultUnitOfMeasurementForLuminance();
	}
}

EGameplayInteropUnitsOfMeasurement_Temperature UGameplayInteropGeneralFunctionLibrary::GetUnitOfMeasurementForTemperature(EGameplayInteropUnitsOfMeasurement Unit)
{
	switch (Unit)
	{
	case EGameplayInteropUnitsOfMeasurement::UnitCelsius:
		return EGameplayInteropUnitsOfMeasurement_Temperature::Celsius;

	case EGameplayInteropUnitsOfMeasurement::UnitKelvin:
		return EGameplayInteropUnitsOfMeasurement_Temperature::Kelvin;

	default:
		return GetDefaultUnitOfMeasurementForTemperature();
	}
}

EGameplayInteropUnitsOfMeasurement_Mass UGameplayInteropGeneralFunctionLibrary::GetUnitOfMeasurementForMass(EGameplayInteropUnitsOfMeasurement Unit)
{
	switch (Unit)
	{
	case EGameplayInteropUnitsOfMeasurement::UnitMicrograms:
		return EGameplayInteropUnitsOfMeasurement_Mass::Micrograms;

	case EGameplayInteropUnitsOfMeasurement::UnitMilligrams:
		return EGameplayInteropUnitsOfMeasurement_Mass::Milligrams;

	case EGameplayInteropUnitsOfMeasurement::UnitGrams:
		return EGameplayInteropUnitsOfMeasurement_Mass::Grams;

	case EGameplayInteropUnitsOfMeasurement::UnitKilograms:
		return EGameplayInteropUnitsOfMeasurement_Mass::Kilograms;

	case EGameplayInteropUnitsOfMeasurement::UnitMetricTons:
		return EGameplayInteropUnitsOfMeasurement_Mass::MetricTons;

	default:
		return GetDefaultUnitOfMeasurementForMass();
	}
}

EGameplayInteropUnitsOfMeasurement_Density UGameplayInteropGeneralFunctionLibrary::GetUnitOfMeasurementForDensity(EGameplayInteropUnitsOfMeasurement Unit)
{
	switch (Unit)
	{
	case EGameplayInteropUnitsOfMeasurement::UnitGramsPerCubicCentimeter:
		return EGameplayInteropUnitsOfMeasurement_Density::GramsPerCubicCentimeter;

	case EGameplayInteropUnitsOfMeasurement::UnitGramsPerCubicMeter:
		return EGameplayInteropUnitsOfMeasurement_Density::GramsPerCubicMeter;

	case EGameplayInteropUnitsOfMeasurement::UnitKilogramsPerCubicCentimeter:
		return EGameplayInteropUnitsOfMeasurement_Density::KilogramsPerCubicCentimeter;

	case EGameplayInteropUnitsOfMeasurement::UnitKilogramsPerCubicMeter:
		return EGameplayInteropUnitsOfMeasurement_Density::KilogramsPerCubicMeter;

	default:
		return GetDefaultUnitOfMeasurementForDensity();
	}
}

EGameplayInteropUnitsOfMeasurement_Pressure UGameplayInteropGeneralFunctionLibrary::GetUnitOfMeasurementForPressure(EGameplayInteropUnitsOfMeasurement Unit)
{
	switch (Unit)
	{
	case EGameplayInteropUnitsOfMeasurement::UnitPascals:
		return EGameplayInteropUnitsOfMeasurement_Pressure::Pascals;

	case EGameplayInteropUnitsOfMeasurement::UnitKiloPascals:
		return EGameplayInteropUnitsOfMeasurement_Pressure::KiloPascals;

	case EGameplayInteropUnitsOfMeasurement::UnitMegaPascals:
		return EGameplayInteropUnitsOfMeasurement_Pressure::MegaPascals;

	case EGameplayInteropUnitsOfMeasurement::UnitGigaPascals:
		return EGameplayInteropUnitsOfMeasurement_Pressure::GigaPascals;

	default:
		return GetDefaultUnitOfMeasurementForPressure();
	}
}

EGameplayInteropUnitsOfMeasurement_DigitalInformation UGameplayInteropGeneralFunctionLibrary::GetUnitOfMeasurementForDigitalInformation(EGameplayInteropUnitsOfMeasurement Unit)
{
	switch (Unit)
	{
	case EGameplayInteropUnitsOfMeasurement::UnitByteUnit:
		return EGameplayInteropUnitsOfMeasurement_DigitalInformation::ByteUnit;

	case EGameplayInteropUnitsOfMeasurement::UnitKilobyte:
		return EGameplayInteropUnitsOfMeasurement_DigitalInformation::Kilobyte;

	case EGameplayInteropUnitsOfMeasurement::UnitMegabyte:
		return EGameplayInteropUnitsOfMeasurement_DigitalInformation::Megabyte;

	case EGameplayInteropUnitsOfMeasurement::UnitGigabyte:
		return EGameplayInteropUnitsOfMeasurement_DigitalInformation::Gigabyte;

	case EGameplayInteropUnitsOfMeasurement::UnitTerabyte:
		return EGameplayInteropUnitsOfMeasurement_DigitalInformation::Terabyte;

	default:
		return GetDefaultUnitOfMeasurementForDigitalInformation();
	}
}

EGameplayInteropUnitsOfMeasurement_Frequency UGameplayInteropGeneralFunctionLibrary::GetUnitOfMeasurementForFrequency(EGameplayInteropUnitsOfMeasurement Unit)
{
	switch (Unit)
	{
	case EGameplayInteropUnitsOfMeasurement::UnitHertz:
		return EGameplayInteropUnitsOfMeasurement_Frequency::Hertz;

	case EGameplayInteropUnitsOfMeasurement::UnitKilohertz:
		return EGameplayInteropUnitsOfMeasurement_Frequency::Kilohertz;

	case EGameplayInteropUnitsOfMeasurement::UnitMegahertz:
		return EGameplayInteropUnitsOfMeasurement_Frequency::Megahertz;

	case EGameplayInteropUnitsOfMeasurement::UnitGigahertz:
		return EGameplayInteropUnitsOfMeasurement_Frequency::Gigahertz;

	case EGameplayInteropUnitsOfMeasurement::UnitRevolutionsPerMinute:
		return EGameplayInteropUnitsOfMeasurement_Frequency::RevolutionsPerMinute;

	default:
		return GetDefaultUnitOfMeasurementForFrequency();
	}
}

EGameplayInteropUnitsOfMeasurement_ElectricalCurrent UGameplayInteropGeneralFunctionLibrary::GetUnitOfMeasurementForElectricalCurrent(EGameplayInteropUnitsOfMeasurement Unit)
{
	switch (Unit)
	{
	case EGameplayInteropUnitsOfMeasurement::UnitMilliamperes:
		return EGameplayInteropUnitsOfMeasurement_ElectricalCurrent::Milliamperes;

	case EGameplayInteropUnitsOfMeasurement::UnitAmperes:
		return EGameplayInteropUnitsOfMeasurement_ElectricalCurrent::Amperes;

	default:
		return GetDefaultUnitOfMeasurementForElectricalCurrent();
	}
}

EGameplayInteropUnitsOfMeasurement_ElectricalVoltage UGameplayInteropGeneralFunctionLibrary::GetUnitOfMeasurementForElectricalVoltage(EGameplayInteropUnitsOfMeasurement Unit)
{
	switch (Unit)
	{
	case EGameplayInteropUnitsOfMeasurement::UnitMillivolts:
		return EGameplayInteropUnitsOfMeasurement_ElectricalVoltage::Millivolts;

	case EGameplayInteropUnitsOfMeasurement::UnitVolts:
		return EGameplayInteropUnitsOfMeasurement_ElectricalVoltage::Volts;

	default:
		return GetDefaultUnitOfMeasurementForElectricalVoltage();
	}
}

EGameplayInteropUnitsOfMeasurement_ElectricalResistance UGameplayInteropGeneralFunctionLibrary::GetUnitOfMeasurementForElectricalResistance(EGameplayInteropUnitsOfMeasurement Unit)
{
	switch (Unit)
	{
	case EGameplayInteropUnitsOfMeasurement::UnitOhms:
		return EGameplayInteropUnitsOfMeasurement_ElectricalResistance::Ohms;

	case EGameplayInteropUnitsOfMeasurement::UnitKiloohms:
		return EGameplayInteropUnitsOfMeasurement_ElectricalResistance::Kiloohms;

	default:
		return GetDefaultUnitOfMeasurementForElectricalResistance();
	}
}

EGameplayInteropUnitsOfMeasurement_ElectricalPower UGameplayInteropGeneralFunctionLibrary::GetUnitOfMeasurementForElectricalPower(EGameplayInteropUnitsOfMeasurement Unit)
{
	switch (Unit)
	{
	case EGameplayInteropUnitsOfMeasurement::UnitWatts:
		return EGameplayInteropUnitsOfMeasurement_ElectricalPower::Watts;

	case EGameplayInteropUnitsOfMeasurement::UnitKilowatts:
		return EGameplayInteropUnitsOfMeasurement_ElectricalPower::Kilowatts;

	case EGameplayInteropUnitsOfMeasurement::UnitMegawatts:
		return EGameplayInteropUnitsOfMeasurement_ElectricalPower::Megawatts;

	case EGameplayInteropUnitsOfMeasurement::UnitGigawatts:
		return EGameplayInteropUnitsOfMeasurement_ElectricalPower::Gigawatts;

	default:
		return GetDefaultUnitOfMeasurementForElectricalPower();
	}
}

EGameplayInteropUnitsOfMeasurement_ElectricalCharge UGameplayInteropGeneralFunctionLibrary::GetUnitOfMeasurementForElectricalCharge(EGameplayInteropUnitsOfMeasurement Unit)
{
	switch (Unit)
	{
	case EGameplayInteropUnitsOfMeasurement::UnitColoumb:
		return EGameplayInteropUnitsOfMeasurement_ElectricalCharge::Coloumb;

	default:
		return GetDefaultUnitOfMeasurementForElectricalCharge();
	}
}

EGameplayInteropUnitsOfMeasurement_ElectricalEnergy UGameplayInteropGeneralFunctionLibrary::GetUnitOfMeasurementForElectricalEnergy(EGameplayInteropUnitsOfMeasurement Unit)
{
	switch (Unit)
	{
	case EGameplayInteropUnitsOfMeasurement::UnitJoules:
		return EGameplayInteropUnitsOfMeasurement_ElectricalEnergy::Joules;

	default:
		return GetDefaultUnitOfMeasurementForElectricalEnergy();
	}
}

EGameplayInteropUnitsOfMeasurement_ElectricalPowerConsumption UGameplayInteropGeneralFunctionLibrary::GetUnitOfMeasurementForElectricalPowerConsumption(EGameplayInteropUnitsOfMeasurement Unit)
{
	switch (Unit)
	{
	case EGameplayInteropUnitsOfMeasurement::UnitKilowattsPerHour:
		return EGameplayInteropUnitsOfMeasurement_ElectricalPowerConsumption::KilowattsPerHour;

	default:
		return GetDefaultUnitOfMeasurementForElectricalPowerConsumption();
	}
}

AGameplayInteropManager* UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(UObject* WorldContextObject)
{
	return Cast<AGameplayInteropManager>(UGameplayStatics::GetActorOfClass(WorldContextObject, AGameplayInteropManager::StaticClass()));
}

AGameplayInteropPlayerHandle* UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(AActor* Target, FString& OutMessage)
{
	UWorld* World = Target ? Target->GetWorld() : nullptr;
	if (!IsValid(World))
	{
		OutMessage = TEXT("World not initialized yet!");
		return nullptr;
	}

	const APlayerController* PlayerController = World->GetFirstPlayerController();
	if (!IsValid(PlayerController))
	{
		OutMessage = TEXT("No Player Controller found!");
		return nullptr;
	}

	const APlayerState* PlayerState = PlayerController->GetPlayerState<APlayerState>();
	if (!IsValid(PlayerState))
	{
		OutMessage = TEXT("No Player State found!");
		return nullptr;
	}

	TArray<AActor*> PlayerHandleActors;
	UGameplayStatics::GetAllActorsOfClass(World, AGameplayInteropPlayerHandle::StaticClass(), PlayerHandleActors);

	for (AActor* HandleActor : PlayerHandleActors)
	{
		AGameplayInteropPlayerHandle* Handle = Cast<AGameplayInteropPlayerHandle>(HandleActor);
		if (IsValid(Handle) && Handle->PlayerID == PlayerState->GetPlayerId())
		{
			return Handle;
		}
	}

	OutMessage = TEXT("No Player Handle found!");
	return nullptr;
}