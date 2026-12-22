//	Copyright © 2027 Robin Hasenbach
//	SPDX-License-Identifier: Apache-2.0
//
//=============================================================================
//	PLUGIN:		GameplayInterop
//	MODULE:		GameplayInterop
//	FILE:		GameplayInteropUnitUtilities.cpp
//
//	DESCRIPTION:
//
//=============================================================================

#include "GameplayInteropUnitUtilities.h"

namespace GameplayInteropUnits
{
	EGameplayInteropUnitsOfMeasurement_Ratio GetDefaultUnitForRatio()
	{
		return EGameplayInteropUnitsOfMeasurement_Ratio::Percentage;
	}

	EGameplayInteropUnitsOfMeasurement_Time GetDefaultUnitForTime()
	{
		return EGameplayInteropUnitsOfMeasurement_Time::Seconds;
	}

	EGameplayInteropUnitsOfMeasurement_DistanceAndLength GetDefaultUnitForDistanceAndLength()
	{
		return EGameplayInteropUnitsOfMeasurement_DistanceAndLength::Centimeters;
	}

	EGameplayInteropUnitsOfMeasurement_VelocityAndSpeed GetDefaultUnitForVelocityAndSpeed()
	{
		return EGameplayInteropUnitsOfMeasurement_VelocityAndSpeed::MetersPerSecond;
	}

	EGameplayInteropUnitsOfMeasurement_Acceleration GetDefaultUnitForAcceleration()
	{
		return EGameplayInteropUnitsOfMeasurement_Acceleration::CentimetersPerSecondSquared;
	}

	EGameplayInteropUnitsOfMeasurement_Angles GetDefaultUnitForAngles()
	{
		return EGameplayInteropUnitsOfMeasurement_Angles::Degrees;
	}

	EGameplayInteropUnitsOfMeasurement_AngularVelocity GetDefaultUnitForAngularVelocity()
	{
		return EGameplayInteropUnitsOfMeasurement_AngularVelocity::DegreesPerSecond;
	}

	EGameplayInteropUnitsOfMeasurement_LuminousFlux GetDefaultUnitForLuminousFlux()
	{
		return EGameplayInteropUnitsOfMeasurement_LuminousFlux::Lumens;
	}

	EGameplayInteropUnitsOfMeasurement_LuminousIntensity GetDefaultUnitForLuminousIntensity()
	{
		return EGameplayInteropUnitsOfMeasurement_LuminousIntensity::Candela;
	}

	EGameplayInteropUnitsOfMeasurement_Illuminance GetDefaultUnitForIlluminance()
	{
		return EGameplayInteropUnitsOfMeasurement_Illuminance::Lux;
	}

	EGameplayInteropUnitsOfMeasurement_Luminance GetDefaultUnitForLuminance()
	{
		return EGameplayInteropUnitsOfMeasurement_Luminance::CandelaPerMeterSquared;
	}

	EGameplayInteropUnitsOfMeasurement_Temperature GetDefaultUnitForTemperature()
	{
		return EGameplayInteropUnitsOfMeasurement_Temperature::Celsius;
	}

	EGameplayInteropUnitsOfMeasurement_Mass GetDefaultUnitForMass()
	{
		return EGameplayInteropUnitsOfMeasurement_Mass::Kilograms;
	}

	EGameplayInteropUnitsOfMeasurement_Density GetDefaultUnitForDensity()
	{
		return EGameplayInteropUnitsOfMeasurement_Density::KilogramsPerCubicMeter;
	}

	EGameplayInteropUnitsOfMeasurement_Pressure GetDefaultUnitForPressure()
	{
		return EGameplayInteropUnitsOfMeasurement_Pressure::Pascals;
	}

	EGameplayInteropUnitsOfMeasurement_DigitalInformation GetDefaultUnitForDigitalInformation()
	{
		return EGameplayInteropUnitsOfMeasurement_DigitalInformation::ByteUnit;
	}

	EGameplayInteropUnitsOfMeasurement_Frequency GetDefaultUnitForFrequency()
	{
		return EGameplayInteropUnitsOfMeasurement_Frequency::Hertz;
	}

	EGameplayInteropUnitsOfMeasurement_ElectricalCurrent GetDefaultUnitForElectricalCurrent()
	{
		return EGameplayInteropUnitsOfMeasurement_ElectricalCurrent::Amperes;
	}

	EGameplayInteropUnitsOfMeasurement_ElectricalVoltage GetDefaultUnitForElectricalVoltage()
	{
		return EGameplayInteropUnitsOfMeasurement_ElectricalVoltage::Volts;
	}

	EGameplayInteropUnitsOfMeasurement_ElectricalResistance GetDefaultUnitForElectricalResistance()
	{
		return EGameplayInteropUnitsOfMeasurement_ElectricalResistance::Ohms;
	}

	EGameplayInteropUnitsOfMeasurement_ElectricalPower GetDefaultUnitForElectricalPower()
	{
		return EGameplayInteropUnitsOfMeasurement_ElectricalPower::Watts;
	}

	EGameplayInteropUnitsOfMeasurement_ElectricalCharge GetDefaultUnitForElectricalCharge()
	{
		return EGameplayInteropUnitsOfMeasurement_ElectricalCharge::Coloumb;
	}

	EGameplayInteropUnitsOfMeasurement_ElectricalEnergy GetDefaultUnitForElectricalEnergy()
	{
		return EGameplayInteropUnitsOfMeasurement_ElectricalEnergy::Joules;
	}

	EGameplayInteropUnitsOfMeasurement_ElectricalPowerConsumption GetDefaultUnitForElectricalPowerConsumption()
	{
		return EGameplayInteropUnitsOfMeasurement_ElectricalPowerConsumption::KilowattsPerHour;
	}

	EGameplayInteropUnitsOfMeasurementType GetUnitType(EGameplayInteropUnitsOfMeasurement Unit)
	{
		switch (Unit)
		{
			case EGameplayInteropUnitsOfMeasurement::UnitPercentage:
				return EGameplayInteropUnitsOfMeasurementType::Ratio;

			case EGameplayInteropUnitsOfMeasurement::UnitNanoseconds:
			case EGameplayInteropUnitsOfMeasurement::UnitMicroseconds:
			case EGameplayInteropUnitsOfMeasurement::UnitMilliseconds:
			case EGameplayInteropUnitsOfMeasurement::UnitSeconds:
			case EGameplayInteropUnitsOfMeasurement::UnitMinutes:
			case EGameplayInteropUnitsOfMeasurement::UnitHours:
			case EGameplayInteropUnitsOfMeasurement::UnitDays:
			case EGameplayInteropUnitsOfMeasurement::UnitMonths:
			case EGameplayInteropUnitsOfMeasurement::UnitYears:
				return EGameplayInteropUnitsOfMeasurementType::Time;

			case EGameplayInteropUnitsOfMeasurement::UnitMicrometers:
			case EGameplayInteropUnitsOfMeasurement::UnitMillimeters:
			case EGameplayInteropUnitsOfMeasurement::UnitCentimeters:
			case EGameplayInteropUnitsOfMeasurement::UnitMeters:
			case EGameplayInteropUnitsOfMeasurement::UnitKilometers:
				return EGameplayInteropUnitsOfMeasurementType::DistanceAndLength;

			case EGameplayInteropUnitsOfMeasurement::UnitCentimetersPerSecond:
			case EGameplayInteropUnitsOfMeasurement::UnitMetersPerSecond:
			case EGameplayInteropUnitsOfMeasurement::UnitKilometersPerSecond:
			case EGameplayInteropUnitsOfMeasurement::UnitKilometersPerHour:
				return EGameplayInteropUnitsOfMeasurementType::VelocityAndSpeed;

			case EGameplayInteropUnitsOfMeasurement::UnitCentimetersPerSecondSquared:
			case EGameplayInteropUnitsOfMeasurement::UnitMetersPerSecondSquared:
				return EGameplayInteropUnitsOfMeasurementType::Acceleration;

			case EGameplayInteropUnitsOfMeasurement::UnitDegrees:
			case EGameplayInteropUnitsOfMeasurement::UnitRadians:
				return EGameplayInteropUnitsOfMeasurementType::Angles;

			case EGameplayInteropUnitsOfMeasurement::UnitDegreesPerSecond:
			case EGameplayInteropUnitsOfMeasurement::UnitRadiansPerSecond:
				return EGameplayInteropUnitsOfMeasurementType::AngularVelocity;

			case EGameplayInteropUnitsOfMeasurement::UnitLumens:
				return EGameplayInteropUnitsOfMeasurementType::LuminousFlux;

			case EGameplayInteropUnitsOfMeasurement::UnitCandela:
				return EGameplayInteropUnitsOfMeasurementType::LuminousIntensity;

			case EGameplayInteropUnitsOfMeasurement::UnitLux:
				return EGameplayInteropUnitsOfMeasurementType::Illuminance;

			case EGameplayInteropUnitsOfMeasurement::UnitCandelaPerMeterSquared:
				return EGameplayInteropUnitsOfMeasurementType::Luminance;

			case EGameplayInteropUnitsOfMeasurement::UnitCelsius:
			case EGameplayInteropUnitsOfMeasurement::UnitKelvin:
				return EGameplayInteropUnitsOfMeasurementType::Temperature;

			case EGameplayInteropUnitsOfMeasurement::UnitMicrograms:
			case EGameplayInteropUnitsOfMeasurement::UnitMilligrams:
			case EGameplayInteropUnitsOfMeasurement::UnitGrams:
			case EGameplayInteropUnitsOfMeasurement::UnitKilograms:
			case EGameplayInteropUnitsOfMeasurement::UnitMetricTons:
				return EGameplayInteropUnitsOfMeasurementType::Mass;

			case EGameplayInteropUnitsOfMeasurement::UnitGramsPerCubicCentimeter:
			case EGameplayInteropUnitsOfMeasurement::UnitGramsPerCubicMeter:
			case EGameplayInteropUnitsOfMeasurement::UnitKilogramsPerCubicCentimeter:
			case EGameplayInteropUnitsOfMeasurement::UnitKilogramsPerCubicMeter:
				return EGameplayInteropUnitsOfMeasurementType::Density;

			case EGameplayInteropUnitsOfMeasurement::UnitPascals:
			case EGameplayInteropUnitsOfMeasurement::UnitKiloPascals:
			case EGameplayInteropUnitsOfMeasurement::UnitMegaPascals:
			case EGameplayInteropUnitsOfMeasurement::UnitGigaPascals:
				return EGameplayInteropUnitsOfMeasurementType::Pressure;

			case EGameplayInteropUnitsOfMeasurement::UnitByteUnit:
			case EGameplayInteropUnitsOfMeasurement::UnitKilobyte:
			case EGameplayInteropUnitsOfMeasurement::UnitMegabyte:
			case EGameplayInteropUnitsOfMeasurement::UnitGigabyte:
			case EGameplayInteropUnitsOfMeasurement::UnitTerabyte:
				return EGameplayInteropUnitsOfMeasurementType::DigitalInformation;

			case EGameplayInteropUnitsOfMeasurement::UnitHertz:
			case EGameplayInteropUnitsOfMeasurement::UnitKilohertz:
			case EGameplayInteropUnitsOfMeasurement::UnitMegahertz:
			case EGameplayInteropUnitsOfMeasurement::UnitGigahertz:
			case EGameplayInteropUnitsOfMeasurement::UnitRevolutionsPerMinute:
				return EGameplayInteropUnitsOfMeasurementType::Frequency;

			case EGameplayInteropUnitsOfMeasurement::UnitMilliamperes:
			case EGameplayInteropUnitsOfMeasurement::UnitAmperes:
				return EGameplayInteropUnitsOfMeasurementType::ElectricalCurrent;

			case EGameplayInteropUnitsOfMeasurement::UnitMillivolts:
			case EGameplayInteropUnitsOfMeasurement::UnitVolts:
				return EGameplayInteropUnitsOfMeasurementType::ElectricalVoltage;

			case EGameplayInteropUnitsOfMeasurement::UnitOhms:
			case EGameplayInteropUnitsOfMeasurement::UnitKiloohms:
				return EGameplayInteropUnitsOfMeasurementType::ElectricalResistance;

			case EGameplayInteropUnitsOfMeasurement::UnitWatts:
			case EGameplayInteropUnitsOfMeasurement::UnitKilowatts:
			case EGameplayInteropUnitsOfMeasurement::UnitMegawatts:
			case EGameplayInteropUnitsOfMeasurement::UnitGigawatts:
				return EGameplayInteropUnitsOfMeasurementType::ElectricalPower;

			case EGameplayInteropUnitsOfMeasurement::UnitColoumb:
				return EGameplayInteropUnitsOfMeasurementType::ElectricalCharge;

			case EGameplayInteropUnitsOfMeasurement::UnitJoules:
				return EGameplayInteropUnitsOfMeasurementType::ElectricalEnergy;

			case EGameplayInteropUnitsOfMeasurement::UnitKilowattsPerHour:
				return EGameplayInteropUnitsOfMeasurementType::ElectricalPowerConsumption;

			default:
				return EGameplayInteropUnitsOfMeasurementType::Unspecified;
		}
	}

	EGameplayInteropUnitsOfMeasurement_Ratio GetUnitForRatio(EGameplayInteropUnitsOfMeasurement Unit)
	{
		switch (Unit)
		{
			case EGameplayInteropUnitsOfMeasurement::UnitPercentage:
				return EGameplayInteropUnitsOfMeasurement_Ratio::Percentage;

			default:
				return EGameplayInteropUnitsOfMeasurement_Ratio::Percentage;
		}
	}

	EGameplayInteropUnitsOfMeasurement_Time GetUnitForTime(EGameplayInteropUnitsOfMeasurement Unit)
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
				return EGameplayInteropUnitsOfMeasurement_Time::Seconds;
		}
	}

	EGameplayInteropUnitsOfMeasurement_DistanceAndLength GetUnitForDistanceAndLength(EGameplayInteropUnitsOfMeasurement Unit)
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
				return EGameplayInteropUnitsOfMeasurement_DistanceAndLength::Meters;
		}
	}

	EGameplayInteropUnitsOfMeasurement_VelocityAndSpeed GetUnitForVelocityAndSpeed(EGameplayInteropUnitsOfMeasurement Unit)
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
				return EGameplayInteropUnitsOfMeasurement_VelocityAndSpeed::MetersPerSecond;
		}
	}

	EGameplayInteropUnitsOfMeasurement_Acceleration GetUnitForAcceleration(EGameplayInteropUnitsOfMeasurement Unit)
	{
		switch (Unit)
		{
			case EGameplayInteropUnitsOfMeasurement::UnitCentimetersPerSecondSquared:
				return EGameplayInteropUnitsOfMeasurement_Acceleration::CentimetersPerSecondSquared;

			case EGameplayInteropUnitsOfMeasurement::UnitMetersPerSecondSquared:
				return EGameplayInteropUnitsOfMeasurement_Acceleration::MetersPerSecondSquared;

			default:
				return EGameplayInteropUnitsOfMeasurement_Acceleration::CentimetersPerSecondSquared;
		}
	}

	EGameplayInteropUnitsOfMeasurement_Angles GetUnitForAngles(EGameplayInteropUnitsOfMeasurement Unit)
	{
		switch (Unit)
		{
			case EGameplayInteropUnitsOfMeasurement::UnitDegrees:
				return EGameplayInteropUnitsOfMeasurement_Angles::Degrees;

			case EGameplayInteropUnitsOfMeasurement::UnitRadians:
				return EGameplayInteropUnitsOfMeasurement_Angles::Radians;

			default:
				return EGameplayInteropUnitsOfMeasurement_Angles::Degrees;
		}
	}

	EGameplayInteropUnitsOfMeasurement_AngularVelocity GetUnitForAngularVelocity(EGameplayInteropUnitsOfMeasurement Unit)
	{
		switch (Unit)
		{
			case EGameplayInteropUnitsOfMeasurement::UnitDegreesPerSecond:
				return EGameplayInteropUnitsOfMeasurement_AngularVelocity::DegreesPerSecond;

			case EGameplayInteropUnitsOfMeasurement::UnitRadiansPerSecond:
				return EGameplayInteropUnitsOfMeasurement_AngularVelocity::RadiansPerSecond;

			default:
				return EGameplayInteropUnitsOfMeasurement_AngularVelocity::DegreesPerSecond;
		}
	}

	EGameplayInteropUnitsOfMeasurement_LuminousFlux GetUnitForLuminousFlux(EGameplayInteropUnitsOfMeasurement Unit)
	{
		return EGameplayInteropUnitsOfMeasurement_LuminousFlux::Lumens;
	}

	EGameplayInteropUnitsOfMeasurement_LuminousIntensity GetUnitForLuminousIntensity(EGameplayInteropUnitsOfMeasurement Unit)
	{
		return EGameplayInteropUnitsOfMeasurement_LuminousIntensity::Candela;
	}

	EGameplayInteropUnitsOfMeasurement_Illuminance GetUnitForIlluminance(EGameplayInteropUnitsOfMeasurement Unit)
	{
		return EGameplayInteropUnitsOfMeasurement_Illuminance::Lux;
	}

	EGameplayInteropUnitsOfMeasurement_Luminance GetUnitForLuminance(EGameplayInteropUnitsOfMeasurement Unit)
	{
		return EGameplayInteropUnitsOfMeasurement_Luminance::CandelaPerMeterSquared;
	}

	EGameplayInteropUnitsOfMeasurement_Temperature GetUnitForTemperature(EGameplayInteropUnitsOfMeasurement Unit)
	{
		switch (Unit)
		{
			case EGameplayInteropUnitsOfMeasurement::UnitCelsius:
				return EGameplayInteropUnitsOfMeasurement_Temperature::Celsius;

			case EGameplayInteropUnitsOfMeasurement::UnitKelvin:
				return EGameplayInteropUnitsOfMeasurement_Temperature::Kelvin;

			default:
				return EGameplayInteropUnitsOfMeasurement_Temperature::Celsius;
		}
	}

	EGameplayInteropUnitsOfMeasurement_Mass GetUnitForMass(EGameplayInteropUnitsOfMeasurement Unit)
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
				return EGameplayInteropUnitsOfMeasurement_Mass::Kilograms;
		}
	}

	EGameplayInteropUnitsOfMeasurement_Density GetUnitForDensity(EGameplayInteropUnitsOfMeasurement Unit)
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
				return EGameplayInteropUnitsOfMeasurement_Density::KilogramsPerCubicMeter;
		}
	}

	EGameplayInteropUnitsOfMeasurement_Pressure GetUnitForPressure(EGameplayInteropUnitsOfMeasurement Unit)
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
				return EGameplayInteropUnitsOfMeasurement_Pressure::Pascals;
		}
	}

	EGameplayInteropUnitsOfMeasurement_DigitalInformation GetUnitForDigitalInformation(EGameplayInteropUnitsOfMeasurement Unit)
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
				return EGameplayInteropUnitsOfMeasurement_DigitalInformation::ByteUnit;
		}
	}

	EGameplayInteropUnitsOfMeasurement_Frequency GetUnitForFrequency(EGameplayInteropUnitsOfMeasurement Unit)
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
				return EGameplayInteropUnitsOfMeasurement_Frequency::Hertz;
		}
	}

	EGameplayInteropUnitsOfMeasurement_ElectricalCurrent GetUnitForElectricalCurrent(EGameplayInteropUnitsOfMeasurement Unit)
	{
		switch (Unit)
		{
			case EGameplayInteropUnitsOfMeasurement::UnitMilliamperes:
				return EGameplayInteropUnitsOfMeasurement_ElectricalCurrent::Milliamperes;

			case EGameplayInteropUnitsOfMeasurement::UnitAmperes:
				return EGameplayInteropUnitsOfMeasurement_ElectricalCurrent::Amperes;

			default:
				return EGameplayInteropUnitsOfMeasurement_ElectricalCurrent::Amperes;
		}
	}

	EGameplayInteropUnitsOfMeasurement_ElectricalVoltage GetUnitForElectricalVoltage(EGameplayInteropUnitsOfMeasurement Unit)
	{
		switch (Unit)
		{
			case EGameplayInteropUnitsOfMeasurement::UnitMillivolts:
				return EGameplayInteropUnitsOfMeasurement_ElectricalVoltage::Millivolts;

			case EGameplayInteropUnitsOfMeasurement::UnitVolts:
				return EGameplayInteropUnitsOfMeasurement_ElectricalVoltage::Volts;

			default:
				return EGameplayInteropUnitsOfMeasurement_ElectricalVoltage::Volts;
		}
	}

	EGameplayInteropUnitsOfMeasurement_ElectricalResistance GetUnitForElectricalResistance(EGameplayInteropUnitsOfMeasurement Unit)
	{
		switch (Unit)
		{
			case EGameplayInteropUnitsOfMeasurement::UnitOhms:
				return EGameplayInteropUnitsOfMeasurement_ElectricalResistance::Ohms;

			case EGameplayInteropUnitsOfMeasurement::UnitKiloohms:
				return EGameplayInteropUnitsOfMeasurement_ElectricalResistance::Kiloohms;

			default:
				return EGameplayInteropUnitsOfMeasurement_ElectricalResistance::Ohms;
		}
	}

	EGameplayInteropUnitsOfMeasurement_ElectricalPower GetUnitForElectricalPower(EGameplayInteropUnitsOfMeasurement Unit)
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
				return EGameplayInteropUnitsOfMeasurement_ElectricalPower::Watts;
		}
	}

	EGameplayInteropUnitsOfMeasurement_ElectricalCharge GetUnitForElectricalCharge(EGameplayInteropUnitsOfMeasurement Unit)
	{
		return EGameplayInteropUnitsOfMeasurement_ElectricalCharge::Coloumb;
	}

	EGameplayInteropUnitsOfMeasurement_ElectricalEnergy GetUnitForElectricalEnergy(EGameplayInteropUnitsOfMeasurement Unit)
	{
		return EGameplayInteropUnitsOfMeasurement_ElectricalEnergy::Joules;
	}

	EGameplayInteropUnitsOfMeasurement_ElectricalPowerConsumption GetUnitForElectricalPowerConsumption(EGameplayInteropUnitsOfMeasurement Unit)
	{
		return EGameplayInteropUnitsOfMeasurement_ElectricalPowerConsumption::KilowattsPerHour;
	}
}