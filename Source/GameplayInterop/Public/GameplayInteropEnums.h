//	Copyright © 2027 Robin Hasenbach
//	SPDX-License-Identifier: Apache-2.0
//
//=============================================================================
//	PLUGIN:		GameplayInterop
//	MODULE:		GameplayInterop
//	FILE:		GameplayInteropEnums.h
//
//	DESCRIPTION:
//	Contains enumerations defining shared data types, options, and
//	classifications used throughout the GameplayInterop Plugin.
//=============================================================================

#pragma once

#include "CoreMinimal.h"

UENUM(BlueprintType, DisplayName = "GameplayInterop Communication Type", Category = "GameplayInterop", meta = (Tooltip = "Communication Type"))
enum EGameplayInteropCommunicationType
{
	Command									UMETA(DisplayName = "Command"),
	BooleanSingle							UMETA(DisplayName = "Boolean"),
	ByteSingle								UMETA(DisplayName = "Byte"),
	IntegerSingle							UMETA(DisplayName = "Integer"),
	Integer64Single							UMETA(DisplayName = "Integer64"),
	FloatSingle								UMETA(DisplayName = "Float"),
	StringSingle							UMETA(DisplayName = "String"),
	VectorSingle							UMETA(DisplayName = "Vector"),
	RotatorSingle							UMETA(DisplayName = "Rotator"),
	TransformSingle							UMETA(DisplayName = "Transform"),
	Vector2DSingle							UMETA(DisplayName = "Vector2D"),
	LinearColorSingle						UMETA(DisplayName = "Linear Color"),
	ActorObjectReferenceSingle				UMETA(DisplayName = "Actor Object Reference"),
	ActorClassReferenceSingle				UMETA(DisplayName = "Actor Class Reference"),
	ObjectReferenceSingle					UMETA(DisplayName = "Object Reference"),
	ObjectClassReferenceSingle				UMETA(DisplayName = "Object Class Reference"),
	ActorComponentObjectReferenceSingle		UMETA(DisplayName = "Actor Component Object Reference"),
	ActorComponentClassReferenceSingle		UMETA(DisplayName = "Actor Component Class Reference"),
	Texture2DReferenceSingle				UMETA(DisplayName = "Texture2D Reference"),
	MaterialReferenceSingle					UMETA(DisplayName = "Material Reference"),
	StaticMeshReferenceSingle				UMETA(DisplayName = "Static Mesh Reference"),
	SkeletalMeshReferenceSingle				UMETA(DisplayName = "Skeletal Mesh Reference"),
	SoundReferenceSingle					UMETA(DisplayName = "Sound Reference"),
	NiagaraSystemReferenceSingle			UMETA(DisplayName = "Niagara System Reference"),
	BooleanArray							UMETA(DisplayName = "Boolean Array"),
	ByteArray								UMETA(DisplayName = "Byte Array"),
	IntegerArray							UMETA(DisplayName = "Integer Array"),
	Integer64Array							UMETA(DisplayName = "Integer64 Array"),
	FloatArray								UMETA(DisplayName = "Float Array"),
	StringArray								UMETA(DisplayName = "String Array"),
	VectorArray								UMETA(DisplayName = "Vector Array"),
	RotatorArray							UMETA(DisplayName = "Rotator Array"),
	TransformArray							UMETA(DisplayName = "Transform Array"),
	Vector2DArray							UMETA(DisplayName = "Vector2D Array"),
	LinearColorArray						UMETA(DisplayName = "Linear Color Array"),
	ActorObjectReferenceArray				UMETA(DisplayName = "Actor Object Reference Array"),
	ActorClassReferenceArray				UMETA(DisplayName = "Actor Class Reference Array"),
	ObjectReferenceArray					UMETA(DisplayName = "Object Reference Array"),
	ObjectClassReferenceArray				UMETA(DisplayName = "Object Class Reference Array"),
	ActorComponentObjectReferenceArray		UMETA(DisplayName = "Actor Component Object Reference Array"),
	ActorComponentClassReferenceArray		UMETA(DisplayName = "Actor Component Class Reference Array"),
	Texture2DReferenceArray					UMETA(DisplayName = "Texture2D Reference Array"),
	MaterialReferenceArray					UMETA(DisplayName = "Material Reference Array"),
	StaticMeshReferenceArray				UMETA(DisplayName = "Static Mesh Reference Array"),
	SkeletalMeshReferenceArray				UMETA(DisplayName = "Skeletal Mesh Reference Array"),
	SoundReferenceArray						UMETA(DisplayName = "Sound Reference Array"),
	NiagaraSystemReferenceArray				UMETA(DisplayName = "Niagara System Reference Array"),
};

UENUM(BlueprintType, DisplayName = "GameplayInterop Data Type", Category = "GameplayInterop", meta = (Tooltip = "Data Type"))
enum EGameplayInteropDataType
{
	Boolean								UMETA(DisplayName = "Boolean"),
	Byte								UMETA(DisplayName = "Byte"),
	Integer								UMETA(DisplayName = "Integer"),
	Integer64							UMETA(DisplayName = "Integer64"),
	Float								UMETA(DisplayName = "Float"),
	String								UMETA(DisplayName = "String"),
	Vector								UMETA(DisplayName = "Vector"),
	Rotator								UMETA(DisplayName = "Rotator"),
	Transform							UMETA(DisplayName = "Transform"),
	Vector2D							UMETA(DisplayName = "Vector2D"),
	LinearColor							UMETA(DisplayName = "Linear Color"),
	ActorObjectReference				UMETA(DisplayName = "Actor Object Reference"),
	ActorClassReference					UMETA(DisplayName = "Actor Class Reference"),
	ObjectReference						UMETA(DisplayName = "Object Reference"),
	ObjectClassReference				UMETA(DisplayName = "Object Class Reference"),
	ActorComponentObjectReference		UMETA(DisplayName = "Actor Component Object Reference"),
	ActorComponentClassReference		UMETA(DisplayName = "Actor Component Class Reference"),
	Texture2DReference					UMETA(DisplayName = "Texture2D Reference"),
	MaterialReference					UMETA(DisplayName = "Material Reference"),
	StaticMeshReference					UMETA(DisplayName = "Static Mesh Reference"),
	SkeletalMeshReference				UMETA(DisplayName = "Skeletal Mesh Reference"),
	SoundReference						UMETA(DisplayName = "Sound Reference"),
	NiagaraSystemReference				UMETA(DisplayName = "Niagara System Reference"),
};

UENUM(BlueprintType, DisplayName = "Unit of Measurement", Category = "GameplayInterop|Units", meta = (Tooltip = "A Unit of Measurement for numeric values (Metric & SI Units only!)"))
enum EGameplayInteropUnitsOfMeasurement
{
	// Other
	UnitUnspecified							UMETA(DisplayName = "Unspecified"),
	UnitPercentage							UMETA(DisplayName = "Percentage (%)"),
	// Time
	UnitNanoseconds							UMETA(DisplayName = "Nanoseconds (ns)"),
	UnitMicroseconds						UMETA(DisplayName = "Microseconds (µs)"),
	UnitMilliseconds						UMETA(DisplayName = "Milliseconds (ms)"),
	UnitSeconds								UMETA(DisplayName = "Seconds (s)"),
	UnitMinutes								UMETA(DisplayName = "Minutes (min)"),
	UnitHours								UMETA(DisplayName = "Hours (hr)"),
	UnitDays								UMETA(DisplayName = "Days (d)"),
	UnitMonths								UMETA(DisplayName = "Months (mo)"),
	UnitYears								UMETA(DisplayName = "Years (yr)"),
	// Distance & Length
	UnitMicrometers							UMETA(DisplayName = "Micrometers (µm)"),
	UnitMillimeters							UMETA(DisplayName = "Millimeters (mm)"),
	UnitCentimeters							UMETA(DisplayName = "Centimeters (cm)"),
	UnitMeters								UMETA(DisplayName = "Meters (m)"),
	UnitKilometers							UMETA(DisplayName = "Kilometers (km)"),
	// Velocity & Speed
	UnitCentimetersPerSecond				UMETA(DisplayName = "Centimeters per Second (cm/s)"),
	UnitMetersPerSecond						UMETA(DisplayName = "Meters per Second (m/s)"),
	UnitKilometersPerSecond					UMETA(DisplayName = "Kilometers per Second (km/s)"),
	UnitKilometersPerHour					UMETA(DisplayName = "Kilometers per Hour (km/h)"),
	// Temperature
	UnitCelsius								UMETA(DisplayName = "Celsius (C)"),
	UnitKelvin								UMETA(DisplayName = "Kelvin (K)"),
	// Luminous Flux
	UnitLumens								UMETA(DisplayName = "Lumens (lm)"),
	// Luminous Intensity
	UnitCandela								UMETA(DisplayName = "Candela (cd)"),
	// Illuminance
	UnitLux									UMETA(DisplayName = "Lux (lx)"),
	// Mass
	UnitMicrograms							UMETA(DisplayName = "Micrograms (µg)"),
	UnitMilligrams							UMETA(DisplayName = "Milligrams (mg)"),
	UnitGrams								UMETA(DisplayName = "Grams (g)"),
	UnitKilograms							UMETA(DisplayName = "Kilograms (kg)"),
	UnitMetricTons							UMETA(DisplayName = "Metric Tons (t)"),
	// Digital Information
	UnitByteUnit							UMETA(DisplayName = "Byte (B)"),
	UnitKilobyte							UMETA(DisplayName = "Kilobyte (kB)"),
	UnitMegabyte							UMETA(DisplayName = "Megabyte (MB)"),
	UnitGigabyte							UMETA(DisplayName = "Gigabyte (GB)"),
	UnitTerabyte							UMETA(DisplayName = "Terabyte (TB)"),
	// Frequency
	UnitHertz								UMETA(DisplayName = "Hertz (Hz)"),
	UnitKilohertz							UMETA(DisplayName = "Kilohertz (kHz)"),
	UnitMegahertz							UMETA(DisplayName = "Megahertz (MHz)"),
	UnitGigahertz							UMETA(DisplayName = "Gigahertz (GHz)"),
	UnitRevolutionsPerMinute				UMETA(DisplayName = "Revolutions per Minute (rpm)"),
	// Angles
	UnitDegrees								UMETA(DisplayName = "Degrees (°, deg)"),
	UnitRadians								UMETA(DisplayName = "Radians (rad)"),
	// Angular Velocity
	UnitDegreesPerSecond					UMETA(DisplayName = "Degrees per Second (deg/s)"),
	UnitRadiansPerSecond					UMETA(DisplayName = "Radians per Second (rad/s)"),
	// Pressure
	UnitPascals								UMETA(DisplayName = "Pascals (Pa)"),
	UnitKiloPascals							UMETA(DisplayName = "Kilo Pascals (KPa)"),
	UnitMegaPascals							UMETA(DisplayName = "Mega Pascals (MPa)"),
	UnitGigaPascals							UMETA(DisplayName = "Giga Pascals (GPa)"),
	// Electrical Current
	UnitMilliamperes						UMETA(DisplayName = "Milliamperes (mA)"),
	UnitAmperes								UMETA(DisplayName = "Amperes (A)"),
	// Electrical Voltage
	UnitMillivolts							UMETA(DisplayName = "Millivolts (mV)"),
	UnitVolts								UMETA(DisplayName = "Volts (V)"),
	// Electrical Resistance
	UnitOhms								UMETA(DisplayName = "Ohms (Ohm)"),
	UnitKiloohms							UMETA(DisplayName = "Kiloohms (kOhm)"),
	// Electrical Power
	UnitWatts								UMETA(DisplayName = "Watts (W)"),
	UnitKilowatts							UMETA(DisplayName = "Kilowatts (kW)"),
	UnitMegawatts							UMETA(DisplayName = "Megawatts (MW)"),
	UnitGigawatts							UMETA(DisplayName = "Gigawatts (GW)"),
	// Electrical Charge
	UnitColoumb								UMETA(DisplayName = "Coloumbs (C)"),
	// Electrical Energy
	UnitJoules								UMETA(DisplayName = "Joules (J)"),
	// Electrical Power Consumption
	UnitKilowattsPerHour					UMETA(DisplayName = "Kilowatt-hour (kWh)"),
	// Density
	UnitGramsPerCubicCentimeter				UMETA(DisplayName = "Grams per Cubic Centimeter (g/cm³)"),
	UnitGramsPerCubicMeter					UMETA(DisplayName = "Grams per Cubic Meter (g/m³)"),
	UnitKilogramsPerCubicCentimeter			UMETA(DisplayName = "Kilograms per Cubic Centimeter (kg/cm³)"),
	UnitKilogramsPerCubicMeter				UMETA(DisplayName = "Kilograms per Cubic Meter (kg/m³)"),
	// Acceleration
	UnitCentimetersPerSecondSquared			UMETA(DisplayName = "Centimeters per Second Squared (cm/s²)"),
	UnitMetersPerSecondSquared				UMETA(DisplayName = "Meters per Second Squared (m/s²)"),
	// Luminance
	UnitCandelaPerMeterSquared				UMETA(DisplayName = "Candela per Meter Squared (cd/m²)"),
};

UENUM(BlueprintType, DisplayName = "Unit Category", Category = "GameplayInterop|Units", meta = (Tooltip = "The category of a Measurement Unit"))
enum EGameplayInteropUnitsOfMeasurementType
{
	Unspecified						UMETA(DisplayName = "Unspecified"),
	Ratio							UMETA(DisplayName = "Ratio"),
	Time							UMETA(DisplayName = "Time"),
	DistanceAndLength				UMETA(DisplayName = "Distance & Length"),
	VelocityAndSpeed				UMETA(DisplayName = "Velocity & Speed"),
	Acceleration					UMETA(DisplayName = "Acceleration"),
	Angles							UMETA(DisplayName = "Angles"),
	AngularVelocity					UMETA(DisplayName = "Angular Velocity"),
	LuminousFlux					UMETA(DisplayName = "Luminous Flux"),
	LuminousIntensity				UMETA(DisplayName = "Luminous Intensity"),
	Illuminance						UMETA(DisplayName = "Illuminance"),
	Luminance						UMETA(DisplayName = "Luminance"),
	Temperature						UMETA(DisplayName = "Temperature"),
	Mass							UMETA(DisplayName = "Mass"),
	Density							UMETA(DisplayName = "Density"),
	Pressure						UMETA(DisplayName = "Pressure"),
	DigitalInformation				UMETA(DisplayName = "Digital Information"),
	Frequency						UMETA(DisplayName = "Frequency"),
	ElectricalCurrent				UMETA(DisplayName = "Electrical Current"),
	ElectricalVoltage				UMETA(DisplayName = "Electrical Voltage"),
	ElectricalResistance			UMETA(DisplayName = "Electrical Resistance"),
	ElectricalPower					UMETA(DisplayName = "Electrical Power"),
	ElectricalCharge				UMETA(DisplayName = "Electrical Charge"),
	ElectricalEnergy				UMETA(DisplayName = "Electrical Energy"),
	ElectricalPowerConsumption		UMETA(DisplayName = "Electrical Power Consumption"),
};

#pragma region Units of Measurement

// Ratio
UENUM(BlueprintType, DisplayName = "Ratio Units of Measurement", Category = "GameplayInterop|Units", meta = (Tooltip = "Dimensionless ratios and proportional values."))
enum EGameplayInteropUnitsOfMeasurement_Ratio
{
	Percentage							UMETA(DisplayName = "Percentage (%)"),
};

// Time
UENUM(BlueprintType, DisplayName = "Time Units of Measurement", Category = "GameplayInterop|Units", meta = (Tooltip = "Units of time."))
enum EGameplayInteropUnitsOfMeasurement_Time
{
	Nanoseconds							UMETA(DisplayName = "Nanoseconds (ns)"),
	Microseconds						UMETA(DisplayName = "Microseconds (µs)"),
	Milliseconds						UMETA(DisplayName = "Milliseconds (ms)"),
	Seconds								UMETA(DisplayName = "Seconds (s)"),
	Minutes								UMETA(DisplayName = "Minutes (min)"),
	Hours								UMETA(DisplayName = "Hours (hr)"),
	Days								UMETA(DisplayName = "Days (d)"),
	Months								UMETA(DisplayName = "Months (mo)"),
	Years								UMETA(DisplayName = "Years (yr)"),
};

// Distance & Length
UENUM(BlueprintType, DisplayName = "Distance & Length Units of Measurement", Category = "GameplayInterop|Units", meta = (Tooltip = "Units of distance and length."))
enum EGameplayInteropUnitsOfMeasurement_DistanceAndLength
{
	Micrometers							UMETA(DisplayName = "Micrometers (µm)"),
	Millimeters							UMETA(DisplayName = "Millimeters (mm)"),
	Centimeters							UMETA(DisplayName = "Centimeters (cm)"),
	Meters								UMETA(DisplayName = "Meters (m)"),
	Kilometers							UMETA(DisplayName = "Kilometers (km)"),
};

// Velocity & Speed
UENUM(BlueprintType, DisplayName = "Velocity & Speed Units of Measurement", Category = "GameplayInterop|Units", meta = (Tooltip = "Units of velocity and speed."))
enum EGameplayInteropUnitsOfMeasurement_VelocityAndSpeed
{
	CentimetersPerSecond				UMETA(DisplayName = "Centimeters per Second (cm/s)"),
	MetersPerSecond						UMETA(DisplayName = "Meters per Second (m/s)"),
	KilometersPerSecond					UMETA(DisplayName = "Kilometers per Second (km/s)"),
	KilometersPerHour					UMETA(DisplayName = "Kilometers per Hour (km/h)"),
};

// Temperature
UENUM(BlueprintType, DisplayName = "Temperature Units of Measurement", Category = "GameplayInterop|Units", meta = (Tooltip = "Units of temperature."))
enum EGameplayInteropUnitsOfMeasurement_Temperature
{
	Celsius								UMETA(DisplayName = "Celsius (C)"),
	Kelvin								UMETA(DisplayName = "Kelvin (K)"),
};

// Luminous Flux
UENUM(BlueprintType, DisplayName = "Luminous Flux Units of Measurement", Category = "GameplayInterop|Units", meta = (Tooltip = "Units of luminous flux."))
enum EGameplayInteropUnitsOfMeasurement_LuminousFlux
{
	Lumens								UMETA(DisplayName = "Lumens (lm)"),
};

// Luminous Intensity
UENUM(BlueprintType, DisplayName = "Luminous Intensity Units of Measurement", Category = "GameplayInterop|Units", meta = (Tooltip = "Units of luminous intensity."))
enum EGameplayInteropUnitsOfMeasurement_LuminousIntensity
{
	Candela								UMETA(DisplayName = "Candela (cd)"),
};

// Illuminance
UENUM(BlueprintType, DisplayName = "Illuminance Units of Measurement", Category = "GameplayInterop|Units", meta = (Tooltip = "Units of illuminance."))
enum EGameplayInteropUnitsOfMeasurement_Illuminance
{
	Lux									UMETA(DisplayName = "Lux (lx)"),
};

// Mass
UENUM(BlueprintType, DisplayName = "Mass Units of Measurement", Category = "GameplayInterop|Units", meta = (Tooltip = "Units of mass."))
enum EGameplayInteropUnitsOfMeasurement_Mass
{
	Micrograms							UMETA(DisplayName = "Micrograms (µg)"),
	Milligrams							UMETA(DisplayName = "Milligrams (mg)"),
	Grams								UMETA(DisplayName = "Grams (g)"),
	Kilograms							UMETA(DisplayName = "Kilograms (kg)"),
	MetricTons							UMETA(DisplayName = "Metric Tons (t)"),
};

// Digital Information
UENUM(BlueprintType, DisplayName = "Digital Information Units of Measurement", Category = "GameplayInterop|Units", meta = (Tooltip = "Units of digital information."))
enum EGameplayInteropUnitsOfMeasurement_DigitalInformation
{
	ByteUnit							UMETA(DisplayName = "Byte (B)"),
	Kilobyte							UMETA(DisplayName = "Kilobyte (kB)"),
	Megabyte							UMETA(DisplayName = "Megabyte (MB)"),
	Gigabyte							UMETA(DisplayName = "Gigabyte (GB)"),
	Terabyte							UMETA(DisplayName = "Terabyte (TB)"),
};

// Frequency
UENUM(BlueprintType, DisplayName = "Frequency Units of Measurement", Category = "GameplayInterop|Units", meta = (Tooltip = "Units of frequency."))
enum EGameplayInteropUnitsOfMeasurement_Frequency
{
	Hertz								UMETA(DisplayName = "Hertz (Hz)"),
	Kilohertz							UMETA(DisplayName = "Kilohertz (kHz)"),
	Megahertz							UMETA(DisplayName = "Megahertz (MHz)"),
	Gigahertz							UMETA(DisplayName = "Gigahertz (GHz)"),
	RevolutionsPerMinute				UMETA(DisplayName = "Revolutions per Minute (rpm)"),
};

// Angles
UENUM(BlueprintType, DisplayName = "Angle Units of Measurement", Category = "GameplayInterop|Units", meta = (Tooltip = "Units of angle."))
enum EGameplayInteropUnitsOfMeasurement_Angles
{
	Degrees								UMETA(DisplayName = "Degrees (°, deg)"),
	Radians								UMETA(DisplayName = "Radians (rad)"),
};

// Angular Velocity
UENUM(BlueprintType, DisplayName = "Angular Velocity Units of Measurement", Category = "GameplayInterop|Units", meta = (Tooltip = "Units of angular velocity."))
enum EGameplayInteropUnitsOfMeasurement_AngularVelocity
{
	DegreesPerSecond					UMETA(DisplayName = "Degrees per Second (deg/s)"),
	RadiansPerSecond					UMETA(DisplayName = "Radians per Second (rad/s)"),
};

// Pressure
UENUM(BlueprintType, DisplayName = "Pressure Units of Measurement", Category = "GameplayInterop|Units", meta = (Tooltip = "Units of pressure."))
enum EGameplayInteropUnitsOfMeasurement_Pressure
{
	Pascals								UMETA(DisplayName = "Pascals (Pa)"),
	KiloPascals							UMETA(DisplayName = "Kilo Pascals (KPa)"),
	MegaPascals							UMETA(DisplayName = "Mega Pascals (MPa)"),
	GigaPascals							UMETA(DisplayName = "Giga Pascals (GPa)"),
};

// Electrical Current
UENUM(BlueprintType, DisplayName = "Electrical Current Units of Measurement", Category = "GameplayInterop|Units", meta = (Tooltip = "Units of electrical current."))
enum EGameplayInteropUnitsOfMeasurement_ElectricalCurrent
{
	Milliamperes						UMETA(DisplayName = "Milliamperes (mA)"),
	Amperes								UMETA(DisplayName = "Amperes (A)"),
};

// Electrical Voltage
UENUM(BlueprintType, DisplayName = "Electrical Voltage Units of Measurement", Category = "GameplayInterop|Units", meta = (Tooltip = "Units of electrical voltage."))
enum EGameplayInteropUnitsOfMeasurement_ElectricalVoltage
{
	Millivolts							UMETA(DisplayName = "Millivolts (mV)"),
	Volts								UMETA(DisplayName = "Volts (V)"),
};

// Electrical Resistance
UENUM(BlueprintType, DisplayName = "Electrical Resistance Units of Measurement", Category = "GameplayInterop|Units", meta = (Tooltip = "Units of electrical resistance."))
enum EGameplayInteropUnitsOfMeasurement_ElectricalResistance
{
	Ohms								UMETA(DisplayName = "Ohms (Ohm)"),
	Kiloohms							UMETA(DisplayName = "Kiloohms (kOhm)"),
};

// Electrical Power
UENUM(BlueprintType, DisplayName = "Electrical Power Units of Measurement", Category = "GameplayInterop|Units", meta = (Tooltip = "Units of electrical power."))
enum EGameplayInteropUnitsOfMeasurement_ElectricalPower
{
	Watts								UMETA(DisplayName = "Watts (W)"),
	Kilowatts							UMETA(DisplayName = "Kilowatts (kW)"),
	Megawatts							UMETA(DisplayName = "Megawatts (MW)"),
	Gigawatts							UMETA(DisplayName = "Gigawatts (GW)"),
};

// Electrical Charge
UENUM(BlueprintType, DisplayName = "Electrical Charge Units of Measurement", Category = "GameplayInterop|Units", meta = (Tooltip = "Units of electrical charge."))
enum EGameplayInteropUnitsOfMeasurement_ElectricalCharge
{
	Coloumb								UMETA(DisplayName = "Coloumbs (C)"),
};

// Electrical Energy
UENUM(BlueprintType, DisplayName = "Electrical Energy Units of Measurement", Category = "GameplayInterop|Units", meta = (Tooltip = "Units of electrical energy."))
enum EGameplayInteropUnitsOfMeasurement_ElectricalEnergy
{
	Joules								UMETA(DisplayName = "Joules (J)"),
};

// Electrical Power Consumption
UENUM(BlueprintType, DisplayName = "Electrical Power Consumption Units of Measurement", Category = "GameplayInterop|Units", meta = (Tooltip = "Units of electrical energy consumption."))
enum EGameplayInteropUnitsOfMeasurement_ElectricalPowerConsumption
{
	KilowattsPerHour					UMETA(DisplayName = "Kilowatt-hour (kWh)"),
};

// Density
UENUM(BlueprintType, DisplayName = "Density Units of Measurement", Category = "GameplayInterop|Units", meta = (Tooltip = "Units of density."))
enum EGameplayInteropUnitsOfMeasurement_Density
{
	GramsPerCubicCentimeter				UMETA(DisplayName = "Grams per Cubic Centimeter (g/cm³)"),
	GramsPerCubicMeter					UMETA(DisplayName = "Grams per Cubic Meter (g/m³)"),
	KilogramsPerCubicCentimeter			UMETA(DisplayName = "Kilograms per Cubic Centimeter (kg/cm³)"),
	KilogramsPerCubicMeter				UMETA(DisplayName = "Kilograms per Cubic Meter (kg/m³)"),
};

// Acceleration
UENUM(BlueprintType, DisplayName = "Acceleration Units of Measurement", Category = "GameplayInterop|Units", meta = (Tooltip = "Units of acceleration."))
enum EGameplayInteropUnitsOfMeasurement_Acceleration
{
	CentimetersPerSecondSquared			UMETA(DisplayName = "Centimeters per Second Squared (cm/s²)"),
	MetersPerSecondSquared				UMETA(DisplayName = "Meters per Second Squared (m/s²)"),
};

// Luminance
UENUM(BlueprintType, DisplayName = "Luminance Units of Measurement", Category = "GameplayInterop|Units", meta = (Tooltip = "Units of luminance."))
enum EGameplayInteropUnitsOfMeasurement_Luminance
{
	CandelaPerMeterSquared				UMETA(DisplayName = "Candela per Meter Squared (cd/m²)"),
};

#pragma endregion

UENUM(BlueprintType, DisplayName = "Boolean Type", Category = "GameplayInterop|Units", meta = (Tooltip = "The Type of Boolean (Displayed Texts, Meaning)"))
enum EGameplayInteropBooleanType
{
	TrueFalse			UMETA(DisplayName = "True / False"),
	OnOff				UMETA(DisplayName = "On / Off"),
	YesNo				UMETA(DisplayName = "Yes / No"),
	OneZero				UMETA(DisplayName = "1 / 0"),
	PositiveNegative	UMETA(DisplayName = "Positive / Negative"),
};

UENUM(BlueprintType, DisplayName = "Common Actions", Category = "GameplayInterop|Common", meta = (ToolTip = "Frequently used Actions Actors send to other Actors."))
enum class EGameplayInteropCommonActions : uint8
{
	PrimaryInteraction				UMETA(DisplayName = "Primary Interaction", ToolTip = "e.g. Interact with Actor, Start Shooting a Gun.\n\nPayload:\nNone"),
	StopPrimaryInteraction			UMETA(DisplayName = "Stop Primary Interaction", ToolTip = "e.g. Cancel Interaction with Actor, Stop Shooting a Gun.\n\nPayload:\nNone"),
	SecondaryInteraction			UMETA(DisplayName = "Secondary Interaction", ToolTip = "e.g. Second Type of Interaction with Actor, Start Aim Ironsight.\n\nPayload:\nNone"),
	StopSecondaryInteraction		UMETA(DisplayName = "Stop Secondary Interaction", ToolTip = "e.g. Cancel Second Type of Interaction with Actor, Stop Aim Ironsight.\n\nPayload:\nNone"),
	SpecialInteraction				UMETA(DisplayName = "Special Interaction", ToolTip = "e.g. Start Weapon/Tool/Actor extra Interaction.\n\nPayload:\nNone"),
	StopSpecialInteraction			UMETA(DisplayName = "Stop Special Interaction", ToolTip = "e.g. Stop Weapon/Tool/Actor extra Interaction.\n\nPayload:\nNone"),
	Reload							UMETA(DisplayName = "Reload", ToolTip = "e.g. Start Reloading Weapon/Actor.\n\nPayload:\nNone"),
	CancelReload					UMETA(DisplayName = "Cancel Reload", ToolTip = "e.g. Cancel Reloading Weapon/Actor.\n\nPayload:\nNone"),
	Charge							UMETA(DisplayName = "Charge", ToolTip = "e.g. Start Charging a Weapon/Actor.\n\nPayload:\nNone"),
	StopCharging					UMETA(DisplayName = "Stop Charging", ToolTip = "e.g. Stop Charging a Weapon/Actor.\n\nPayload:\nNone"),

	Pickup							UMETA(DisplayName = "Pickup", ToolTip = "e.g. Pickup Actor in World (likely to go to some kind of Inventory).\n\nPayload:\nNone"),
	Grab							UMETA(DisplayName = "Grab", ToolTip = "e.g. Grab Actor in World by putting some kind of physics constraint to it.\n\nPayload:\nNone"),
	LetGo							UMETA(DisplayName = "Let Go", ToolTip = "e.g. Let go of grabbed Actor, so some kind of ending a physics constraint.\n\nPayload:\nNone"),
	Attach							UMETA(DisplayName = "Attach", ToolTip = "e.g. Attach Actor to Player (Similar to Grab, but not physically).\n\nPayload:\nNone"),
	Detach							UMETA(DisplayName = "Detach", ToolTip = "e.g. Detach Actor from Player (Similar to Let Go, but not physically).\n\nPayload:\nNone"),
	Consume							UMETA(DisplayName = "Consume", ToolTip = "e.g. Consume Actor (like a Health Potion, Ammo, etc.).\n\nPayload:\nNone"),
	Equip							UMETA(DisplayName = "Equip", ToolTip = "e.g. Equip to Character (like wielding a Weapon or putting on armor).\n\nPayload:\nNone"),
	Store							UMETA(DisplayName = "Store", ToolTip = "e.g. Unequip from Character or store something (likely to go to some kind of Inventory or holstering a weapon).\n\nPayload:\nNone"),

	Up								UMETA(DisplayName = "Up", ToolTip = "e.g. Move Character / Actor Up.\n\nPayload:\nNone"),
	Down							UMETA(DisplayName = "Down", ToolTip = "e.g. Move Character / Actor Down.\n\nPayload:\nNone"),
	Left							UMETA(DisplayName = "Left", ToolTip = "e.g. Move Character / Actor Left.\n\nPayload:\nNone"),
	Right							UMETA(DisplayName = "Right", ToolTip = "e.g. Move Character / Actor Right.\n\nPayload:\nNone"),
	RotateClockwise					UMETA(DisplayName = "Rotate Clockwise", ToolTip = "e.g. Rotate Character / Actor Clockwise.\n\nPayload:\nNone"),
	RotateCounterclockwise			UMETA(DisplayName = "Rotate Counterclockwise", ToolTip = "e.g. Rotate Character / Actor Counterclockwise.\n\nPayload:\nNone"),
	Mount							UMETA(DisplayName = "Mount", ToolTip = "e.g. Start controlling a Vehicle / Mount.\n\nPayload:\nNone"),
	Dismount						UMETA(DisplayName = "Dismount", ToolTip = "e.g. Stop controlling a Vehicle / Mount.\n\nPayload:\nNone"),
	Enter							UMETA(DisplayName = "Enter", ToolTip = "e.g. Enter a Building / Structure.\n\nPayload:\nNone"),
	Exit							UMETA(DisplayName = "Exit", ToolTip = "e.g. Leave a Building / Structure.\n\nPayload:\nNone"),
	StopFollow						UMETA(DisplayName = "Stop Follow", ToolTip = "e.g. Make Target stop following an Actor.\n\nPayload:\nNone"),

	Enable							UMETA(DisplayName = "Enable", ToolTip = "e.g. Turn an Actor on (Turning on device).\n\nPayload:\nNone"),
	Disable							UMETA(DisplayName = "Disable", ToolTip = "e.g. Turn an Actor off (Turning off device).\n\nPayload:\nNone"),
	Toggle							UMETA(DisplayName = "Toggle", ToolTip = "e.g. Turn an enabled Actor off OR a disabled Object on.\n\nPayload:\nNone"),
	Activate						UMETA(DisplayName = "Activate", ToolTip = "e.g. Activate an Actor.\n\nPayload:\nNone"),
	Deactivate						UMETA(DisplayName = "Deactivate", ToolTip = "e.g. Deactivate an Actor.\n\nPayload:\nNone"),
	ToggleActive					UMETA(DisplayName = "Toggle Active", ToolTip = "e.g. Deactive an active Actor OR Activate an inactive Actor.\n\nPayload:\nNone"),
	Start							UMETA(DisplayName = "Start", ToolTip = "e.g. Generic Start Command for an Actor.\n\nPayload:\nNone"),
	Stop							UMETA(DisplayName = "Stop", ToolTip = "e.g. Generic Stop Command for an Actor.\n\nPayload:\nNone"),
	Pause							UMETA(DisplayName = "Pause", ToolTip = "e.g. Generic Pause Command for an Actor.\n\nPayload:\nNone"),
	Resume							UMETA(DisplayName = "Resume", ToolTip = "e.g. Generic Resume Command for an Actor.\n\nPayload:\nNone"),
	Reset							UMETA(DisplayName = "Reset", ToolTip = "e.g. Reset an Actor to some kind of original/previous state.\n\nPayload:\nNone"),
	Destroy							UMETA(DisplayName = "Destroy", ToolTip = "e.g. Tell Actor to Destroy itself (like despawning).\n\nPayload:\nNone"),
	Kill							UMETA(DisplayName = "Kill", ToolTip = "e.g. Tell Actor to be killed (like taking massive Damage).\n\nPayload:\nNone"),
	Revive							UMETA(DisplayName = "Revive", ToolTip = "e.g. Tell Actor to start living again after being killed (like receiving powerful revive magic).\n\nPayload:\nNone"),
	Open							UMETA(DisplayName = "Open", ToolTip = "e.g. Open an Actor (Door, Chest, etc.).\n\nPayload:\nNone"),
	Close							UMETA(DisplayName = "Close", ToolTip = "e.g. Close an Actor (Door, Chest, etc.).\n\nPayload:\nNone"),
	Lock							UMETA(DisplayName = "Lock", ToolTip = "e.g. Lock an Actor (Door, Chest, etc.).\n\nPayload:\nNone"),
	Unlock							UMETA(DisplayName = "Unlock", ToolTip = "e.g. Unlock an Actor (Door, Chest, etc.).\n\nPayload:\nNone"),

	Damage							UMETA(DisplayName = "Damage", ToolTip = "e.g. Deal Damage to NPC/Player/Object.\n\nPayload:\nAmount (Float)"),
	Heal							UMETA(DisplayName = "Heal", ToolTip = "e.g. Heal NPC/Player/Object (negative damage).\n\nPayload:\nAmount (Float)"),
	Repair							UMETA(DisplayName = "Repair", ToolTip = "e.g. Repair durability of an Object.\n\nPayload:\nAmount (Float)"),
	SetHoldingStyle					UMETA(DisplayName = "Set Holding Style", ToolTip = "e.g. Sets how an Actor is holding something (likely how a Character is holding an Item/Weapon/Actor).\n\nPayload:\nHolding Style (String)"),
	SetTargetLocation				UMETA(DisplayName = "Set Target Location", ToolTip = "e.g. Aim at a target Point.\n\nPayload:\nLocation (Vector)"),
	SetOriginLocation				UMETA(DisplayName = "Set Origin Location", ToolTip = "e.g. Set where something starts.\n\nPayload:\nLocation (Vector)"),
	DropAt							UMETA(DisplayName = "Drop At", ToolTip = "e.g. Drop an Actor at a specific Location/Rotation in the World.\n\nPayload:\nLocation (Vector)\nRotation (Rotator)"),

	PickedUpBy						UMETA(DisplayName = "Picked Up By", ToolTip = "e.g. This Actor is picked up by the referenced Actor.\n\nPayload:\nActor (Actor Object Reference)"),
	TransferTo						UMETA(DisplayName = "Transfer To", ToolTip = "e.g. Transfer this Actor to target Actor (likely a Container).\n\nPayload:\nActor (Actor Object Reference)"),

	StartFollow						UMETA(DisplayName = "Start Follow", ToolTip = "e.g. Make Target follow an Actor.\n\nPayload:\nActor (Actor Object Reference)"),

	// Used as hidden last entry of Enum for iteration purpose
	MAX UMETA(Hidden)
};

UENUM(BlueprintType, DisplayName = "Common Queries", Category = "GameplayInterop|Common", meta = (ToolTip = "Frequently used Queries Actors send to other Actors."))
enum class EGameplayInteropCommonQueries : uint8
{
	GetHealth						UMETA(DisplayName = "Get Health", ToolTip = "e.g. Retrieve a Health / Durability Value.\n\nPayload:\nNone\n\nResult:\nHealth (Float)"),

	// Used as hidden last entry of Enum for iteration purpose
	MAX UMETA(Hidden)
};

UENUM(BlueprintType, DisplayName = "Common Events", Category = "GameplayInterop|Common", meta = (ToolTip = "Frequently used Events Actors broadcast so other Actors can react to them."))
enum class EGameplayInteropCommonEvents : uint8
{
	PrimaryInteractionStarted		UMETA(DisplayName = "Primary Interaction Started", ToolTip = "e.g. Actor was interacted with, Gun started shooting.\n\nPayload:\nNone"),
	PrimaryInteractionStopped		UMETA(DisplayName = "Primary Interaction Stopped", ToolTip = "e.g. Interaction with Actor was cancelled, Gun stopped shooting.\n\nPayload:\nNone"),
	SecondaryInteractionStarted		UMETA(DisplayName = "Secondary Interaction Started", ToolTip = "e.g. Second type of Interaction with Actor started, Aiming Ironsight started.\n\nPayload:\nNone"),
	SecondaryInteractionStopped		UMETA(DisplayName = "Secondary Interaction Stopped", ToolTip = "e.g. Second type of Interaction with Actor stopped, Aiming Ironsight stopped.\n\nPayload:\nNone"),
	SpecialInteractionStarted		UMETA(DisplayName = "Special Interaction Started", ToolTip = "e.g. Weapon/Tool/Actor extra Interaction started.\n\nPayload:\nNone"),
	SpecialInteractionStopped		UMETA(DisplayName = "Special Interaction Stopped", ToolTip = "e.g. Weapon/Tool/Actor extra Interaction stopped.\n\nPayload:\nNone"),
	ReloadStarted					UMETA(DisplayName = "Reload Started", ToolTip = "e.g. Weapon/Actor started Reloading.\n\nPayload:\nNone"),
	ReloadCancelled					UMETA(DisplayName = "Reload Cancelled", ToolTip = "e.g. Reloading Weapon/Actor was cancelled.\n\nPayload:\nNone"),
	ChargeStarted					UMETA(DisplayName = "Charge Started", ToolTip = "e.g. Weapon/Actor started Charging.\n\nPayload:\nNone"),
	ChargeStopped					UMETA(DisplayName = "Charge Stopped", ToolTip = "e.g. Weapon/Actor stopped Charging.\n\nPayload:\nNone"),

	PickedUp						UMETA(DisplayName = "Picked Up", ToolTip = "e.g. Actor in World was picked up (likely went to some kind of Inventory).\n\nPayload:\nNone"),
	Grabbed							UMETA(DisplayName = "Grabbed", ToolTip = "e.g. Actor in World was grabbed via some kind of physics constraint.\n\nPayload:\nNone"),
	Released						UMETA(DisplayName = "Released", ToolTip = "e.g. Grabbed Actor was let go, ending a physics constraint.\n\nPayload:\nNone"),
	Attached						UMETA(DisplayName = "Attached", ToolTip = "e.g. Actor was attached to Player (similar to Grab, but not physically).\n\nPayload:\nNone"),
	Detached						UMETA(DisplayName = "Detached", ToolTip = "e.g. Actor was detached from Player (similar to Let Go, but not physically).\n\nPayload:\nNone"),
	Consumed						UMETA(DisplayName = "Consumed", ToolTip = "e.g. Actor was consumed (like a Health Potion, Ammo, etc.).\n\nPayload:\nNone"),
	Equipped						UMETA(DisplayName = "Equipped", ToolTip = "e.g. Actor was equipped to Character (like wielding a Weapon or putting on Armor).\n\nPayload:\nNone"),
	Unequipped						UMETA(DisplayName = "Unequipped", ToolTip = "e.g. Actor was unequipped from Character or stored (likely went to some kind of Inventory or holstering a Weapon).\n\nPayload:\nNone"),

	MovedUp							UMETA(DisplayName = "Moved Up", ToolTip = "e.g. Character / Actor moved Up.\n\nPayload:\nNone"),
	MovedDown						UMETA(DisplayName = "Moved Down", ToolTip = "e.g. Character / Actor moved Down.\n\nPayload:\nNone"),
	MovedLeft						UMETA(DisplayName = "Moved Left", ToolTip = "e.g. Character / Actor moved Left.\n\nPayload:\nNone"),
	MovedRight						UMETA(DisplayName = "Moved Right", ToolTip = "e.g. Character / Actor moved Right.\n\nPayload:\nNone"),
	RotatedClockwise				UMETA(DisplayName = "Rotated Clockwise", ToolTip = "e.g. Character / Actor rotated Clockwise.\n\nPayload:\nNone"),
	RotatedCounterclockwise			UMETA(DisplayName = "Rotated Counterclockwise", ToolTip = "e.g. Character / Actor rotated Counterclockwise.\n\nPayload:\nNone"),
	Mounted							UMETA(DisplayName = "Mounted", ToolTip = "e.g. Character started controlling a Vehicle / Mount.\n\nPayload:\nNone"),
	Dismounted						UMETA(DisplayName = "Dismounted", ToolTip = "e.g. Character stopped controlling a Vehicle / Mount.\n\nPayload:\nNone"),
	Entered							UMETA(DisplayName = "Entered", ToolTip = "e.g. Actor entered a Building / Structure.\n\nPayload:\nNone"),
	Exited							UMETA(DisplayName = "Exited", ToolTip = "e.g. Actor left a Building / Structure.\n\nPayload:\nNone"),
	FollowStopped					UMETA(DisplayName = "Follow Stopped", ToolTip = "e.g. Target stopped following an Actor.\n\nPayload:\nNone"),

	Enabled							UMETA(DisplayName = "Enabled", ToolTip = "e.g. Actor was turned on (device turned on).\n\nPayload:\nNone"),
	Disabled						UMETA(DisplayName = "Disabled", ToolTip = "e.g. Actor was turned off (device turned off).\n\nPayload:\nNone"),
	Toggled							UMETA(DisplayName = "Toggled", ToolTip = "e.g. Enabled Actor was turned off OR disabled Actor was turned on.\n\nPayload:\nNone"),
	Activated						UMETA(DisplayName = "Activated", ToolTip = "e.g. Actor was activated.\n\nPayload:\nNone"),
	Deactivated						UMETA(DisplayName = "Deactivated", ToolTip = "e.g. Actor was deactivated.\n\nPayload:\nNone"),
	ToggledActive					UMETA(DisplayName = "Toggled Active", ToolTip = "e.g. Active Actor was deactivated OR inactive Actor was activated.\n\nPayload:\nNone"),
	Started							UMETA(DisplayName = "Started", ToolTip = "e.g. Actor received a generic Start Command and started.\n\nPayload:\nNone"),
	Stopped							UMETA(DisplayName = "Stopped", ToolTip = "e.g. Actor stopped after a generic Stop Command.\n\nPayload:\nNone"),
	Paused							UMETA(DisplayName = "Paused", ToolTip = "e.g. Actor was paused after a generic Pause Command.\n\nPayload:\nNone"),
	Resumed							UMETA(DisplayName = "Resumed", ToolTip = "e.g. Actor was resumed after a generic Resume Command.\n\nPayload:\nNone"),
	Reset							UMETA(DisplayName = "Reset", ToolTip = "e.g. Actor was reset to some kind of original/previous state.\n\nPayload:\nNone"),
	Destroyed						UMETA(DisplayName = "Destroyed", ToolTip = "e.g. Actor destroyed itself (like despawning).\n\nPayload:\nNone"),
	Died							UMETA(DisplayName = "Died", ToolTip = "e.g. Actor was killed (like taking massive Damage).\n\nPayload:\nNone"),
	Revived							UMETA(DisplayName = "Revived", ToolTip = "e.g. Actor started living again after being killed (like receiving powerful revive magic).\n\nPayload:\nNone"),
	Opened							UMETA(DisplayName = "Opened", ToolTip = "e.g. Actor (Door, Chest, etc.) was opened.\n\nPayload:\nNone"),
	Closed							UMETA(DisplayName = "Closed", ToolTip = "e.g. Actor (Door, Chest, etc.) was closed.\n\nPayload:\nNone"),
	Locked							UMETA(DisplayName = "Locked", ToolTip = "e.g. Actor (Door, Chest, etc.) was locked.\n\nPayload:\nNone"),
	Unlocked						UMETA(DisplayName = "Unlocked", ToolTip = "e.g. Actor (Door, Chest, etc.) was unlocked.\n\nPayload:\nNone"),

	Damaged							UMETA(DisplayName = "Damaged", ToolTip = "e.g. NPC/Player/Object took Damage.\n\nPayload:\nAmount (Float)"),
	Healed							UMETA(DisplayName = "Healed", ToolTip = "e.g. NPC/Player/Object was healed (negative damage).\n\nPayload:\nAmount (Float)"),
	Repaired						UMETA(DisplayName = "Repaired", ToolTip = "e.g. Durability of an Object was repaired.\n\nPayload:\nAmount (Float)"),
	HoldingStyleSet					UMETA(DisplayName = "Holding Style Set", ToolTip = "e.g. How an Actor is holding something changed (likely how a Character is holding an Item/Weapon/Actor).\n\nPayload:\nHolding Style (String)"),
	TargetLocationSet				UMETA(DisplayName = "Target Location Set", ToolTip = "e.g. Aimed-at target Point changed.\n\nPayload:\nLocation (Vector)"),
	OriginLocationSet				UMETA(DisplayName = "Origin Location Set", ToolTip = "e.g. Where something starts changed.\n\nPayload:\nLocation (Vector)"),
	DroppedAt						UMETA(DisplayName = "Dropped At", ToolTip = "e.g. Actor was dropped at a specific Location/Rotation in the World.\n\nPayload:\nLocation (Vector)\nRotation (Rotator)"),

	PickedUpBy						UMETA(DisplayName = "Picked Up By", ToolTip = "e.g. This Actor was picked up by the referenced Actor.\n\nPayload:\nActor (Actor Object Reference)"),
	TransferredTo					UMETA(DisplayName = "Transferred To", ToolTip = "e.g. This Actor was transferred to target Actor (likely a Container).\n\nPayload:\nActor (Actor Object Reference)"),
	FollowStarted					UMETA(DisplayName = "Follow Started", ToolTip = "e.g. Target started following an Actor.\n\nPayload:\nActor (Actor Object Reference)"),

	// Used as hidden last entry of Enum for iteration purpose
	MAX UMETA(Hidden)
};