//	Copyright © 2027 Robin Hasenbach
//	SPDX-License-Identifier: Apache-2.0
//
//=============================================================================
//	PLUGIN:		GameplayInterop
//	MODULE:		GameplayInterop
//	FILE:		PropertiesComponent.cpp
//
//	DESCRIPTION:
//	Implements runtime Property storage and management, including
//	retrieval, modification, removal, and replication of Actor Properties.
//=============================================================================

#include "PropertiesSystem/PropertiesComponent.h"
#include "PropertiesConfigSystem/PropertiesConfigComponent.h"
#include "Engine/Texture2D.h"
#include "Materials/MaterialInterface.h"
#include "Engine/StaticMesh.h"
#include "Engine/SkeletalMesh.h"
#include "Sound/SoundBase.h"
#include "NiagaraSystem.h"

UPropertiesComponent::UPropertiesComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	PrimaryComponentTick.bTickEvenWhenPaused = false;
	PrimaryComponentTick.bStartWithTickEnabled = false;
	SetIsReplicatedByDefault(true);
	SetAutoActivate(true);
	bWantsInitializeComponent = true;
}

void UPropertiesComponent::InitializeComponent()
{
	Super::InitializeComponent();

	AActor* Owner = GetOwner();
	if (IsValid(Owner) && Owner->HasAuthority())
	{
		OnConfigInitialized_Server.AddDynamic(this, &UPropertiesComponent::HandleConfigInitializedOnServer);
	}
}

void UPropertiesComponent::BeginPlay()
{
	Super::BeginPlay();
}

void UPropertiesComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(UPropertiesComponent, Properties_Bool);
	DOREPLIFETIME(UPropertiesComponent, Properties_Byte);
	DOREPLIFETIME(UPropertiesComponent, Properties_Integer);
	DOREPLIFETIME(UPropertiesComponent, Properties_Integer64);
	DOREPLIFETIME(UPropertiesComponent, Properties_Float);
	DOREPLIFETIME(UPropertiesComponent, Properties_String);
	DOREPLIFETIME(UPropertiesComponent, Properties_Vector);
	DOREPLIFETIME(UPropertiesComponent, Properties_Rotator);
	DOREPLIFETIME(UPropertiesComponent, Properties_Transform);
	DOREPLIFETIME(UPropertiesComponent, Properties_Vector2D);
	DOREPLIFETIME(UPropertiesComponent, Properties_LinearColor);
	DOREPLIFETIME(UPropertiesComponent, Properties_ActorObjectReference);
	DOREPLIFETIME(UPropertiesComponent, Properties_ActorClassReference);
	DOREPLIFETIME(UPropertiesComponent, Properties_ObjectReference);
	DOREPLIFETIME(UPropertiesComponent, Properties_ObjectClassReference);
	DOREPLIFETIME(UPropertiesComponent, Properties_ActorComponentObjectReference);
	DOREPLIFETIME(UPropertiesComponent, Properties_ActorComponentClassReference);
	DOREPLIFETIME(UPropertiesComponent, Properties_Texture2DReference);
	DOREPLIFETIME(UPropertiesComponent, Properties_MaterialReference);
	DOREPLIFETIME(UPropertiesComponent, Properties_StaticMeshReference);
	DOREPLIFETIME(UPropertiesComponent, Properties_SkeletalMeshReference);
	DOREPLIFETIME(UPropertiesComponent, Properties_SoundReference);
	DOREPLIFETIME(UPropertiesComponent, Properties_NiagaraSystemReference);
}

void UPropertiesComponent::CallOnConfigInitializedMulticast_Implementation()
{
	OnConfigInitialized_Multicast.Broadcast();
}

void UPropertiesComponent::HandleConfigInitializedOnServer()
{
	AActor* Owner = GetOwner();
	if (IsValid(Owner) && Owner->HasAuthority())
	{
		CallOnConfigInitializedMulticast();
	}
}

bool UPropertiesComponent::IsPropertyReadOnly(FName Name, EGameplayInteropDataType DataType, bool IsArray) const
{
	if (Name.IsNone())
	{
		return false;
	}

	const AActor* Owner = GetOwner();
	if (!IsValid(Owner))
	{
		return false;
	}

	const UPropertiesConfigComponent* ConfigComponent = Owner->FindComponentByClass<UPropertiesConfigComponent>();
	if (!IsValid(ConfigComponent))
	{
		return false;
	}

	switch (DataType)
	{
	case EGameplayInteropDataType::Boolean:
	{
		if (const FPropertyConfig_Bool* Found = ConfigComponent->Configs_Bool.Find(Name))
		{
			return Found->Info.IsReadOnly;
		}
		return false;
	}
	case EGameplayInteropDataType::Byte:
	{
		if (const FPropertyConfig_Byte* Found = ConfigComponent->Configs_Byte.Find(Name))
		{
			return Found->Info.IsReadOnly;
		}
		return false;
	}
	case EGameplayInteropDataType::Integer:
	{
		if (const FPropertyConfig_Integer* Found = ConfigComponent->Configs_Integer.Find(Name))
		{
			return Found->Info.IsReadOnly;
		}
		return false;
	}
	case EGameplayInteropDataType::Integer64:
	{
		if (const FPropertyConfig_Integer64* Found = ConfigComponent->Configs_Integer64.Find(Name))
		{
			return Found->Info.IsReadOnly;
		}
		return false;
	}
	case EGameplayInteropDataType::Float:
	{
		if (const FPropertyConfig_Float* Found = ConfigComponent->Configs_Float.Find(Name))
		{
			return Found->Info.IsReadOnly;
		}
		return false;
	}
	case EGameplayInteropDataType::String:
	{
		if (const FPropertyConfig_String* Found = ConfigComponent->Configs_String.Find(Name))
		{
			return Found->Info.IsReadOnly;
		}
		return false;
	}
	case EGameplayInteropDataType::Vector:
	{
		if (const FPropertyConfig_Vector* Found = ConfigComponent->Configs_Vector.Find(Name))
		{
			return Found->Info.IsReadOnly;
		}
		return false;
	}
	case EGameplayInteropDataType::Rotator:
	{
		if (const FPropertyConfig_Rotator* Found = ConfigComponent->Configs_Rotator.Find(Name))
		{
			return Found->Info.IsReadOnly;
		}
		return false;
	}
	case EGameplayInteropDataType::Transform:
	{
		if (const FPropertyConfig_Transform* Found = ConfigComponent->Configs_Transform.Find(Name))
		{
			return Found->Info.IsReadOnly;
		}
		return false;
	}
	case EGameplayInteropDataType::Vector2D:
	{
		if (const FPropertyConfig_Vector2D* Found = ConfigComponent->Configs_Vector2D.Find(Name))
		{
			return Found->Info.IsReadOnly;
		}
		return false;
	}
	case EGameplayInteropDataType::LinearColor:
	{
		if (const FPropertyConfig_LinearColor* Found = ConfigComponent->Configs_LinearColor.Find(Name))
		{
			return Found->Info.IsReadOnly;
		}
		return false;
	}
	case EGameplayInteropDataType::ActorObjectReference:
	{
		if (const FPropertyConfig_ActorObjectReference* Found = ConfigComponent->Configs_ActorObjectReference.Find(Name))
		{
			return Found->Info.IsReadOnly;
		}
		return false;
	}
	case EGameplayInteropDataType::ActorClassReference:
	{
		if (const FPropertyConfig_ActorClassReference* Found = ConfigComponent->Configs_ActorClassReference.Find(Name))
		{
			return Found->Info.IsReadOnly;
		}
		return false;
	}
	case EGameplayInteropDataType::ObjectClassReference:
	{
		if (const FPropertyConfig_ObjectClassReference* Found = ConfigComponent->Configs_ObjectClassReference.Find(Name))
		{
			return Found->Info.IsReadOnly;
		}
		return false;
	}
	case EGameplayInteropDataType::ActorComponentClassReference:
	{
		if (const FPropertyConfig_ActorComponentClassReference* Found = ConfigComponent->Configs_ActorComponentClassReference.Find(Name))
		{
			return Found->Info.IsReadOnly;
		}
		return false;
	}
	case EGameplayInteropDataType::Texture2DReference:
	{
		if (const FPropertyConfig_Texture2DReference* Found = ConfigComponent->Configs_Texture2DReference.Find(Name))
		{
			return Found->Info.IsReadOnly;
		}
		return false;
	}
	case EGameplayInteropDataType::MaterialReference:
	{
		if (const FPropertyConfig_MaterialReference* Found = ConfigComponent->Configs_MaterialReference.Find(Name))
		{
			return Found->Info.IsReadOnly;
		}
		return false;
	}
	case EGameplayInteropDataType::StaticMeshReference:
	{
		if (const FPropertyConfig_StaticMeshReference* Found = ConfigComponent->Configs_StaticMeshReference.Find(Name))
		{
			return Found->Info.IsReadOnly;
		}
		return false;
	}
	case EGameplayInteropDataType::SkeletalMeshReference:
	{
		if (const FPropertyConfig_SkeletalMeshReference* Found = ConfigComponent->Configs_SkeletalMeshReference.Find(Name))
		{
			return Found->Info.IsReadOnly;
		}
		return false;
	}
	case EGameplayInteropDataType::SoundReference:
	{
		if (const FPropertyConfig_SoundReference* Found = ConfigComponent->Configs_SoundReference.Find(Name))
		{
			return Found->Info.IsReadOnly;
		}
		return false;
	}
	case EGameplayInteropDataType::NiagaraSystemReference:
	{
		if (const FPropertyConfig_NiagaraSystemReference* Found = ConfigComponent->Configs_NiagaraSystemReference.Find(Name))
		{
			return Found->Info.IsReadOnly;
		}
		return false;
	}
	default: return false;
	}
}

bool UPropertiesComponent::HasAnyProperties() const
{
	return !(
		Properties_Bool.IsEmpty() &&
		Properties_Byte.IsEmpty() &&
		Properties_Integer.IsEmpty() &&
		Properties_Integer64.IsEmpty() &&
		Properties_Float.IsEmpty() &&
		Properties_String.IsEmpty() &&
		Properties_Vector.IsEmpty() &&
		Properties_Rotator.IsEmpty() &&
		Properties_Transform.IsEmpty() &&
		Properties_Vector2D.IsEmpty() &&
		Properties_LinearColor.IsEmpty() &&
		Properties_ActorObjectReference.IsEmpty() &&
		Properties_ActorClassReference.IsEmpty() &&
		Properties_ObjectReference.IsEmpty() &&
		Properties_ObjectClassReference.IsEmpty() &&
		Properties_ActorComponentObjectReference.IsEmpty() &&
		Properties_ActorComponentClassReference.IsEmpty() &&
		Properties_Texture2DReference.IsEmpty() &&
		Properties_MaterialReference.IsEmpty() &&
		Properties_StaticMeshReference.IsEmpty() &&
		Properties_SkeletalMeshReference.IsEmpty() &&
		Properties_SoundReference.IsEmpty() &&
		Properties_NiagaraSystemReference.IsEmpty()
		);
}

// Bool
int32 UPropertiesComponent::GetBoolIndex(FName Name) const
{
	for (int32 i = 0; i < Properties_Bool.Num(); ++i)
	{
		if (Properties_Bool[i].Name == Name)
		{
			return i;
		}
	}
	return INDEX_NONE;
}

void UPropertiesComponent::GetBool(FName Name, bool& Exists, bool& Value)
{
	const int32 Index = GetBoolIndex(Name);
	Exists = Index != INDEX_NONE;
	Value = ((Index != INDEX_NONE && Properties_Bool[Index].Values.Num() > 0) ? Properties_Bool[Index].Values[0] : false);
}

void UPropertiesComponent::SetBool_Implementation(FName Name, bool Value)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Boolean, false))
	{
		return;
	}

	const int32 Index = GetBoolIndex(Name);
	const bool Old = ((Index != INDEX_NONE && Properties_Bool[Index].Values.Num() > 0) ? Properties_Bool[Index].Values[0] : false);

	if (Index != INDEX_NONE)
	{
		Properties_Bool[Index] = FProperty_Bool(Name, Value);
	}
	else
	{
		Properties_Bool.Add(FProperty_Bool(Name, Value));
	}

	OnPropertySetOrClear_Bool.Broadcast(Name, Value, Old, true);
}

void UPropertiesComponent::ClearBool_Implementation(FName Name)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Boolean, false))
	{
		return;
	}

	const int32 Index = GetBoolIndex(Name);
	if (Index == INDEX_NONE)
		return;

	const bool Old = ((Index != INDEX_NONE && Properties_Bool[Index].Values.Num() > 0) ? Properties_Bool[Index].Values[0] : false);
	Properties_Bool.RemoveAt(Index);
	OnPropertySetOrClear_Bool.Broadcast(Name, false, Old, false);
}

// Bool Array
int32 UPropertiesComponent::GetBoolArrayIndex(FName Name) const
{
	return GetBoolIndex(Name);
}

void UPropertiesComponent::GetBoolArray(FName Name, bool& Exists, TArray<bool>& Values)
{
	const int32 Index = GetBoolArrayIndex(Name);
	Exists = Index != INDEX_NONE;
	Values = Exists ? Properties_Bool[Index].Values : TArray<bool>();
}

void UPropertiesComponent::SetBoolArray_Implementation(FName Name, const TArray<bool>& Values)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Boolean, true))
	{
		return;
	}

	const int32 Index = GetBoolArrayIndex(Name);
	TArray<bool> Old;

	if (Index != INDEX_NONE)
	{
		Old = Properties_Bool[Index].Values;
		Properties_Bool[Index] = FProperty_Bool(Name, Values);
	}
	else
	{
		Properties_Bool.Add(FProperty_Bool(Name, Values));
	}

	OnPropertySetOrClear_BoolArray.Broadcast(Name, Values, Old, true);
}

void UPropertiesComponent::ClearBoolArray_Implementation(FName Name)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Boolean, true))
	{
		return;
	}

	const int32 Index = GetBoolArrayIndex(Name);
	if (Index == INDEX_NONE)
	{
		return;
	}

	const TArray<bool> Old = Properties_Bool[Index].Values;
	Properties_Bool.RemoveAt(Index);
	OnPropertySetOrClear_BoolArray.Broadcast(Name, TArray<bool>(), Old, false);
}

// Byte
int32 UPropertiesComponent::GetByteIndex(FName Name) const
{
	for (int32 i = 0; i < Properties_Byte.Num(); ++i)
	{
		if (Properties_Byte[i].Name == Name)
		{
			return i;
		}
	}
	return INDEX_NONE;
}

void UPropertiesComponent::GetByte(FName Name, bool& Exists, uint8& Value)
{
	const int32 Index = GetByteIndex(Name);
	Exists = Index != INDEX_NONE;
	Value = ((Index != INDEX_NONE && Properties_Byte[Index].Values.Num() > 0) ? Properties_Byte[Index].Values[0] : static_cast<uint8>(0));
}

void UPropertiesComponent::SetByte_Implementation(FName Name, uint8 Value)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Byte, false))
	{
		return;
	}
	const int32 Index = GetByteIndex(Name);
	const uint8 Old = ((Index != INDEX_NONE && Properties_Byte[Index].Values.Num() > 0) ? Properties_Byte[Index].Values[0] : static_cast<uint8>(0));
	if (Index != INDEX_NONE)
	{
		Properties_Byte[Index] = FProperty_Byte(Name, Value);
	}
	else
	{
		Properties_Byte.Add(FProperty_Byte(Name, Value));
	}
	OnPropertySetOrClear_Byte.Broadcast(Name, Value, Old, true);
}

void UPropertiesComponent::ClearByte_Implementation(FName Name)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Byte, false))
	{
		return;
	}
	const int32 Index = GetByteIndex(Name);
	if (Index == INDEX_NONE)
	{
		return;
	}
	const uint8 Old = ((Index != INDEX_NONE && Properties_Byte[Index].Values.Num() > 0) ? Properties_Byte[Index].Values[0] : static_cast<uint8>(0));
	Properties_Byte.RemoveAt(Index);
	OnPropertySetOrClear_Byte.Broadcast(Name, 0, Old, false);
}

int32 UPropertiesComponent::GetByteArrayIndex(FName Name) const
{
	return GetByteIndex(Name);
}

void UPropertiesComponent::GetByteArray(FName Name, bool& Exists, TArray<uint8>& Values)
{
	const int32 Index = GetByteArrayIndex(Name);
	Exists = Index != INDEX_NONE;
	Values = Exists ? Properties_Byte[Index].Values : TArray<uint8>();
}

void UPropertiesComponent::SetByteArray_Implementation(FName Name, const TArray<uint8>& Values)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Byte, true))
	{
		return;
	}
	const int32 Index = GetByteArrayIndex(Name);
	TArray<uint8> Old;
	if (Index != INDEX_NONE)
	{
		Old = Properties_Byte[Index].Values;
		Properties_Byte[Index] = FProperty_Byte(Name, Values);
	}
	else
	{
		Properties_Byte.Add(FProperty_Byte(Name, Values));
	}
	OnPropertySetOrClear_ByteArray.Broadcast(Name, Values, Old, true);
}

void UPropertiesComponent::ClearByteArray_Implementation(FName Name)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Byte, true))
	{
		return;
	}
	const int32 Index = GetByteArrayIndex(Name);
	if (Index == INDEX_NONE)
	{
		return;
	}
	const TArray<uint8> Old = Properties_Byte[Index].Values;
	Properties_Byte.RemoveAt(Index);
	OnPropertySetOrClear_ByteArray.Broadcast(Name, TArray<uint8>(), Old, false);
}

// Integer
int32 UPropertiesComponent::GetIntegerIndex(FName Name) const
{
	for (int32 i = 0; i < Properties_Integer.Num(); ++i)
	{
		if (Properties_Integer[i].Name == Name)
		{
			return i;
		}
	}
	return INDEX_NONE;
}

void UPropertiesComponent::GetInteger(FName Name, bool& Exists, int32& Value)
{
	const int32 Index = GetIntegerIndex(Name);
	Exists = Index != INDEX_NONE;
	Value = ((Index != INDEX_NONE && Properties_Integer[Index].Values.Num() > 0) ? Properties_Integer[Index].Values[0] : 0);
}

void UPropertiesComponent::SetInteger_Implementation(FName Name, int32 Value)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Integer, false))
	{
		return;
	}
	const int32 Index = GetIntegerIndex(Name);
	const int32 Old = ((Index != INDEX_NONE && Properties_Integer[Index].Values.Num() > 0) ? Properties_Integer[Index].Values[0] : 0);
	if (Index != INDEX_NONE)
	{
		Properties_Integer[Index] = FProperty_Integer(Name, Value);
	}
	else
	{
		Properties_Integer.Add(FProperty_Integer(Name, Value));
	}
	OnPropertySetOrClear_Integer.Broadcast(Name, Value, Old, true);
}

void UPropertiesComponent::ClearInteger_Implementation(FName Name)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Integer, false))
	{
		return;
	}
	const int32 Index = GetIntegerIndex(Name);
	if (Index == INDEX_NONE)
	{
		return;
	}
	const int32 Old = ((Index != INDEX_NONE && Properties_Integer[Index].Values.Num() > 0) ? Properties_Integer[Index].Values[0] : 0);
	Properties_Integer.RemoveAt(Index);
	OnPropertySetOrClear_Integer.Broadcast(Name, 0, Old, false);
}

int32 UPropertiesComponent::GetIntegerArrayIndex(FName Name) const
{
	return GetIntegerIndex(Name);
}

void UPropertiesComponent::GetIntegerArray(FName Name, bool& Exists, TArray<int32>& Values)
{
	const int32 Index = GetIntegerArrayIndex(Name);
	Exists = Index != INDEX_NONE;
	Values = Exists ? Properties_Integer[Index].Values : TArray<int32>();
}

void UPropertiesComponent::SetIntegerArray_Implementation(FName Name, const TArray<int32>& Values)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Integer, true))
	{
		return;
	}
	const int32 Index = GetIntegerArrayIndex(Name);
	TArray<int32> Old;
	if (Index != INDEX_NONE)
	{
		Old = Properties_Integer[Index].Values;
		Properties_Integer[Index] = FProperty_Integer(Name, Values);
	}
	else
	{
		Properties_Integer.Add(FProperty_Integer(Name, Values));
	}
	OnPropertySetOrClear_IntegerArray.Broadcast(Name, Values, Old, true);
}

void UPropertiesComponent::ClearIntegerArray_Implementation(FName Name)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Integer, true))
	{
		return;
	}
	const int32 Index = GetIntegerArrayIndex(Name);
	if (Index == INDEX_NONE)
	{
		return;
	}
	const TArray<int32> Old = Properties_Integer[Index].Values;
	Properties_Integer.RemoveAt(Index);
	OnPropertySetOrClear_IntegerArray.Broadcast(Name, TArray<int32>(), Old, false);
}

// Integer64
int32 UPropertiesComponent::GetInteger64Index(FName Name) const
{
	for (int32 i = 0; i < Properties_Integer64.Num(); ++i)
	{
		if (Properties_Integer64[i].Name == Name)
		{
			return i;
		}
	}
	return INDEX_NONE;
}

void UPropertiesComponent::GetInteger64(FName Name, bool& Exists, int64& Value)
{
	const int32 Index = GetInteger64Index(Name);
	Exists = Index != INDEX_NONE;
	Value = ((Index != INDEX_NONE && Properties_Integer64[Index].Values.Num() > 0) ? Properties_Integer64[Index].Values[0] : static_cast<int64>(0));
}

void UPropertiesComponent::SetInteger64_Implementation(FName Name, int64 Value)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Integer64, false))
	{
		return;
	}
	const int32 Index = GetInteger64Index(Name);
	const int64 Old = ((Index != INDEX_NONE && Properties_Integer64[Index].Values.Num() > 0) ? Properties_Integer64[Index].Values[0] : static_cast<int64>(0));
	if (Index != INDEX_NONE)
	{
		Properties_Integer64[Index] = FProperty_Integer64(Name, Value);
	}
	else
	{
		Properties_Integer64.Add(FProperty_Integer64(Name, Value));
	}
	OnPropertySetOrClear_Integer64.Broadcast(Name, Value, Old, true);
}

void UPropertiesComponent::ClearInteger64_Implementation(FName Name)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Integer64, false))
	{
		return;
	}
	const int32 Index = GetInteger64Index(Name);
	if (Index == INDEX_NONE)
	{
		return;
	}
	const int64 Old = ((Index != INDEX_NONE && Properties_Integer64[Index].Values.Num() > 0) ? Properties_Integer64[Index].Values[0] : static_cast<int64>(0));
	Properties_Integer64.RemoveAt(Index);
	OnPropertySetOrClear_Integer64.Broadcast(Name, 0, Old, false);
}

int32 UPropertiesComponent::GetInteger64ArrayIndex(FName Name) const
{
	return GetInteger64Index(Name);
}

void UPropertiesComponent::GetInteger64Array(FName Name, bool& Exists, TArray<int64>& Values)
{
	const int32 Index = GetInteger64ArrayIndex(Name);
	Exists = Index != INDEX_NONE;
	Values = Exists ? Properties_Integer64[Index].Values : TArray<int64>();
}

void UPropertiesComponent::SetInteger64Array_Implementation(FName Name, const TArray<int64>& Values)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Integer64, true))
	{
		return;
	}
	const int32 Index = GetInteger64ArrayIndex(Name);
	TArray<int64> Old;
	if (Index != INDEX_NONE)
	{
		Old = Properties_Integer64[Index].Values;
		Properties_Integer64[Index] = FProperty_Integer64(Name, Values);
	}
	else
	{
		Properties_Integer64.Add(FProperty_Integer64(Name, Values));
	}
	OnPropertySetOrClear_Integer64Array.Broadcast(Name, Values, Old, true);
}

void UPropertiesComponent::ClearInteger64Array_Implementation(FName Name)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Integer64, true))
	{
		return;
	}
	const int32 Index = GetInteger64ArrayIndex(Name);
	if (Index == INDEX_NONE)
	{
		return;
	}
	const TArray<int64> Old = Properties_Integer64[Index].Values;
	Properties_Integer64.RemoveAt(Index);
	OnPropertySetOrClear_Integer64Array.Broadcast(Name, TArray<int64>(), Old, false);
}

// Float
int32 UPropertiesComponent::GetFloatIndex(FName Name) const
{
	for (int32 i = 0; i < Properties_Float.Num(); ++i)
	{
		if (Properties_Float[i].Name == Name)
		{
			return i;
		}
	}
	return INDEX_NONE;
}

void UPropertiesComponent::GetFloat(FName Name, bool& Exists, double& Value)
{
	const int32 Index = GetFloatIndex(Name);
	Exists = Index != INDEX_NONE;
	Value = ((Index != INDEX_NONE && Properties_Float[Index].Values.Num() > 0) ? Properties_Float[Index].Values[0] : 0.0);
}

void UPropertiesComponent::SetFloat_Implementation(FName Name, double Value)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Float, false))
	{
		return;
	}
	const int32 Index = GetFloatIndex(Name);
	const double Old = ((Index != INDEX_NONE && Properties_Float[Index].Values.Num() > 0) ? Properties_Float[Index].Values[0] : 0.0);
	if (Index != INDEX_NONE)
	{
		Properties_Float[Index] = FProperty_Float(Name, Value);
	}
	else
	{
		Properties_Float.Add(FProperty_Float(Name, Value));
	}
	OnPropertySetOrClear_Float.Broadcast(Name, Value, Old, true);
}

void UPropertiesComponent::ClearFloat_Implementation(FName Name)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Float, false))
	{
		return;
	}
	const int32 Index = GetFloatIndex(Name);
	if (Index == INDEX_NONE)
	{
		return;
	}
	const double Old = ((Index != INDEX_NONE && Properties_Float[Index].Values.Num() > 0) ? Properties_Float[Index].Values[0] : 0.0);
	Properties_Float.RemoveAt(Index);
	OnPropertySetOrClear_Float.Broadcast(Name, 0.0, Old, false);
}

int32 UPropertiesComponent::GetFloatArrayIndex(FName Name) const
{
	return GetFloatIndex(Name);
}

void UPropertiesComponent::GetFloatArray(FName Name, bool& Exists, TArray<double>& Values)
{
	const int32 Index = GetFloatArrayIndex(Name);
	Exists = Index != INDEX_NONE;
	Values = Exists ? Properties_Float[Index].Values : TArray<double>();
}

void UPropertiesComponent::SetFloatArray_Implementation(FName Name, const TArray<double>& Values)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Float, true))
	{
		return;
	}
	const int32 Index = GetFloatArrayIndex(Name);
	TArray<double> Old;
	if (Index != INDEX_NONE)
	{
		Old = Properties_Float[Index].Values;
		Properties_Float[Index] = FProperty_Float(Name, Values);
	}
	else
	{
		Properties_Float.Add(FProperty_Float(Name, Values));
	}
	OnPropertySetOrClear_FloatArray.Broadcast(Name, Values, Old, true);
}

void UPropertiesComponent::ClearFloatArray_Implementation(FName Name)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Float, true))
	{
		return;
	}
	const int32 Index = GetFloatArrayIndex(Name);
	if (Index == INDEX_NONE)
	{
		return;
	}
	const TArray<double> Old = Properties_Float[Index].Values;
	Properties_Float.RemoveAt(Index);
	OnPropertySetOrClear_FloatArray.Broadcast(Name, TArray<double>(), Old, false);
}

// String
int32 UPropertiesComponent::GetStringIndex(FName Name) const
{
	for (int32 i = 0; i < Properties_String.Num(); ++i)
	{
		if (Properties_String[i].Name == Name)
		{
			return i;
		}
	}
	return INDEX_NONE;
}

void UPropertiesComponent::GetString(FName Name, bool& Exists, FString& Value)
{
	const int32 Index = GetStringIndex(Name);
	Exists = Index != INDEX_NONE;
	Value = ((Index != INDEX_NONE && Properties_String[Index].Values.Num() > 0) ? Properties_String[Index].Values[0] : FString());
}

void UPropertiesComponent::SetString_Implementation(FName Name, const FString& Value)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::String, false))
	{
		return;
	}
	const int32 Index = GetStringIndex(Name);
	const FString Old = ((Index != INDEX_NONE && Properties_String[Index].Values.Num() > 0) ? Properties_String[Index].Values[0] : FString());
	if (Index != INDEX_NONE)
	{
		Properties_String[Index] = FProperty_String(Name, Value);
	}
	else
	{
		Properties_String.Add(FProperty_String(Name, Value));
	}
	OnPropertySetOrClear_String.Broadcast(Name, Value, Old, true);
}

void UPropertiesComponent::ClearString_Implementation(FName Name)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::String, false))
	{
		return;
	}
	const int32 Index = GetStringIndex(Name);
	if (Index == INDEX_NONE)
	{
		return;
	}
	const FString Old = ((Index != INDEX_NONE && Properties_String[Index].Values.Num() > 0) ? Properties_String[Index].Values[0] : FString());
	Properties_String.RemoveAt(Index);
	OnPropertySetOrClear_String.Broadcast(Name, FString(), Old, false);
}

int32 UPropertiesComponent::GetStringArrayIndex(FName Name) const
{
	return GetStringIndex(Name);
}

void UPropertiesComponent::GetStringArray(FName Name, bool& Exists, TArray<FString>& Values)
{
	const int32 Index = GetStringArrayIndex(Name);
	Exists = Index != INDEX_NONE;
	Values = Exists ? Properties_String[Index].Values : TArray<FString>();
}

void UPropertiesComponent::SetStringArray_Implementation(FName Name, const TArray<FString>& Values)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::String, true))
	{
		return;
	}
	const int32 Index = GetStringArrayIndex(Name);
	TArray<FString> Old;
	if (Index != INDEX_NONE)
	{
		Old = Properties_String[Index].Values;
		Properties_String[Index] = FProperty_String(Name, Values);
	}
	else
	{
		Properties_String.Add(FProperty_String(Name, Values));
	}
	OnPropertySetOrClear_StringArray.Broadcast(Name, Values, Old, true);
}

void UPropertiesComponent::ClearStringArray_Implementation(FName Name)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::String, true))
	{
		return;
	}
	const int32 Index = GetStringArrayIndex(Name);
	if (Index == INDEX_NONE)
	{
		return;
	}
	const TArray<FString> Old = Properties_String[Index].Values;
	Properties_String.RemoveAt(Index);
	OnPropertySetOrClear_StringArray.Broadcast(Name, TArray<FString>(), Old, false);
}

// Vector
int32 UPropertiesComponent::GetVectorIndex(FName Name) const
{
	for (int32 i = 0; i < Properties_Vector.Num(); ++i)
	{
		if (Properties_Vector[i].Name == Name)
		{
			return i;
		}
	}
	return INDEX_NONE;
}

void UPropertiesComponent::GetVector(FName Name, bool& Exists, FVector& Value)
{
	const int32 Index = GetVectorIndex(Name);
	Exists = Index != INDEX_NONE;
	Value = ((Index != INDEX_NONE && Properties_Vector[Index].Values.Num() > 0) ? Properties_Vector[Index].Values[0] : FVector::ZeroVector);
}

void UPropertiesComponent::SetVector_Implementation(FName Name, FVector Value)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Vector, false))
	{
		return;
	}
	const int32 Index = GetVectorIndex(Name);
	const FVector Old = ((Index != INDEX_NONE && Properties_Vector[Index].Values.Num() > 0) ? Properties_Vector[Index].Values[0] : FVector::ZeroVector);
	if (Index != INDEX_NONE)
	{
		Properties_Vector[Index] = FProperty_Vector(Name, Value);
	}
	else
	{
		Properties_Vector.Add(FProperty_Vector(Name, Value));
	}
	OnPropertySetOrClear_Vector.Broadcast(Name, Value, Old, true);
}

void UPropertiesComponent::ClearVector_Implementation(FName Name)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Vector, false))
	{
		return;
	}
	const int32 Index = GetVectorIndex(Name);
	if (Index == INDEX_NONE)
	{
		return;
	}
	const FVector Old = ((Index != INDEX_NONE && Properties_Vector[Index].Values.Num() > 0) ? Properties_Vector[Index].Values[0] : FVector::ZeroVector);
	Properties_Vector.RemoveAt(Index);
	OnPropertySetOrClear_Vector.Broadcast(Name, FVector::ZeroVector, Old, false);
}

int32 UPropertiesComponent::GetVectorArrayIndex(FName Name) const
{
	return GetVectorIndex(Name);
}

void UPropertiesComponent::GetVectorArray(FName Name, bool& Exists, TArray<FVector>& Values)
{
	const int32 Index = GetVectorArrayIndex(Name);
	Exists = Index != INDEX_NONE;
	Values = Exists ? Properties_Vector[Index].Values : TArray<FVector>();
}

void UPropertiesComponent::SetVectorArray_Implementation(FName Name, const TArray<FVector>& Values)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Vector, true))
	{
		return;
	}
	const int32 Index = GetVectorArrayIndex(Name);
	TArray<FVector> Old;
	if (Index != INDEX_NONE)
	{
		Old = Properties_Vector[Index].Values;
		Properties_Vector[Index] = FProperty_Vector(Name, Values);
	}
	else
	{
		Properties_Vector.Add(FProperty_Vector(Name, Values));
	}
	OnPropertySetOrClear_VectorArray.Broadcast(Name, Values, Old, true);
}

void UPropertiesComponent::ClearVectorArray_Implementation(FName Name)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Vector, true))
	{
		return;
	}
	const int32 Index = GetVectorArrayIndex(Name);
	if (Index == INDEX_NONE)
	{
		return;
	}
	const TArray<FVector> Old = Properties_Vector[Index].Values;
	Properties_Vector.RemoveAt(Index);
	OnPropertySetOrClear_VectorArray.Broadcast(Name, TArray<FVector>(), Old, false);
}

// Rotator
int32 UPropertiesComponent::GetRotatorIndex(FName Name) const
{
	for (int32 i = 0; i < Properties_Rotator.Num(); ++i)
	{
		if (Properties_Rotator[i].Name == Name)
		{
			return i;
		}
	}
	return INDEX_NONE;
}

void UPropertiesComponent::GetRotator(FName Name, bool& Exists, FRotator& Value)
{
	const int32 Index = GetRotatorIndex(Name);
	Exists = Index != INDEX_NONE;
	Value = ((Index != INDEX_NONE && Properties_Rotator[Index].Values.Num() > 0) ? Properties_Rotator[Index].Values[0] : FRotator::ZeroRotator);
}

void UPropertiesComponent::SetRotator_Implementation(FName Name, FRotator Value)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Rotator, false))
	{
		return;
	}
	const int32 Index = GetRotatorIndex(Name);
	const FRotator Old = ((Index != INDEX_NONE && Properties_Rotator[Index].Values.Num() > 0) ? Properties_Rotator[Index].Values[0] : FRotator::ZeroRotator);
	if (Index != INDEX_NONE)
	{
		Properties_Rotator[Index] = FProperty_Rotator(Name, Value);
	}
	else
	{
		Properties_Rotator.Add(FProperty_Rotator(Name, Value));
	}
	OnPropertySetOrClear_Rotator.Broadcast(Name, Value, Old, true);
}

void UPropertiesComponent::ClearRotator_Implementation(FName Name)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Rotator, false))
	{
		return;
	}
	const int32 Index = GetRotatorIndex(Name);
	if (Index == INDEX_NONE)
	{
		return;
	}
	const FRotator Old = ((Index != INDEX_NONE && Properties_Rotator[Index].Values.Num() > 0) ? Properties_Rotator[Index].Values[0] : FRotator::ZeroRotator);
	Properties_Rotator.RemoveAt(Index);
	OnPropertySetOrClear_Rotator.Broadcast(Name, FRotator::ZeroRotator, Old, false);
}

int32 UPropertiesComponent::GetRotatorArrayIndex(FName Name) const
{
	return GetRotatorIndex(Name);
}

void UPropertiesComponent::GetRotatorArray(FName Name, bool& Exists, TArray<FRotator>& Values)
{
	const int32 Index = GetRotatorArrayIndex(Name);
	Exists = Index != INDEX_NONE;
	Values = Exists ? Properties_Rotator[Index].Values : TArray<FRotator>();
}

void UPropertiesComponent::SetRotatorArray_Implementation(FName Name, const TArray<FRotator>& Values)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Rotator, true))
	{
		return;
	}
	const int32 Index = GetRotatorArrayIndex(Name);
	TArray<FRotator> Old;
	if (Index != INDEX_NONE)
	{
		Old = Properties_Rotator[Index].Values;
		Properties_Rotator[Index] = FProperty_Rotator(Name, Values);
	}
	else
	{
		Properties_Rotator.Add(FProperty_Rotator(Name, Values));
	}
	OnPropertySetOrClear_RotatorArray.Broadcast(Name, Values, Old, true);
}

void UPropertiesComponent::ClearRotatorArray_Implementation(FName Name)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Rotator, true))
	{
		return;
	}
	const int32 Index = GetRotatorArrayIndex(Name);
	if (Index == INDEX_NONE)
	{
		return;
	}
	const TArray<FRotator> Old = Properties_Rotator[Index].Values;
	Properties_Rotator.RemoveAt(Index);
	OnPropertySetOrClear_RotatorArray.Broadcast(Name, TArray<FRotator>(), Old, false);
}

// Transform
int32 UPropertiesComponent::GetTransformIndex(FName Name) const
{
	for (int32 i = 0; i < Properties_Transform.Num(); ++i)
	{
		if (Properties_Transform[i].Name == Name)
		{
			return i;
		}
	}
	return INDEX_NONE;
}

void UPropertiesComponent::GetTransform(FName Name, bool& Exists, FTransform& Value)
{
	const int32 Index = GetTransformIndex(Name);
	Exists = Index != INDEX_NONE;
	Value = ((Index != INDEX_NONE && Properties_Transform[Index].Values.Num() > 0) ? Properties_Transform[Index].Values[0] : FTransform::Identity);
}

void UPropertiesComponent::SetTransform_Implementation(FName Name, FTransform Value)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Transform, false))
	{
		return;
	}
	const int32 Index = GetTransformIndex(Name);
	const FTransform Old = ((Index != INDEX_NONE && Properties_Transform[Index].Values.Num() > 0) ? Properties_Transform[Index].Values[0] : FTransform::Identity);
	if (Index != INDEX_NONE)
	{
		Properties_Transform[Index] = FProperty_Transform(Name, Value);
	}
	else
	{
		Properties_Transform.Add(FProperty_Transform(Name, Value));
	}
	OnPropertySetOrClear_Transform.Broadcast(Name, Value, Old, true);
}

void UPropertiesComponent::ClearTransform_Implementation(FName Name)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Transform, false))
	{
		return;
	}
	const int32 Index = GetTransformIndex(Name);
	if (Index == INDEX_NONE)
	{
		return;
	}
	const FTransform Old = ((Index != INDEX_NONE && Properties_Transform[Index].Values.Num() > 0) ? Properties_Transform[Index].Values[0] : FTransform::Identity);
	Properties_Transform.RemoveAt(Index);
	OnPropertySetOrClear_Transform.Broadcast(Name, FTransform::Identity, Old, false);
}

int32 UPropertiesComponent::GetTransformArrayIndex(FName Name) const
{
	return GetTransformIndex(Name);
}

void UPropertiesComponent::GetTransformArray(FName Name, bool& Exists, TArray<FTransform>& Values)
{
	const int32 Index = GetTransformArrayIndex(Name);
	Exists = Index != INDEX_NONE;
	Values = Exists ? Properties_Transform[Index].Values : TArray<FTransform>();
}

void UPropertiesComponent::SetTransformArray_Implementation(FName Name, const TArray<FTransform>& Values)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Transform, true))
	{
		return;
	}
	const int32 Index = GetTransformArrayIndex(Name);
	TArray<FTransform> Old;
	if (Index != INDEX_NONE)
	{
		Old = Properties_Transform[Index].Values;
		Properties_Transform[Index] = FProperty_Transform(Name, Values);
	}
	else
	{
		Properties_Transform.Add(FProperty_Transform(Name, Values));
	}
	OnPropertySetOrClear_TransformArray.Broadcast(Name, Values, Old, true);
}

void UPropertiesComponent::ClearTransformArray_Implementation(FName Name)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Transform, true))
	{
		return;
	}
	const int32 Index = GetTransformArrayIndex(Name);
	if (Index == INDEX_NONE)
	{
		return;
	}
	const TArray<FTransform> Old = Properties_Transform[Index].Values;
	Properties_Transform.RemoveAt(Index);
	OnPropertySetOrClear_TransformArray.Broadcast(Name, TArray<FTransform>(), Old, false);
}

// Vector2D
int32 UPropertiesComponent::GetVector2DIndex(FName Name) const
{
	for (int32 i = 0; i < Properties_Vector2D.Num(); ++i)
	{
		if (Properties_Vector2D[i].Name == Name)
		{
			return i;
		}
	}
	return INDEX_NONE;
}

void UPropertiesComponent::GetVector2D(FName Name, bool& Exists, FVector2D& Value)
{
	const int32 Index = GetVector2DIndex(Name);
	Exists = Index != INDEX_NONE;
	Value = ((Index != INDEX_NONE && Properties_Vector2D[Index].Values.Num() > 0) ? Properties_Vector2D[Index].Values[0] : FVector2D::ZeroVector);
}

void UPropertiesComponent::SetVector2D_Implementation(FName Name, FVector2D Value)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Vector2D, false))
	{
		return;
	}
	const int32 Index = GetVector2DIndex(Name);
	const FVector2D Old = ((Index != INDEX_NONE && Properties_Vector2D[Index].Values.Num() > 0) ? Properties_Vector2D[Index].Values[0] : FVector2D::ZeroVector);
	if (Index != INDEX_NONE)
	{
		Properties_Vector2D[Index] = FProperty_Vector2D(Name, Value);
	}
	else
	{
		Properties_Vector2D.Add(FProperty_Vector2D(Name, Value));
	}
	OnPropertySetOrClear_Vector2D.Broadcast(Name, Value, Old, true);
}

void UPropertiesComponent::ClearVector2D_Implementation(FName Name)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Vector2D, false))
	{
		return;
	}
	const int32 Index = GetVector2DIndex(Name);
	if (Index == INDEX_NONE)
	{
		return;
	}
	const FVector2D Old = ((Index != INDEX_NONE && Properties_Vector2D[Index].Values.Num() > 0) ? Properties_Vector2D[Index].Values[0] : FVector2D::ZeroVector);
	Properties_Vector2D.RemoveAt(Index);
	OnPropertySetOrClear_Vector2D.Broadcast(Name, FVector2D::ZeroVector, Old, false);
}

int32 UPropertiesComponent::GetVector2DArrayIndex(FName Name) const
{
	return GetVector2DIndex(Name);
}

void UPropertiesComponent::GetVector2DArray(FName Name, bool& Exists, TArray<FVector2D>& Values)
{
	const int32 Index = GetVector2DArrayIndex(Name);
	Exists = Index != INDEX_NONE;
	Values = Exists ? Properties_Vector2D[Index].Values : TArray<FVector2D>();
}

void UPropertiesComponent::SetVector2DArray_Implementation(FName Name, const TArray<FVector2D>& Values)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Vector2D, true))
	{
		return;
	}
	const int32 Index = GetVector2DArrayIndex(Name);
	TArray<FVector2D> Old;
	if (Index != INDEX_NONE)
	{
		Old = Properties_Vector2D[Index].Values;
		Properties_Vector2D[Index] = FProperty_Vector2D(Name, Values);
	}
	else
	{
		Properties_Vector2D.Add(FProperty_Vector2D(Name, Values));
	}
	OnPropertySetOrClear_Vector2DArray.Broadcast(Name, Values, Old, true);
}

void UPropertiesComponent::ClearVector2DArray_Implementation(FName Name)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Vector2D, true))
	{
		return;
	}
	const int32 Index = GetVector2DArrayIndex(Name);
	if (Index == INDEX_NONE)
	{
		return;
	}
	const TArray<FVector2D> Old = Properties_Vector2D[Index].Values;
	Properties_Vector2D.RemoveAt(Index);
	OnPropertySetOrClear_Vector2DArray.Broadcast(Name, TArray<FVector2D>(), Old, false);
}

// LinearColor
int32 UPropertiesComponent::GetLinearColorIndex(FName Name) const
{
	for (int32 i = 0; i < Properties_LinearColor.Num(); ++i)
	{
		if (Properties_LinearColor[i].Name == Name)
		{
			return i;
		}
	}
	return INDEX_NONE;
}

void UPropertiesComponent::GetLinearColor(FName Name, bool& Exists, FLinearColor& Value)
{
	const int32 Index = GetLinearColorIndex(Name);
	Exists = Index != INDEX_NONE;
	Value = ((Index != INDEX_NONE && Properties_LinearColor[Index].Values.Num() > 0) ? Properties_LinearColor[Index].Values[0] : FLinearColor::Transparent);
}

void UPropertiesComponent::SetLinearColor_Implementation(FName Name, FLinearColor Value)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::LinearColor, false))
	{
		return;
	}
	const int32 Index = GetLinearColorIndex(Name);
	const FLinearColor Old = ((Index != INDEX_NONE && Properties_LinearColor[Index].Values.Num() > 0) ? Properties_LinearColor[Index].Values[0] : FLinearColor::Black);
	if (Index != INDEX_NONE)
	{
		Properties_LinearColor[Index] = FProperty_LinearColor(Name, Value);
	}
	else
	{
		Properties_LinearColor.Add(FProperty_LinearColor(Name, Value));
	}
	OnPropertySetOrClear_LinearColor.Broadcast(Name, Value, Old, true);
}

void UPropertiesComponent::ClearLinearColor_Implementation(FName Name)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::LinearColor, false))
	{
		return;
	}
	const int32 Index = GetLinearColorIndex(Name);
	if (Index == INDEX_NONE)
	{
		return;
	}
	const FLinearColor Old = ((Index != INDEX_NONE && Properties_LinearColor[Index].Values.Num() > 0) ? Properties_LinearColor[Index].Values[0] : FLinearColor::Black);
	Properties_LinearColor.RemoveAt(Index);
	OnPropertySetOrClear_LinearColor.Broadcast(Name, FLinearColor::Black, Old, false);
}

int32 UPropertiesComponent::GetLinearColorArrayIndex(FName Name) const
{
	return GetLinearColorIndex(Name);
}

void UPropertiesComponent::GetLinearColorArray(FName Name, bool& Exists, TArray<FLinearColor>& Values)
{
	const int32 Index = GetLinearColorArrayIndex(Name);
	Exists = Index != INDEX_NONE;
	Values = Exists ? Properties_LinearColor[Index].Values : TArray<FLinearColor>();
}

void UPropertiesComponent::SetLinearColorArray_Implementation(FName Name, const TArray<FLinearColor>& Values)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::LinearColor, true))
	{
		return;
	}
	const int32 Index = GetLinearColorArrayIndex(Name);
	TArray<FLinearColor> Old;
	if (Index != INDEX_NONE)
	{
		Old = Properties_LinearColor[Index].Values;
		Properties_LinearColor[Index] = FProperty_LinearColor(Name, Values);
	}
	else
	{
		Properties_LinearColor.Add(FProperty_LinearColor(Name, Values));
	}
	OnPropertySetOrClear_LinearColorArray.Broadcast(Name, Values, Old, true);
}

void UPropertiesComponent::ClearLinearColorArray_Implementation(FName Name)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::LinearColor, true))
	{
		return;
	}
	const int32 Index = GetLinearColorArrayIndex(Name);
	if (Index == INDEX_NONE)
	{
		return;
	}
	const TArray<FLinearColor> Old = Properties_LinearColor[Index].Values;
	Properties_LinearColor.RemoveAt(Index);
	OnPropertySetOrClear_LinearColorArray.Broadcast(Name, TArray<FLinearColor>(), Old, false);
}

// ActorObjectReference
int32 UPropertiesComponent::GetActorObjectReferenceIndex(FName Name) const
{
	for (int32 i = 0; i < Properties_ActorObjectReference.Num(); ++i)
	{
		if (Properties_ActorObjectReference[i].Name == Name)
		{
			return i;
		}
	}
	return INDEX_NONE;
}

AActor* UPropertiesComponent::GetActorObjectReference(FName Name, bool& Exists)
{
	const int32 Index = GetActorObjectReferenceIndex(Name);
	Exists = Index != INDEX_NONE;
	return ((Index != INDEX_NONE && Properties_ActorObjectReference[Index].Values.Num() > 0) ? Properties_ActorObjectReference[Index].Values[0].Get() : nullptr);
}

void UPropertiesComponent::SetActorObjectReference_Implementation(FName Name, AActor* Value)
{
	const int32 Index = GetActorObjectReferenceIndex(Name);
	AActor* Old = ((Index != INDEX_NONE && Properties_ActorObjectReference[Index].Values.Num() > 0) ? Properties_ActorObjectReference[Index].Values[0].Get() : nullptr);
	if (Index != INDEX_NONE)
	{
		Properties_ActorObjectReference[Index] = FProperty_ActorObjectReference(Name, Value);
	}
	else
	{
		Properties_ActorObjectReference.Add(FProperty_ActorObjectReference(Name, Value));
	}
	OnPropertySetOrClear_ActorObjectReference.Broadcast(Name, Value, Old, true);
}

void UPropertiesComponent::ClearActorObjectReference_Implementation(FName Name)
{
	const int32 Index = GetActorObjectReferenceIndex(Name);
	if (Index == INDEX_NONE)
	{
		return;
	}
	AActor* Old = ((Index != INDEX_NONE && Properties_ActorObjectReference[Index].Values.Num() > 0) ? Properties_ActorObjectReference[Index].Values[0].Get() : nullptr);
	Properties_ActorObjectReference.RemoveAt(Index);
	OnPropertySetOrClear_ActorObjectReference.Broadcast(Name, nullptr, Old, false);
}

int32 UPropertiesComponent::GetActorObjectReferenceArrayIndex(FName Name) const
{
	return GetActorObjectReferenceIndex(Name);
}

void UPropertiesComponent::GetActorObjectReferenceArray(FName Name, bool& Exists, TArray<AActor*>& Values)
{
	const int32 Index = GetActorObjectReferenceArrayIndex(Name);
	Exists = Index != INDEX_NONE;
	Values.Reset();
	if (Exists)
	{
		Values.Reserve(Properties_ActorObjectReference[Index].Values.Num());
		for (const TObjectPtr<AActor>& Value : Properties_ActorObjectReference[Index].Values)
		{
			Values.Add(Value.Get());
		}
	}
}

void UPropertiesComponent::SetActorObjectReferenceArray_Implementation(FName Name, const TArray<AActor*>& Values)
{
	const int32 Index = GetActorObjectReferenceArrayIndex(Name);
	TArray<TObjectPtr<AActor>> StoredValues;
	StoredValues.Reserve(Values.Num());
	for (AActor* Value : Values)
	{
		StoredValues.Add(Value);
	}

	TArray<AActor*> Old;
	if (Index != INDEX_NONE)
	{
		Old.Reserve(Properties_ActorObjectReference[Index].Values.Num());
		for (const TObjectPtr<AActor>& Value : Properties_ActorObjectReference[Index].Values)
		{
			Old.Add(Value.Get());
		}
		Properties_ActorObjectReference[Index] = FProperty_ActorObjectReference(Name, StoredValues);
	}
	else
	{
		Properties_ActorObjectReference.Add(FProperty_ActorObjectReference(Name, StoredValues));
	}

	OnPropertySetOrClear_ActorObjectReferenceArray.Broadcast(Name, Values, Old, true);
}

void UPropertiesComponent::ClearActorObjectReferenceArray_Implementation(FName Name)
{
	const int32 Index = GetActorObjectReferenceArrayIndex(Name);
	if (Index == INDEX_NONE)
	{
		return;
	}

	TArray<AActor*> Old;
	Old.Reserve(Properties_ActorObjectReference[Index].Values.Num());
	for (const TObjectPtr<AActor>& Value : Properties_ActorObjectReference[Index].Values)
	{
		Old.Add(Value.Get());
	}

	Properties_ActorObjectReference.RemoveAt(Index);
	OnPropertySetOrClear_ActorObjectReferenceArray.Broadcast(Name, TArray<AActor*>(), Old, false);
}

// ActorClassReference
int32 UPropertiesComponent::GetActorClassReferenceIndex(FName Name) const
{
	for (int32 i = 0; i < Properties_ActorClassReference.Num(); ++i)
	{
		if (Properties_ActorClassReference[i].Name == Name)
		{
			return i;
		}
	}
	return INDEX_NONE;
}
TSubclassOf<AActor> UPropertiesComponent::GetActorClassReference(FName Name, bool& Exists)
{
	const int32 Index = GetActorClassReferenceIndex(Name);
	Exists = Index != INDEX_NONE;
	return ((Index != INDEX_NONE && Properties_ActorClassReference[Index].Values.Num() > 0) ? Properties_ActorClassReference[Index].Values[0] : TSubclassOf<AActor>());
}

void UPropertiesComponent::SetActorClassReference_Implementation(FName Name, TSubclassOf<AActor> Value)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::ActorClassReference, false))
	{
		return;
	}
	const int32 Index = GetActorClassReferenceIndex(Name);
	TSubclassOf<AActor> Old = ((Index != INDEX_NONE && Properties_ActorClassReference[Index].Values.Num() > 0) ? Properties_ActorClassReference[Index].Values[0] : TSubclassOf<AActor>());
	if (Index != INDEX_NONE)
	{
		Properties_ActorClassReference[Index] = FProperty_ActorClassReference(Name, Value);
	}
	else
	{
		Properties_ActorClassReference.Add(FProperty_ActorClassReference(Name, Value));
	}
	OnPropertySetOrClear_ActorClassReference.Broadcast(Name, Value, Old, true);
}

void UPropertiesComponent::ClearActorClassReference_Implementation(FName Name)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::ActorClassReference, false))
	{
		return;
	}
	const int32 Index = GetActorClassReferenceIndex(Name);
	if (Index == INDEX_NONE)
	{
		return;
	}
	TSubclassOf<AActor> Old = ((Index != INDEX_NONE && Properties_ActorClassReference[Index].Values.Num() > 0) ? Properties_ActorClassReference[Index].Values[0] : TSubclassOf<AActor>());
	Properties_ActorClassReference.RemoveAt(Index);
	OnPropertySetOrClear_ActorClassReference.Broadcast(Name, nullptr, Old, false);
}

int32 UPropertiesComponent::GetActorClassReferenceArrayIndex(FName Name) const
{
	return GetActorClassReferenceIndex(Name);
}

void UPropertiesComponent::GetActorClassReferenceArray(FName Name, bool& Exists, TArray<TSubclassOf<AActor>>& Values)
{
	const int32 Index = GetActorClassReferenceArrayIndex(Name);
	Exists = Index != INDEX_NONE;
	Values = Exists ? Properties_ActorClassReference[Index].Values : TArray<TSubclassOf<AActor>>();
}

void UPropertiesComponent::SetActorClassReferenceArray_Implementation(FName Name, const TArray<TSubclassOf<AActor>>& Values)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::ActorClassReference, true))
	{
		return;
	}
	const int32 Index = GetActorClassReferenceArrayIndex(Name);
	TArray<TSubclassOf<AActor>> Old;
	if (Index != INDEX_NONE)
	{
		Old = Properties_ActorClassReference[Index].Values;
		Properties_ActorClassReference[Index] = FProperty_ActorClassReference(Name, Values);
	}
	else
	{
		Properties_ActorClassReference.Add(FProperty_ActorClassReference(Name, Values));
	}
	OnPropertySetOrClear_ActorClassReferenceArray.Broadcast(Name, Values, Old, true);
}

void UPropertiesComponent::ClearActorClassReferenceArray_Implementation(FName Name)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::ActorClassReference, true))
	{
		return;
	}
	const int32 Index = GetActorClassReferenceArrayIndex(Name);
	if (Index == INDEX_NONE)
	{
		return;
	}
	const TArray<TSubclassOf<AActor>> Old = Properties_ActorClassReference[Index].Values;
	Properties_ActorClassReference.RemoveAt(Index);
	OnPropertySetOrClear_ActorClassReferenceArray.Broadcast(Name, TArray<TSubclassOf<AActor>>(), Old, false);
}

// ObjectReference
int32 UPropertiesComponent::GetObjectReferenceIndex(FName Name) const
{
	for (int32 i = 0; i < Properties_ObjectReference.Num(); ++i)
	{
		if (Properties_ObjectReference[i].Name == Name)
		{
			return i;
		}
	}
	return INDEX_NONE;
}

UObject* UPropertiesComponent::GetObjectReference(FName Name, bool& Exists)
{
	const int32 Index = GetObjectReferenceIndex(Name);
	Exists = Index != INDEX_NONE;
	return ((Index != INDEX_NONE && Properties_ObjectReference[Index].Values.Num() > 0) ? Properties_ObjectReference[Index].Values[0].Get() : nullptr);
}

void UPropertiesComponent::SetObjectReference_Implementation(FName Name, UObject* Value)
{
	const int32 Index = GetObjectReferenceIndex(Name);
	UObject* Old = ((Index != INDEX_NONE && Properties_ObjectReference[Index].Values.Num() > 0) ? Properties_ObjectReference[Index].Values[0].Get() : nullptr);
	if (Index != INDEX_NONE)
	{
		Properties_ObjectReference[Index] = FProperty_ObjectReference(Name, Value);
	}
	else
	{
		Properties_ObjectReference.Add(FProperty_ObjectReference(Name, Value));
	}
	OnPropertySetOrClear_ObjectReference.Broadcast(Name, Value, Old, true);
}

void UPropertiesComponent::ClearObjectReference_Implementation(FName Name)
{
	const int32 Index = GetObjectReferenceIndex(Name);
	if (Index == INDEX_NONE)
	{
		return;
	}
	UObject* Old = ((Index != INDEX_NONE && Properties_ObjectReference[Index].Values.Num() > 0) ? Properties_ObjectReference[Index].Values[0].Get() : nullptr);
	Properties_ObjectReference.RemoveAt(Index);
	OnPropertySetOrClear_ObjectReference.Broadcast(Name, nullptr, Old, false);
}

int32 UPropertiesComponent::GetObjectReferenceArrayIndex(FName Name) const
{
	return GetObjectReferenceIndex(Name);
}

void UPropertiesComponent::GetObjectReferenceArray(FName Name, bool& Exists, TArray<UObject*>& Values)
{
	const int32 Index = GetObjectReferenceArrayIndex(Name);
	Exists = Index != INDEX_NONE;
	Values.Reset();
	if (Exists)
	{
		Values.Reserve(Properties_ObjectReference[Index].Values.Num());
		for (const TObjectPtr<UObject>& Value : Properties_ObjectReference[Index].Values)
		{
			Values.Add(Value.Get());
		}
	}
}

void UPropertiesComponent::SetObjectReferenceArray_Implementation(FName Name, const TArray<UObject*>& Values)
{
	const int32 Index = GetObjectReferenceArrayIndex(Name);
	TArray<TObjectPtr<UObject>> StoredValues;
	StoredValues.Reserve(Values.Num());
	for (UObject* Value : Values)
	{
		StoredValues.Add(Value);
	}

	TArray<UObject*> Old;
	if (Index != INDEX_NONE)
	{
		Old.Reserve(Properties_ObjectReference[Index].Values.Num());
		for (const TObjectPtr<UObject>& Value : Properties_ObjectReference[Index].Values)
		{
			Old.Add(Value.Get());
		}
		Properties_ObjectReference[Index] = FProperty_ObjectReference(Name, StoredValues);
	}
	else
	{
		Properties_ObjectReference.Add(FProperty_ObjectReference(Name, StoredValues));
	}

	OnPropertySetOrClear_ObjectReferenceArray.Broadcast(Name, Values, Old, true);
}

void UPropertiesComponent::ClearObjectReferenceArray_Implementation(FName Name)
{
	const int32 Index = GetObjectReferenceArrayIndex(Name);
	if (Index == INDEX_NONE)
	{
		return;
	}

	TArray<UObject*> Old;
	Old.Reserve(Properties_ObjectReference[Index].Values.Num());
	for (const TObjectPtr<UObject>& Value : Properties_ObjectReference[Index].Values)
	{
		Old.Add(Value.Get());
	}

	Properties_ObjectReference.RemoveAt(Index);
	OnPropertySetOrClear_ObjectReferenceArray.Broadcast(Name, TArray<UObject*>(), Old, false);
}

// ObjectClassReference
int32 UPropertiesComponent::GetObjectClassReferenceIndex(FName Name) const
{
	for (int32 i = 0; i < Properties_ObjectClassReference.Num(); ++i)
	{
		if (Properties_ObjectClassReference[i].Name == Name)
		{
			return i;
		}
	}
	return INDEX_NONE;
}
TSubclassOf<UObject> UPropertiesComponent::GetObjectClassReference(FName Name, bool& Exists)
{
	const int32 Index = GetObjectClassReferenceIndex(Name);
	Exists = Index != INDEX_NONE;
	return ((Index != INDEX_NONE && Properties_ObjectClassReference[Index].Values.Num() > 0) ? Properties_ObjectClassReference[Index].Values[0] : TSubclassOf<UObject>());
}

void UPropertiesComponent::SetObjectClassReference_Implementation(FName Name, TSubclassOf<UObject> Value)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::ObjectClassReference, false))
	{
		return;
	}
	const int32 Index = GetObjectClassReferenceIndex(Name);
	TSubclassOf<UObject> Old = ((Index != INDEX_NONE && Properties_ObjectClassReference[Index].Values.Num() > 0) ? Properties_ObjectClassReference[Index].Values[0] : TSubclassOf<UObject>());
	if (Index != INDEX_NONE)
	{
		Properties_ObjectClassReference[Index] = FProperty_ObjectClassReference(Name, Value);
	}
	else
	{
		Properties_ObjectClassReference.Add(FProperty_ObjectClassReference(Name, Value));
	}
	OnPropertySetOrClear_ObjectClassReference.Broadcast(Name, Value, Old, true);
}

void UPropertiesComponent::ClearObjectClassReference_Implementation(FName Name)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::ObjectClassReference, false))
	{
		return;
	}
	const int32 Index = GetObjectClassReferenceIndex(Name);
	if (Index == INDEX_NONE)
	{
		return;
	}
	TSubclassOf<UObject> Old = ((Index != INDEX_NONE && Properties_ObjectClassReference[Index].Values.Num() > 0) ? Properties_ObjectClassReference[Index].Values[0] : TSubclassOf<UObject>());
	Properties_ObjectClassReference.RemoveAt(Index);
	OnPropertySetOrClear_ObjectClassReference.Broadcast(Name, nullptr, Old, false);
}

int32 UPropertiesComponent::GetObjectClassReferenceArrayIndex(FName Name) const
{
	return GetObjectClassReferenceIndex(Name);
}

void UPropertiesComponent::GetObjectClassReferenceArray(FName Name, bool& Exists, TArray<TSubclassOf<UObject>>& Values)
{
	const int32 Index = GetObjectClassReferenceArrayIndex(Name);
	Exists = Index != INDEX_NONE;
	Values = Exists ? Properties_ObjectClassReference[Index].Values : TArray<TSubclassOf<UObject>>();
}

void UPropertiesComponent::SetObjectClassReferenceArray_Implementation(FName Name, const TArray<TSubclassOf<UObject>>& Values)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::ObjectClassReference, true))
	{
		return;
	}
	const int32 Index = GetObjectClassReferenceArrayIndex(Name);
	TArray<TSubclassOf<UObject>> Old;
	if (Index != INDEX_NONE)
	{
		Old = Properties_ObjectClassReference[Index].Values;
		Properties_ObjectClassReference[Index] = FProperty_ObjectClassReference(Name, Values);
	}
	else
	{
		Properties_ObjectClassReference.Add(FProperty_ObjectClassReference(Name, Values));
	}
	OnPropertySetOrClear_ObjectClassReferenceArray.Broadcast(Name, Values, Old, true);
}

void UPropertiesComponent::ClearObjectClassReferenceArray_Implementation(FName Name)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::ObjectClassReference, true))
	{
		return;
	}
	const int32 Index = GetObjectClassReferenceArrayIndex(Name);
	if (Index == INDEX_NONE)
	{
		return;
	}
	const TArray<TSubclassOf<UObject>> Old = Properties_ObjectClassReference[Index].Values;
	Properties_ObjectClassReference.RemoveAt(Index);
	OnPropertySetOrClear_ObjectClassReferenceArray.Broadcast(Name, TArray<TSubclassOf<UObject>>(), Old, false);
}

// ActorComponentObjectReference
int32 UPropertiesComponent::GetActorComponentObjectReferenceIndex(FName Name) const
{
	for (int32 i = 0; i < Properties_ActorComponentObjectReference.Num(); ++i)
	{
		if (Properties_ActorComponentObjectReference[i].Name == Name)
		{
			return i;
		}
	}
	return INDEX_NONE;
}

UActorComponent* UPropertiesComponent::GetActorComponentObjectReference(FName Name, bool& Exists)
{
	const int32 Index = GetActorComponentObjectReferenceIndex(Name);
	Exists = Index != INDEX_NONE;
	return ((Index != INDEX_NONE && Properties_ActorComponentObjectReference[Index].Values.Num() > 0) ? Properties_ActorComponentObjectReference[Index].Values[0].Get() : nullptr);
}

void UPropertiesComponent::SetActorComponentObjectReference_Implementation(FName Name, UActorComponent* Value)
{
	const int32 Index = GetActorComponentObjectReferenceIndex(Name);
	UActorComponent* Old = ((Index != INDEX_NONE && Properties_ActorComponentObjectReference[Index].Values.Num() > 0) ? Properties_ActorComponentObjectReference[Index].Values[0].Get() : nullptr);
	if (Index != INDEX_NONE)
	{
		Properties_ActorComponentObjectReference[Index] = FProperty_ActorComponentObjectReference(Name, Value);
	}
	else
	{
		Properties_ActorComponentObjectReference.Add(FProperty_ActorComponentObjectReference(Name, Value));
	}
	OnPropertySetOrClear_ActorComponentObjectReference.Broadcast(Name, Value, Old, true);
}

void UPropertiesComponent::ClearActorComponentObjectReference_Implementation(FName Name)
{
	const int32 Index = GetActorComponentObjectReferenceIndex(Name);
	if (Index == INDEX_NONE)
	{
		return;
	}
	UActorComponent* Old = ((Index != INDEX_NONE && Properties_ActorComponentObjectReference[Index].Values.Num() > 0) ? Properties_ActorComponentObjectReference[Index].Values[0].Get() : nullptr);
	Properties_ActorComponentObjectReference.RemoveAt(Index);
	OnPropertySetOrClear_ActorComponentObjectReference.Broadcast(Name, nullptr, Old, false);
}

int32 UPropertiesComponent::GetActorComponentObjectReferenceArrayIndex(FName Name) const
{
	return GetActorComponentObjectReferenceIndex(Name);
}

void UPropertiesComponent::GetActorComponentObjectReferenceArray(FName Name, bool& Exists, TArray<UActorComponent*>& Values)
{
	const int32 Index = GetActorComponentObjectReferenceArrayIndex(Name);
	Exists = Index != INDEX_NONE;
	Values.Reset();
	if (Exists)
	{
		Values.Reserve(Properties_ActorComponentObjectReference[Index].Values.Num());
		for (const TObjectPtr<UActorComponent>& Value : Properties_ActorComponentObjectReference[Index].Values)
		{
			Values.Add(Value.Get());
		}
	}
}

void UPropertiesComponent::SetActorComponentObjectReferenceArray_Implementation(FName Name, const TArray<UActorComponent*>& Values)
{
	const int32 Index = GetActorComponentObjectReferenceArrayIndex(Name);
	TArray<TObjectPtr<UActorComponent>> StoredValues;
	StoredValues.Reserve(Values.Num());
	for (UActorComponent* Value : Values)
	{
		StoredValues.Add(Value);
	}

	TArray<UActorComponent*> Old;
	if (Index != INDEX_NONE)
	{
		Old.Reserve(Properties_ActorComponentObjectReference[Index].Values.Num());
		for (const TObjectPtr<UActorComponent>& Value : Properties_ActorComponentObjectReference[Index].Values)
		{
			Old.Add(Value.Get());
		}
		Properties_ActorComponentObjectReference[Index] = FProperty_ActorComponentObjectReference(Name, StoredValues);
	}
	else
	{
		Properties_ActorComponentObjectReference.Add(FProperty_ActorComponentObjectReference(Name, StoredValues));
	}

	OnPropertySetOrClear_ActorComponentObjectReferenceArray.Broadcast(Name, Values, Old, true);
}

void UPropertiesComponent::ClearActorComponentObjectReferenceArray_Implementation(FName Name)
{
	const int32 Index = GetActorComponentObjectReferenceArrayIndex(Name);
	if (Index == INDEX_NONE)
	{
		return;
	}

	TArray<UActorComponent*> Old;
	Old.Reserve(Properties_ActorComponentObjectReference[Index].Values.Num());
	for (const TObjectPtr<UActorComponent>& Value : Properties_ActorComponentObjectReference[Index].Values)
	{
		Old.Add(Value.Get());
	}

	Properties_ActorComponentObjectReference.RemoveAt(Index);
	OnPropertySetOrClear_ActorComponentObjectReferenceArray.Broadcast(Name, TArray<UActorComponent*>(), Old, false);
}

// ActorComponentClassReference
int32 UPropertiesComponent::GetActorComponentClassReferenceIndex(FName Name) const
{
	for (int32 i = 0; i < Properties_ActorComponentClassReference.Num(); ++i)
	{
		if (Properties_ActorComponentClassReference[i].Name == Name)
		{
			return i;
		}
	}
	return INDEX_NONE;
}
TSubclassOf<UActorComponent> UPropertiesComponent::GetActorComponentClassReference(FName Name, bool& Exists)
{
	const int32 Index = GetActorComponentClassReferenceIndex(Name);
	Exists = Index != INDEX_NONE;
	return ((Index != INDEX_NONE && Properties_ActorComponentClassReference[Index].Values.Num() > 0) ? Properties_ActorComponentClassReference[Index].Values[0] : TSubclassOf<UActorComponent>());
}

void UPropertiesComponent::SetActorComponentClassReference_Implementation(FName Name, TSubclassOf<UActorComponent> Value)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::ActorComponentClassReference, false))
	{
		return;
	}
	const int32 Index = GetActorComponentClassReferenceIndex(Name);
	TSubclassOf<UActorComponent> Old = ((Index != INDEX_NONE && Properties_ActorComponentClassReference[Index].Values.Num() > 0) ? Properties_ActorComponentClassReference[Index].Values[0] : TSubclassOf<UActorComponent>());
	if (Index != INDEX_NONE)
	{
		Properties_ActorComponentClassReference[Index] = FProperty_ActorComponentClassReference(Name, Value);
	}
	else
	{
		Properties_ActorComponentClassReference.Add(FProperty_ActorComponentClassReference(Name, Value));
	}
	OnPropertySetOrClear_ActorComponentClassReference.Broadcast(Name, Value, Old, true);
}

void UPropertiesComponent::ClearActorComponentClassReference_Implementation(FName Name)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::ActorComponentClassReference, false))
	{
		return;
	}
	const int32 Index = GetActorComponentClassReferenceIndex(Name);
	if (Index == INDEX_NONE)
	{
		return;
	}
	TSubclassOf<UActorComponent> Old = ((Index != INDEX_NONE && Properties_ActorComponentClassReference[Index].Values.Num() > 0) ? Properties_ActorComponentClassReference[Index].Values[0] : TSubclassOf<UActorComponent>());
	Properties_ActorComponentClassReference.RemoveAt(Index);
	OnPropertySetOrClear_ActorComponentClassReference.Broadcast(Name, nullptr, Old, false);
}

int32 UPropertiesComponent::GetActorComponentClassReferenceArrayIndex(FName Name) const
{
	return GetActorComponentClassReferenceIndex(Name);
}

void UPropertiesComponent::GetActorComponentClassReferenceArray(FName Name, bool& Exists, TArray<TSubclassOf<UActorComponent>>& Values)
{
	const int32 Index = GetActorComponentClassReferenceArrayIndex(Name);
	Exists = Index != INDEX_NONE;
	Values = Exists ? Properties_ActorComponentClassReference[Index].Values : TArray<TSubclassOf<UActorComponent>>();
}

void UPropertiesComponent::SetActorComponentClassReferenceArray_Implementation(FName Name, const TArray<TSubclassOf<UActorComponent>>& Values)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::ActorComponentClassReference, true))
	{
		return;
	}
	const int32 Index = GetActorComponentClassReferenceArrayIndex(Name);
	TArray<TSubclassOf<UActorComponent>> Old;
	if (Index != INDEX_NONE)
	{
		Old = Properties_ActorComponentClassReference[Index].Values;
		Properties_ActorComponentClassReference[Index] = FProperty_ActorComponentClassReference(Name, Values);
	}
	else
	{
		Properties_ActorComponentClassReference.Add(FProperty_ActorComponentClassReference(Name, Values));
	}
	OnPropertySetOrClear_ActorComponentClassReferenceArray.Broadcast(Name, Values, Old, true);
}

void UPropertiesComponent::ClearActorComponentClassReferenceArray_Implementation(FName Name)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::ActorComponentClassReference, true))
	{
		return;
	}
	const int32 Index = GetActorComponentClassReferenceArrayIndex(Name);
	if (Index == INDEX_NONE)
	{
		return;
	}
	const TArray<TSubclassOf<UActorComponent>> Old = Properties_ActorComponentClassReference[Index].Values;
	Properties_ActorComponentClassReference.RemoveAt(Index);
	OnPropertySetOrClear_ActorComponentClassReferenceArray.Broadcast(Name, TArray<TSubclassOf<UActorComponent>>(), Old, false);
}

// Texture2DReference
int32 UPropertiesComponent::GetTexture2DReferenceIndex(FName Name) const
{
	for (int32 i = 0; i < Properties_Texture2DReference.Num(); ++i)
	{
		if (Properties_Texture2DReference[i].Name == Name)
		{
			return i;
		}
	}
	return INDEX_NONE;
}

UTexture2D* UPropertiesComponent::GetTexture2DReference(FName Name, bool& Exists)
{
	const int32 Index = GetTexture2DReferenceIndex(Name);
	Exists = Index != INDEX_NONE;
	return ((Index != INDEX_NONE && Properties_Texture2DReference[Index].Values.Num() > 0) ? Properties_Texture2DReference[Index].Values[0].Get() : nullptr);
}

void UPropertiesComponent::SetTexture2DReference_Implementation(FName Name, UTexture2D* Value)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Texture2DReference, false))
	{
		return;
	}
	const int32 Index = GetTexture2DReferenceIndex(Name);
	UTexture2D* Old = ((Index != INDEX_NONE && Properties_Texture2DReference[Index].Values.Num() > 0) ? Properties_Texture2DReference[Index].Values[0].Get() : nullptr);
	if (Index != INDEX_NONE)
	{
		Properties_Texture2DReference[Index] = FProperty_Texture2DReference(Name, Value);
	}
	else
	{
		Properties_Texture2DReference.Add(FProperty_Texture2DReference(Name, Value));
	}
	OnPropertySetOrClear_Texture2DReference.Broadcast(Name, Value, Old, true);
}

void UPropertiesComponent::ClearTexture2DReference_Implementation(FName Name)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Texture2DReference, false))
	{
		return;
	}
	const int32 Index = GetTexture2DReferenceIndex(Name);
	if (Index == INDEX_NONE)
	{
		return;
	}
	UTexture2D* Old = ((Index != INDEX_NONE && Properties_Texture2DReference[Index].Values.Num() > 0) ? Properties_Texture2DReference[Index].Values[0].Get() : nullptr);
	Properties_Texture2DReference.RemoveAt(Index);
	OnPropertySetOrClear_Texture2DReference.Broadcast(Name, nullptr, Old, false);
}

int32 UPropertiesComponent::GetTexture2DReferenceArrayIndex(FName Name) const
{
	return GetTexture2DReferenceIndex(Name);
}

void UPropertiesComponent::GetTexture2DReferenceArray(FName Name, bool& Exists, TArray<UTexture2D*>& Values)
{
	const int32 Index = GetTexture2DReferenceArrayIndex(Name);
	Exists = Index != INDEX_NONE;
	Values.Reset();
	if (Exists)
	{
		Values.Reserve(Properties_Texture2DReference[Index].Values.Num());
		for (const TObjectPtr<UTexture2D>& Value : Properties_Texture2DReference[Index].Values)
		{
			Values.Add(Value.Get());
		}
	}
}

void UPropertiesComponent::SetTexture2DReferenceArray_Implementation(FName Name, const TArray<UTexture2D*>& Values)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Texture2DReference, true))
	{
		return;
	}

	const int32 Index = GetTexture2DReferenceArrayIndex(Name);
	TArray<TObjectPtr<UTexture2D>> StoredValues;
	StoredValues.Reserve(Values.Num());
	for (UTexture2D* Value : Values)
	{
		StoredValues.Add(Value);
	}

	TArray<UTexture2D*> Old;
	if (Index != INDEX_NONE)
	{
		Old.Reserve(Properties_Texture2DReference[Index].Values.Num());
		for (const TObjectPtr<UTexture2D>& Value : Properties_Texture2DReference[Index].Values)
		{
			Old.Add(Value.Get());
		}
		Properties_Texture2DReference[Index] = FProperty_Texture2DReference(Name, StoredValues);
	}
	else
	{
		Properties_Texture2DReference.Add(FProperty_Texture2DReference(Name, StoredValues));
	}

	OnPropertySetOrClear_Texture2DReferenceArray.Broadcast(Name, Values, Old, true);
}

void UPropertiesComponent::ClearTexture2DReferenceArray_Implementation(FName Name)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Texture2DReference, true))
	{
		return;
	}

	const int32 Index = GetTexture2DReferenceArrayIndex(Name);
	if (Index == INDEX_NONE)
	{
		return;
	}

	TArray<UTexture2D*> Old;
	Old.Reserve(Properties_Texture2DReference[Index].Values.Num());
	for (const TObjectPtr<UTexture2D>& Value : Properties_Texture2DReference[Index].Values)
	{
		Old.Add(Value.Get());
	}

	Properties_Texture2DReference.RemoveAt(Index);
	OnPropertySetOrClear_Texture2DReferenceArray.Broadcast(Name, TArray<UTexture2D*>(), Old, false);
}

// MaterialReference
int32 UPropertiesComponent::GetMaterialReferenceIndex(FName Name) const
{
	for (int32 i = 0; i < Properties_MaterialReference.Num(); ++i)
	{
		if (Properties_MaterialReference[i].Name == Name)
		{
			return i;
		}
	}
	return INDEX_NONE;
}

UMaterialInterface* UPropertiesComponent::GetMaterialReference(FName Name, bool& Exists)
{
	const int32 Index = GetMaterialReferenceIndex(Name);
	Exists = Index != INDEX_NONE;
	return ((Index != INDEX_NONE && Properties_MaterialReference[Index].Values.Num() > 0) ? Properties_MaterialReference[Index].Values[0].Get() : nullptr);
}

void UPropertiesComponent::SetMaterialReference_Implementation(FName Name, UMaterialInterface* Value)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::MaterialReference, false))
	{
		return;
	}
	const int32 Index = GetMaterialReferenceIndex(Name);
	UMaterialInterface* Old = ((Index != INDEX_NONE && Properties_MaterialReference[Index].Values.Num() > 0) ? Properties_MaterialReference[Index].Values[0].Get() : nullptr);
	if (Index != INDEX_NONE)
	{
		Properties_MaterialReference[Index] = FProperty_MaterialReference(Name, Value);
	}
	else
	{
		Properties_MaterialReference.Add(FProperty_MaterialReference(Name, Value));
	}
	OnPropertySetOrClear_MaterialReference.Broadcast(Name, Value, Old, true);
}

void UPropertiesComponent::ClearMaterialReference_Implementation(FName Name)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::MaterialReference, false))
	{
		return;
	}
	const int32 Index = GetMaterialReferenceIndex(Name);
	if (Index == INDEX_NONE)
	{
		return;
	}
	UMaterialInterface* Old = ((Index != INDEX_NONE && Properties_MaterialReference[Index].Values.Num() > 0) ? Properties_MaterialReference[Index].Values[0].Get() : nullptr);
	Properties_MaterialReference.RemoveAt(Index);
	OnPropertySetOrClear_MaterialReference.Broadcast(Name, nullptr, Old, false);
}

int32 UPropertiesComponent::GetMaterialReferenceArrayIndex(FName Name) const
{
	return GetMaterialReferenceIndex(Name);
}

void UPropertiesComponent::GetMaterialReferenceArray(FName Name, bool& Exists, TArray<UMaterialInterface*>& Values)
{
	const int32 Index = GetMaterialReferenceArrayIndex(Name);
	Exists = Index != INDEX_NONE;
	Values.Reset();
	if (Exists)
	{
		Values.Reserve(Properties_MaterialReference[Index].Values.Num());
		for (const TObjectPtr<UMaterialInterface>& Value : Properties_MaterialReference[Index].Values)
		{
			Values.Add(Value.Get());
		}
	}
}

void UPropertiesComponent::SetMaterialReferenceArray_Implementation(FName Name, const TArray<UMaterialInterface*>& Values)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::MaterialReference, true))
	{
		return;
	}

	const int32 Index = GetMaterialReferenceArrayIndex(Name);
	TArray<TObjectPtr<UMaterialInterface>> StoredValues;
	StoredValues.Reserve(Values.Num());
	for (UMaterialInterface* Value : Values)
	{
		StoredValues.Add(Value);
	}

	TArray<UMaterialInterface*> Old;
	if (Index != INDEX_NONE)
	{
		Old.Reserve(Properties_MaterialReference[Index].Values.Num());
		for (const TObjectPtr<UMaterialInterface>& Value : Properties_MaterialReference[Index].Values)
		{
			Old.Add(Value.Get());
		}
		Properties_MaterialReference[Index] = FProperty_MaterialReference(Name, StoredValues);
	}
	else
	{
		Properties_MaterialReference.Add(FProperty_MaterialReference(Name, StoredValues));
	}

	OnPropertySetOrClear_MaterialReferenceArray.Broadcast(Name, Values, Old, true);
}

void UPropertiesComponent::ClearMaterialReferenceArray_Implementation(FName Name)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::MaterialReference, true))
	{
		return;
	}

	const int32 Index = GetMaterialReferenceArrayIndex(Name);
	if (Index == INDEX_NONE)
	{
		return;
	}

	TArray<UMaterialInterface*> Old;
	Old.Reserve(Properties_MaterialReference[Index].Values.Num());
	for (const TObjectPtr<UMaterialInterface>& Value : Properties_MaterialReference[Index].Values)
	{
		Old.Add(Value.Get());
	}

	Properties_MaterialReference.RemoveAt(Index);
	OnPropertySetOrClear_MaterialReferenceArray.Broadcast(Name, TArray<UMaterialInterface*>(), Old, false);
}

// StaticMeshReference
int32 UPropertiesComponent::GetStaticMeshReferenceIndex(FName Name) const
{
	for (int32 i = 0; i < Properties_StaticMeshReference.Num(); ++i)
	{
		if (Properties_StaticMeshReference[i].Name == Name)
		{
			return i;
		}
	}
	return INDEX_NONE;
}

UStaticMesh* UPropertiesComponent::GetStaticMeshReference(FName Name, bool& Exists)
{
	const int32 Index = GetStaticMeshReferenceIndex(Name);
	Exists = Index != INDEX_NONE;
	return ((Index != INDEX_NONE && Properties_StaticMeshReference[Index].Values.Num() > 0) ? Properties_StaticMeshReference[Index].Values[0].Get() : nullptr);
}

void UPropertiesComponent::SetStaticMeshReference_Implementation(FName Name, UStaticMesh* Value)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::StaticMeshReference, false))
	{
		return;
	}
	const int32 Index = GetStaticMeshReferenceIndex(Name);
	UStaticMesh* Old = ((Index != INDEX_NONE && Properties_StaticMeshReference[Index].Values.Num() > 0) ? Properties_StaticMeshReference[Index].Values[0].Get() : nullptr);
	if (Index != INDEX_NONE)
	{
		Properties_StaticMeshReference[Index] = FProperty_StaticMeshReference(Name, Value);
	}
	else
	{
		Properties_StaticMeshReference.Add(FProperty_StaticMeshReference(Name, Value));
	}
	OnPropertySetOrClear_StaticMeshReference.Broadcast(Name, Value, Old, true);
}

void UPropertiesComponent::ClearStaticMeshReference_Implementation(FName Name)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::StaticMeshReference, false))
	{
		return;
	}
	const int32 Index = GetStaticMeshReferenceIndex(Name);
	if (Index == INDEX_NONE)
	{
		return;
	}
	UStaticMesh* Old = ((Index != INDEX_NONE && Properties_StaticMeshReference[Index].Values.Num() > 0) ? Properties_StaticMeshReference[Index].Values[0].Get() : nullptr);
	Properties_StaticMeshReference.RemoveAt(Index);
	OnPropertySetOrClear_StaticMeshReference.Broadcast(Name, nullptr, Old, false);
}

int32 UPropertiesComponent::GetStaticMeshReferenceArrayIndex(FName Name) const
{
	return GetStaticMeshReferenceIndex(Name);
}

void UPropertiesComponent::GetStaticMeshReferenceArray(FName Name, bool& Exists, TArray<UStaticMesh*>& Values)
{
	const int32 Index = GetStaticMeshReferenceArrayIndex(Name);
	Exists = Index != INDEX_NONE;
	Values.Reset();
	if (Exists)
	{
		Values.Reserve(Properties_StaticMeshReference[Index].Values.Num());
		for (const TObjectPtr<UStaticMesh>& Value : Properties_StaticMeshReference[Index].Values)
		{
			Values.Add(Value.Get());
		}
	}
}

void UPropertiesComponent::SetStaticMeshReferenceArray_Implementation(FName Name, const TArray<UStaticMesh*>& Values)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::StaticMeshReference, true))
	{
		return;
	}

	const int32 Index = GetStaticMeshReferenceArrayIndex(Name);
	TArray<TObjectPtr<UStaticMesh>> StoredValues;
	StoredValues.Reserve(Values.Num());
	for (UStaticMesh* Value : Values)
	{
		StoredValues.Add(Value);
	}

	TArray<UStaticMesh*> Old;
	if (Index != INDEX_NONE)
	{
		Old.Reserve(Properties_StaticMeshReference[Index].Values.Num());
		for (const TObjectPtr<UStaticMesh>& Value : Properties_StaticMeshReference[Index].Values)
		{
			Old.Add(Value.Get());
		}
		Properties_StaticMeshReference[Index] = FProperty_StaticMeshReference(Name, StoredValues);
	}
	else
	{
		Properties_StaticMeshReference.Add(FProperty_StaticMeshReference(Name, StoredValues));
	}

	OnPropertySetOrClear_StaticMeshReferenceArray.Broadcast(Name, Values, Old, true);
}

void UPropertiesComponent::ClearStaticMeshReferenceArray_Implementation(FName Name)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::StaticMeshReference, true))
	{
		return;
	}

	const int32 Index = GetStaticMeshReferenceArrayIndex(Name);
	if (Index == INDEX_NONE)
	{
		return;
	}

	TArray<UStaticMesh*> Old;
	Old.Reserve(Properties_StaticMeshReference[Index].Values.Num());
	for (const TObjectPtr<UStaticMesh>& Value : Properties_StaticMeshReference[Index].Values)
	{
		Old.Add(Value.Get());
	}

	Properties_StaticMeshReference.RemoveAt(Index);
	OnPropertySetOrClear_StaticMeshReferenceArray.Broadcast(Name, TArray<UStaticMesh*>(), Old, false);
}

// SkeletalMeshReference
int32 UPropertiesComponent::GetSkeletalMeshReferenceIndex(FName Name) const
{
	for (int32 i = 0; i < Properties_SkeletalMeshReference.Num(); ++i)
	{
		if (Properties_SkeletalMeshReference[i].Name == Name)
		{
			return i;
		}
	}
	return INDEX_NONE;
}

USkeletalMesh* UPropertiesComponent::GetSkeletalMeshReference(FName Name, bool& Exists)
{
	const int32 Index = GetSkeletalMeshReferenceIndex(Name);
	Exists = Index != INDEX_NONE;
	return ((Index != INDEX_NONE && Properties_SkeletalMeshReference[Index].Values.Num() > 0) ? Properties_SkeletalMeshReference[Index].Values[0].Get() : nullptr);
}

void UPropertiesComponent::SetSkeletalMeshReference_Implementation(FName Name, USkeletalMesh* Value)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::SkeletalMeshReference, false))
	{
		return;
	}
	const int32 Index = GetSkeletalMeshReferenceIndex(Name);
	USkeletalMesh* Old = ((Index != INDEX_NONE && Properties_SkeletalMeshReference[Index].Values.Num() > 0) ? Properties_SkeletalMeshReference[Index].Values[0].Get() : nullptr);
	if (Index != INDEX_NONE)
	{
		Properties_SkeletalMeshReference[Index] = FProperty_SkeletalMeshReference(Name, Value);
	}
	else
	{
		Properties_SkeletalMeshReference.Add(FProperty_SkeletalMeshReference(Name, Value));
	}
	OnPropertySetOrClear_SkeletalMeshReference.Broadcast(Name, Value, Old, true);
}

void UPropertiesComponent::ClearSkeletalMeshReference_Implementation(FName Name)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::SkeletalMeshReference, false))
	{
		return;
	}
	const int32 Index = GetSkeletalMeshReferenceIndex(Name);
	if (Index == INDEX_NONE)
	{
		return;
	}
	USkeletalMesh* Old = ((Index != INDEX_NONE && Properties_SkeletalMeshReference[Index].Values.Num() > 0) ? Properties_SkeletalMeshReference[Index].Values[0].Get() : nullptr);
	Properties_SkeletalMeshReference.RemoveAt(Index);
	OnPropertySetOrClear_SkeletalMeshReference.Broadcast(Name, nullptr, Old, false);
}

int32 UPropertiesComponent::GetSkeletalMeshReferenceArrayIndex(FName Name) const
{
	return GetSkeletalMeshReferenceIndex(Name);
}

void UPropertiesComponent::GetSkeletalMeshReferenceArray(FName Name, bool& Exists, TArray<USkeletalMesh*>& Values)
{
	const int32 Index = GetSkeletalMeshReferenceArrayIndex(Name);
	Exists = Index != INDEX_NONE;
	Values.Reset();
	if (Exists)
	{
		Values.Reserve(Properties_SkeletalMeshReference[Index].Values.Num());
		for (const TObjectPtr<USkeletalMesh>& Value : Properties_SkeletalMeshReference[Index].Values)
		{
			Values.Add(Value.Get());
		}
	}
}

void UPropertiesComponent::SetSkeletalMeshReferenceArray_Implementation(FName Name, const TArray<USkeletalMesh*>& Values)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::SkeletalMeshReference, true))
	{
		return;
	}

	const int32 Index = GetSkeletalMeshReferenceArrayIndex(Name);
	TArray<TObjectPtr<USkeletalMesh>> StoredValues;
	StoredValues.Reserve(Values.Num());
	for (USkeletalMesh* Value : Values)
	{
		StoredValues.Add(Value);
	}

	TArray<USkeletalMesh*> Old;
	if (Index != INDEX_NONE)
	{
		Old.Reserve(Properties_SkeletalMeshReference[Index].Values.Num());
		for (const TObjectPtr<USkeletalMesh>& Value : Properties_SkeletalMeshReference[Index].Values)
		{
			Old.Add(Value.Get());
		}
		Properties_SkeletalMeshReference[Index] = FProperty_SkeletalMeshReference(Name, StoredValues);
	}
	else
	{
		Properties_SkeletalMeshReference.Add(FProperty_SkeletalMeshReference(Name, StoredValues));
	}

	OnPropertySetOrClear_SkeletalMeshReferenceArray.Broadcast(Name, Values, Old, true);
}

void UPropertiesComponent::ClearSkeletalMeshReferenceArray_Implementation(FName Name)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::SkeletalMeshReference, true))
	{
		return;
	}

	const int32 Index = GetSkeletalMeshReferenceArrayIndex(Name);
	if (Index == INDEX_NONE)
	{
		return;
	}

	TArray<USkeletalMesh*> Old;
	Old.Reserve(Properties_SkeletalMeshReference[Index].Values.Num());
	for (const TObjectPtr<USkeletalMesh>& Value : Properties_SkeletalMeshReference[Index].Values)
	{
		Old.Add(Value.Get());
	}

	Properties_SkeletalMeshReference.RemoveAt(Index);
	OnPropertySetOrClear_SkeletalMeshReferenceArray.Broadcast(Name, TArray<USkeletalMesh*>(), Old, false);
}

// SoundReference
int32 UPropertiesComponent::GetSoundReferenceIndex(FName Name) const
{
	for (int32 i = 0; i < Properties_SoundReference.Num(); ++i)
	{
		if (Properties_SoundReference[i].Name == Name)
		{
			return i;
		}
	}
	return INDEX_NONE;
}

USoundBase* UPropertiesComponent::GetSoundReference(FName Name, bool& Exists)
{
	const int32 Index = GetSoundReferenceIndex(Name);
	Exists = Index != INDEX_NONE;
	return ((Index != INDEX_NONE && Properties_SoundReference[Index].Values.Num() > 0) ? Properties_SoundReference[Index].Values[0].Get() : nullptr);
}

void UPropertiesComponent::SetSoundReference_Implementation(FName Name, USoundBase* Value)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::SoundReference, false))
	{
		return;
	}
	const int32 Index = GetSoundReferenceIndex(Name);
	USoundBase* Old = ((Index != INDEX_NONE && Properties_SoundReference[Index].Values.Num() > 0) ? Properties_SoundReference[Index].Values[0].Get() : nullptr);
	if (Index != INDEX_NONE)
	{
		Properties_SoundReference[Index] = FProperty_SoundReference(Name, Value);
	}
	else
	{
		Properties_SoundReference.Add(FProperty_SoundReference(Name, Value));
	}
	OnPropertySetOrClear_SoundReference.Broadcast(Name, Value, Old, true);
}

void UPropertiesComponent::ClearSoundReference_Implementation(FName Name)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::SoundReference, false))
	{
		return;
	}
	const int32 Index = GetSoundReferenceIndex(Name);
	if (Index == INDEX_NONE)
	{
		return;
	}
	USoundBase* Old = ((Index != INDEX_NONE && Properties_SoundReference[Index].Values.Num() > 0) ? Properties_SoundReference[Index].Values[0].Get() : nullptr);
	Properties_SoundReference.RemoveAt(Index);
	OnPropertySetOrClear_SoundReference.Broadcast(Name, nullptr, Old, false);
}

int32 UPropertiesComponent::GetSoundReferenceArrayIndex(FName Name) const
{
	return GetSoundReferenceIndex(Name);
}

void UPropertiesComponent::GetSoundReferenceArray(FName Name, bool& Exists, TArray<USoundBase*>& Values)
{
	const int32 Index = GetSoundReferenceArrayIndex(Name);
	Exists = Index != INDEX_NONE;
	Values.Reset();
	if (Exists)
	{
		Values.Reserve(Properties_SoundReference[Index].Values.Num());
		for (const TObjectPtr<USoundBase>& Value : Properties_SoundReference[Index].Values)
		{
			Values.Add(Value.Get());
		}
	}
}

void UPropertiesComponent::SetSoundReferenceArray_Implementation(FName Name, const TArray<USoundBase*>& Values)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::SoundReference, true))
	{
		return;
	}

	const int32 Index = GetSoundReferenceArrayIndex(Name);
	TArray<TObjectPtr<USoundBase>> StoredValues;
	StoredValues.Reserve(Values.Num());
	for (USoundBase* Value : Values)
	{
		StoredValues.Add(Value);
	}

	TArray<USoundBase*> Old;
	if (Index != INDEX_NONE)
	{
		Old.Reserve(Properties_SoundReference[Index].Values.Num());
		for (const TObjectPtr<USoundBase>& Value : Properties_SoundReference[Index].Values)
		{
			Old.Add(Value.Get());
		}
		Properties_SoundReference[Index] = FProperty_SoundReference(Name, StoredValues);
	}
	else
	{
		Properties_SoundReference.Add(FProperty_SoundReference(Name, StoredValues));
	}

	OnPropertySetOrClear_SoundReferenceArray.Broadcast(Name, Values, Old, true);
}

void UPropertiesComponent::ClearSoundReferenceArray_Implementation(FName Name)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::SoundReference, true))
	{
		return;
	}

	const int32 Index = GetSoundReferenceArrayIndex(Name);
	if (Index == INDEX_NONE)
	{
		return;
	}

	TArray<USoundBase*> Old;
	Old.Reserve(Properties_SoundReference[Index].Values.Num());
	for (const TObjectPtr<USoundBase>& Value : Properties_SoundReference[Index].Values)
	{
		Old.Add(Value.Get());
	}

	Properties_SoundReference.RemoveAt(Index);
	OnPropertySetOrClear_SoundReferenceArray.Broadcast(Name, TArray<USoundBase*>(), Old, false);
}

// NiagaraSystemReference
int32 UPropertiesComponent::GetNiagaraSystemReferenceIndex(FName Name) const
{
	for (int32 i = 0; i < Properties_NiagaraSystemReference.Num(); ++i)
	{
		if (Properties_NiagaraSystemReference[i].Name == Name)
		{
			return i;
		}
	}
	return INDEX_NONE;
}

UNiagaraSystem* UPropertiesComponent::GetNiagaraSystemReference(FName Name, bool& Exists)
{
	const int32 Index = GetNiagaraSystemReferenceIndex(Name);
	Exists = Index != INDEX_NONE;
	return ((Index != INDEX_NONE && Properties_NiagaraSystemReference[Index].Values.Num() > 0) ? Properties_NiagaraSystemReference[Index].Values[0].Get() : nullptr);
}

void UPropertiesComponent::SetNiagaraSystemReference_Implementation(FName Name, UNiagaraSystem* Value)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::NiagaraSystemReference, false))
	{
		return;
	}
	const int32 Index = GetNiagaraSystemReferenceIndex(Name);
	UNiagaraSystem* Old = ((Index != INDEX_NONE && Properties_NiagaraSystemReference[Index].Values.Num() > 0) ? Properties_NiagaraSystemReference[Index].Values[0].Get() : nullptr);
	if (Index != INDEX_NONE)
	{
		Properties_NiagaraSystemReference[Index] = FProperty_NiagaraSystemReference(Name, Value);
	}
	else
	{
		Properties_NiagaraSystemReference.Add(FProperty_NiagaraSystemReference(Name, Value));
	}
	OnPropertySetOrClear_NiagaraSystemReference.Broadcast(Name, Value, Old, true);
}

void UPropertiesComponent::ClearNiagaraSystemReference_Implementation(FName Name)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::NiagaraSystemReference, false))
	{
		return;
	}
	const int32 Index = GetNiagaraSystemReferenceIndex(Name);
	if (Index == INDEX_NONE)
	{
		return;
	}
	UNiagaraSystem* Old = ((Index != INDEX_NONE && Properties_NiagaraSystemReference[Index].Values.Num() > 0) ? Properties_NiagaraSystemReference[Index].Values[0].Get() : nullptr);
	Properties_NiagaraSystemReference.RemoveAt(Index);
	OnPropertySetOrClear_NiagaraSystemReference.Broadcast(Name, nullptr, Old, false);
}

int32 UPropertiesComponent::GetNiagaraSystemReferenceArrayIndex(FName Name) const
{
	return GetNiagaraSystemReferenceIndex(Name);
}

void UPropertiesComponent::GetNiagaraSystemReferenceArray(FName Name, bool& Exists, TArray<UNiagaraSystem*>& Values)
{
	const int32 Index = GetNiagaraSystemReferenceArrayIndex(Name);
	Exists = Index != INDEX_NONE;
	Values.Reset();
	if (Exists)
	{
		Values.Reserve(Properties_NiagaraSystemReference[Index].Values.Num());
		for (const TObjectPtr<UNiagaraSystem>& Value : Properties_NiagaraSystemReference[Index].Values)
		{
			Values.Add(Value.Get());
		}
	}
}

void UPropertiesComponent::SetNiagaraSystemReferenceArray_Implementation(FName Name, const TArray<UNiagaraSystem*>& Values)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::NiagaraSystemReference, true))
	{
		return;
	}

	const int32 Index = GetNiagaraSystemReferenceArrayIndex(Name);
	TArray<TObjectPtr<UNiagaraSystem>> StoredValues;
	StoredValues.Reserve(Values.Num());
	for (UNiagaraSystem* Value : Values)
	{
		StoredValues.Add(Value);
	}

	TArray<UNiagaraSystem*> Old;
	if (Index != INDEX_NONE)
	{
		Old.Reserve(Properties_NiagaraSystemReference[Index].Values.Num());
		for (const TObjectPtr<UNiagaraSystem>& Value : Properties_NiagaraSystemReference[Index].Values)
		{
			Old.Add(Value.Get());
		}
		Properties_NiagaraSystemReference[Index] = FProperty_NiagaraSystemReference(Name, StoredValues);
	}
	else
	{
		Properties_NiagaraSystemReference.Add(FProperty_NiagaraSystemReference(Name, StoredValues));
	}

	OnPropertySetOrClear_NiagaraSystemReferenceArray.Broadcast(Name, Values, Old, true);
}

void UPropertiesComponent::ClearNiagaraSystemReferenceArray_Implementation(FName Name)
{
	if (IsPropertyReadOnly(Name, EGameplayInteropDataType::NiagaraSystemReference, true))
	{
		return;
	}

	const int32 Index = GetNiagaraSystemReferenceArrayIndex(Name);
	if (Index == INDEX_NONE)
	{
		return;
	}

	TArray<UNiagaraSystem*> Old;
	Old.Reserve(Properties_NiagaraSystemReference[Index].Values.Num());
	for (const TObjectPtr<UNiagaraSystem>& Value : Properties_NiagaraSystemReference[Index].Values)
	{
		Old.Add(Value.Get());
	}

	Properties_NiagaraSystemReference.RemoveAt(Index);
	OnPropertySetOrClear_NiagaraSystemReferenceArray.Broadcast(Name, TArray<UNiagaraSystem*>(), Old, false);
}
