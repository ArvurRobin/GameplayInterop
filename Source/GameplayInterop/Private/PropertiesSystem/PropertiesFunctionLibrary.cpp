/*
Copyright © 2027 Arvur GmbH / Robin Hasenbach.
*/

#include "PropertiesSystem/PropertiesFunctionLibrary.h"
#include "GameplayInteropPlayerHandle.h"
#include "GameplayInteropGeneralFunctionLibrary.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/PlayerState.h"
#include "Kismet/GameplayStatics.h"

bool UPropertiesFunctionLibrary::CheckForPropertiesComponent(const AActor* Actor)
{
	if (!IsValid(Actor))
	{
		return false;
	}

	return IsValid(Actor->GetComponentByClass<UPropertiesComponent>());
}

UPropertiesComponent* UPropertiesFunctionLibrary::GetPropertiesComponent(const AActor* Actor)
{
	if (!IsValid(Actor))
	{
		return nullptr;
	}

	return Actor->FindComponentByClass<UPropertiesComponent>();
}

UPropertiesComponent* UPropertiesFunctionLibrary::EnsureSinglePropertiesComponent(AActor* Actor, bool bAddComponentIfMissing)
{
	if (!IsValid(Actor))
	{
		return nullptr;
	}

	if (!Actor->GetIsReplicated())
	{
		Actor->SetReplicates(true);
	}

	UPropertiesComponent* PropertiesComponent = Actor->GetComponentByClass<UPropertiesComponent>();
	if (!PropertiesComponent)
	{
		if (bAddComponentIfMissing)
		{
			Actor->AddComponentByClass(UPropertiesComponent::StaticClass(), false, FTransform::Identity, true);
			PropertiesComponent = Actor->GetComponentByClass<UPropertiesComponent>();
		}
		return PropertiesComponent;
	}

	TArray<UActorComponent*> OwnerComponents;
	Actor->GetComponents(OwnerComponents, false);

	TArray<UPropertiesComponent*> MatchingComponents;
	for (UActorComponent* Component : OwnerComponents)
	{
		UPropertiesComponent* TypedComp = Cast<UPropertiesComponent>(Component);
		if (TypedComp)
		{
			MatchingComponents.Add(TypedComp);
		}
	}

	if (MatchingComponents.Num() > 1)
	{
		for (int32 i = MatchingComponents.Num() - 1; i > 0; --i)
		{
			if (IsValid(MatchingComponents[i]))
			{
				MatchingComponents[i]->DestroyComponent(false);
			}
		}
	}

	return Actor->GetComponentByClass<UPropertiesComponent>();
}

TArray<FPropertyInfo> UPropertiesFunctionLibrary::GetProperties(AActor* Actor)
{
	TArray<FPropertyInfo> Properties;
	UPropertiesComponent* Comp = GetPropertiesComponent(Actor);
	if (!IsValid(Comp))
	{
		return Properties;
	}

	auto AppendEntries = [&Properties](const auto& Entries, EGameplayInteropDataType DataType)
		{
			Properties.Reserve(Properties.Num() + Entries.Num());
			for (const auto& Entry : Entries)
			{
				Properties.Add(FPropertyInfo(Entry.Name, DataType, Entry.IsArray));
			}
		};

	AppendEntries(Comp->Properties_Bool, EGameplayInteropDataType::Boolean);
	AppendEntries(Comp->Properties_Byte, EGameplayInteropDataType::Byte);
	AppendEntries(Comp->Properties_Integer, EGameplayInteropDataType::Integer);
	AppendEntries(Comp->Properties_Integer64, EGameplayInteropDataType::Integer64);
	AppendEntries(Comp->Properties_Float, EGameplayInteropDataType::Float);
	AppendEntries(Comp->Properties_String, EGameplayInteropDataType::String);
	AppendEntries(Comp->Properties_Vector, EGameplayInteropDataType::Vector);
	AppendEntries(Comp->Properties_Rotator, EGameplayInteropDataType::Rotator);
	AppendEntries(Comp->Properties_Transform, EGameplayInteropDataType::Transform);
	AppendEntries(Comp->Properties_Vector2D, EGameplayInteropDataType::Vector2D);
	AppendEntries(Comp->Properties_LinearColor, EGameplayInteropDataType::LinearColor);
	AppendEntries(Comp->Properties_ActorObjectReference, EGameplayInteropDataType::ActorObjectReference);
	AppendEntries(Comp->Properties_ActorClassReference, EGameplayInteropDataType::ActorClassReference);
	AppendEntries(Comp->Properties_ObjectReference, EGameplayInteropDataType::ObjectReference);
	AppendEntries(Comp->Properties_ObjectClassReference, EGameplayInteropDataType::ObjectClassReference);
	AppendEntries(Comp->Properties_ActorComponentObjectReference, EGameplayInteropDataType::ActorComponentObjectReference);
	AppendEntries(Comp->Properties_ActorComponentClassReference, EGameplayInteropDataType::ActorComponentClassReference);
	AppendEntries(Comp->Properties_Texture2DReference, EGameplayInteropDataType::Texture2DReference);
	AppendEntries(Comp->Properties_MaterialReference, EGameplayInteropDataType::MaterialReference);
	AppendEntries(Comp->Properties_StaticMeshReference, EGameplayInteropDataType::StaticMeshReference);
	AppendEntries(Comp->Properties_SkeletalMeshReference, EGameplayInteropDataType::SkeletalMeshReference);
	AppendEntries(Comp->Properties_SoundReference, EGameplayInteropDataType::SoundReference);
	AppendEntries(Comp->Properties_NiagaraSystemReference, EGameplayInteropDataType::NiagaraSystemReference);

	return Properties;
}

#pragma region Get (Single)

void UPropertiesFunctionLibrary::GetBool(AActor* Actor, FName Name, bool& bExists, bool& Value)
{
	bExists = false;
	Value = false;
	UPropertiesComponent* Comp = GetPropertiesComponent(Actor);
	if (IsValid(Comp)) { Comp->GetBool(Name, bExists, Value); }
}

void UPropertiesFunctionLibrary::GetByte(AActor* Actor, FName Name, bool& bExists, uint8& Value)
{
	bExists = false;
	Value = 0;
	UPropertiesComponent* Comp = GetPropertiesComponent(Actor);
	if (IsValid(Comp)) { Comp->GetByte(Name, bExists, Value); }
}

void UPropertiesFunctionLibrary::GetInteger(AActor* Actor, FName Name, bool& bExists, int32& Value)
{
	bExists = false;
	Value = 0;
	UPropertiesComponent* Comp = GetPropertiesComponent(Actor);
	if (IsValid(Comp)) { Comp->GetInteger(Name, bExists, Value); }
}

void UPropertiesFunctionLibrary::GetInteger64(AActor* Actor, FName Name, bool& bExists, int64& Value)
{
	bExists = false;
	Value = 0;
	UPropertiesComponent* Comp = GetPropertiesComponent(Actor);
	if (IsValid(Comp)) { Comp->GetInteger64(Name, bExists, Value); }
}

void UPropertiesFunctionLibrary::GetFloat(AActor* Actor, FName Name, bool& bExists, double& Value)
{
	bExists = false;
	Value = 0.0;
	UPropertiesComponent* Comp = GetPropertiesComponent(Actor);
	if (IsValid(Comp)) { Comp->GetFloat(Name, bExists, Value); }
}

void UPropertiesFunctionLibrary::GetString(AActor* Actor, FName Name, bool& bExists, FString& Value)
{
	bExists = false;
	Value.Reset();
	UPropertiesComponent* Comp = GetPropertiesComponent(Actor);
	if (IsValid(Comp)) { Comp->GetString(Name, bExists, Value); }
}

void UPropertiesFunctionLibrary::GetVector(AActor* Actor, FName Name, bool& bExists, FVector& Value)
{
	bExists = false;
	Value = FVector::ZeroVector;
	UPropertiesComponent* Comp = GetPropertiesComponent(Actor);
	if (IsValid(Comp)) { Comp->GetVector(Name, bExists, Value); }
}

void UPropertiesFunctionLibrary::GetRotator(AActor* Actor, FName Name, bool& bExists, FRotator& Value)
{
	bExists = false;
	Value = FRotator::ZeroRotator;
	UPropertiesComponent* Comp = GetPropertiesComponent(Actor);
	if (IsValid(Comp)) { Comp->GetRotator(Name, bExists, Value); }
}

void UPropertiesFunctionLibrary::GetTransform(AActor* Actor, FName Name, bool& bExists, FTransform& Value)
{
	bExists = false;
	Value = FTransform::Identity;
	UPropertiesComponent* Comp = GetPropertiesComponent(Actor);
	if (IsValid(Comp)) { Comp->GetTransform(Name, bExists, Value); }
}

void UPropertiesFunctionLibrary::GetVector2D(AActor* Actor, FName Name, bool& bExists, FVector2D& Value)
{
	bExists = false;
	Value = FVector2D::ZeroVector;
	UPropertiesComponent* Comp = GetPropertiesComponent(Actor);
	if (IsValid(Comp)) { Comp->GetVector2D(Name, bExists, Value); }
}

void UPropertiesFunctionLibrary::GetLinearColor(AActor* Actor, FName Name, bool& bExists, FLinearColor& Value)
{
	bExists = false;
	Value = FLinearColor::Transparent;
	UPropertiesComponent* Comp = GetPropertiesComponent(Actor);
	if (IsValid(Comp)) { Comp->GetLinearColor(Name, bExists, Value); }
}

AActor* UPropertiesFunctionLibrary::GetActorObjectReference(AActor* Actor, FName Name, bool& bExists)
{
	bExists = false;
	UPropertiesComponent* Comp = GetPropertiesComponent(Actor);
	return IsValid(Comp) ? Comp->GetActorObjectReference(Name, bExists) : nullptr;
}

TSubclassOf<AActor> UPropertiesFunctionLibrary::GetActorClassReference(AActor* Actor, FName Name, bool& bExists)
{
	bExists = false;
	UPropertiesComponent* Comp = GetPropertiesComponent(Actor);
	return IsValid(Comp) ? Comp->GetActorClassReference(Name, bExists) : nullptr;
}

UObject* UPropertiesFunctionLibrary::GetObjectReference(AActor* Actor, FName Name, bool& bExists)
{
	bExists = false;
	UPropertiesComponent* Comp = GetPropertiesComponent(Actor);
	return IsValid(Comp) ? Comp->GetObjectReference(Name, bExists) : nullptr;
}

TSubclassOf<UObject> UPropertiesFunctionLibrary::GetObjectClassReference(AActor* Actor, FName Name, bool& bExists)
{
	bExists = false;
	UPropertiesComponent* Comp = GetPropertiesComponent(Actor);
	return IsValid(Comp) ? Comp->GetObjectClassReference(Name, bExists) : nullptr;
}

UActorComponent* UPropertiesFunctionLibrary::GetActorComponentObjectReference(AActor* Actor, FName Name, bool& bExists)
{
	bExists = false;
	UPropertiesComponent* Comp = GetPropertiesComponent(Actor);
	return IsValid(Comp) ? Comp->GetActorComponentObjectReference(Name, bExists) : nullptr;
}

TSubclassOf<UActorComponent> UPropertiesFunctionLibrary::GetActorComponentClassReference(AActor* Actor, FName Name, bool& bExists)
{
	bExists = false;
	UPropertiesComponent* Comp = GetPropertiesComponent(Actor);
	return IsValid(Comp) ? Comp->GetActorComponentClassReference(Name, bExists) : nullptr;
}

UTexture2D* UPropertiesFunctionLibrary::GetTexture2DReference(AActor* Actor, FName Name, bool& bExists)
{
	bExists = false;
	UPropertiesComponent* Comp = GetPropertiesComponent(Actor);
	return IsValid(Comp) ? Comp->GetTexture2DReference(Name, bExists) : nullptr;
}

UMaterialInterface* UPropertiesFunctionLibrary::GetMaterialReference(AActor* Actor, FName Name, bool& bExists)
{
	bExists = false;
	UPropertiesComponent* Comp = GetPropertiesComponent(Actor);
	return IsValid(Comp) ? Comp->GetMaterialReference(Name, bExists) : nullptr;
}

UStaticMesh* UPropertiesFunctionLibrary::GetStaticMeshReference(AActor* Actor, FName Name, bool& bExists)
{
	bExists = false;
	UPropertiesComponent* Comp = GetPropertiesComponent(Actor);
	return IsValid(Comp) ? Comp->GetStaticMeshReference(Name, bExists) : nullptr;
}

USkeletalMesh* UPropertiesFunctionLibrary::GetSkeletalMeshReference(AActor* Actor, FName Name, bool& bExists)
{
	bExists = false;
	UPropertiesComponent* Comp = GetPropertiesComponent(Actor);
	return IsValid(Comp) ? Comp->GetSkeletalMeshReference(Name, bExists) : nullptr;
}

USoundBase* UPropertiesFunctionLibrary::GetSoundReference(AActor* Actor, FName Name, bool& bExists)
{
	bExists = false;
	UPropertiesComponent* Comp = GetPropertiesComponent(Actor);
	return IsValid(Comp) ? Comp->GetSoundReference(Name, bExists) : nullptr;
}

UNiagaraSystem* UPropertiesFunctionLibrary::GetNiagaraSystemReference(AActor* Actor, FName Name, bool& bExists)
{
	bExists = false;
	UPropertiesComponent* Comp = GetPropertiesComponent(Actor);
	return IsValid(Comp) ? Comp->GetNiagaraSystemReference(Name, bExists) : nullptr;
}

#pragma endregion

#pragma region Get (Arrays)

void UPropertiesFunctionLibrary::GetBoolArray(AActor* Actor, FName Name, bool& bExists, TArray<bool>& Values) { bExists = false; Values.Reset(); UPropertiesComponent* Comp = GetPropertiesComponent(Actor); if (IsValid(Comp)) { Comp->GetBoolArray(Name, bExists, Values); } }
void UPropertiesFunctionLibrary::GetByteArray(AActor* Actor, FName Name, bool& bExists, TArray<uint8>& Values) { bExists = false; Values.Reset(); UPropertiesComponent* Comp = GetPropertiesComponent(Actor); if (IsValid(Comp)) { Comp->GetByteArray(Name, bExists, Values); } }
void UPropertiesFunctionLibrary::GetIntegerArray(AActor* Actor, FName Name, bool& bExists, TArray<int32>& Values) { bExists = false; Values.Reset(); UPropertiesComponent* Comp = GetPropertiesComponent(Actor); if (IsValid(Comp)) { Comp->GetIntegerArray(Name, bExists, Values); } }
void UPropertiesFunctionLibrary::GetInteger64Array(AActor* Actor, FName Name, bool& bExists, TArray<int64>& Values) { bExists = false; Values.Reset(); UPropertiesComponent* Comp = GetPropertiesComponent(Actor); if (IsValid(Comp)) { Comp->GetInteger64Array(Name, bExists, Values); } }
void UPropertiesFunctionLibrary::GetFloatArray(AActor* Actor, FName Name, bool& bExists, TArray<double>& Values) { bExists = false; Values.Reset(); UPropertiesComponent* Comp = GetPropertiesComponent(Actor); if (IsValid(Comp)) { Comp->GetFloatArray(Name, bExists, Values); } }
void UPropertiesFunctionLibrary::GetStringArray(AActor* Actor, FName Name, bool& bExists, TArray<FString>& Values) { bExists = false; Values.Reset(); UPropertiesComponent* Comp = GetPropertiesComponent(Actor); if (IsValid(Comp)) { Comp->GetStringArray(Name, bExists, Values); } }
void UPropertiesFunctionLibrary::GetVectorArray(AActor* Actor, FName Name, bool& bExists, TArray<FVector>& Values) { bExists = false; Values.Reset(); UPropertiesComponent* Comp = GetPropertiesComponent(Actor); if (IsValid(Comp)) { Comp->GetVectorArray(Name, bExists, Values); } }
void UPropertiesFunctionLibrary::GetRotatorArray(AActor* Actor, FName Name, bool& bExists, TArray<FRotator>& Values) { bExists = false; Values.Reset(); UPropertiesComponent* Comp = GetPropertiesComponent(Actor); if (IsValid(Comp)) { Comp->GetRotatorArray(Name, bExists, Values); } }
void UPropertiesFunctionLibrary::GetTransformArray(AActor* Actor, FName Name, bool& bExists, TArray<FTransform>& Values) { bExists = false; Values.Reset(); UPropertiesComponent* Comp = GetPropertiesComponent(Actor); if (IsValid(Comp)) { Comp->GetTransformArray(Name, bExists, Values); } }
void UPropertiesFunctionLibrary::GetVector2DArray(AActor* Actor, FName Name, bool& bExists, TArray<FVector2D>& Values) { bExists = false; Values.Reset(); UPropertiesComponent* Comp = GetPropertiesComponent(Actor); if (IsValid(Comp)) { Comp->GetVector2DArray(Name, bExists, Values); } }
void UPropertiesFunctionLibrary::GetLinearColorArray(AActor* Actor, FName Name, bool& bExists, TArray<FLinearColor>& Values) { bExists = false; Values.Reset(); UPropertiesComponent* Comp = GetPropertiesComponent(Actor); if (IsValid(Comp)) { Comp->GetLinearColorArray(Name, bExists, Values); } }
void UPropertiesFunctionLibrary::GetActorObjectReferenceArray(AActor* Actor, FName Name, bool& bExists, TArray<AActor*>& Values) { bExists = false; Values.Reset(); UPropertiesComponent* Comp = GetPropertiesComponent(Actor); if (IsValid(Comp)) { Comp->GetActorObjectReferenceArray(Name, bExists, Values); } }
void UPropertiesFunctionLibrary::GetActorClassReferenceArray(AActor* Actor, FName Name, bool& bExists, TArray<TSubclassOf<AActor>>& Values) { bExists = false; Values.Reset(); UPropertiesComponent* Comp = GetPropertiesComponent(Actor); if (IsValid(Comp)) { Comp->GetActorClassReferenceArray(Name, bExists, Values); } }
void UPropertiesFunctionLibrary::GetObjectReferenceArray(AActor* Actor, FName Name, bool& bExists, TArray<UObject*>& Values) { bExists = false; Values.Reset(); UPropertiesComponent* Comp = GetPropertiesComponent(Actor); if (IsValid(Comp)) { Comp->GetObjectReferenceArray(Name, bExists, Values); } }
void UPropertiesFunctionLibrary::GetObjectClassReferenceArray(AActor* Actor, FName Name, bool& bExists, TArray<TSubclassOf<UObject>>& Values) { bExists = false; Values.Reset(); UPropertiesComponent* Comp = GetPropertiesComponent(Actor); if (IsValid(Comp)) { Comp->GetObjectClassReferenceArray(Name, bExists, Values); } }
void UPropertiesFunctionLibrary::GetActorComponentObjectReferenceArray(AActor* Actor, FName Name, bool& bExists, TArray<UActorComponent*>& Values) { bExists = false; Values.Reset(); UPropertiesComponent* Comp = GetPropertiesComponent(Actor); if (IsValid(Comp)) { Comp->GetActorComponentObjectReferenceArray(Name, bExists, Values); } }
void UPropertiesFunctionLibrary::GetActorComponentClassReferenceArray(AActor* Actor, FName Name, bool& bExists, TArray<TSubclassOf<UActorComponent>>& Values) { bExists = false; Values.Reset(); UPropertiesComponent* Comp = GetPropertiesComponent(Actor); if (IsValid(Comp)) { Comp->GetActorComponentClassReferenceArray(Name, bExists, Values); } }
void UPropertiesFunctionLibrary::GetTexture2DReferenceArray(AActor* Actor, FName Name, bool& bExists, TArray<UTexture2D*>& Values) { bExists = false; Values.Reset(); UPropertiesComponent* Comp = GetPropertiesComponent(Actor); if (IsValid(Comp)) { Comp->GetTexture2DReferenceArray(Name, bExists, Values); } }
void UPropertiesFunctionLibrary::GetMaterialReferenceArray(AActor* Actor, FName Name, bool& bExists, TArray<UMaterialInterface*>& Values) { bExists = false; Values.Reset(); UPropertiesComponent* Comp = GetPropertiesComponent(Actor); if (IsValid(Comp)) { Comp->GetMaterialReferenceArray(Name, bExists, Values); } }
void UPropertiesFunctionLibrary::GetStaticMeshReferenceArray(AActor* Actor, FName Name, bool& bExists, TArray<UStaticMesh*>& Values) { bExists = false; Values.Reset(); UPropertiesComponent* Comp = GetPropertiesComponent(Actor); if (IsValid(Comp)) { Comp->GetStaticMeshReferenceArray(Name, bExists, Values); } }
void UPropertiesFunctionLibrary::GetSkeletalMeshReferenceArray(AActor* Actor, FName Name, bool& bExists, TArray<USkeletalMesh*>& Values) { bExists = false; Values.Reset(); UPropertiesComponent* Comp = GetPropertiesComponent(Actor); if (IsValid(Comp)) { Comp->GetSkeletalMeshReferenceArray(Name, bExists, Values); } }
void UPropertiesFunctionLibrary::GetSoundReferenceArray(AActor* Actor, FName Name, bool& bExists, TArray<USoundBase*>& Values) { bExists = false; Values.Reset(); UPropertiesComponent* Comp = GetPropertiesComponent(Actor); if (IsValid(Comp)) { Comp->GetSoundReferenceArray(Name, bExists, Values); } }
void UPropertiesFunctionLibrary::GetNiagaraSystemReferenceArray(AActor* Actor, FName Name, bool& bExists, TArray<UNiagaraSystem*>& Values) { bExists = false; Values.Reset(); UPropertiesComponent* Comp = GetPropertiesComponent(Actor); if (IsValid(Comp)) { Comp->GetNiagaraSystemReferenceArray(Name, bExists, Values); } }

#pragma endregion

#pragma region Set (Single)

bool UPropertiesFunctionLibrary::SetBool(AActor* Target, FName Name, bool Value, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }
	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle)) { if (bReliable) { Handle->SetBoolReliable(Target, Name, Value); } else { Handle->SetBoolUnreliable(Target, Name, Value); } Message = TEXT("Call successful!"); return true; }
	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, true);
	if (!IsValid(Comp)) { Message = HandleError; return false; }
	Comp->SetBool(Name, Value);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::SetByte(AActor* Target, FName Name, uint8 Value, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }
	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle)) { if (bReliable) { Handle->SetByteReliable(Target, Name, Value); } else { Handle->SetByteUnreliable(Target, Name, Value); } Message = TEXT("Call successful!"); return true; }
	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, true);
	if (!IsValid(Comp)) { Message = HandleError; return false; }
	Comp->SetByte(Name, Value);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::SetInteger(AActor* Target, FName Name, int32 Value, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }
	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle)) { if (bReliable) { Handle->SetIntegerReliable(Target, Name, Value); } else { Handle->SetIntegerUnreliable(Target, Name, Value); } Message = TEXT("Call successful!"); return true; }
	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, true);
	if (!IsValid(Comp)) { Message = HandleError; return false; }
	Comp->SetInteger(Name, Value);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::SetInteger64(AActor* Target, FName Name, int64 Value, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }
	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle)) { if (bReliable) { Handle->SetInteger64Reliable(Target, Name, Value); } else { Handle->SetInteger64Unreliable(Target, Name, Value); } Message = TEXT("Call successful!"); return true; }
	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, true);
	if (!IsValid(Comp)) { Message = HandleError; return false; }
	Comp->SetInteger64(Name, Value);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::SetFloat(AActor* Target, FName Name, double Value, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }
	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle)) { if (bReliable) { Handle->SetFloatReliable(Target, Name, Value); } else { Handle->SetFloatUnreliable(Target, Name, Value); } Message = TEXT("Call successful!"); return true; }
	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, true);
	if (!IsValid(Comp)) { Message = HandleError; return false; }
	Comp->SetFloat(Name, Value);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::SetString(AActor* Target, FName Name, const FString& Value, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }
	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle)) { if (bReliable) { Handle->SetStringReliable(Target, Name, Value); } else { Handle->SetStringUnreliable(Target, Name, Value); } Message = TEXT("Call successful!"); return true; }
	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, true);
	if (!IsValid(Comp)) { Message = HandleError; return false; }
	Comp->SetString(Name, Value);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::SetVector(AActor* Target, FName Name, const FVector& Value, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }
	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle)) { if (bReliable) { Handle->SetVectorReliable(Target, Name, Value); } else { Handle->SetVectorUnreliable(Target, Name, Value); } Message = TEXT("Call successful!"); return true; }
	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, true);
	if (!IsValid(Comp)) { Message = HandleError; return false; }
	Comp->SetVector(Name, Value);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::SetRotator(AActor* Target, FName Name, const FRotator& Value, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }
	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle)) { if (bReliable) { Handle->SetRotatorReliable(Target, Name, Value); } else { Handle->SetRotatorUnreliable(Target, Name, Value); } Message = TEXT("Call successful!"); return true; }
	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, true);
	if (!IsValid(Comp)) { Message = HandleError; return false; }
	Comp->SetRotator(Name, Value);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::SetTransform(AActor* Target, FName Name, const FTransform& Value, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }
	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle)) { if (bReliable) { Handle->SetTransformReliable(Target, Name, Value); } else { Handle->SetTransformUnreliable(Target, Name, Value); } Message = TEXT("Call successful!"); return true; }
	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, true);
	if (!IsValid(Comp)) { Message = HandleError; return false; }
	Comp->SetTransform(Name, Value);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::SetVector2D(AActor* Target, FName Name, const FVector2D& Value, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }
	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle)) { if (bReliable) { Handle->SetVector2DReliable(Target, Name, Value); } else { Handle->SetVector2DUnreliable(Target, Name, Value); } Message = TEXT("Call successful!"); return true; }
	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, true);
	if (!IsValid(Comp)) { Message = HandleError; return false; }
	Comp->SetVector2D(Name, Value);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::SetLinearColor(AActor* Target, FName Name, const FLinearColor& Value, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }
	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle)) { if (bReliable) { Handle->SetLinearColorReliable(Target, Name, Value); } else { Handle->SetLinearColorUnreliable(Target, Name, Value); } Message = TEXT("Call successful!"); return true; }
	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, true);
	if (!IsValid(Comp)) { Message = HandleError; return false; }
	Comp->SetLinearColor(Name, Value);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::SetActorObjectReference(AActor* Target, FName Name, AActor* Value, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }
	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle)) { if (bReliable) { Handle->SetActorObjectReferenceReliable(Target, Name, Value); } else { Handle->SetActorObjectReferenceUnreliable(Target, Name, Value); } Message = TEXT("Call successful!"); return true; }
	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, true);
	if (!IsValid(Comp)) { Message = HandleError; return false; }
	Comp->SetActorObjectReference(Name, Value);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::SetActorClassReference(AActor* Target, FName Name, TSubclassOf<AActor> Value, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }
	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle)) { if (bReliable) { Handle->SetActorClassReferenceReliable(Target, Name, Value); } else { Handle->SetActorClassReferenceUnreliable(Target, Name, Value); } Message = TEXT("Call successful!"); return true; }
	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, true);
	if (!IsValid(Comp)) { Message = HandleError; return false; }
	if (!Target->HasAuthority()) { Message = TEXT("Call unsuccessful!"); return false; }
	Comp->SetActorClassReference(Name, Value);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::SetObjectReference(AActor* Target, FName Name, UObject* Value, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }
	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle)) { if (bReliable) { Handle->SetObjectReferenceReliable(Target, Name, Value); } else { Handle->SetObjectReferenceUnreliable(Target, Name, Value); } Message = TEXT("Call successful!"); return true; }
	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, true);
	if (!IsValid(Comp)) { Message = HandleError; return false; }
	Comp->SetObjectReference(Name, Value);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::SetObjectClassReference(AActor* Target, FName Name, TSubclassOf<UObject> Value, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }
	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle)) { if (bReliable) { Handle->SetObjectClassReferenceReliable(Target, Name, Value); } else { Handle->SetObjectClassReferenceUnreliable(Target, Name, Value); } Message = TEXT("Call successful!"); return true; }
	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, true);
	if (!IsValid(Comp)) { Message = HandleError; return false; }
	if (!Target->HasAuthority()) { Message = TEXT("Call unsuccessful!"); return false; }
	Comp->SetObjectClassReference(Name, Value);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::SetActorComponentObjectReference(AActor* Target, FName Name, UActorComponent* Value, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }
	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle)) { if (bReliable) { Handle->SetActorComponentObjectReferenceReliable(Target, Name, Value); } else { Handle->SetActorComponentObjectReferenceUnreliable(Target, Name, Value); } Message = TEXT("Call successful!"); return true; }
	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, true);
	if (!IsValid(Comp)) { Message = HandleError; return false; }
	Comp->SetActorComponentObjectReference(Name, Value);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::SetActorComponentClassReference(AActor* Target, FName Name, TSubclassOf<UActorComponent> Value, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }
	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle)) { if (bReliable) { Handle->SetActorComponentClassReferenceReliable(Target, Name, Value); } else { Handle->SetActorComponentClassReferenceUnreliable(Target, Name, Value); } Message = TEXT("Call successful!"); return true; }
	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, true);
	if (!IsValid(Comp)) { Message = HandleError; return false; }
	if (!Target->HasAuthority()) { Message = TEXT("Call unsuccessful!"); return false; }
	Comp->SetActorComponentClassReference(Name, Value);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::SetTexture2DReference(AActor* Target, FName Name, UTexture2D* Value, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }
	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle)) { if (bReliable) { Handle->SetTexture2DReferenceReliable(Target, Name, Value); } else { Handle->SetTexture2DReferenceUnreliable(Target, Name, Value); } Message = TEXT("Call successful!"); return true; }
	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, true);
	if (!IsValid(Comp)) { Message = HandleError; return false; }
	Comp->SetTexture2DReference(Name, Value);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::SetMaterialReference(AActor* Target, FName Name, UMaterialInterface* Value, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }
	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle)) { if (bReliable) { Handle->SetMaterialReferenceReliable(Target, Name, Value); } else { Handle->SetMaterialReferenceUnreliable(Target, Name, Value); } Message = TEXT("Call successful!"); return true; }
	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, true);
	if (!IsValid(Comp)) { Message = HandleError; return false; }
	Comp->SetMaterialReference(Name, Value);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::SetStaticMeshReference(AActor* Target, FName Name, UStaticMesh* Value, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }
	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle)) { if (bReliable) { Handle->SetStaticMeshReferenceReliable(Target, Name, Value); } else { Handle->SetStaticMeshReferenceUnreliable(Target, Name, Value); } Message = TEXT("Call successful!"); return true; }
	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, true);
	if (!IsValid(Comp)) { Message = HandleError; return false; }
	Comp->SetStaticMeshReference(Name, Value);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::SetSkeletalMeshReference(AActor* Target, FName Name, USkeletalMesh* Value, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }
	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle)) { if (bReliable) { Handle->SetSkeletalMeshReferenceReliable(Target, Name, Value); } else { Handle->SetSkeletalMeshReferenceUnreliable(Target, Name, Value); } Message = TEXT("Call successful!"); return true; }
	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, true);
	if (!IsValid(Comp)) { Message = HandleError; return false; }
	Comp->SetSkeletalMeshReference(Name, Value);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::SetSoundReference(AActor* Target, FName Name, USoundBase* Value, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }
	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle)) { if (bReliable) { Handle->SetSoundReferenceReliable(Target, Name, Value); } else { Handle->SetSoundReferenceUnreliable(Target, Name, Value); } Message = TEXT("Call successful!"); return true; }
	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, true);
	if (!IsValid(Comp)) { Message = HandleError; return false; }
	Comp->SetSoundReference(Name, Value);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::SetNiagaraSystemReference(AActor* Target, FName Name, UNiagaraSystem* Value, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }
	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle)) { if (bReliable) { Handle->SetNiagaraSystemReferenceReliable(Target, Name, Value); } else { Handle->SetNiagaraSystemReferenceUnreliable(Target, Name, Value); } Message = TEXT("Call successful!"); return true; }
	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, true);
	if (!IsValid(Comp)) { Message = HandleError; return false; }
	Comp->SetNiagaraSystemReference(Name, Value);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

#pragma endregion

#pragma region Set (Arrays)

bool UPropertiesFunctionLibrary::SetBoolArray(AActor* Target, FName Name, const TArray<bool>& Values, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->SetBoolArrayReliable(Target, Name, Values); }
		else { Handle->SetBoolArrayUnreliable(Target, Name, Values); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, true);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->SetBoolArray(Name, Values);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::SetByteArray(AActor* Target, FName Name, const TArray<uint8>& Values, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->SetByteArrayReliable(Target, Name, Values); }
		else { Handle->SetByteArrayUnreliable(Target, Name, Values); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, true);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->SetByteArray(Name, Values);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::SetIntegerArray(AActor* Target, FName Name, const TArray<int32>& Values, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->SetIntegerArrayReliable(Target, Name, Values); }
		else { Handle->SetIntegerArrayUnreliable(Target, Name, Values); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, true);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->SetIntegerArray(Name, Values);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::SetInteger64Array(AActor* Target, FName Name, const TArray<int64>& Values, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->SetInteger64ArrayReliable(Target, Name, Values); }
		else { Handle->SetInteger64ArrayUnreliable(Target, Name, Values); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, true);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->SetInteger64Array(Name, Values);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::SetFloatArray(AActor* Target, FName Name, const TArray<double>& Values, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->SetFloatArrayReliable(Target, Name, Values); }
		else { Handle->SetFloatArrayUnreliable(Target, Name, Values); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, true);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->SetFloatArray(Name, Values);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::SetStringArray(AActor* Target, FName Name, const TArray<FString>& Values, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->SetStringArrayReliable(Target, Name, Values); }
		else { Handle->SetStringArrayUnreliable(Target, Name, Values); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, true);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->SetStringArray(Name, Values);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::SetVectorArray(AActor* Target, FName Name, const TArray<FVector>& Values, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->SetVectorArrayReliable(Target, Name, Values); }
		else { Handle->SetVectorArrayUnreliable(Target, Name, Values); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, true);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->SetVectorArray(Name, Values);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::SetRotatorArray(AActor* Target, FName Name, const TArray<FRotator>& Values, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->SetRotatorArrayReliable(Target, Name, Values); }
		else { Handle->SetRotatorArrayUnreliable(Target, Name, Values); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, true);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->SetRotatorArray(Name, Values);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::SetTransformArray(AActor* Target, FName Name, const TArray<FTransform>& Values, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->SetTransformArrayReliable(Target, Name, Values); }
		else { Handle->SetTransformArrayUnreliable(Target, Name, Values); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, true);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->SetTransformArray(Name, Values);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::SetVector2DArray(AActor* Target, FName Name, const TArray<FVector2D>& Values, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->SetVector2DArrayReliable(Target, Name, Values); }
		else { Handle->SetVector2DArrayUnreliable(Target, Name, Values); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, true);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->SetVector2DArray(Name, Values);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::SetLinearColorArray(AActor* Target, FName Name, const TArray<FLinearColor>& Values, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->SetLinearColorArrayReliable(Target, Name, Values); }
		else { Handle->SetLinearColorArrayUnreliable(Target, Name, Values); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, true);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->SetLinearColorArray(Name, Values);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::SetActorObjectReferenceArray(AActor* Target, FName Name, const TArray<AActor*>& Values, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->SetActorObjectReferenceArrayReliable(Target, Name, Values); }
		else { Handle->SetActorObjectReferenceArrayUnreliable(Target, Name, Values); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, true);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->SetActorObjectReferenceArray(Name, Values);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::SetActorClassReferenceArray(AActor* Target, FName Name, const TArray<TSubclassOf<AActor>>& Values, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->SetActorClassReferenceArrayReliable(Target, Name, Values); }
		else { Handle->SetActorClassReferenceArrayUnreliable(Target, Name, Values); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, true);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->SetActorClassReferenceArray(Name, Values);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::SetObjectReferenceArray(AActor* Target, FName Name, const TArray<UObject*>& Values, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->SetObjectReferenceArrayReliable(Target, Name, Values); }
		else { Handle->SetObjectReferenceArrayUnreliable(Target, Name, Values); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, true);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->SetObjectReferenceArray(Name, Values);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::SetObjectClassReferenceArray(AActor* Target, FName Name, const TArray<TSubclassOf<UObject>>& Values, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable)
		{
			Handle->SetObjectClassReferenceArrayReliable(Target, Name, Values);
		}
		else
		{
			Handle->SetObjectClassReferenceArrayUnreliable(Target, Name, Values);
		}
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, true);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->SetObjectClassReferenceArray(Name, Values);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::SetActorComponentObjectReferenceArray(AActor* Target, FName Name, const TArray<UActorComponent*>& Values, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->SetActorComponentObjectReferenceArrayReliable(Target, Name, Values); }
		else { Handle->SetActorComponentObjectReferenceArrayUnreliable(Target, Name, Values); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, true);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->SetActorComponentObjectReferenceArray(Name, Values);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::SetActorComponentClassReferenceArray(AActor* Target, FName Name, const TArray<TSubclassOf<UActorComponent>>& Values, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->SetActorComponentClassReferenceArrayReliable(Target, Name, Values); }
		else { Handle->SetActorComponentClassReferenceArrayUnreliable(Target, Name, Values); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, true);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->SetActorComponentClassReferenceArray(Name, Values);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::SetTexture2DReferenceArray(AActor* Target, FName Name, const TArray<UTexture2D*>& Values, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->SetTexture2DReferenceArrayReliable(Target, Name, Values); }
		else { Handle->SetTexture2DReferenceArrayUnreliable(Target, Name, Values); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, true);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->SetTexture2DReferenceArray(Name, Values);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::SetMaterialReferenceArray(AActor* Target, FName Name, const TArray<UMaterialInterface*>& Values, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->SetMaterialReferenceArrayReliable(Target, Name, Values); }
		else { Handle->SetMaterialReferenceArrayUnreliable(Target, Name, Values); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, true);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->SetMaterialReferenceArray(Name, Values);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::SetStaticMeshReferenceArray(AActor* Target, FName Name, const TArray<UStaticMesh*>& Values, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->SetStaticMeshReferenceArrayReliable(Target, Name, Values); }
		else { Handle->SetStaticMeshReferenceArrayUnreliable(Target, Name, Values); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, true);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->SetStaticMeshReferenceArray(Name, Values);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::SetSkeletalMeshReferenceArray(AActor* Target, FName Name, const TArray<USkeletalMesh*>& Values, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->SetSkeletalMeshReferenceArrayReliable(Target, Name, Values); }
		else { Handle->SetSkeletalMeshReferenceArrayUnreliable(Target, Name, Values); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, true);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->SetSkeletalMeshReferenceArray(Name, Values);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::SetSoundReferenceArray(AActor* Target, FName Name, const TArray<USoundBase*>& Values, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->SetSoundReferenceArrayReliable(Target, Name, Values); }
		else { Handle->SetSoundReferenceArrayUnreliable(Target, Name, Values); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, true);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->SetSoundReferenceArray(Name, Values);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::SetNiagaraSystemReferenceArray(AActor* Target, FName Name, const TArray<UNiagaraSystem*>& Values, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->SetNiagaraSystemReferenceArrayReliable(Target, Name, Values); }
		else { Handle->SetNiagaraSystemReferenceArrayUnreliable(Target, Name, Values); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, true);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->SetNiagaraSystemReferenceArray(Name, Values);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

#pragma endregion

#pragma region Clear (Single)

bool UPropertiesFunctionLibrary::ClearBool(AActor* Target, FName Name, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->ClearBoolReliable(Target, Name); }
		else { Handle->ClearBoolUnreliable(Target, Name); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, false);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->ClearBool(Name);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::ClearByte(AActor* Target, FName Name, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->ClearByteReliable(Target, Name); }
		else { Handle->ClearByteUnreliable(Target, Name); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, false);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->ClearByte(Name);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::ClearInteger(AActor* Target, FName Name, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->ClearIntegerReliable(Target, Name); }
		else { Handle->ClearIntegerUnreliable(Target, Name); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, false);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->ClearInteger(Name);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::ClearInteger64(AActor* Target, FName Name, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->ClearInteger64Reliable(Target, Name); }
		else { Handle->ClearInteger64Unreliable(Target, Name); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, false);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->ClearInteger64(Name);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::ClearFloat(AActor* Target, FName Name, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->ClearFloatReliable(Target, Name); }
		else { Handle->ClearFloatUnreliable(Target, Name); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, false);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->ClearFloat(Name);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::ClearString(AActor* Target, FName Name, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->ClearStringReliable(Target, Name); }
		else { Handle->ClearStringUnreliable(Target, Name); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, false);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->ClearString(Name);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::ClearVector(AActor* Target, FName Name, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->ClearVectorReliable(Target, Name); }
		else { Handle->ClearVectorUnreliable(Target, Name); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, false);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->ClearVector(Name);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::ClearRotator(AActor* Target, FName Name, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->ClearRotatorReliable(Target, Name); }
		else { Handle->ClearRotatorUnreliable(Target, Name); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, false);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->ClearRotator(Name);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::ClearTransform(AActor* Target, FName Name, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->ClearTransformReliable(Target, Name); }
		else { Handle->ClearTransformUnreliable(Target, Name); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, false);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->ClearTransform(Name);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::ClearVector2D(AActor* Target, FName Name, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->ClearVector2DReliable(Target, Name); }
		else { Handle->ClearVector2DUnreliable(Target, Name); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, false);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->ClearVector2D(Name);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::ClearLinearColor(AActor* Target, FName Name, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->ClearLinearColorReliable(Target, Name); }
		else { Handle->ClearLinearColorUnreliable(Target, Name); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, false);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->ClearLinearColor(Name);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::ClearActorObjectReference(AActor* Target, FName Name, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->ClearActorObjectReferenceReliable(Target, Name); }
		else { Handle->ClearActorObjectReferenceUnreliable(Target, Name); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, false);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->ClearActorObjectReference(Name);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::ClearActorClassReference(AActor* Target, FName Name, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->ClearActorClassReferenceReliable(Target, Name); }
		else { Handle->ClearActorClassReferenceUnreliable(Target, Name); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, false);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->ClearActorClassReference(Name);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::ClearObjectReference(AActor* Target, FName Name, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->ClearObjectReferenceReliable(Target, Name); }
		else { Handle->ClearObjectReferenceUnreliable(Target, Name); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, false);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->ClearObjectReference(Name);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::ClearObjectClassReference(AActor* Target, FName Name, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->ClearObjectClassReferenceReliable(Target, Name); }
		else { Handle->ClearObjectClassReferenceUnreliable(Target, Name); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, false);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->ClearObjectClassReference(Name);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::ClearActorComponentObjectReference(AActor* Target, FName Name, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->ClearActorComponentObjectReferenceReliable(Target, Name); }
		else { Handle->ClearActorComponentObjectReferenceUnreliable(Target, Name); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, false);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->ClearActorComponentObjectReference(Name);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::ClearActorComponentClassReference(AActor* Target, FName Name, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->ClearActorComponentClassReferenceReliable(Target, Name); }
		else { Handle->ClearActorComponentClassReferenceUnreliable(Target, Name); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, false);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->ClearActorComponentClassReference(Name);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::ClearTexture2DReference(AActor* Target, FName Name, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->ClearTexture2DReferenceReliable(Target, Name); }
		else { Handle->ClearTexture2DReferenceUnreliable(Target, Name); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, false);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->ClearTexture2DReference(Name);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::ClearMaterialReference(AActor* Target, FName Name, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->ClearMaterialReferenceReliable(Target, Name); }
		else { Handle->ClearMaterialReferenceUnreliable(Target, Name); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, false);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->ClearMaterialReference(Name);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::ClearStaticMeshReference(AActor* Target, FName Name, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->ClearStaticMeshReferenceReliable(Target, Name); }
		else { Handle->ClearStaticMeshReferenceUnreliable(Target, Name); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, false);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->ClearStaticMeshReference(Name);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::ClearSkeletalMeshReference(AActor* Target, FName Name, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->ClearSkeletalMeshReferenceReliable(Target, Name); }
		else { Handle->ClearSkeletalMeshReferenceUnreliable(Target, Name); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, false);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->ClearSkeletalMeshReference(Name);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::ClearSoundReference(AActor* Target, FName Name, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->ClearSoundReferenceReliable(Target, Name); }
		else { Handle->ClearSoundReferenceUnreliable(Target, Name); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, false);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->ClearSoundReference(Name);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::ClearNiagaraSystemReference(AActor* Target, FName Name, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->ClearNiagaraSystemReferenceReliable(Target, Name); }
		else { Handle->ClearNiagaraSystemReferenceUnreliable(Target, Name); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, false);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->ClearNiagaraSystemReference(Name);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

#pragma endregion

#pragma region Clear (Arrays)
bool UPropertiesFunctionLibrary::ClearBoolArray(AActor* Target, FName Name, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->ClearBoolArrayReliable(Target, Name); }
		else { Handle->ClearBoolArrayUnreliable(Target, Name); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, false);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->ClearBoolArray(Name);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::ClearByteArray(AActor* Target, FName Name, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->ClearByteArrayReliable(Target, Name); }
		else { Handle->ClearByteArrayUnreliable(Target, Name); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, false);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->ClearByteArray(Name);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::ClearIntegerArray(AActor* Target, FName Name, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->ClearIntegerArrayReliable(Target, Name); }
		else { Handle->ClearIntegerArrayUnreliable(Target, Name); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, false);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->ClearIntegerArray(Name);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::ClearInteger64Array(AActor* Target, FName Name, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->ClearInteger64ArrayReliable(Target, Name); }
		else { Handle->ClearInteger64ArrayUnreliable(Target, Name); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, false);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->ClearInteger64Array(Name);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::ClearFloatArray(AActor* Target, FName Name, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->ClearFloatArrayReliable(Target, Name); }
		else { Handle->ClearFloatArrayUnreliable(Target, Name); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, false);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->ClearFloatArray(Name);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::ClearStringArray(AActor* Target, FName Name, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->ClearStringArrayReliable(Target, Name); }
		else { Handle->ClearStringArrayUnreliable(Target, Name); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, false);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->ClearStringArray(Name);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::ClearVectorArray(AActor* Target, FName Name, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->ClearVectorArrayReliable(Target, Name); }
		else { Handle->ClearVectorArrayUnreliable(Target, Name); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, false);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->ClearVectorArray(Name);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::ClearRotatorArray(AActor* Target, FName Name, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->ClearRotatorArrayReliable(Target, Name); }
		else { Handle->ClearRotatorArrayUnreliable(Target, Name); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, false);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->ClearRotatorArray(Name);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::ClearTransformArray(AActor* Target, FName Name, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->ClearTransformArrayReliable(Target, Name); }
		else { Handle->ClearTransformArrayUnreliable(Target, Name); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, false);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->ClearTransformArray(Name);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::ClearVector2DArray(AActor* Target, FName Name, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->ClearVector2DArrayReliable(Target, Name); }
		else { Handle->ClearVector2DArrayUnreliable(Target, Name); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, false);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->ClearVector2DArray(Name);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::ClearLinearColorArray(AActor* Target, FName Name, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->ClearLinearColorArrayReliable(Target, Name); }
		else { Handle->ClearLinearColorArrayUnreliable(Target, Name); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, false);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->ClearLinearColorArray(Name);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::ClearActorObjectReferenceArray(AActor* Target, FName Name, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->ClearActorObjectReferenceArrayReliable(Target, Name); }
		else { Handle->ClearActorObjectReferenceArrayUnreliable(Target, Name); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, false);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->ClearActorObjectReferenceArray(Name);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::ClearActorClassReferenceArray(AActor* Target, FName Name, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->ClearActorClassReferenceArrayReliable(Target, Name); }
		else { Handle->ClearActorClassReferenceArrayUnreliable(Target, Name); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, false);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->ClearActorClassReferenceArray(Name);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::ClearObjectReferenceArray(AActor* Target, FName Name, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->ClearObjectReferenceArrayReliable(Target, Name); }
		else { Handle->ClearObjectReferenceArrayUnreliable(Target, Name); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, false);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->ClearObjectReferenceArray(Name);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::ClearObjectClassReferenceArray(AActor* Target, FName Name, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->ClearObjectClassReferenceArrayReliable(Target, Name); }
		else { Handle->ClearObjectClassReferenceArrayUnreliable(Target, Name); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, false);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->ClearObjectClassReferenceArray(Name);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::ClearActorComponentObjectReferenceArray(AActor* Target, FName Name, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->ClearActorComponentObjectReferenceArrayReliable(Target, Name); }
		else { Handle->ClearActorComponentObjectReferenceArrayUnreliable(Target, Name); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, false);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->ClearActorComponentObjectReferenceArray(Name);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::ClearActorComponentClassReferenceArray(AActor* Target, FName Name, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->ClearActorComponentClassReferenceArrayReliable(Target, Name); }
		else { Handle->ClearActorComponentClassReferenceArrayUnreliable(Target, Name); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, false);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->ClearActorComponentClassReferenceArray(Name);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::ClearTexture2DReferenceArray(AActor* Target, FName Name, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->ClearTexture2DReferenceArrayReliable(Target, Name); }
		else { Handle->ClearTexture2DReferenceArrayUnreliable(Target, Name); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, false);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->ClearTexture2DReferenceArray(Name);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::ClearMaterialReferenceArray(AActor* Target, FName Name, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->ClearMaterialReferenceArrayReliable(Target, Name); }
		else { Handle->ClearMaterialReferenceArrayUnreliable(Target, Name); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, false);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->ClearMaterialReferenceArray(Name);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::ClearStaticMeshReferenceArray(AActor* Target, FName Name, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->ClearStaticMeshReferenceArrayReliable(Target, Name); }
		else { Handle->ClearStaticMeshReferenceArrayUnreliable(Target, Name); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, false);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->ClearStaticMeshReferenceArray(Name);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::ClearSkeletalMeshReferenceArray(AActor* Target, FName Name, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->ClearSkeletalMeshReferenceArrayReliable(Target, Name); }
		else { Handle->ClearSkeletalMeshReferenceArrayUnreliable(Target, Name); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, false);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->ClearSkeletalMeshReferenceArray(Name);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::ClearSoundReferenceArray(AActor* Target, FName Name, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->ClearSoundReferenceArrayReliable(Target, Name); }
		else { Handle->ClearSoundReferenceArrayUnreliable(Target, Name); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, false);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->ClearSoundReferenceArray(Name);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UPropertiesFunctionLibrary::ClearNiagaraSystemReferenceArray(AActor* Target, FName Name, bool bReliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle))
	{
		if (bReliable) { Handle->ClearNiagaraSystemReferenceArrayReliable(Target, Name); }
		else { Handle->ClearNiagaraSystemReferenceArrayUnreliable(Target, Name); }
		Message = TEXT("Call successful!");
		return true;
	}

	UPropertiesComponent* Comp = EnsureSinglePropertiesComponent(Target, false);
	if (!IsValid(Comp)) { Message = HandleError; return false; }

	Comp->ClearNiagaraSystemReferenceArray(Name);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

#pragma endregion