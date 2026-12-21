//	Copyright © 2027 Robin Hasenbach
//	SPDX-License-Identifier: Apache-2.0
//
//=============================================================================
//	PLUGIN:		GameplayInterop
//	MODULE:		GameplayInterop
//	FILE:		GameplayInteropUnitUtilities.h
//
//	DESCRIPTION:

//=============================================================================

#pragma once

#include "GameplayInteropEnums.h"

namespace GameplayInteropUnits
{
	EGameplayInteropUnitsOfMeasurement_Ratio GetDefaultUnitForRatio();
	EGameplayInteropUnitsOfMeasurement_Time GetDefaultUnitForTime();
	EGameplayInteropUnitsOfMeasurement_DistanceAndLength GetDefaultUnitForDistanceAndLength();
	EGameplayInteropUnitsOfMeasurement_VelocityAndSpeed GetDefaultUnitForVelocityAndSpeed();
	EGameplayInteropUnitsOfMeasurement_Acceleration GetDefaultUnitForAcceleration();
	EGameplayInteropUnitsOfMeasurement_Angles GetDefaultUnitForAngles();
	EGameplayInteropUnitsOfMeasurement_AngularVelocity GetDefaultUnitForAngularVelocity();
	EGameplayInteropUnitsOfMeasurement_LuminousFlux GetDefaultUnitForLuminousFlux();
	EGameplayInteropUnitsOfMeasurement_LuminousIntensity GetDefaultUnitForLuminousIntensity();
	EGameplayInteropUnitsOfMeasurement_Illuminance GetDefaultUnitForIlluminance();
	EGameplayInteropUnitsOfMeasurement_Luminance GetDefaultUnitForLuminance();
	EGameplayInteropUnitsOfMeasurement_Temperature GetDefaultUnitForTemperature();
	EGameplayInteropUnitsOfMeasurement_Mass GetDefaultUnitForMass();
	EGameplayInteropUnitsOfMeasurement_Density GetDefaultUnitForDensity();
	EGameplayInteropUnitsOfMeasurement_Pressure GetDefaultUnitForPressure();
	EGameplayInteropUnitsOfMeasurement_DigitalInformation GetDefaultUnitForDigitalInformation();
	EGameplayInteropUnitsOfMeasurement_Frequency GetDefaultUnitForFrequency();
	EGameplayInteropUnitsOfMeasurement_ElectricalCurrent GetDefaultUnitForElectricalCurrent();
	EGameplayInteropUnitsOfMeasurement_ElectricalVoltage GetDefaultUnitForElectricalVoltage();
	EGameplayInteropUnitsOfMeasurement_ElectricalResistance GetDefaultUnitForElectricalResistance();
	EGameplayInteropUnitsOfMeasurement_ElectricalPower GetDefaultUnitForElectricalPower();
	EGameplayInteropUnitsOfMeasurement_ElectricalCharge GetDefaultUnitForElectricalCharge();
	EGameplayInteropUnitsOfMeasurement_ElectricalEnergy GetDefaultUnitForElectricalEnergy();
	EGameplayInteropUnitsOfMeasurement_ElectricalPowerConsumption GetDefaultUnitForElectricalPowerConsumption();

	EGameplayInteropUnitsOfMeasurementType GetUnitType(EGameplayInteropUnitsOfMeasurement Unit);

	EGameplayInteropUnitsOfMeasurement_Ratio GetUnitForRatio(EGameplayInteropUnitsOfMeasurement Unit);
	EGameplayInteropUnitsOfMeasurement_Time GetUnitForTime(EGameplayInteropUnitsOfMeasurement Unit);
	EGameplayInteropUnitsOfMeasurement_DistanceAndLength GetUnitForDistanceAndLength(EGameplayInteropUnitsOfMeasurement Unit);
	EGameplayInteropUnitsOfMeasurement_VelocityAndSpeed GetUnitForVelocityAndSpeed(EGameplayInteropUnitsOfMeasurement Unit);
	EGameplayInteropUnitsOfMeasurement_Acceleration GetUnitForAcceleration(EGameplayInteropUnitsOfMeasurement Unit);
	EGameplayInteropUnitsOfMeasurement_Angles GetUnitForAngles(EGameplayInteropUnitsOfMeasurement Unit);
	EGameplayInteropUnitsOfMeasurement_AngularVelocity GetUnitForAngularVelocity(EGameplayInteropUnitsOfMeasurement Unit);
	EGameplayInteropUnitsOfMeasurement_LuminousFlux GetUnitForLuminousFlux(EGameplayInteropUnitsOfMeasurement Unit);
	EGameplayInteropUnitsOfMeasurement_LuminousIntensity GetUnitForLuminousIntensity(EGameplayInteropUnitsOfMeasurement Unit);
	EGameplayInteropUnitsOfMeasurement_Illuminance GetUnitForIlluminance(EGameplayInteropUnitsOfMeasurement Unit);
	EGameplayInteropUnitsOfMeasurement_Luminance GetUnitForLuminance(EGameplayInteropUnitsOfMeasurement Unit);
	EGameplayInteropUnitsOfMeasurement_Temperature GetUnitForTemperature(EGameplayInteropUnitsOfMeasurement Unit);
	EGameplayInteropUnitsOfMeasurement_Mass GetUnitForMass(EGameplayInteropUnitsOfMeasurement Unit);
	EGameplayInteropUnitsOfMeasurement_Density GetUnitForDensity(EGameplayInteropUnitsOfMeasurement Unit);
	EGameplayInteropUnitsOfMeasurement_Pressure GetUnitForPressure(EGameplayInteropUnitsOfMeasurement Unit);
	EGameplayInteropUnitsOfMeasurement_DigitalInformation GetUnitForDigitalInformation(EGameplayInteropUnitsOfMeasurement Unit);
	EGameplayInteropUnitsOfMeasurement_Frequency GetUnitForFrequency(EGameplayInteropUnitsOfMeasurement Unit);
	EGameplayInteropUnitsOfMeasurement_ElectricalCurrent GetUnitForElectricalCurrent(EGameplayInteropUnitsOfMeasurement Unit);
	EGameplayInteropUnitsOfMeasurement_ElectricalVoltage GetUnitForElectricalVoltage(EGameplayInteropUnitsOfMeasurement Unit);
	EGameplayInteropUnitsOfMeasurement_ElectricalResistance GetUnitForElectricalResistance(EGameplayInteropUnitsOfMeasurement Unit);
	EGameplayInteropUnitsOfMeasurement_ElectricalPower GetUnitForElectricalPower(EGameplayInteropUnitsOfMeasurement Unit);
	EGameplayInteropUnitsOfMeasurement_ElectricalCharge GetUnitForElectricalCharge(EGameplayInteropUnitsOfMeasurement Unit);
	EGameplayInteropUnitsOfMeasurement_ElectricalEnergy GetUnitForElectricalEnergy(EGameplayInteropUnitsOfMeasurement Unit);
	EGameplayInteropUnitsOfMeasurement_ElectricalPowerConsumption GetUnitForElectricalPowerConsumption(EGameplayInteropUnitsOfMeasurement Unit);
}