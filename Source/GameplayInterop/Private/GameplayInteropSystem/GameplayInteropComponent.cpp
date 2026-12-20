/*
Copyright © 2027 Arvur GmbH / Robin Hasenbach.
*/

#include "GameplayInteropSystem/GameplayInteropComponent.h"

UGameplayInteropComponent::UGameplayInteropComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	PrimaryComponentTick.bTickEvenWhenPaused = false;
	PrimaryComponentTick.bStartWithTickEnabled = false;
	SetIsReplicatedByDefault(true);
	SetAutoActivate(true);
}

void UGameplayInteropComponent::HandleIncomingData(FName Name, TEnumAsByte<EGameplayInteropDataType> DataType, bool IsArray, UGameplayInteropComponent* Origin)
{
	OnAnyDataReceived.Broadcast(Name, DataType, IsArray, Origin);

	const bool bDataWasExpected = IncomingData.ContainsByPredicate([&](const FPropertyInfo& Info)
		{
			return Info.Name == Name && Info.DataType == DataType && Info.IsArray == IsArray;
		});

	(bDataWasExpected ? OnExpectedDataReceived : OnUnexpectedDataReceived).Broadcast(Name, DataType, IsArray, Origin);
}

void UGameplayInteropComponent::SendCommand_Implementation(UGameplayInteropComponent* Origin, FName Name)
{
	OnAnyCommandReceived.Broadcast(Name, Origin);

	(IncomingCommands.Contains(Name) ? OnExpectedCommandReceived : OnUnexpectedCommandReceived).Broadcast(Name, Origin);
}

void UGameplayInteropComponent::SendCommonAction_Implementation(UGameplayInteropComponent* Origin, EGameplayInteropCommonActions Action)
{
	FName Name;

	if (UGameplayInteropFunctionLibrary::GetNameFromCommonCommand(Action, Name))
	{
		OnAnyCommandReceived.Broadcast(Name, Origin);

		(IncomingCommands.Contains(Name) ? OnExpectedCommandReceived : OnUnexpectedCommandReceived).Broadcast(Name, Origin);
		OnCommonActionReceived.Broadcast(Action, Origin);
	}
}

#pragma region Single Variable Parameters

void UGameplayInteropComponent::SendBool_Implementation(UGameplayInteropComponent* Origin, FName Name, bool Value)
{
	HandleIncomingData(Name, EGameplayInteropDataType::Boolean, false, Origin);
	OnBoolReceived.Broadcast(Name, Value, Origin);
}

void UGameplayInteropComponent::SendByte_Implementation(UGameplayInteropComponent* Origin, FName Name, uint8 Value)
{
	HandleIncomingData(Name, EGameplayInteropDataType::Byte, false, Origin);
	OnByteReceived.Broadcast(Name, Value, Origin);
}

void UGameplayInteropComponent::SendInteger_Implementation(UGameplayInteropComponent* Origin, FName Name, int32 Value)
{
	HandleIncomingData(Name, EGameplayInteropDataType::Integer, false, Origin);
	OnIntegerReceived.Broadcast(Name, Value, Origin);
}

void UGameplayInteropComponent::SendInteger64_Implementation(UGameplayInteropComponent* Origin, FName Name, int64 Value)
{
	HandleIncomingData(Name, EGameplayInteropDataType::Integer64, false, Origin);
	OnInteger64Received.Broadcast(Name, Value, Origin);
}

void UGameplayInteropComponent::SendFloat_Implementation(UGameplayInteropComponent* Origin, FName Name, double Value)
{
	HandleIncomingData(Name, EGameplayInteropDataType::Float, false, Origin);
	OnFloatReceived.Broadcast(Name, Value, Origin);
}

/*
void UGameplayInteropComponent::SendCommonActionFloat_Implementation(UGameplayInteropComponent* Origin, EGameplayInteropCommonActionsFloat Action, double Value)
{
	FName Name;

	if (UGameplayInteropFunctionLibrary::GetNameFromCommonDataFloat(Action, Name))
	{
		HandleIncomingData(Name, EGameplayInteropDataType::Float, false, Origin);
		OnFloatReceived.Broadcast(Name, Value, Origin);
		OnCommonActionFloatReceived.Broadcast(Action, Value, Origin);
	}
}
*/

void UGameplayInteropComponent::SendString_Implementation(UGameplayInteropComponent* Origin, FName Name, const FString& Value)
{
	HandleIncomingData(Name, EGameplayInteropDataType::String, false, Origin);
	OnStringReceived.Broadcast(Name, Value, Origin);
}

/*
void UGameplayInteropComponent::SendCommonActionString_Implementation(UGameplayInteropComponent* Origin, EGameplayInteropCommonActionsString Action, const FString& Value)
{
	FName Name;

	if (UGameplayInteropFunctionLibrary::GetNameFromCommonDataString(Action, Name))
	{
		HandleIncomingData(Name, EGameplayInteropDataType::String, false, Origin);
		OnStringReceived.Broadcast(Name, Value, Origin);
		OnCommonActionStringReceived.Broadcast(Action, Value, Origin);
	}
}
*/

void UGameplayInteropComponent::SendVector_Implementation(UGameplayInteropComponent* Origin, FName Name, FVector Value)
{
	HandleIncomingData(Name, EGameplayInteropDataType::Vector, false, Origin);
	OnVectorReceived.Broadcast(Name, Value, Origin);
}

/*
void UGameplayInteropComponent::SendCommonVector_Implementation(UGameplayInteropComponent* Origin, EGameplayInteropCommonDataVector Data, FVector Value)
{
	FName Name;
	
	if (UGameplayInteropFunctionLibrary::GetNameFromCommonDataVector(Data, Name))
	{
		HandleIncomingData(Name, EGameplayInteropDataType::Vector, false, Origin);
		OnVectorReceived.Broadcast(Name, Value, Origin);
		OnCommonDataVectorReceived.Broadcast(Data, Value, Origin);
	}
}
*/

void UGameplayInteropComponent::SendRotator_Implementation(UGameplayInteropComponent* Origin, FName Name, FRotator Value)
{
	HandleIncomingData(Name, EGameplayInteropDataType::Rotator, false, Origin);
	OnRotatorReceived.Broadcast(Name, Value, Origin);
}

void UGameplayInteropComponent::SendTransform_Implementation(UGameplayInteropComponent* Origin, FName Name, FTransform Value)
{
	HandleIncomingData(Name, EGameplayInteropDataType::Transform, false, Origin);
	OnTransformReceived.Broadcast(Name, Value, Origin);
}

/*
void UGameplayInteropComponent::SendCommonTransform_Implementation(UGameplayInteropComponent* Origin, EGameplayInteropCommonDataTransform Data, FTransform Value)
{
	FName Name;

	if (UGameplayInteropFunctionLibrary::GetNameFromCommonDataTransform(Data, Name))
	{
		HandleIncomingData(Name, EGameplayInteropDataType::Transform, false, Origin);
		OnTransformReceived.Broadcast(Name, Value, Origin);
		OnCommonDataTransformReceived.Broadcast(Data, Value, Origin);
	}
}
*/

void UGameplayInteropComponent::SendVector2D_Implementation(UGameplayInteropComponent* Origin, FName Name, FVector2D Value)
{
	HandleIncomingData(Name, EGameplayInteropDataType::Vector2D, false, Origin);
	OnVector2DReceived.Broadcast(Name, Value, Origin);
}

void UGameplayInteropComponent::SendLinearColor_Implementation(UGameplayInteropComponent* Origin, FName Name, FLinearColor Value)
{
	HandleIncomingData(Name, EGameplayInteropDataType::LinearColor, false, Origin);
	OnLinearColorReceived.Broadcast(Name, Value, Origin);
}

void UGameplayInteropComponent::SendActorObjectReference_Implementation(UGameplayInteropComponent* Origin, FName Name, AActor* Value)
{
	HandleIncomingData(Name, EGameplayInteropDataType::ActorObjectReference, false, Origin);
	OnActorObjectReferenceReceived.Broadcast(Name, Value, Origin);
}

/*
void UGameplayInteropComponent::SendCommonActorObjectReference_Implementation(UGameplayInteropComponent* Origin, EGameplayInteropCommonDataActorObjectReference Data, AActor* Value)
{
	FName Name;

	if (UGameplayInteropFunctionLibrary::GetNameFromCommonDataActorObjectReference(Data, Name))
	{
		HandleIncomingData(Name, EGameplayInteropDataType::ActorObjectReference, false, Origin);
		OnActorObjectReferenceReceived.Broadcast(Name, Value, Origin);
		OnCommonDataActorObjectReferenceReceived.Broadcast(Data, Value, Origin);
	}
}
*/

void UGameplayInteropComponent::SendActorClassReference_Implementation(UGameplayInteropComponent* Origin, FName Name, TSubclassOf<AActor> Value)
{
	HandleIncomingData(Name, EGameplayInteropDataType::ActorClassReference, false, Origin);
	OnActorClassReferenceReceived.Broadcast(Name, Value, Origin);
}

void UGameplayInteropComponent::SendObjectReference_Implementation(UGameplayInteropComponent* Origin, FName Name, UObject* Value)
{
	HandleIncomingData(Name, EGameplayInteropDataType::ObjectReference, false, Origin);
	OnObjectReferenceReceived.Broadcast(Name, Value, Origin);
}

void UGameplayInteropComponent::SendObjectClassReference_Implementation(UGameplayInteropComponent* Origin, FName Name, TSubclassOf<UObject> Value)
{
	HandleIncomingData(Name, EGameplayInteropDataType::ObjectClassReference, false, Origin);
	OnObjectClassReferenceReceived.Broadcast(Name, Value, Origin);
}

void UGameplayInteropComponent::SendActorComponentObjectReference_Implementation(UGameplayInteropComponent* Origin, FName Name, UActorComponent* Value)
{
	HandleIncomingData(Name, EGameplayInteropDataType::ActorComponentObjectReference, false, Origin);
	OnActorComponentObjectReferenceReceived.Broadcast(Name, Value, Origin);
}

void UGameplayInteropComponent::SendActorComponentClassReference_Implementation(UGameplayInteropComponent* Origin, FName Name, TSubclassOf<UActorComponent> Value)
{
	HandleIncomingData(Name, EGameplayInteropDataType::ActorComponentClassReference, false, Origin);
	OnActorComponentClassReferenceReceived.Broadcast(Name, Value, Origin);
}

void UGameplayInteropComponent::SendTexture2DReference_Implementation(UGameplayInteropComponent* Origin, FName Name, UTexture2D* Value)
{
	HandleIncomingData(Name, EGameplayInteropDataType::Texture2DReference, false, Origin);
	OnTexture2DReferenceReceived.Broadcast(Name, Value, Origin);
}

void UGameplayInteropComponent::SendMaterialReference_Implementation(UGameplayInteropComponent* Origin, FName Name, UMaterialInterface* Value)
{
	HandleIncomingData(Name, EGameplayInteropDataType::MaterialReference, false, Origin);
	OnMaterialReferenceReceived.Broadcast(Name, Value, Origin);
}

void UGameplayInteropComponent::SendStaticMeshReference_Implementation(UGameplayInteropComponent* Origin, FName Name, UStaticMesh* Value)
{
	HandleIncomingData(Name, EGameplayInteropDataType::StaticMeshReference, false, Origin);
	OnStaticMeshReferenceReceived.Broadcast(Name, Value, Origin);
}

void UGameplayInteropComponent::SendSkeletalMeshReference_Implementation(UGameplayInteropComponent* Origin, FName Name, USkeletalMesh* Value)
{
	HandleIncomingData(Name, EGameplayInteropDataType::SkeletalMeshReference, false, Origin);
	OnSkeletalMeshReferenceReceived.Broadcast(Name, Value, Origin);
}

void UGameplayInteropComponent::SendSoundReference_Implementation(UGameplayInteropComponent* Origin, FName Name, USoundBase* Value)
{
	HandleIncomingData(Name, EGameplayInteropDataType::SoundReference, false, Origin);
	OnSoundReferenceReceived.Broadcast(Name, Value, Origin);
}

void UGameplayInteropComponent::SendNiagaraSystemReference_Implementation(UGameplayInteropComponent* Origin, FName Name, UNiagaraSystem* Value)
{
	HandleIncomingData(Name, EGameplayInteropDataType::NiagaraSystemReference, false, Origin);
	OnNiagaraSystemReferenceReceived.Broadcast(Name, Value, Origin);
}

#pragma endregion

#pragma region Array Variable Parameters

void UGameplayInteropComponent::SendBoolArray_Implementation(UGameplayInteropComponent* Origin, FName Name, const TArray<bool>& Value)
{
	HandleIncomingData(Name, EGameplayInteropDataType::Boolean, true, Origin);
	OnBoolArrayReceived.Broadcast(Name, Value, Origin);
}

void UGameplayInteropComponent::SendByteArray_Implementation(UGameplayInteropComponent* Origin, FName Name, const TArray<uint8>& Value)
{
	HandleIncomingData(Name, EGameplayInteropDataType::Byte, true, Origin);
	OnByteArrayReceived.Broadcast(Name, Value, Origin);
}

void UGameplayInteropComponent::SendIntegerArray_Implementation(UGameplayInteropComponent* Origin, FName Name, const TArray<int32>& Value)
{
	HandleIncomingData(Name, EGameplayInteropDataType::Integer, true, Origin);
	OnIntegerArrayReceived.Broadcast(Name, Value, Origin);
}

void UGameplayInteropComponent::SendInteger64Array_Implementation(UGameplayInteropComponent* Origin, FName Name, const TArray<int64>& Value)
{
	HandleIncomingData(Name, EGameplayInteropDataType::Integer64, true, Origin);
	OnInteger64ArrayReceived.Broadcast(Name, Value, Origin);
}

void UGameplayInteropComponent::SendFloatArray_Implementation(UGameplayInteropComponent* Origin, FName Name, const TArray<double>& Value)
{
	HandleIncomingData(Name, EGameplayInteropDataType::Float, true, Origin);
	OnFloatArrayReceived.Broadcast(Name, Value, Origin);
}

void UGameplayInteropComponent::SendStringArray_Implementation(UGameplayInteropComponent* Origin, FName Name, const TArray<FString>& Value)
{
	HandleIncomingData(Name, EGameplayInteropDataType::String, true, Origin);
	OnStringArrayReceived.Broadcast(Name, Value, Origin);
}

void UGameplayInteropComponent::SendVectorArray_Implementation(UGameplayInteropComponent* Origin, FName Name, const TArray<FVector>& Value)
{
	HandleIncomingData(Name, EGameplayInteropDataType::Vector, true, Origin);
	OnVectorArrayReceived.Broadcast(Name, Value, Origin);
}

void UGameplayInteropComponent::SendRotatorArray_Implementation(UGameplayInteropComponent* Origin, FName Name, const TArray<FRotator>& Value)
{
	HandleIncomingData(Name, EGameplayInteropDataType::Rotator, true, Origin);
	OnRotatorArrayReceived.Broadcast(Name, Value, Origin);
}

void UGameplayInteropComponent::SendTransformArray_Implementation(UGameplayInteropComponent* Origin, FName Name, const TArray<FTransform>& Value)
{
	HandleIncomingData(Name, EGameplayInteropDataType::Transform, true, Origin);
	OnTransformArrayReceived.Broadcast(Name, Value, Origin);
}

void UGameplayInteropComponent::SendVector2DArray_Implementation(UGameplayInteropComponent* Origin, FName Name, const TArray<FVector2D>& Value)
{
	HandleIncomingData(Name, EGameplayInteropDataType::Vector2D, true, Origin);
	OnVector2DArrayReceived.Broadcast(Name, Value, Origin);
}

void UGameplayInteropComponent::SendLinearColorArray_Implementation(UGameplayInteropComponent* Origin, FName Name, const TArray<FLinearColor>& Value)
{
	HandleIncomingData(Name, EGameplayInteropDataType::LinearColor, true, Origin);
	OnLinearColorArrayReceived.Broadcast(Name, Value, Origin);
}

void UGameplayInteropComponent::SendActorObjectReferenceArray_Implementation(UGameplayInteropComponent* Origin, FName Name, const TArray<AActor*>& Value)
{
	HandleIncomingData(Name, EGameplayInteropDataType::ActorObjectReference, true, Origin);
	OnActorObjectReferenceArrayReceived.Broadcast(Name, Value, Origin);
}

void UGameplayInteropComponent::SendActorClassReferenceArray_Implementation(UGameplayInteropComponent* Origin, FName Name, const TArray<TSubclassOf<AActor>>& Value)
{
	HandleIncomingData(Name, EGameplayInteropDataType::ActorClassReference, true, Origin);
	OnActorClassReferenceArrayReceived.Broadcast(Name, Value, Origin);
}

void UGameplayInteropComponent::SendObjectReferenceArray_Implementation(UGameplayInteropComponent* Origin, FName Name, const TArray<UObject*>& Value)
{
	HandleIncomingData(Name, EGameplayInteropDataType::ObjectReference, true, Origin);
	OnObjectReferenceArrayReceived.Broadcast(Name, Value, Origin);
}

void UGameplayInteropComponent::SendObjectClassReferenceArray_Implementation(UGameplayInteropComponent* Origin, FName Name, const TArray<TSubclassOf<UObject>>& Value)
{
	HandleIncomingData(Name, EGameplayInteropDataType::ObjectClassReference, true, Origin);
	OnObjectClassReferenceArrayReceived.Broadcast(Name, Value, Origin);
}

void UGameplayInteropComponent::SendActorComponentObjectReferenceArray_Implementation(UGameplayInteropComponent* Origin, FName Name, const TArray<UActorComponent*>& Value)
{
	HandleIncomingData(Name, EGameplayInteropDataType::ActorComponentObjectReference, true, Origin);
	OnActorComponentObjectReferenceArrayReceived.Broadcast(Name, Value, Origin);
}

void UGameplayInteropComponent::SendActorComponentClassReferenceArray_Implementation(UGameplayInteropComponent* Origin, FName Name, const TArray<TSubclassOf<UActorComponent>>& Value)
{
	HandleIncomingData(Name, EGameplayInteropDataType::ActorComponentClassReference, true, Origin);
	OnActorComponentClassReferenceArrayReceived.Broadcast(Name, Value, Origin);
}

void UGameplayInteropComponent::SendTexture2DReferenceArray_Implementation(UGameplayInteropComponent* Origin, FName Name, const TArray<UTexture2D*>& Value)
{
	HandleIncomingData(Name, EGameplayInteropDataType::Texture2DReference, true, Origin);
	OnTexture2DReferenceArrayReceived.Broadcast(Name, Value, Origin);
}

void UGameplayInteropComponent::SendMaterialReferenceArray_Implementation(UGameplayInteropComponent* Origin, FName Name, const TArray<UMaterialInterface*>& Value)
{
	HandleIncomingData(Name, EGameplayInteropDataType::MaterialReference, true, Origin);
	OnMaterialReferenceArrayReceived.Broadcast(Name, Value, Origin);
}

void UGameplayInteropComponent::SendStaticMeshReferenceArray_Implementation(UGameplayInteropComponent* Origin, FName Name, const TArray<UStaticMesh*>& Value)
{
	HandleIncomingData(Name, EGameplayInteropDataType::StaticMeshReference, true, Origin);
	OnStaticMeshReferenceArrayReceived.Broadcast(Name, Value, Origin);
}

void UGameplayInteropComponent::SendSkeletalMeshReferenceArray_Implementation(UGameplayInteropComponent* Origin, FName Name, const TArray<USkeletalMesh*>& Value)
{
	HandleIncomingData(Name, EGameplayInteropDataType::SkeletalMeshReference, true, Origin);
	OnSkeletalMeshReferenceArrayReceived.Broadcast(Name, Value, Origin);
}

void UGameplayInteropComponent::SendSoundReferenceArray_Implementation(UGameplayInteropComponent* Origin, FName Name, const TArray<USoundBase*>& Value)
{
	HandleIncomingData(Name, EGameplayInteropDataType::SoundReference, true, Origin);
	OnSoundReferenceArrayReceived.Broadcast(Name, Value, Origin);
}

void UGameplayInteropComponent::SendNiagaraSystemReferenceArray_Implementation(UGameplayInteropComponent* Origin, FName Name, const TArray<UNiagaraSystem*>& Value)
{
	HandleIncomingData(Name, EGameplayInteropDataType::NiagaraSystemReference, true, Origin);
	OnNiagaraSystemReferenceArrayReceived.Broadcast(Name, Value, Origin);
}

#pragma endregion