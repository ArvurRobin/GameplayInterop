/*
Copyright © 2027 Arvur GmbH / Robin Hasenbach.
*/

#include "PropertiesSystem/PropertiesComponent.h"
#include "PropertiesConfigSystem/PropertiesConfigComponent.h"
#include "Engine/Texture2D.h"
#include "Materials/MaterialInterface.h"
#include "Engine/StaticMesh.h"
#include "Engine/SkeletalMesh.h"
#include "Sound/SoundBase.h"
#include "NiagaraSystem.h"

namespace
{
	template <typename TPropArray>
	int32 FindIndexByName(const TPropArray& Array, FName Name)
	{
		for (int32 i = 0; i < Array.Num(); ++i)
		{
			if (Array[i].Name == Name)
			{
				return i;
			}
		}
		return INDEX_NONE;
	}

	template <typename TConfigMap>
	bool IsMapEntryReadOnly(const TConfigMap& Map, FName Name)
	{
		const auto* Found = Map.Find(Name);
		return Found && Found->Info.IsReadOnly;
	}

	template <typename TPropStruct, typename TValue>
	TValue GetSingleValueOrDefault(const TArray<TPropStruct>& Array, int32 Idx, const TValue& DefaultValue)
	{
		if (Idx == INDEX_NONE || Array[Idx].Values.Num() == 0)
		{
			return DefaultValue;
		}
		return Array[Idx].Values[0];
	}

	template <typename TObjectType>
	TArray<TObjectPtr<TObjectType>> ToObjectPtrArray(const TArray<TObjectType*>& RawValues)
	{
		TArray<TObjectPtr<TObjectType>> Result;
		Result.Reserve(RawValues.Num());
		for (TObjectType* Ptr : RawValues)
		{
			Result.Add(Ptr);
		}
		return Result;
	}

	template <typename TObjectType>
	TArray<TObjectType*> ToRawPtrArray(const TArray<TObjectPtr<TObjectType>>& PtrValues)
	{
		TArray<TObjectType*> Result;
		Result.Reserve(PtrValues.Num());
		for (const TObjectPtr<TObjectPtr<TObjectType>>& Ptr : PtrValues)
		{
			Result.Add(Ptr.Get());
		}
		return Result;
	}

	template <typename TObjectType>
	TArray<TObjectType*> ToRawPtrArrayDirect(const TArray<TObjectPtr<TObjectType>>& PtrValues)
	{
		TArray<TObjectType*> Result;
		Result.Reserve(PtrValues.Num());
		for (const TObjectPtr<TObjectType>& Ptr : PtrValues)
		{
			Result.Add(Ptr.Get());
		}
		return Result;
	}
}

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
		OnConfigInitialized_Server.AddDynamic(
			this,
			&UPropertiesComponent::HandleConfigInitializedOnServer
		);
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
	case EGameplayInteropDataType::Boolean: return IsMapEntryReadOnly(ConfigComponent->Configs_Bool, Name);
	case EGameplayInteropDataType::Byte: return IsMapEntryReadOnly(ConfigComponent->Configs_Byte, Name);
	case EGameplayInteropDataType::Integer: return IsMapEntryReadOnly(ConfigComponent->Configs_Integer, Name);
	case EGameplayInteropDataType::Integer64: return IsMapEntryReadOnly(ConfigComponent->Configs_Integer64, Name);
	case EGameplayInteropDataType::Float: return IsMapEntryReadOnly(ConfigComponent->Configs_Float, Name);
	case EGameplayInteropDataType::String: return IsMapEntryReadOnly(ConfigComponent->Configs_String, Name);
	case EGameplayInteropDataType::Vector: return IsMapEntryReadOnly(ConfigComponent->Configs_Vector, Name);
	case EGameplayInteropDataType::Rotator: return IsMapEntryReadOnly(ConfigComponent->Configs_Rotator, Name);
	case EGameplayInteropDataType::Transform: return IsMapEntryReadOnly(ConfigComponent->Configs_Transform, Name);
	case EGameplayInteropDataType::Vector2D: return IsMapEntryReadOnly(ConfigComponent->Configs_Vector2D, Name);
	case EGameplayInteropDataType::LinearColor: return IsMapEntryReadOnly(ConfigComponent->Configs_LinearColor, Name);
	case EGameplayInteropDataType::ActorObjectReference: return IsMapEntryReadOnly(ConfigComponent->Configs_ActorObjectReference, Name);
	case EGameplayInteropDataType::ActorClassReference: return IsMapEntryReadOnly(ConfigComponent->Configs_ActorClassReference, Name);
	case EGameplayInteropDataType::ObjectClassReference: return IsMapEntryReadOnly(ConfigComponent->Configs_ObjectClassReference, Name);
	case EGameplayInteropDataType::ActorComponentClassReference: return IsMapEntryReadOnly(ConfigComponent->Configs_ActorComponentClassReference, Name);
	case EGameplayInteropDataType::Texture2DReference: return IsMapEntryReadOnly(ConfigComponent->Configs_Texture2DReference, Name);
	case EGameplayInteropDataType::MaterialReference: return IsMapEntryReadOnly(ConfigComponent->Configs_MaterialReference, Name);
	case EGameplayInteropDataType::StaticMeshReference: return IsMapEntryReadOnly(ConfigComponent->Configs_StaticMeshReference, Name);
	case EGameplayInteropDataType::SkeletalMeshReference: return IsMapEntryReadOnly(ConfigComponent->Configs_SkeletalMeshReference, Name);
	case EGameplayInteropDataType::SoundReference: return IsMapEntryReadOnly(ConfigComponent->Configs_SoundReference, Name);
	case EGameplayInteropDataType::NiagaraSystemReference: return IsMapEntryReadOnly(ConfigComponent->Configs_NiagaraSystemReference, Name);
	default: return false;
	}
}

bool UPropertiesComponent::HasAnyProperties() const
{
	return !(
		Properties_Bool.IsEmpty() && Properties_Byte.IsEmpty() && Properties_Integer.IsEmpty() &&
		Properties_Integer64.IsEmpty() && Properties_Float.IsEmpty() && Properties_String.IsEmpty() &&
		Properties_Vector.IsEmpty() && Properties_Rotator.IsEmpty() && Properties_Transform.IsEmpty() &&
		Properties_Vector2D.IsEmpty() && Properties_LinearColor.IsEmpty() &&
		Properties_ActorObjectReference.IsEmpty() && Properties_ActorClassReference.IsEmpty() &&
		Properties_ObjectReference.IsEmpty() && Properties_ObjectClassReference.IsEmpty() &&
		Properties_ActorComponentObjectReference.IsEmpty() && Properties_ActorComponentClassReference.IsEmpty() &&
		Properties_Texture2DReference.IsEmpty() && Properties_MaterialReference.IsEmpty() &&
		Properties_StaticMeshReference.IsEmpty() && Properties_SkeletalMeshReference.IsEmpty() &&
		Properties_SoundReference.IsEmpty() && Properties_NiagaraSystemReference.IsEmpty()
		);
}

// Bool
int32 UPropertiesComponent::GetBoolIndex(FName Name) const { return FindIndexByName(Properties_Bool, Name); }
void UPropertiesComponent::GetBool(FName Name, bool& Exists, bool& Value) { const int32 Idx = GetBoolIndex(Name); Exists = Idx != INDEX_NONE; Value = GetSingleValueOrDefault(Properties_Bool, Idx, false); }
void UPropertiesComponent::SetBool_Implementation(FName Name, bool Value) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Boolean, false)) return; const int32 Idx = GetBoolIndex(Name); const bool Old = GetSingleValueOrDefault(Properties_Bool, Idx, false); if (Idx != INDEX_NONE) Properties_Bool[Idx] = FProperty_Bool(Name, Value); else Properties_Bool.Add(FProperty_Bool(Name, Value)); OnPropertySetOrClear_Bool.Broadcast(Name, Value, Old, true); }
void UPropertiesComponent::ClearBool_Implementation(FName Name) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Boolean, false)) return; const int32 Idx = GetBoolIndex(Name); if (Idx == INDEX_NONE) return; const bool Old = GetSingleValueOrDefault(Properties_Bool, Idx, false); Properties_Bool.RemoveAt(Idx); OnPropertySetOrClear_Bool.Broadcast(Name, false, Old, false); }
int32 UPropertiesComponent::GetBoolArrayIndex(FName Name) const { return GetBoolIndex(Name); }
void UPropertiesComponent::GetBoolArray(FName Name, bool& Exists, TArray<bool>& Values) { const int32 Idx = GetBoolArrayIndex(Name); Exists = Idx != INDEX_NONE; Values = Exists ? Properties_Bool[Idx].Values : TArray<bool>(); }
void UPropertiesComponent::SetBoolArray_Implementation(FName Name, const TArray<bool>& Values) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Boolean, true)) return; const int32 Idx = GetBoolArrayIndex(Name); TArray<bool> Old; if (Idx != INDEX_NONE) { Old = Properties_Bool[Idx].Values; Properties_Bool[Idx] = FProperty_Bool(Name, Values); } else { Properties_Bool.Add(FProperty_Bool(Name, Values)); } OnPropertySetOrClear_BoolArray.Broadcast(Name, Values, Old, true); }
void UPropertiesComponent::ClearBoolArray_Implementation(FName Name) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Boolean, true)) return; const int32 Idx = GetBoolArrayIndex(Name); if (Idx == INDEX_NONE) return; const TArray<bool> Old = Properties_Bool[Idx].Values; Properties_Bool.RemoveAt(Idx); OnPropertySetOrClear_BoolArray.Broadcast(Name, TArray<bool>(), Old, false); }

// Byte
int32 UPropertiesComponent::GetByteIndex(FName Name) const { return FindIndexByName(Properties_Byte, Name); }
void UPropertiesComponent::GetByte(FName Name, bool& Exists, uint8& Value) { const int32 Idx = GetByteIndex(Name); Exists = Idx != INDEX_NONE; Value = GetSingleValueOrDefault(Properties_Byte, Idx, static_cast<uint8>(0)); }
void UPropertiesComponent::SetByte_Implementation(FName Name, uint8 Value) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Byte, false)) return; const int32 Idx = GetByteIndex(Name); const uint8 Old = GetSingleValueOrDefault(Properties_Byte, Idx, static_cast<uint8>(0)); if (Idx != INDEX_NONE) Properties_Byte[Idx] = FProperty_Byte(Name, Value); else Properties_Byte.Add(FProperty_Byte(Name, Value)); OnPropertySetOrClear_Byte.Broadcast(Name, Value, Old, true); }
void UPropertiesComponent::ClearByte_Implementation(FName Name) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Byte, false)) return; const int32 Idx = GetByteIndex(Name); if (Idx == INDEX_NONE) return; const uint8 Old = GetSingleValueOrDefault(Properties_Byte, Idx, static_cast<uint8>(0)); Properties_Byte.RemoveAt(Idx); OnPropertySetOrClear_Byte.Broadcast(Name, 0, Old, false); }
int32 UPropertiesComponent::GetByteArrayIndex(FName Name) const { return GetByteIndex(Name); }
void UPropertiesComponent::GetByteArray(FName Name, bool& Exists, TArray<uint8>& Values) { const int32 Idx = GetByteArrayIndex(Name); Exists = Idx != INDEX_NONE; Values = Exists ? Properties_Byte[Idx].Values : TArray<uint8>(); }
void UPropertiesComponent::SetByteArray_Implementation(FName Name, const TArray<uint8>& Values) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Byte, true)) return; const int32 Idx = GetByteArrayIndex(Name); TArray<uint8> Old; if (Idx != INDEX_NONE) { Old = Properties_Byte[Idx].Values; Properties_Byte[Idx] = FProperty_Byte(Name, Values); } else { Properties_Byte.Add(FProperty_Byte(Name, Values)); } OnPropertySetOrClear_ByteArray.Broadcast(Name, Values, Old, true); }
void UPropertiesComponent::ClearByteArray_Implementation(FName Name) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Byte, true)) return; const int32 Idx = GetByteArrayIndex(Name); if (Idx == INDEX_NONE) return; const TArray<uint8> Old = Properties_Byte[Idx].Values; Properties_Byte.RemoveAt(Idx); OnPropertySetOrClear_ByteArray.Broadcast(Name, TArray<uint8>(), Old, false); }

// Integer
int32 UPropertiesComponent::GetIntegerIndex(FName Name) const { return FindIndexByName(Properties_Integer, Name); }
void UPropertiesComponent::GetInteger(FName Name, bool& Exists, int32& Value) { const int32 Idx = GetIntegerIndex(Name); Exists = Idx != INDEX_NONE; Value = GetSingleValueOrDefault(Properties_Integer, Idx, 0); }
void UPropertiesComponent::SetInteger_Implementation(FName Name, int32 Value) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Integer, false)) return; const int32 Idx = GetIntegerIndex(Name); const int32 Old = GetSingleValueOrDefault(Properties_Integer, Idx, 0); if (Idx != INDEX_NONE) Properties_Integer[Idx] = FProperty_Integer(Name, Value); else Properties_Integer.Add(FProperty_Integer(Name, Value)); OnPropertySetOrClear_Integer.Broadcast(Name, Value, Old, true); }
void UPropertiesComponent::ClearInteger_Implementation(FName Name) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Integer, false)) return; const int32 Idx = GetIntegerIndex(Name); if (Idx == INDEX_NONE) return; const int32 Old = GetSingleValueOrDefault(Properties_Integer, Idx, 0); Properties_Integer.RemoveAt(Idx); OnPropertySetOrClear_Integer.Broadcast(Name, 0, Old, false); }
int32 UPropertiesComponent::GetIntegerArrayIndex(FName Name) const { return GetIntegerIndex(Name); }
void UPropertiesComponent::GetIntegerArray(FName Name, bool& Exists, TArray<int32>& Values) { const int32 Idx = GetIntegerArrayIndex(Name); Exists = Idx != INDEX_NONE; Values = Exists ? Properties_Integer[Idx].Values : TArray<int32>(); }
void UPropertiesComponent::SetIntegerArray_Implementation(FName Name, const TArray<int32>& Values) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Integer, true)) return; const int32 Idx = GetIntegerArrayIndex(Name); TArray<int32> Old; if (Idx != INDEX_NONE) { Old = Properties_Integer[Idx].Values; Properties_Integer[Idx] = FProperty_Integer(Name, Values); } else { Properties_Integer.Add(FProperty_Integer(Name, Values)); } OnPropertySetOrClear_IntegerArray.Broadcast(Name, Values, Old, true); }
void UPropertiesComponent::ClearIntegerArray_Implementation(FName Name) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Integer, true)) return; const int32 Idx = GetIntegerArrayIndex(Name); if (Idx == INDEX_NONE) return; const TArray<int32> Old = Properties_Integer[Idx].Values; Properties_Integer.RemoveAt(Idx); OnPropertySetOrClear_IntegerArray.Broadcast(Name, TArray<int32>(), Old, false); }

// Integer64
int32 UPropertiesComponent::GetInteger64Index(FName Name) const { return FindIndexByName(Properties_Integer64, Name); }
void UPropertiesComponent::GetInteger64(FName Name, bool& Exists, int64& Value) { const int32 Idx = GetInteger64Index(Name); Exists = Idx != INDEX_NONE; Value = GetSingleValueOrDefault(Properties_Integer64, Idx, static_cast<int64>(0)); }
void UPropertiesComponent::SetInteger64_Implementation(FName Name, int64 Value) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Integer64, false)) return; const int32 Idx = GetInteger64Index(Name); const int64 Old = GetSingleValueOrDefault(Properties_Integer64, Idx, static_cast<int64>(0)); if (Idx != INDEX_NONE) Properties_Integer64[Idx] = FProperty_Integer64(Name, Value); else Properties_Integer64.Add(FProperty_Integer64(Name, Value)); OnPropertySetOrClear_Integer64.Broadcast(Name, Value, Old, true); }
void UPropertiesComponent::ClearInteger64_Implementation(FName Name) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Integer64, false)) return; const int32 Idx = GetInteger64Index(Name); if (Idx == INDEX_NONE) return; const int64 Old = GetSingleValueOrDefault(Properties_Integer64, Idx, static_cast<int64>(0)); Properties_Integer64.RemoveAt(Idx); OnPropertySetOrClear_Integer64.Broadcast(Name, 0, Old, false); }
int32 UPropertiesComponent::GetInteger64ArrayIndex(FName Name) const { return GetInteger64Index(Name); }
void UPropertiesComponent::GetInteger64Array(FName Name, bool& Exists, TArray<int64>& Values) { const int32 Idx = GetInteger64ArrayIndex(Name); Exists = Idx != INDEX_NONE; Values = Exists ? Properties_Integer64[Idx].Values : TArray<int64>(); }
void UPropertiesComponent::SetInteger64Array_Implementation(FName Name, const TArray<int64>& Values) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Integer64, true)) return; const int32 Idx = GetInteger64ArrayIndex(Name); TArray<int64> Old; if (Idx != INDEX_NONE) { Old = Properties_Integer64[Idx].Values; Properties_Integer64[Idx] = FProperty_Integer64(Name, Values); } else { Properties_Integer64.Add(FProperty_Integer64(Name, Values)); } OnPropertySetOrClear_Integer64Array.Broadcast(Name, Values, Old, true); }
void UPropertiesComponent::ClearInteger64Array_Implementation(FName Name) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Integer64, true)) return; const int32 Idx = GetInteger64ArrayIndex(Name); if (Idx == INDEX_NONE) return; const TArray<int64> Old = Properties_Integer64[Idx].Values; Properties_Integer64.RemoveAt(Idx); OnPropertySetOrClear_Integer64Array.Broadcast(Name, TArray<int64>(), Old, false); }

// Float
int32 UPropertiesComponent::GetFloatIndex(FName Name) const { return FindIndexByName(Properties_Float, Name); }
void UPropertiesComponent::GetFloat(FName Name, bool& Exists, double& Value) { const int32 Idx = GetFloatIndex(Name); Exists = Idx != INDEX_NONE; Value = GetSingleValueOrDefault(Properties_Float, Idx, 0.0); }
void UPropertiesComponent::SetFloat_Implementation(FName Name, double Value) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Float, false)) return; const int32 Idx = GetFloatIndex(Name); const double Old = GetSingleValueOrDefault(Properties_Float, Idx, 0.0); if (Idx != INDEX_NONE) Properties_Float[Idx] = FProperty_Float(Name, Value); else Properties_Float.Add(FProperty_Float(Name, Value)); OnPropertySetOrClear_Float.Broadcast(Name, Value, Old, true); }
void UPropertiesComponent::ClearFloat_Implementation(FName Name) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Float, false)) return; const int32 Idx = GetFloatIndex(Name); if (Idx == INDEX_NONE) return; const double Old = GetSingleValueOrDefault(Properties_Float, Idx, 0.0); Properties_Float.RemoveAt(Idx); OnPropertySetOrClear_Float.Broadcast(Name, 0.0, Old, false); }
int32 UPropertiesComponent::GetFloatArrayIndex(FName Name) const { return GetFloatIndex(Name); }
void UPropertiesComponent::GetFloatArray(FName Name, bool& Exists, TArray<double>& Values) { const int32 Idx = GetFloatArrayIndex(Name); Exists = Idx != INDEX_NONE; Values = Exists ? Properties_Float[Idx].Values : TArray<double>(); }
void UPropertiesComponent::SetFloatArray_Implementation(FName Name, const TArray<double>& Values) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Float, true)) return; const int32 Idx = GetFloatArrayIndex(Name); TArray<double> Old; if (Idx != INDEX_NONE) { Old = Properties_Float[Idx].Values; Properties_Float[Idx] = FProperty_Float(Name, Values); } else { Properties_Float.Add(FProperty_Float(Name, Values)); } OnPropertySetOrClear_FloatArray.Broadcast(Name, Values, Old, true); }
void UPropertiesComponent::ClearFloatArray_Implementation(FName Name) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Float, true)) return; const int32 Idx = GetFloatArrayIndex(Name); if (Idx == INDEX_NONE) return; const TArray<double> Old = Properties_Float[Idx].Values; Properties_Float.RemoveAt(Idx); OnPropertySetOrClear_FloatArray.Broadcast(Name, TArray<double>(), Old, false); }

// String
int32 UPropertiesComponent::GetStringIndex(FName Name) const { return FindIndexByName(Properties_String, Name); }
void UPropertiesComponent::GetString(FName Name, bool& Exists, FString& Value) { const int32 Idx = GetStringIndex(Name); Exists = Idx != INDEX_NONE; Value = GetSingleValueOrDefault(Properties_String, Idx, FString()); }
void UPropertiesComponent::SetString_Implementation(FName Name, const FString& Value) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::String, false)) return; const int32 Idx = GetStringIndex(Name); const FString Old = GetSingleValueOrDefault(Properties_String, Idx, FString()); if (Idx != INDEX_NONE) Properties_String[Idx] = FProperty_String(Name, Value); else Properties_String.Add(FProperty_String(Name, Value)); OnPropertySetOrClear_String.Broadcast(Name, Value, Old, true); }
void UPropertiesComponent::ClearString_Implementation(FName Name) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::String, false)) return; const int32 Idx = GetStringIndex(Name); if (Idx == INDEX_NONE) return; const FString Old = GetSingleValueOrDefault(Properties_String, Idx, FString()); Properties_String.RemoveAt(Idx); OnPropertySetOrClear_String.Broadcast(Name, FString(), Old, false); }
int32 UPropertiesComponent::GetStringArrayIndex(FName Name) const { return GetStringIndex(Name); }
void UPropertiesComponent::GetStringArray(FName Name, bool& Exists, TArray<FString>& Values) { const int32 Idx = GetStringArrayIndex(Name); Exists = Idx != INDEX_NONE; Values = Exists ? Properties_String[Idx].Values : TArray<FString>(); }
void UPropertiesComponent::SetStringArray_Implementation(FName Name, const TArray<FString>& Values) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::String, true)) return; const int32 Idx = GetStringArrayIndex(Name); TArray<FString> Old; if (Idx != INDEX_NONE) { Old = Properties_String[Idx].Values; Properties_String[Idx] = FProperty_String(Name, Values); } else { Properties_String.Add(FProperty_String(Name, Values)); } OnPropertySetOrClear_StringArray.Broadcast(Name, Values, Old, true); }
void UPropertiesComponent::ClearStringArray_Implementation(FName Name) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::String, true)) return; const int32 Idx = GetStringArrayIndex(Name); if (Idx == INDEX_NONE) return; const TArray<FString> Old = Properties_String[Idx].Values; Properties_String.RemoveAt(Idx); OnPropertySetOrClear_StringArray.Broadcast(Name, TArray<FString>(), Old, false); }

// Vector
int32 UPropertiesComponent::GetVectorIndex(FName Name) const { return FindIndexByName(Properties_Vector, Name); }
void UPropertiesComponent::GetVector(FName Name, bool& Exists, FVector& Value) { const int32 Idx = GetVectorIndex(Name); Exists = Idx != INDEX_NONE; Value = GetSingleValueOrDefault(Properties_Vector, Idx, FVector::ZeroVector); }
void UPropertiesComponent::SetVector_Implementation(FName Name, FVector Value) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Vector, false)) return; const int32 Idx = GetVectorIndex(Name); const FVector Old = GetSingleValueOrDefault(Properties_Vector, Idx, FVector::ZeroVector); if (Idx != INDEX_NONE) Properties_Vector[Idx] = FProperty_Vector(Name, Value); else Properties_Vector.Add(FProperty_Vector(Name, Value)); OnPropertySetOrClear_Vector.Broadcast(Name, Value, Old, true); }
void UPropertiesComponent::ClearVector_Implementation(FName Name) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Vector, false)) return; const int32 Idx = GetVectorIndex(Name); if (Idx == INDEX_NONE) return; const FVector Old = GetSingleValueOrDefault(Properties_Vector, Idx, FVector::ZeroVector); Properties_Vector.RemoveAt(Idx); OnPropertySetOrClear_Vector.Broadcast(Name, FVector::ZeroVector, Old, false); }
int32 UPropertiesComponent::GetVectorArrayIndex(FName Name) const { return GetVectorIndex(Name); }
void UPropertiesComponent::GetVectorArray(FName Name, bool& Exists, TArray<FVector>& Values) { const int32 Idx = GetVectorArrayIndex(Name); Exists = Idx != INDEX_NONE; Values = Exists ? Properties_Vector[Idx].Values : TArray<FVector>(); }
void UPropertiesComponent::SetVectorArray_Implementation(FName Name, const TArray<FVector>& Values) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Vector, true)) return; const int32 Idx = GetVectorArrayIndex(Name); TArray<FVector> Old; if (Idx != INDEX_NONE) { Old = Properties_Vector[Idx].Values; Properties_Vector[Idx] = FProperty_Vector(Name, Values); } else { Properties_Vector.Add(FProperty_Vector(Name, Values)); } OnPropertySetOrClear_VectorArray.Broadcast(Name, Values, Old, true); }
void UPropertiesComponent::ClearVectorArray_Implementation(FName Name) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Vector, true)) return; const int32 Idx = GetVectorArrayIndex(Name); if (Idx == INDEX_NONE) return; const TArray<FVector> Old = Properties_Vector[Idx].Values; Properties_Vector.RemoveAt(Idx); OnPropertySetOrClear_VectorArray.Broadcast(Name, TArray<FVector>(), Old, false); }

// Rotator
int32 UPropertiesComponent::GetRotatorIndex(FName Name) const { return FindIndexByName(Properties_Rotator, Name); }
void UPropertiesComponent::GetRotator(FName Name, bool& Exists, FRotator& Value) { const int32 Idx = GetRotatorIndex(Name); Exists = Idx != INDEX_NONE; Value = GetSingleValueOrDefault(Properties_Rotator, Idx, FRotator::ZeroRotator); }
void UPropertiesComponent::SetRotator_Implementation(FName Name, FRotator Value) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Rotator, false)) return; const int32 Idx = GetRotatorIndex(Name); const FRotator Old = GetSingleValueOrDefault(Properties_Rotator, Idx, FRotator::ZeroRotator); if (Idx != INDEX_NONE) Properties_Rotator[Idx] = FProperty_Rotator(Name, Value); else Properties_Rotator.Add(FProperty_Rotator(Name, Value)); OnPropertySetOrClear_Rotator.Broadcast(Name, Value, Old, true); }
void UPropertiesComponent::ClearRotator_Implementation(FName Name) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Rotator, false)) return; const int32 Idx = GetRotatorIndex(Name); if (Idx == INDEX_NONE) return; const FRotator Old = GetSingleValueOrDefault(Properties_Rotator, Idx, FRotator::ZeroRotator); Properties_Rotator.RemoveAt(Idx); OnPropertySetOrClear_Rotator.Broadcast(Name, FRotator::ZeroRotator, Old, false); }
int32 UPropertiesComponent::GetRotatorArrayIndex(FName Name) const { return GetRotatorIndex(Name); }
void UPropertiesComponent::GetRotatorArray(FName Name, bool& Exists, TArray<FRotator>& Values) { const int32 Idx = GetRotatorArrayIndex(Name); Exists = Idx != INDEX_NONE; Values = Exists ? Properties_Rotator[Idx].Values : TArray<FRotator>(); }
void UPropertiesComponent::SetRotatorArray_Implementation(FName Name, const TArray<FRotator>& Values) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Rotator, true)) return; const int32 Idx = GetRotatorArrayIndex(Name); TArray<FRotator> Old; if (Idx != INDEX_NONE) { Old = Properties_Rotator[Idx].Values; Properties_Rotator[Idx] = FProperty_Rotator(Name, Values); } else { Properties_Rotator.Add(FProperty_Rotator(Name, Values)); } OnPropertySetOrClear_RotatorArray.Broadcast(Name, Values, Old, true); }
void UPropertiesComponent::ClearRotatorArray_Implementation(FName Name) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Rotator, true)) return; const int32 Idx = GetRotatorArrayIndex(Name); if (Idx == INDEX_NONE) return; const TArray<FRotator> Old = Properties_Rotator[Idx].Values; Properties_Rotator.RemoveAt(Idx); OnPropertySetOrClear_RotatorArray.Broadcast(Name, TArray<FRotator>(), Old, false); }

// Transform
int32 UPropertiesComponent::GetTransformIndex(FName Name) const { return FindIndexByName(Properties_Transform, Name); }
void UPropertiesComponent::GetTransform(FName Name, bool& Exists, FTransform& Value) { const int32 Idx = GetTransformIndex(Name); Exists = Idx != INDEX_NONE; Value = GetSingleValueOrDefault(Properties_Transform, Idx, FTransform::Identity); }
void UPropertiesComponent::SetTransform_Implementation(FName Name, FTransform Value) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Transform, false)) return; const int32 Idx = GetTransformIndex(Name); const FTransform Old = GetSingleValueOrDefault(Properties_Transform, Idx, FTransform::Identity); if (Idx != INDEX_NONE) Properties_Transform[Idx] = FProperty_Transform(Name, Value); else Properties_Transform.Add(FProperty_Transform(Name, Value)); OnPropertySetOrClear_Transform.Broadcast(Name, Value, Old, true); }
void UPropertiesComponent::ClearTransform_Implementation(FName Name) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Transform, false)) return; const int32 Idx = GetTransformIndex(Name); if (Idx == INDEX_NONE) return; const FTransform Old = GetSingleValueOrDefault(Properties_Transform, Idx, FTransform::Identity); Properties_Transform.RemoveAt(Idx); OnPropertySetOrClear_Transform.Broadcast(Name, FTransform::Identity, Old, false); }
int32 UPropertiesComponent::GetTransformArrayIndex(FName Name) const { return GetTransformIndex(Name); }
void UPropertiesComponent::GetTransformArray(FName Name, bool& Exists, TArray<FTransform>& Values) { const int32 Idx = GetTransformArrayIndex(Name); Exists = Idx != INDEX_NONE; Values = Exists ? Properties_Transform[Idx].Values : TArray<FTransform>(); }
void UPropertiesComponent::SetTransformArray_Implementation(FName Name, const TArray<FTransform>& Values) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Transform, true)) return; const int32 Idx = GetTransformArrayIndex(Name); TArray<FTransform> Old; if (Idx != INDEX_NONE) { Old = Properties_Transform[Idx].Values; Properties_Transform[Idx] = FProperty_Transform(Name, Values); } else { Properties_Transform.Add(FProperty_Transform(Name, Values)); } OnPropertySetOrClear_TransformArray.Broadcast(Name, Values, Old, true); }
void UPropertiesComponent::ClearTransformArray_Implementation(FName Name) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Transform, true)) return; const int32 Idx = GetTransformArrayIndex(Name); if (Idx == INDEX_NONE) return; const TArray<FTransform> Old = Properties_Transform[Idx].Values; Properties_Transform.RemoveAt(Idx); OnPropertySetOrClear_TransformArray.Broadcast(Name, TArray<FTransform>(), Old, false); }

// Vector2D
int32 UPropertiesComponent::GetVector2DIndex(FName Name) const { return FindIndexByName(Properties_Vector2D, Name); }
void UPropertiesComponent::GetVector2D(FName Name, bool& Exists, FVector2D& Value) { const int32 Idx = GetVector2DIndex(Name); Exists = Idx != INDEX_NONE; Value = GetSingleValueOrDefault(Properties_Vector2D, Idx, FVector2D::ZeroVector); }
void UPropertiesComponent::SetVector2D_Implementation(FName Name, FVector2D Value) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Vector2D, false)) return; const int32 Idx = GetVector2DIndex(Name); const FVector2D Old = GetSingleValueOrDefault(Properties_Vector2D, Idx, FVector2D::ZeroVector); if (Idx != INDEX_NONE) Properties_Vector2D[Idx] = FProperty_Vector2D(Name, Value); else Properties_Vector2D.Add(FProperty_Vector2D(Name, Value)); OnPropertySetOrClear_Vector2D.Broadcast(Name, Value, Old, true); }
void UPropertiesComponent::ClearVector2D_Implementation(FName Name) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Vector2D, false)) return; const int32 Idx = GetVector2DIndex(Name); if (Idx == INDEX_NONE) return; const FVector2D Old = GetSingleValueOrDefault(Properties_Vector2D, Idx, FVector2D::ZeroVector); Properties_Vector2D.RemoveAt(Idx); OnPropertySetOrClear_Vector2D.Broadcast(Name, FVector2D::ZeroVector, Old, false); }
int32 UPropertiesComponent::GetVector2DArrayIndex(FName Name) const { return GetVector2DIndex(Name); }
void UPropertiesComponent::GetVector2DArray(FName Name, bool& Exists, TArray<FVector2D>& Values) { const int32 Idx = GetVector2DArrayIndex(Name); Exists = Idx != INDEX_NONE; Values = Exists ? Properties_Vector2D[Idx].Values : TArray<FVector2D>(); }
void UPropertiesComponent::SetVector2DArray_Implementation(FName Name, const TArray<FVector2D>& Values) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Vector2D, true)) return; const int32 Idx = GetVector2DArrayIndex(Name); TArray<FVector2D> Old; if (Idx != INDEX_NONE) { Old = Properties_Vector2D[Idx].Values; Properties_Vector2D[Idx] = FProperty_Vector2D(Name, Values); } else { Properties_Vector2D.Add(FProperty_Vector2D(Name, Values)); } OnPropertySetOrClear_Vector2DArray.Broadcast(Name, Values, Old, true); }
void UPropertiesComponent::ClearVector2DArray_Implementation(FName Name) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Vector2D, true)) return; const int32 Idx = GetVector2DArrayIndex(Name); if (Idx == INDEX_NONE) return; const TArray<FVector2D> Old = Properties_Vector2D[Idx].Values; Properties_Vector2D.RemoveAt(Idx); OnPropertySetOrClear_Vector2DArray.Broadcast(Name, TArray<FVector2D>(), Old, false); }

// LinearColor
int32 UPropertiesComponent::GetLinearColorIndex(FName Name) const { return FindIndexByName(Properties_LinearColor, Name); }
void UPropertiesComponent::GetLinearColor(FName Name, bool& Exists, FLinearColor& Value) { const int32 Idx = GetLinearColorIndex(Name); Exists = Idx != INDEX_NONE; Value = GetSingleValueOrDefault(Properties_LinearColor, Idx, FLinearColor::Transparent); }
void UPropertiesComponent::SetLinearColor_Implementation(FName Name, FLinearColor Value) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::LinearColor, false)) return; const int32 Idx = GetLinearColorIndex(Name); const FLinearColor Old = GetSingleValueOrDefault(Properties_LinearColor, Idx, FLinearColor::Black); if (Idx != INDEX_NONE) Properties_LinearColor[Idx] = FProperty_LinearColor(Name, Value); else Properties_LinearColor.Add(FProperty_LinearColor(Name, Value)); OnPropertySetOrClear_LinearColor.Broadcast(Name, Value, Old, true); }
void UPropertiesComponent::ClearLinearColor_Implementation(FName Name) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::LinearColor, false)) return; const int32 Idx = GetLinearColorIndex(Name); if (Idx == INDEX_NONE) return; const FLinearColor Old = GetSingleValueOrDefault(Properties_LinearColor, Idx, FLinearColor::Black); Properties_LinearColor.RemoveAt(Idx); OnPropertySetOrClear_LinearColor.Broadcast(Name, FLinearColor::Black, Old, false); }
int32 UPropertiesComponent::GetLinearColorArrayIndex(FName Name) const { return GetLinearColorIndex(Name); }
void UPropertiesComponent::GetLinearColorArray(FName Name, bool& Exists, TArray<FLinearColor>& Values) { const int32 Idx = GetLinearColorArrayIndex(Name); Exists = Idx != INDEX_NONE; Values = Exists ? Properties_LinearColor[Idx].Values : TArray<FLinearColor>(); }
void UPropertiesComponent::SetLinearColorArray_Implementation(FName Name, const TArray<FLinearColor>& Values) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::LinearColor, true)) return; const int32 Idx = GetLinearColorArrayIndex(Name); TArray<FLinearColor> Old; if (Idx != INDEX_NONE) { Old = Properties_LinearColor[Idx].Values; Properties_LinearColor[Idx] = FProperty_LinearColor(Name, Values); } else { Properties_LinearColor.Add(FProperty_LinearColor(Name, Values)); } OnPropertySetOrClear_LinearColorArray.Broadcast(Name, Values, Old, true); }
void UPropertiesComponent::ClearLinearColorArray_Implementation(FName Name) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::LinearColor, true)) return; const int32 Idx = GetLinearColorArrayIndex(Name); if (Idx == INDEX_NONE) return; const TArray<FLinearColor> Old = Properties_LinearColor[Idx].Values; Properties_LinearColor.RemoveAt(Idx); OnPropertySetOrClear_LinearColorArray.Broadcast(Name, TArray<FLinearColor>(), Old, false); }

// ActorObjectReference
int32 UPropertiesComponent::GetActorObjectReferenceIndex(FName Name) const { return FindIndexByName(Properties_ActorObjectReference, Name); }
AActor* UPropertiesComponent::GetActorObjectReference(FName Name, bool& Exists) { const int32 Idx = GetActorObjectReferenceIndex(Name); Exists = Idx != INDEX_NONE; return GetSingleValueOrDefault<FProperty_ActorObjectReference, TObjectPtr<AActor>>(Properties_ActorObjectReference, Idx, nullptr).Get(); }
void UPropertiesComponent::SetActorObjectReference_Implementation(FName Name, AActor* Value) { const int32 Idx = GetActorObjectReferenceIndex(Name); AActor* Old = GetSingleValueOrDefault<FProperty_ActorObjectReference, TObjectPtr<AActor>>(Properties_ActorObjectReference, Idx, nullptr).Get(); if (Idx != INDEX_NONE) Properties_ActorObjectReference[Idx] = FProperty_ActorObjectReference(Name, Value); else Properties_ActorObjectReference.Add(FProperty_ActorObjectReference(Name, Value)); OnPropertySetOrClear_ActorObjectReference.Broadcast(Name, Value, Old, true); }
void UPropertiesComponent::ClearActorObjectReference_Implementation(FName Name) { const int32 Idx = GetActorObjectReferenceIndex(Name); if (Idx == INDEX_NONE) return; AActor* Old = GetSingleValueOrDefault<FProperty_ActorObjectReference, TObjectPtr<AActor>>(Properties_ActorObjectReference, Idx, nullptr).Get(); Properties_ActorObjectReference.RemoveAt(Idx); OnPropertySetOrClear_ActorObjectReference.Broadcast(Name, nullptr, Old, false); }
int32 UPropertiesComponent::GetActorObjectReferenceArrayIndex(FName Name) const { return GetActorObjectReferenceIndex(Name); }
void UPropertiesComponent::GetActorObjectReferenceArray(FName Name, bool& Exists, TArray<AActor*>& Values) { const int32 Idx = GetActorObjectReferenceArrayIndex(Name); Exists = Idx != INDEX_NONE; Values = Exists ? ToRawPtrArrayDirect(Properties_ActorObjectReference[Idx].Values) : TArray<AActor*>(); }
void UPropertiesComponent::SetActorObjectReferenceArray_Implementation(FName Name, const TArray<AActor*>& Values) { const int32 Idx = GetActorObjectReferenceArrayIndex(Name); TArray<AActor*> Old; if (Idx != INDEX_NONE) { Old = ToRawPtrArrayDirect(Properties_ActorObjectReference[Idx].Values); Properties_ActorObjectReference[Idx] = FProperty_ActorObjectReference(Name, ToObjectPtrArray(Values)); } else { Properties_ActorObjectReference.Add(FProperty_ActorObjectReference(Name, ToObjectPtrArray(Values))); } OnPropertySetOrClear_ActorObjectReferenceArray.Broadcast(Name, Values, Old, true); }
void UPropertiesComponent::ClearActorObjectReferenceArray_Implementation(FName Name) { const int32 Idx = GetActorObjectReferenceArrayIndex(Name); if (Idx == INDEX_NONE) return; TArray<AActor*> Old = ToRawPtrArrayDirect(Properties_ActorObjectReference[Idx].Values); Properties_ActorObjectReference.RemoveAt(Idx); OnPropertySetOrClear_ActorObjectReferenceArray.Broadcast(Name, TArray<AActor*>(), Old, false); }

// ActorClassReference
int32 UPropertiesComponent::GetActorClassReferenceIndex(FName Name) const { return FindIndexByName(Properties_ActorClassReference, Name); }
TSubclassOf<AActor> UPropertiesComponent::GetActorClassReference(FName Name, bool& Exists) { const int32 Idx = GetActorClassReferenceIndex(Name); Exists = Idx != INDEX_NONE; return GetSingleValueOrDefault<FProperty_ActorClassReference, TSubclassOf<AActor>>(Properties_ActorClassReference, Idx, nullptr); }
void UPropertiesComponent::SetActorClassReference_Implementation(FName Name, TSubclassOf<AActor> Value) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::ActorClassReference, false)) return; const int32 Idx = GetActorClassReferenceIndex(Name); TSubclassOf<AActor> Old = GetSingleValueOrDefault<FProperty_ActorClassReference, TSubclassOf<AActor>>(Properties_ActorClassReference, Idx, nullptr); if (Idx != INDEX_NONE) Properties_ActorClassReference[Idx] = FProperty_ActorClassReference(Name, Value); else Properties_ActorClassReference.Add(FProperty_ActorClassReference(Name, Value)); OnPropertySetOrClear_ActorClassReference.Broadcast(Name, Value, Old, true); }
void UPropertiesComponent::ClearActorClassReference_Implementation(FName Name) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::ActorClassReference, false)) return; const int32 Idx = GetActorClassReferenceIndex(Name); if (Idx == INDEX_NONE) return; TSubclassOf<AActor> Old = GetSingleValueOrDefault<FProperty_ActorClassReference, TSubclassOf<AActor>>(Properties_ActorClassReference, Idx, nullptr); Properties_ActorClassReference.RemoveAt(Idx); OnPropertySetOrClear_ActorClassReference.Broadcast(Name, nullptr, Old, false); }
int32 UPropertiesComponent::GetActorClassReferenceArrayIndex(FName Name) const { return GetActorClassReferenceIndex(Name); }
void UPropertiesComponent::GetActorClassReferenceArray(FName Name, bool& Exists, TArray<TSubclassOf<AActor>>& Values) { const int32 Idx = GetActorClassReferenceArrayIndex(Name); Exists = Idx != INDEX_NONE; Values = Exists ? Properties_ActorClassReference[Idx].Values : TArray<TSubclassOf<AActor>>(); }
void UPropertiesComponent::SetActorClassReferenceArray_Implementation(FName Name, const TArray<TSubclassOf<AActor>>& Values) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::ActorClassReference, true)) return; const int32 Idx = GetActorClassReferenceArrayIndex(Name); TArray<TSubclassOf<AActor>> Old; if (Idx != INDEX_NONE) { Old = Properties_ActorClassReference[Idx].Values; Properties_ActorClassReference[Idx] = FProperty_ActorClassReference(Name, Values); } else { Properties_ActorClassReference.Add(FProperty_ActorClassReference(Name, Values)); } OnPropertySetOrClear_ActorClassReferenceArray.Broadcast(Name, Values, Old, true); }
void UPropertiesComponent::ClearActorClassReferenceArray_Implementation(FName Name) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::ActorClassReference, true)) return; const int32 Idx = GetActorClassReferenceArrayIndex(Name); if (Idx == INDEX_NONE) return; const TArray<TSubclassOf<AActor>> Old = Properties_ActorClassReference[Idx].Values; Properties_ActorClassReference.RemoveAt(Idx); OnPropertySetOrClear_ActorClassReferenceArray.Broadcast(Name, TArray<TSubclassOf<AActor>>(), Old, false); }

// ObjectReference
int32 UPropertiesComponent::GetObjectReferenceIndex(FName Name) const { return FindIndexByName(Properties_ObjectReference, Name); }
UObject* UPropertiesComponent::GetObjectReference(FName Name, bool& Exists) { const int32 Idx = GetObjectReferenceIndex(Name); Exists = Idx != INDEX_NONE; return GetSingleValueOrDefault<FProperty_ObjectReference, TObjectPtr<UObject>>(Properties_ObjectReference, Idx, nullptr).Get(); }
void UPropertiesComponent::SetObjectReference_Implementation(FName Name, UObject* Value) { const int32 Idx = GetObjectReferenceIndex(Name); UObject* Old = GetSingleValueOrDefault<FProperty_ObjectReference, TObjectPtr<UObject>>(Properties_ObjectReference, Idx, nullptr).Get(); if (Idx != INDEX_NONE) Properties_ObjectReference[Idx] = FProperty_ObjectReference(Name, Value); else Properties_ObjectReference.Add(FProperty_ObjectReference(Name, Value)); OnPropertySetOrClear_ObjectReference.Broadcast(Name, Value, Old, true); }
void UPropertiesComponent::ClearObjectReference_Implementation(FName Name) { const int32 Idx = GetObjectReferenceIndex(Name); if (Idx == INDEX_NONE) return; UObject* Old = GetSingleValueOrDefault<FProperty_ObjectReference, TObjectPtr<UObject>>(Properties_ObjectReference, Idx, nullptr).Get(); Properties_ObjectReference.RemoveAt(Idx); OnPropertySetOrClear_ObjectReference.Broadcast(Name, nullptr, Old, false); }
int32 UPropertiesComponent::GetObjectReferenceArrayIndex(FName Name) const { return GetObjectReferenceIndex(Name); }
void UPropertiesComponent::GetObjectReferenceArray(FName Name, bool& Exists, TArray<UObject*>& Values) { const int32 Idx = GetObjectReferenceArrayIndex(Name); Exists = Idx != INDEX_NONE; Values = Exists ? ToRawPtrArrayDirect(Properties_ObjectReference[Idx].Values) : TArray<UObject*>(); }
void UPropertiesComponent::SetObjectReferenceArray_Implementation(FName Name, const TArray<UObject*>& Values) { const int32 Idx = GetObjectReferenceArrayIndex(Name); TArray<UObject*> Old; if (Idx != INDEX_NONE) { Old = ToRawPtrArrayDirect(Properties_ObjectReference[Idx].Values); Properties_ObjectReference[Idx] = FProperty_ObjectReference(Name, ToObjectPtrArray(Values)); } else { Properties_ObjectReference.Add(FProperty_ObjectReference(Name, ToObjectPtrArray(Values))); } OnPropertySetOrClear_ObjectReferenceArray.Broadcast(Name, Values, Old, true); }
void UPropertiesComponent::ClearObjectReferenceArray_Implementation(FName Name) { const int32 Idx = GetObjectReferenceArrayIndex(Name); if (Idx == INDEX_NONE) return; TArray<UObject*> Old = ToRawPtrArrayDirect(Properties_ObjectReference[Idx].Values); Properties_ObjectReference.RemoveAt(Idx); OnPropertySetOrClear_ObjectReferenceArray.Broadcast(Name, TArray<UObject*>(), Old, false); }

// ObjectClassReference
int32 UPropertiesComponent::GetObjectClassReferenceIndex(FName Name) const { return FindIndexByName(Properties_ObjectClassReference, Name); }
TSubclassOf<UObject> UPropertiesComponent::GetObjectClassReference(FName Name, bool& Exists) { const int32 Idx = GetObjectClassReferenceIndex(Name); Exists = Idx != INDEX_NONE; return GetSingleValueOrDefault<FProperty_ObjectClassReference, TSubclassOf<UObject>>(Properties_ObjectClassReference, Idx, nullptr); }
void UPropertiesComponent::SetObjectClassReference_Implementation(FName Name, TSubclassOf<UObject> Value) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::ObjectClassReference, false)) return; const int32 Idx = GetObjectClassReferenceIndex(Name); TSubclassOf<UObject> Old = GetSingleValueOrDefault<FProperty_ObjectClassReference, TSubclassOf<UObject>>(Properties_ObjectClassReference, Idx, nullptr); if (Idx != INDEX_NONE) Properties_ObjectClassReference[Idx] = FProperty_ObjectClassReference(Name, Value); else Properties_ObjectClassReference.Add(FProperty_ObjectClassReference(Name, Value)); OnPropertySetOrClear_ObjectClassReference.Broadcast(Name, Value, Old, true); }
void UPropertiesComponent::ClearObjectClassReference_Implementation(FName Name) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::ObjectClassReference, false)) return; const int32 Idx = GetObjectClassReferenceIndex(Name); if (Idx == INDEX_NONE) return; TSubclassOf<UObject> Old = GetSingleValueOrDefault<FProperty_ObjectClassReference, TSubclassOf<UObject>>(Properties_ObjectClassReference, Idx, nullptr); Properties_ObjectClassReference.RemoveAt(Idx); OnPropertySetOrClear_ObjectClassReference.Broadcast(Name, nullptr, Old, false); }
int32 UPropertiesComponent::GetObjectClassReferenceArrayIndex(FName Name) const { return GetObjectClassReferenceIndex(Name); }
void UPropertiesComponent::GetObjectClassReferenceArray(FName Name, bool& Exists, TArray<TSubclassOf<UObject>>& Values) { const int32 Idx = GetObjectClassReferenceArrayIndex(Name); Exists = Idx != INDEX_NONE; Values = Exists ? Properties_ObjectClassReference[Idx].Values : TArray<TSubclassOf<UObject>>(); }
void UPropertiesComponent::SetObjectClassReferenceArray_Implementation(FName Name, const TArray<TSubclassOf<UObject>>& Values) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::ObjectClassReference, true)) return; const int32 Idx = GetObjectClassReferenceArrayIndex(Name); TArray<TSubclassOf<UObject>> Old; if (Idx != INDEX_NONE) { Old = Properties_ObjectClassReference[Idx].Values; Properties_ObjectClassReference[Idx] = FProperty_ObjectClassReference(Name, Values); } else { Properties_ObjectClassReference.Add(FProperty_ObjectClassReference(Name, Values)); } OnPropertySetOrClear_ObjectClassReferenceArray.Broadcast(Name, Values, Old, true); }
void UPropertiesComponent::ClearObjectClassReferenceArray_Implementation(FName Name) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::ObjectClassReference, true)) return; const int32 Idx = GetObjectClassReferenceArrayIndex(Name); if (Idx == INDEX_NONE) return; const TArray<TSubclassOf<UObject>> Old = Properties_ObjectClassReference[Idx].Values; Properties_ObjectClassReference.RemoveAt(Idx); OnPropertySetOrClear_ObjectClassReferenceArray.Broadcast(Name, TArray<TSubclassOf<UObject>>(), Old, false); }

// ActorComponentObjectReference
int32 UPropertiesComponent::GetActorComponentObjectReferenceIndex(FName Name) const { return FindIndexByName(Properties_ActorComponentObjectReference, Name); }
UActorComponent* UPropertiesComponent::GetActorComponentObjectReference(FName Name, bool& Exists) { const int32 Idx = GetActorComponentObjectReferenceIndex(Name); Exists = Idx != INDEX_NONE; return GetSingleValueOrDefault<FProperty_ActorComponentObjectReference, TObjectPtr<UActorComponent>>(Properties_ActorComponentObjectReference, Idx, nullptr).Get(); }
void UPropertiesComponent::SetActorComponentObjectReference_Implementation(FName Name, UActorComponent* Value) { const int32 Idx = GetActorComponentObjectReferenceIndex(Name); UActorComponent* Old = GetSingleValueOrDefault<FProperty_ActorComponentObjectReference, TObjectPtr<UActorComponent>>(Properties_ActorComponentObjectReference, Idx, nullptr).Get(); if (Idx != INDEX_NONE) Properties_ActorComponentObjectReference[Idx] = FProperty_ActorComponentObjectReference(Name, Value); else Properties_ActorComponentObjectReference.Add(FProperty_ActorComponentObjectReference(Name, Value)); OnPropertySetOrClear_ActorComponentObjectReference.Broadcast(Name, Value, Old, true); }
void UPropertiesComponent::ClearActorComponentObjectReference_Implementation(FName Name) { const int32 Idx = GetActorComponentObjectReferenceIndex(Name); if (Idx == INDEX_NONE) return; UActorComponent* Old = GetSingleValueOrDefault<FProperty_ActorComponentObjectReference, TObjectPtr<UActorComponent>>(Properties_ActorComponentObjectReference, Idx, nullptr).Get(); Properties_ActorComponentObjectReference.RemoveAt(Idx); OnPropertySetOrClear_ActorComponentObjectReference.Broadcast(Name, nullptr, Old, false); }
int32 UPropertiesComponent::GetActorComponentObjectReferenceArrayIndex(FName Name) const { return GetActorComponentObjectReferenceIndex(Name); }
void UPropertiesComponent::GetActorComponentObjectReferenceArray(FName Name, bool& Exists, TArray<UActorComponent*>& Values) { const int32 Idx = GetActorComponentObjectReferenceArrayIndex(Name); Exists = Idx != INDEX_NONE; Values = Exists ? ToRawPtrArrayDirect(Properties_ActorComponentObjectReference[Idx].Values) : TArray<UActorComponent*>(); }
void UPropertiesComponent::SetActorComponentObjectReferenceArray_Implementation(FName Name, const TArray<UActorComponent*>& Values) { const int32 Idx = GetActorComponentObjectReferenceArrayIndex(Name); TArray<UActorComponent*> Old; if (Idx != INDEX_NONE) { Old = ToRawPtrArrayDirect(Properties_ActorComponentObjectReference[Idx].Values); Properties_ActorComponentObjectReference[Idx] = FProperty_ActorComponentObjectReference(Name, ToObjectPtrArray(Values)); } else { Properties_ActorComponentObjectReference.Add(FProperty_ActorComponentObjectReference(Name, ToObjectPtrArray(Values))); } OnPropertySetOrClear_ActorComponentObjectReferenceArray.Broadcast(Name, Values, Old, true); }
void UPropertiesComponent::ClearActorComponentObjectReferenceArray_Implementation(FName Name) { const int32 Idx = GetActorComponentObjectReferenceArrayIndex(Name); if (Idx == INDEX_NONE) return; TArray<UActorComponent*> Old = ToRawPtrArrayDirect(Properties_ActorComponentObjectReference[Idx].Values); Properties_ActorComponentObjectReference.RemoveAt(Idx); OnPropertySetOrClear_ActorComponentObjectReferenceArray.Broadcast(Name, TArray<UActorComponent*>(), Old, false); }

// ActorComponentClassReference
int32 UPropertiesComponent::GetActorComponentClassReferenceIndex(FName Name) const { return FindIndexByName(Properties_ActorComponentClassReference, Name); }
TSubclassOf<UActorComponent> UPropertiesComponent::GetActorComponentClassReference(FName Name, bool& Exists) { const int32 Idx = GetActorComponentClassReferenceIndex(Name); Exists = Idx != INDEX_NONE; return GetSingleValueOrDefault<FProperty_ActorComponentClassReference, TSubclassOf<UActorComponent>>(Properties_ActorComponentClassReference, Idx, nullptr); }
void UPropertiesComponent::SetActorComponentClassReference_Implementation(FName Name, TSubclassOf<UActorComponent> Value) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::ActorComponentClassReference, false)) return; const int32 Idx = GetActorComponentClassReferenceIndex(Name); TSubclassOf<UActorComponent> Old = GetSingleValueOrDefault<FProperty_ActorComponentClassReference, TSubclassOf<UActorComponent>>(Properties_ActorComponentClassReference, Idx, nullptr); if (Idx != INDEX_NONE) Properties_ActorComponentClassReference[Idx] = FProperty_ActorComponentClassReference(Name, Value); else Properties_ActorComponentClassReference.Add(FProperty_ActorComponentClassReference(Name, Value)); OnPropertySetOrClear_ActorComponentClassReference.Broadcast(Name, Value, Old, true); }
void UPropertiesComponent::ClearActorComponentClassReference_Implementation(FName Name) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::ActorComponentClassReference, false)) return; const int32 Idx = GetActorComponentClassReferenceIndex(Name); if (Idx == INDEX_NONE) return; TSubclassOf<UActorComponent> Old = GetSingleValueOrDefault<FProperty_ActorComponentClassReference, TSubclassOf<UActorComponent>>(Properties_ActorComponentClassReference, Idx, nullptr); Properties_ActorComponentClassReference.RemoveAt(Idx); OnPropertySetOrClear_ActorComponentClassReference.Broadcast(Name, nullptr, Old, false); }
int32 UPropertiesComponent::GetActorComponentClassReferenceArrayIndex(FName Name) const { return GetActorComponentClassReferenceIndex(Name); }
void UPropertiesComponent::GetActorComponentClassReferenceArray(FName Name, bool& Exists, TArray<TSubclassOf<UActorComponent>>& Values) { const int32 Idx = GetActorComponentClassReferenceArrayIndex(Name); Exists = Idx != INDEX_NONE; Values = Exists ? Properties_ActorComponentClassReference[Idx].Values : TArray<TSubclassOf<UActorComponent>>(); }
void UPropertiesComponent::SetActorComponentClassReferenceArray_Implementation(FName Name, const TArray<TSubclassOf<UActorComponent>>& Values) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::ActorComponentClassReference, true)) return; const int32 Idx = GetActorComponentClassReferenceArrayIndex(Name); TArray<TSubclassOf<UActorComponent>> Old; if (Idx != INDEX_NONE) { Old = Properties_ActorComponentClassReference[Idx].Values; Properties_ActorComponentClassReference[Idx] = FProperty_ActorComponentClassReference(Name, Values); } else { Properties_ActorComponentClassReference.Add(FProperty_ActorComponentClassReference(Name, Values)); } OnPropertySetOrClear_ActorComponentClassReferenceArray.Broadcast(Name, Values, Old, true); }
void UPropertiesComponent::ClearActorComponentClassReferenceArray_Implementation(FName Name) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::ActorComponentClassReference, true)) return; const int32 Idx = GetActorComponentClassReferenceArrayIndex(Name); if (Idx == INDEX_NONE) return; const TArray<TSubclassOf<UActorComponent>> Old = Properties_ActorComponentClassReference[Idx].Values; Properties_ActorComponentClassReference.RemoveAt(Idx); OnPropertySetOrClear_ActorComponentClassReferenceArray.Broadcast(Name, TArray<TSubclassOf<UActorComponent>>(), Old, false); }

// Texture2DReference
int32 UPropertiesComponent::GetTexture2DReferenceIndex(FName Name) const { return FindIndexByName(Properties_Texture2DReference, Name); }
UTexture2D* UPropertiesComponent::GetTexture2DReference(FName Name, bool& Exists) { const int32 Idx = GetTexture2DReferenceIndex(Name); Exists = Idx != INDEX_NONE; return GetSingleValueOrDefault<FProperty_Texture2DReference, TObjectPtr<UTexture2D>>(Properties_Texture2DReference, Idx, nullptr).Get(); }
void UPropertiesComponent::SetTexture2DReference_Implementation(FName Name, UTexture2D* Value) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Texture2DReference, false)) return; const int32 Idx = GetTexture2DReferenceIndex(Name); UTexture2D* Old = GetSingleValueOrDefault<FProperty_Texture2DReference, TObjectPtr<UTexture2D>>(Properties_Texture2DReference, Idx, nullptr).Get(); if (Idx != INDEX_NONE) Properties_Texture2DReference[Idx] = FProperty_Texture2DReference(Name, Value); else Properties_Texture2DReference.Add(FProperty_Texture2DReference(Name, Value)); OnPropertySetOrClear_Texture2DReference.Broadcast(Name, Value, Old, true); }
void UPropertiesComponent::ClearTexture2DReference_Implementation(FName Name) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Texture2DReference, false)) return; const int32 Idx = GetTexture2DReferenceIndex(Name); if (Idx == INDEX_NONE) return; UTexture2D* Old = GetSingleValueOrDefault<FProperty_Texture2DReference, TObjectPtr<UTexture2D>>(Properties_Texture2DReference, Idx, nullptr).Get(); Properties_Texture2DReference.RemoveAt(Idx); OnPropertySetOrClear_Texture2DReference.Broadcast(Name, nullptr, Old, false); }
int32 UPropertiesComponent::GetTexture2DReferenceArrayIndex(FName Name) const { return GetTexture2DReferenceIndex(Name); }
void UPropertiesComponent::GetTexture2DReferenceArray(FName Name, bool& Exists, TArray<UTexture2D*>& Values) { const int32 Idx = GetTexture2DReferenceArrayIndex(Name); Exists = Idx != INDEX_NONE; Values = Exists ? ToRawPtrArrayDirect(Properties_Texture2DReference[Idx].Values) : TArray<UTexture2D*>(); }
void UPropertiesComponent::SetTexture2DReferenceArray_Implementation(FName Name, const TArray<UTexture2D*>& Values) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Texture2DReference, true)) return; const int32 Idx = GetTexture2DReferenceArrayIndex(Name); TArray<UTexture2D*> Old; if (Idx != INDEX_NONE) { Old = ToRawPtrArrayDirect(Properties_Texture2DReference[Idx].Values); Properties_Texture2DReference[Idx] = FProperty_Texture2DReference(Name, ToObjectPtrArray(Values)); } else { Properties_Texture2DReference.Add(FProperty_Texture2DReference(Name, ToObjectPtrArray(Values))); } OnPropertySetOrClear_Texture2DReferenceArray.Broadcast(Name, Values, Old, true); }
void UPropertiesComponent::ClearTexture2DReferenceArray_Implementation(FName Name) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::Texture2DReference, true)) return; const int32 Idx = GetTexture2DReferenceArrayIndex(Name); if (Idx == INDEX_NONE) return; TArray<UTexture2D*> Old = ToRawPtrArrayDirect(Properties_Texture2DReference[Idx].Values); Properties_Texture2DReference.RemoveAt(Idx); OnPropertySetOrClear_Texture2DReferenceArray.Broadcast(Name, TArray<UTexture2D*>(), Old, false); }

// MaterialReference
int32 UPropertiesComponent::GetMaterialReferenceIndex(FName Name) const { return FindIndexByName(Properties_MaterialReference, Name); }
UMaterialInterface* UPropertiesComponent::GetMaterialReference(FName Name, bool& Exists) { const int32 Idx = GetMaterialReferenceIndex(Name); Exists = Idx != INDEX_NONE; return GetSingleValueOrDefault<FProperty_MaterialReference, TObjectPtr<UMaterialInterface>>(Properties_MaterialReference, Idx, nullptr).Get(); }
void UPropertiesComponent::SetMaterialReference_Implementation(FName Name, UMaterialInterface* Value) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::MaterialReference, false)) return; const int32 Idx = GetMaterialReferenceIndex(Name); UMaterialInterface* Old = GetSingleValueOrDefault<FProperty_MaterialReference, TObjectPtr<UMaterialInterface>>(Properties_MaterialReference, Idx, nullptr).Get(); if (Idx != INDEX_NONE) Properties_MaterialReference[Idx] = FProperty_MaterialReference(Name, Value); else Properties_MaterialReference.Add(FProperty_MaterialReference(Name, Value)); OnPropertySetOrClear_MaterialReference.Broadcast(Name, Value, Old, true); }
void UPropertiesComponent::ClearMaterialReference_Implementation(FName Name) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::MaterialReference, false)) return; const int32 Idx = GetMaterialReferenceIndex(Name); if (Idx == INDEX_NONE) return; UMaterialInterface* Old = GetSingleValueOrDefault<FProperty_MaterialReference, TObjectPtr<UMaterialInterface>>(Properties_MaterialReference, Idx, nullptr).Get(); Properties_MaterialReference.RemoveAt(Idx); OnPropertySetOrClear_MaterialReference.Broadcast(Name, nullptr, Old, false); }
int32 UPropertiesComponent::GetMaterialReferenceArrayIndex(FName Name) const { return GetMaterialReferenceIndex(Name); }
void UPropertiesComponent::GetMaterialReferenceArray(FName Name, bool& Exists, TArray<UMaterialInterface*>& Values) { const int32 Idx = GetMaterialReferenceArrayIndex(Name); Exists = Idx != INDEX_NONE; Values = Exists ? ToRawPtrArrayDirect(Properties_MaterialReference[Idx].Values) : TArray<UMaterialInterface*>(); }
void UPropertiesComponent::SetMaterialReferenceArray_Implementation(FName Name, const TArray<UMaterialInterface*>& Values) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::MaterialReference, true)) return; const int32 Idx = GetMaterialReferenceArrayIndex(Name); TArray<UMaterialInterface*> Old; if (Idx != INDEX_NONE) { Old = ToRawPtrArrayDirect(Properties_MaterialReference[Idx].Values); Properties_MaterialReference[Idx] = FProperty_MaterialReference(Name, ToObjectPtrArray(Values)); } else { Properties_MaterialReference.Add(FProperty_MaterialReference(Name, ToObjectPtrArray(Values))); } OnPropertySetOrClear_MaterialReferenceArray.Broadcast(Name, Values, Old, true); }
void UPropertiesComponent::ClearMaterialReferenceArray_Implementation(FName Name) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::MaterialReference, true)) return; const int32 Idx = GetMaterialReferenceArrayIndex(Name); if (Idx == INDEX_NONE) return; TArray<UMaterialInterface*> Old = ToRawPtrArrayDirect(Properties_MaterialReference[Idx].Values); Properties_MaterialReference.RemoveAt(Idx); OnPropertySetOrClear_MaterialReferenceArray.Broadcast(Name, TArray<UMaterialInterface*>(), Old, false); }

// StaticMeshReference
int32 UPropertiesComponent::GetStaticMeshReferenceIndex(FName Name) const { return FindIndexByName(Properties_StaticMeshReference, Name); }
UStaticMesh* UPropertiesComponent::GetStaticMeshReference(FName Name, bool& Exists) { const int32 Idx = GetStaticMeshReferenceIndex(Name); Exists = Idx != INDEX_NONE; return GetSingleValueOrDefault<FProperty_StaticMeshReference, TObjectPtr<UStaticMesh>>(Properties_StaticMeshReference, Idx, nullptr).Get(); }
void UPropertiesComponent::SetStaticMeshReference_Implementation(FName Name, UStaticMesh* Value) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::StaticMeshReference, false)) return; const int32 Idx = GetStaticMeshReferenceIndex(Name); UStaticMesh* Old = GetSingleValueOrDefault<FProperty_StaticMeshReference, TObjectPtr<UStaticMesh>>(Properties_StaticMeshReference, Idx, nullptr).Get(); if (Idx != INDEX_NONE) Properties_StaticMeshReference[Idx] = FProperty_StaticMeshReference(Name, Value); else Properties_StaticMeshReference.Add(FProperty_StaticMeshReference(Name, Value)); OnPropertySetOrClear_StaticMeshReference.Broadcast(Name, Value, Old, true); }
void UPropertiesComponent::ClearStaticMeshReference_Implementation(FName Name) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::StaticMeshReference, false)) return; const int32 Idx = GetStaticMeshReferenceIndex(Name); if (Idx == INDEX_NONE) return; UStaticMesh* Old = GetSingleValueOrDefault<FProperty_StaticMeshReference, TObjectPtr<UStaticMesh>>(Properties_StaticMeshReference, Idx, nullptr).Get(); Properties_StaticMeshReference.RemoveAt(Idx); OnPropertySetOrClear_StaticMeshReference.Broadcast(Name, nullptr, Old, false); }
int32 UPropertiesComponent::GetStaticMeshReferenceArrayIndex(FName Name) const { return GetStaticMeshReferenceIndex(Name); }
void UPropertiesComponent::GetStaticMeshReferenceArray(FName Name, bool& Exists, TArray<UStaticMesh*>& Values) { const int32 Idx = GetStaticMeshReferenceArrayIndex(Name); Exists = Idx != INDEX_NONE; Values = Exists ? ToRawPtrArrayDirect(Properties_StaticMeshReference[Idx].Values) : TArray<UStaticMesh*>(); }
void UPropertiesComponent::SetStaticMeshReferenceArray_Implementation(FName Name, const TArray<UStaticMesh*>& Values) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::StaticMeshReference, true)) return; const int32 Idx = GetStaticMeshReferenceArrayIndex(Name); TArray<UStaticMesh*> Old; if (Idx != INDEX_NONE) { Old = ToRawPtrArrayDirect(Properties_StaticMeshReference[Idx].Values); Properties_StaticMeshReference[Idx] = FProperty_StaticMeshReference(Name, ToObjectPtrArray(Values)); } else { Properties_StaticMeshReference.Add(FProperty_StaticMeshReference(Name, ToObjectPtrArray(Values))); } OnPropertySetOrClear_StaticMeshReferenceArray.Broadcast(Name, Values, Old, true); }
void UPropertiesComponent::ClearStaticMeshReferenceArray_Implementation(FName Name) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::StaticMeshReference, true)) return; const int32 Idx = GetStaticMeshReferenceArrayIndex(Name); if (Idx == INDEX_NONE) return; TArray<UStaticMesh*> Old = ToRawPtrArrayDirect(Properties_StaticMeshReference[Idx].Values); Properties_StaticMeshReference.RemoveAt(Idx); OnPropertySetOrClear_StaticMeshReferenceArray.Broadcast(Name, TArray<UStaticMesh*>(), Old, false); }

// SkeletalMeshReference
int32 UPropertiesComponent::GetSkeletalMeshReferenceIndex(FName Name) const { return FindIndexByName(Properties_SkeletalMeshReference, Name); }
USkeletalMesh* UPropertiesComponent::GetSkeletalMeshReference(FName Name, bool& Exists) { const int32 Idx = GetSkeletalMeshReferenceIndex(Name); Exists = Idx != INDEX_NONE; return GetSingleValueOrDefault<FProperty_SkeletalMeshReference, TObjectPtr<USkeletalMesh>>(Properties_SkeletalMeshReference, Idx, nullptr).Get(); }
void UPropertiesComponent::SetSkeletalMeshReference_Implementation(FName Name, USkeletalMesh* Value) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::SkeletalMeshReference, false)) return; const int32 Idx = GetSkeletalMeshReferenceIndex(Name); USkeletalMesh* Old = GetSingleValueOrDefault<FProperty_SkeletalMeshReference, TObjectPtr<USkeletalMesh>>(Properties_SkeletalMeshReference, Idx, nullptr).Get(); if (Idx != INDEX_NONE) Properties_SkeletalMeshReference[Idx] = FProperty_SkeletalMeshReference(Name, Value); else Properties_SkeletalMeshReference.Add(FProperty_SkeletalMeshReference(Name, Value)); OnPropertySetOrClear_SkeletalMeshReference.Broadcast(Name, Value, Old, true); }
void UPropertiesComponent::ClearSkeletalMeshReference_Implementation(FName Name) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::SkeletalMeshReference, false)) return; const int32 Idx = GetSkeletalMeshReferenceIndex(Name); if (Idx == INDEX_NONE) return; USkeletalMesh* Old = GetSingleValueOrDefault<FProperty_SkeletalMeshReference, TObjectPtr<USkeletalMesh>>(Properties_SkeletalMeshReference, Idx, nullptr).Get(); Properties_SkeletalMeshReference.RemoveAt(Idx); OnPropertySetOrClear_SkeletalMeshReference.Broadcast(Name, nullptr, Old, false); }
int32 UPropertiesComponent::GetSkeletalMeshReferenceArrayIndex(FName Name) const { return GetSkeletalMeshReferenceIndex(Name); }
void UPropertiesComponent::GetSkeletalMeshReferenceArray(FName Name, bool& Exists, TArray<USkeletalMesh*>& Values) { const int32 Idx = GetSkeletalMeshReferenceArrayIndex(Name); Exists = Idx != INDEX_NONE; Values = Exists ? ToRawPtrArrayDirect(Properties_SkeletalMeshReference[Idx].Values) : TArray<USkeletalMesh*>(); }
void UPropertiesComponent::SetSkeletalMeshReferenceArray_Implementation(FName Name, const TArray<USkeletalMesh*>& Values) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::SkeletalMeshReference, true)) return; const int32 Idx = GetSkeletalMeshReferenceArrayIndex(Name); TArray<USkeletalMesh*> Old; if (Idx != INDEX_NONE) { Old = ToRawPtrArrayDirect(Properties_SkeletalMeshReference[Idx].Values); Properties_SkeletalMeshReference[Idx] = FProperty_SkeletalMeshReference(Name, ToObjectPtrArray(Values)); } else { Properties_SkeletalMeshReference.Add(FProperty_SkeletalMeshReference(Name, ToObjectPtrArray(Values))); } OnPropertySetOrClear_SkeletalMeshReferenceArray.Broadcast(Name, Values, Old, true); }
void UPropertiesComponent::ClearSkeletalMeshReferenceArray_Implementation(FName Name) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::SkeletalMeshReference, true)) return; const int32 Idx = GetSkeletalMeshReferenceArrayIndex(Name); if (Idx == INDEX_NONE) return; TArray<USkeletalMesh*> Old = ToRawPtrArrayDirect(Properties_SkeletalMeshReference[Idx].Values); Properties_SkeletalMeshReference.RemoveAt(Idx); OnPropertySetOrClear_SkeletalMeshReferenceArray.Broadcast(Name, TArray<USkeletalMesh*>(), Old, false); }

// SoundReference
int32 UPropertiesComponent::GetSoundReferenceIndex(FName Name) const { return FindIndexByName(Properties_SoundReference, Name); }
USoundBase* UPropertiesComponent::GetSoundReference(FName Name, bool& Exists) { const int32 Idx = GetSoundReferenceIndex(Name); Exists = Idx != INDEX_NONE; return GetSingleValueOrDefault<FProperty_SoundReference, TObjectPtr<USoundBase>>(Properties_SoundReference, Idx, nullptr).Get(); }
void UPropertiesComponent::SetSoundReference_Implementation(FName Name, USoundBase* Value) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::SoundReference, false)) return; const int32 Idx = GetSoundReferenceIndex(Name); USoundBase* Old = GetSingleValueOrDefault<FProperty_SoundReference, TObjectPtr<USoundBase>>(Properties_SoundReference, Idx, nullptr).Get(); if (Idx != INDEX_NONE) Properties_SoundReference[Idx] = FProperty_SoundReference(Name, Value); else Properties_SoundReference.Add(FProperty_SoundReference(Name, Value)); OnPropertySetOrClear_SoundReference.Broadcast(Name, Value, Old, true); }
void UPropertiesComponent::ClearSoundReference_Implementation(FName Name) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::SoundReference, false)) return; const int32 Idx = GetSoundReferenceIndex(Name); if (Idx == INDEX_NONE) return; USoundBase* Old = GetSingleValueOrDefault<FProperty_SoundReference, TObjectPtr<USoundBase>>(Properties_SoundReference, Idx, nullptr).Get(); Properties_SoundReference.RemoveAt(Idx); OnPropertySetOrClear_SoundReference.Broadcast(Name, nullptr, Old, false); }
int32 UPropertiesComponent::GetSoundReferenceArrayIndex(FName Name) const { return GetSoundReferenceIndex(Name); }
void UPropertiesComponent::GetSoundReferenceArray(FName Name, bool& Exists, TArray<USoundBase*>& Values) { const int32 Idx = GetSoundReferenceArrayIndex(Name); Exists = Idx != INDEX_NONE; Values = Exists ? ToRawPtrArrayDirect(Properties_SoundReference[Idx].Values) : TArray<USoundBase*>(); }
void UPropertiesComponent::SetSoundReferenceArray_Implementation(FName Name, const TArray<USoundBase*>& Values) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::SoundReference, true)) return; const int32 Idx = GetSoundReferenceArrayIndex(Name); TArray<USoundBase*> Old; if (Idx != INDEX_NONE) { Old = ToRawPtrArrayDirect(Properties_SoundReference[Idx].Values); Properties_SoundReference[Idx] = FProperty_SoundReference(Name, ToObjectPtrArray(Values)); } else { Properties_SoundReference.Add(FProperty_SoundReference(Name, ToObjectPtrArray(Values))); } OnPropertySetOrClear_SoundReferenceArray.Broadcast(Name, Values, Old, true); }
void UPropertiesComponent::ClearSoundReferenceArray_Implementation(FName Name) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::SoundReference, true)) return; const int32 Idx = GetSoundReferenceArrayIndex(Name); if (Idx == INDEX_NONE) return; TArray<USoundBase*> Old = ToRawPtrArrayDirect(Properties_SoundReference[Idx].Values); Properties_SoundReference.RemoveAt(Idx); OnPropertySetOrClear_SoundReferenceArray.Broadcast(Name, TArray<USoundBase*>(), Old, false); }

// NiagaraSystemReference
int32 UPropertiesComponent::GetNiagaraSystemReferenceIndex(FName Name) const { return FindIndexByName(Properties_NiagaraSystemReference, Name); }
UNiagaraSystem* UPropertiesComponent::GetNiagaraSystemReference(FName Name, bool& Exists) { const int32 Idx = GetNiagaraSystemReferenceIndex(Name); Exists = Idx != INDEX_NONE; return GetSingleValueOrDefault<FProperty_NiagaraSystemReference, TObjectPtr<UNiagaraSystem>>(Properties_NiagaraSystemReference, Idx, nullptr).Get(); }
void UPropertiesComponent::SetNiagaraSystemReference_Implementation(FName Name, UNiagaraSystem* Value) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::NiagaraSystemReference, false)) return; const int32 Idx = GetNiagaraSystemReferenceIndex(Name); UNiagaraSystem* Old = GetSingleValueOrDefault<FProperty_NiagaraSystemReference, TObjectPtr<UNiagaraSystem>>(Properties_NiagaraSystemReference, Idx, nullptr).Get(); if (Idx != INDEX_NONE) Properties_NiagaraSystemReference[Idx] = FProperty_NiagaraSystemReference(Name, Value); else Properties_NiagaraSystemReference.Add(FProperty_NiagaraSystemReference(Name, Value)); OnPropertySetOrClear_NiagaraSystemReference.Broadcast(Name, Value, Old, true); }
void UPropertiesComponent::ClearNiagaraSystemReference_Implementation(FName Name) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::NiagaraSystemReference, false)) return; const int32 Idx = GetNiagaraSystemReferenceIndex(Name); if (Idx == INDEX_NONE) return; UNiagaraSystem* Old = GetSingleValueOrDefault<FProperty_NiagaraSystemReference, TObjectPtr<UNiagaraSystem>>(Properties_NiagaraSystemReference, Idx, nullptr).Get(); Properties_NiagaraSystemReference.RemoveAt(Idx); OnPropertySetOrClear_NiagaraSystemReference.Broadcast(Name, nullptr, Old, false); }
int32 UPropertiesComponent::GetNiagaraSystemReferenceArrayIndex(FName Name) const { return GetNiagaraSystemReferenceIndex(Name); }
void UPropertiesComponent::GetNiagaraSystemReferenceArray(FName Name, bool& Exists, TArray<UNiagaraSystem*>& Values) { const int32 Idx = GetNiagaraSystemReferenceArrayIndex(Name); Exists = Idx != INDEX_NONE; Values = Exists ? ToRawPtrArrayDirect(Properties_NiagaraSystemReference[Idx].Values) : TArray<UNiagaraSystem*>(); }
void UPropertiesComponent::SetNiagaraSystemReferenceArray_Implementation(FName Name, const TArray<UNiagaraSystem*>& Values) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::NiagaraSystemReference, true)) return; const int32 Idx = GetNiagaraSystemReferenceArrayIndex(Name); TArray<UNiagaraSystem*> Old; if (Idx != INDEX_NONE) { Old = ToRawPtrArrayDirect(Properties_NiagaraSystemReference[Idx].Values); Properties_NiagaraSystemReference[Idx] = FProperty_NiagaraSystemReference(Name, ToObjectPtrArray(Values)); } else { Properties_NiagaraSystemReference.Add(FProperty_NiagaraSystemReference(Name, ToObjectPtrArray(Values))); } OnPropertySetOrClear_NiagaraSystemReferenceArray.Broadcast(Name, Values, Old, true); }
void UPropertiesComponent::ClearNiagaraSystemReferenceArray_Implementation(FName Name) { if (IsPropertyReadOnly(Name, EGameplayInteropDataType::NiagaraSystemReference, true)) return; const int32 Idx = GetNiagaraSystemReferenceArrayIndex(Name); if (Idx == INDEX_NONE) return; TArray<UNiagaraSystem*> Old = ToRawPtrArrayDirect(Properties_NiagaraSystemReference[Idx].Values); Properties_NiagaraSystemReference.RemoveAt(Idx); OnPropertySetOrClear_NiagaraSystemReferenceArray.Broadcast(Name, TArray<UNiagaraSystem*>(), Old, false); }