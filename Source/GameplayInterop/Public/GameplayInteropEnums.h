/*
Copyright © 2027 Arvur GmbH / Robin Hasenbach.
*/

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

UENUM(BlueprintType, DisplayName = "Unit Category", Category = "GameplayInterop|Units", meta = (Tooltip = "The category of a Measurement Unit"))
enum EGameplayInteropUnitsOfMeasurementType
{
	Other							UMETA(DisplayName = "Other"),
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

UENUM(BlueprintType, DisplayName = "Unit of Measurement", Category = "GameplayInterop|Units", meta = (Tooltip = "A Unit of Measurement for numeric values (Metric & SI Units only!)"))
enum EGameplayInteropUnitsOfMeasurement
{
	// Other
	Unspecified							UMETA(DisplayName = "Unspecified"),
	Percentage							UMETA(DisplayName = "Percentage (%)"),
	// Time
	Nanoseconds							UMETA(DisplayName = "Nanoseconds (ns)"),
	Microseconds						UMETA(DisplayName = "Microseconds (µs)"),
	Milliseconds						UMETA(DisplayName = "Milliseconds (ms)"),
	Seconds								UMETA(DisplayName = "Seconds (s)"),
	Minutes								UMETA(DisplayName = "Minutes (min)"),
	Hours								UMETA(DisplayName = "Hours (hr)"),
	Days								UMETA(DisplayName = "Days (d)"),
	Months								UMETA(DisplayName = "Months (mo)"),
	Years								UMETA(DisplayName = "Years (yr)"),
	// Distance & Length
	Micrometers							UMETA(DisplayName = "Micrometers (µm)"),
	Millimeters							UMETA(DisplayName = "Millimeters (mm)"),
	Centimeters							UMETA(DisplayName = "Centimeters (cm)"),
	Meters								UMETA(DisplayName = "Meters (m)"),
	Kilometers							UMETA(DisplayName = "Kilometers (km)"),
	// Velocity & Speed
	CentimetersPerSecond				UMETA(DisplayName = "Centimeters per Second (cm/s)"),
	MetersPerSecond						UMETA(DisplayName = "Meters per Second (m/s)"),
	KilometersPerSecond					UMETA(DisplayName = "Kilometers per Second (km/s)"),
	KilometersPerHour					UMETA(DisplayName = "Kilometers per Hour (km/h)"),
	// Temperature
	Celsius								UMETA(DisplayName = "Celsius (C)"),
	Kelvin								UMETA(DisplayName = "Kelvin (K)"),
	// Luminous Flux
	Lumens								UMETA(DisplayName = "Lumens (lm)"),
	// Luminous Intensity
	Candela								UMETA(DisplayName = "Candela (cd)"),
	// Illuminance
	Lux									UMETA(DisplayName = "Lux (lx)"),
	// Mass
	Micrograms							UMETA(DisplayName = "Micrograms (µg)"),
	Milligrams							UMETA(DisplayName = "Milligrams (mg)"),
	Grams								UMETA(DisplayName = "Grams (g)"),
	Kilograms							UMETA(DisplayName = "Kilograms (kg)"),
	MetricTons							UMETA(DisplayName = "Metric Tons (t)"),
	// Digital Information
	ByteUnit							UMETA(DisplayName = "Byte (B)"),
	Kilobyte							UMETA(DisplayName = "Kilobyte (kB)"),
	Megabyte							UMETA(DisplayName = "Megabyte (MB)"),
	Gigabyte							UMETA(DisplayName = "Gigabyte (GB)"),
	Terabyte							UMETA(DisplayName = "Terabyte (TB)"),
	// Frequency
	Hertz								UMETA(DisplayName = "Hertz (Hz)"),
	Kilohertz							UMETA(DisplayName = "Kilohertz (kHz)"),
	Megahertz							UMETA(DisplayName = "Megahertz (MHz)"),
	Gigahertz							UMETA(DisplayName = "Gigahertz (GHz)"),
	RevolutionsPerMinute				UMETA(DisplayName = "Revolutions per Minute (rpm)"),
	// Angles
	Degrees								UMETA(DisplayName = "Degrees (°, deg)"),
	Radians								UMETA(DisplayName = "Radians (rad)"),
	// Angular Velocity
	DegreesPerSecond					UMETA(DisplayName = "Degrees per Second (deg/s)"),
	RadiansPerSecond					UMETA(DisplayName = "Radians per Second (rad/s)"),
	// Pressure
	Pascals								UMETA(DisplayName = "Pascals (Pa)"),
	KiloPascals							UMETA(DisplayName = "Kilo Pascals (KPa)"),
	MegaPascals							UMETA(DisplayName = "Mega Pascals (MPa)"),
	GigaPascals							UMETA(DisplayName = "Giga Pascals (GPa)"),
	// Electrical Current
	Milliamperes						UMETA(DisplayName = "Milliamperes (mA)"),
	Amperes								UMETA(DisplayName = "Amperes (A)"),
	// Electrical Voltage
	Millivolts							UMETA(DisplayName = "Millivolts (mV)"),
	Volts								UMETA(DisplayName = "Volts (V)"),
	// Electrical Resistance
	Ohms								UMETA(DisplayName = "Ohms (Ohm)"),
	Kiloohms							UMETA(DisplayName = "Kiloohms (kOhm)"),
	// Electrical Power
	Watts								UMETA(DisplayName = "Watts (W)"),
	Kilowatts							UMETA(DisplayName = "Kilowatts (kW)"),
	Megawatts							UMETA(DisplayName = "Megawatts (MW)"),
	Gigawatts							UMETA(DisplayName = "Gigawatts (GW)"),
	// Electrical Charge
	Coloumb								UMETA(DisplayName = "Coloumbs (C)"),
	// Electrical Energy
	Joules								UMETA(DisplayName = "Joules (J)"),
	// Electrical Power Consumption
	KilowattsPerHour					UMETA(DisplayName = "Kilowatt-hour (kWh)"),
	// Density
	GramsPerCubicCentimeter				UMETA(DisplayName = "Grams per Cubic Centimeter (g/cm³)"),
	GramsPerCubicMeter					UMETA(DisplayName = "Grams per Cubic Meter (g/m³)"),
	KilogramsPerCubicCentimeter			UMETA(DisplayName = "Kilograms per Cubic Centimeter (kg/cm³)"),
	KilogramsPerCubicMeter				UMETA(DisplayName = "Kilograms per Cubic Meter (kg/m³)"),
	// Acceleration
	CentimetersPerSecondSquared			UMETA(DisplayName = "Centimeters per Second Squared (cm/s²)"),
	MetersPerSecondSquared				UMETA(DisplayName = "Meters per Second Squared (m/s²)"),
	// Luminance
	CandelaPerMeterSquared				UMETA(DisplayName = "Candela per Meter Squared (cd/m²)"),
};

UENUM(BlueprintType, DisplayName = "Boolean Type", Category = "GameplayInterop|Units", meta = (Tooltip = "The Type of Boolean (Displayed Texts, Meaning)"))
enum EGameplayInteropBooleanType
{
	TrueFalse			UMETA(DisplayName = "True / False"),
	OnOff				UMETA(DisplayName = "On / Off"),
	YesNo				UMETA(DisplayName = "Yes / No"),
	OneZero				UMETA(DisplayName = "1 / 0"),
	PositiveNegative	UMETA(DisplayName = "Positive / Negative"),
};

UENUM(BlueprintType, DisplayName = "Common Actions", Category = "GameplayInterop|Common", meta = (Tooltip = "Frequently used Actions Actors send to other Actors."))
enum class EGameplayInteropCommonActions : uint8
{
	// Interaction

	/** e.g. Interact with Actor, Start Shooting a Gun */
	PrimaryInteraction				UMETA(DisplayName = "Primary Interaction"),

	/** e.g. Cancel Interaction with Actor, Stop Shooting a Gun */
	StopPrimaryInteraction			UMETA(DisplayName = "Stop Primary Interaction"),

	/** e.g. Second Type of Interaction with Actor, Start Aim Ironsight */
	SecondaryInteraction			UMETA(DisplayName = "Secondary Interaction"),

	/** e.g. Cancel Second Type of Interaction with Actor, Stop Aim Ironsight */
	StopSecondaryInteraction		UMETA(DisplayName = "Stop Secondary Interaction"),

	/** e.g. Start Weapon/Tool/Actor extra Interaction */
	SpecialInteraction				UMETA(DisplayName = "Special Interaction"),

	/** e.g. Stop Weapon/Tool/Actor extra Interaction */
	StopSpecialInteraction			UMETA(DisplayName = "Stop Special Interaction"),

	/** e.g. Start Reloading Weapon/Actor */
	Reload							UMETA(DisplayName = "Reload"),

	/** e.g. Cancel Reloading Weapon/Actor */
	CancelReload					UMETA(DisplayName = "Cancel Reload"),

	/** e.g. Start Charging a Weapon/Actor */
	Charge							UMETA(DisplayName = "Charge"),

	/** e.g. Stop Charging a Weapon/Actor */
	StopCharging					UMETA(DisplayName = "Stop Charging"),

	// Inventory / Ownership / Equipment

	/** e.g. Pickup Actor in World (likely to go to some kind of Inventory) */
	Pickup							UMETA(DisplayName = "Pickup"),

	/** e.g. Grab Actor in World by putting some kind of physics constraint to it */
	Grab							UMETA(DisplayName = "Grab"),

	/** e.g. Let go of grabbed Actor, so some kind of ending a physics constraint */
	LetGo							UMETA(DisplayName = "Let Go"),

	/** e.g. Attach Actor to Player (Similar to Grab, but not physically) */
	Attach							UMETA(DisplayName = "Attach"),

	/** e.g. Detach Actor from Player (Similar to Let Go, but not physically) */
	Detach							UMETA(DisplayName = "Detach"),
	
	/** e.g. Consume Actor (like a Health Potion, Ammo, etc.) */
	Consume							UMETA(DisplayName = "Consume"),
	
	/** e.g. Equip to Character (like wielding a Weapon or putting on armor) */
	Equip							UMETA(DisplayName = "Equip"),
	
	/** e.g. Unequip from Character or store something (likely to go to some kind of Inventory or holstering a weapon) */
	Store							UMETA(DisplayName = "Store"),

	// Movement / Navigation / Control

	/** e.g. Move Character / Actor Up */
	Up								UMETA(DisplayName = "Up"),

	/** e.g. Move Character / Actor Down */
	Down							UMETA(DisplayName = "Down"),

	/** e.g. Move Character / Actor Left */
	Left							UMETA(DisplayName = "Left"),

	/** e.g. Move Character / Actor Right */
	Right							UMETA(DisplayName = "Right"),

	/** e.g. Rotate Character / Actor Clockwise */
	RotateClockwise					UMETA(DisplayName = "Rotate Clockwise"),

	/** e.g. Rotate Character / Actor Counterclockwise */
	RotateCounterclockwise			UMETA(DisplayName = "Rotate Counterclockwise"),

	/** e.g. Start controlling a Vehicle / Mount */
	Mount							UMETA(DisplayName = "Mount"),

	/** e.g. Stop controlling a Vehicle / Mount */
	Dismount						UMETA(DisplayName = "Dismount"),

	/** e.g. Enter a Building / Structure */
	Enter							UMETA(DisplayName = "Enter"),

	/** e.g. Leave a Building / Structure */
	Exit							UMETA(DisplayName = "Exit"),

	/** e.g. Make Target stop following an Actor */
	StopFollow						UMETA(DisplayName = "Stop Follow"),

	// Gameplay

	/** e.g. Turn an Actor on (Turning on device) */
	Enable							UMETA(DisplayName = "Enable"),

	/** e.g. Turn an Actor off (Turning off device) */
	Disable							UMETA(DisplayName = "Disable"),

	/** e.g. Turn an enabled Actor off OR a disabled Object on */
	Toggle							UMETA(DisplayName = "Toggle"),

	/** e.g. Activate an Actor */
	Activate						UMETA(DisplayName = "Activate"),

	/** e.g. Deactivate an Actor */
	Deactivate						UMETA(DisplayName = "Deactivate"),

	/** e.g. Deactive an active Actor OR Activate an inactive Actor */
	ToggleActive					UMETA(DisplayName = "Toggle Active"),
	
	/** e.g. Generic Start Command for an Actor */
	Start							UMETA(DisplayName = "Start"),

	/** e.g. Generic Stop Command for an Actor */
	Stop							UMETA(DisplayName = "Stop"),
	
	/** e.g. Generic Pause Command for an Actor */
	Pause							UMETA(DisplayName = "Pause"),

	/** e.g. Generic Resume Command for an Actor */
	Resume							UMETA(DisplayName = "Resume"),

	/** e.g. Reset an Actor to some kind of original/previous state */
	Reset							UMETA(DisplayName = "Reset"),

	/** e.g. Tell Actor to Destroy itself (like despawning) */
	Destroy							UMETA(DisplayName = "Destroy"),

	/** e.g. Tell Actor to be killed (like taking massive Damage) */
	Kill							UMETA(DisplayName = "Kill"),

	/** e.g. Tell Actor to start living again after being killed (like receiving powerful revive magic) */
	Revive							UMETA(DisplayName = "Revive"),
	
	/** e.g. Open an Actor (Door, Chest, etc.)) */
	Open							UMETA(DisplayName = "Open"),

	/** e.g. Close an Actor (Door, Chest, etc.) */
	Close							UMETA(DisplayName = "Close"),
	
	/** e.g. Lock an Actor (Door, Chest, etc.) */
	Lock							UMETA(DisplayName = "Lock"),

	/** e.g. Unlock an Actor (Door, Chest, etc.) */
	Unlock							UMETA(DisplayName = "Unlock"),

	/** Used as hidden last entry of Enum for iteration purpose */
	MAX UMETA(Hidden)
};

UENUM(BlueprintType, DisplayName = "Common Actions (Float)", Category = "GameplayInterop|Common", meta = (Tooltip = "Frequently used Actions with a Float-Input Actors send to other Actors."))
enum class EGameplayInteropCommonActionsFloat : uint8
{
	// Gameplay

	/** e.g. Deal Damage to NPC/Player/Object */
	Damage							UMETA(DisplayName = "Damage"),

	/** e.g. Heal NPC/Player/Object (negative damage) */
	Heal							UMETA(DisplayName = "Heal"),

	/** e.g. Repair durability of an Object */
	Repair							UMETA(DisplayName = "Repair"),

	/** Used as hidden last entry of Enum for iteration purpose */
	MAX UMETA(Hidden)
};

UENUM(BlueprintType, DisplayName = "Common Actions (String)", Category = "GameplayInterop|Common", meta = (Tooltip = "Frequently used Actions with a String-Input Actors send to other Actors."))
enum class EGameplayInteropCommonActionsString : uint8
{
	// Gameplay

	/** e.g. Sets how an Actor is holding something (likely how a Character is holding an Item/Weapon/Actor) */
	SetHoldingStyle				UMETA(DisplayName = "Set Holding Style"),

	/** Used as hidden last entry of Enum for iteration purpose */
	MAX UMETA(Hidden)
};

UENUM(BlueprintType, DisplayName = "Common Data (Vector)", Category = "GameplayInterop|Common", meta = (Tooltip = "Common Data (Vector) often send from one Actor to another"))
enum class EGameplayInteropCommonDataVector : uint8
{
	/** e.g. Aim at a target Point */
	SetTargetLocation				UMETA(DisplayName = "Set Target Location"),

	/** e.g. Set where something starts */
	SetOriginLocation				UMETA(DisplayName = "Set Origin Location"),

	/** Used as hidden last entry of Enum for iteration purpose */
	MAX UMETA(Hidden)
};

UENUM(BlueprintType, DisplayName = "Common Data (Transform)", Category = "GameplayInterop|Common", meta = (Tooltip = "Common Data (Vector) often send from one Actor to another"))
enum class EGameplayInteropCommonDataTransform : uint8
{
	/** e.g. Drop an Actor at a specific Location/Rotation in the World */
	DropAtTransform					UMETA(DisplayName = "Drop at Transform"),

	/** Used as hidden last entry of Enum for iteration purpose */
	MAX UMETA(Hidden)
};

UENUM(BlueprintType, DisplayName = "Common Data (Actor Object Reference)", Category = "GameplayInterop|Common", meta = (Tooltip = "Common Data (Actor Object Reference) often send from one Actor to another"))
enum class EGameplayInteropCommonDataActorObjectReference : uint8
{
	// Inventory / Ownership / Equipment

	/** e.g. This Actor is picked up by the referenced Actor */
	PickedUp						UMETA(DisplayName = "Picked Up"),

	/** e.g. Transfer this Actor to target Actor (likely a Container) */
	TransferTo						UMETA(DisplayName = "Transfer To"),

	// Movement / Control

	/** e.g. Make Target follow an Actor */
	StartFollow						UMETA(DisplayName = "Start Follow"),

	/** Used as hidden last entry of Enum for iteration purpose */
	MAX UMETA(Hidden)
};