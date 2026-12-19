/*
Copyright © 2025 Arvur GmbH / Robin Hasenbach.
*/

#include "GameplayInteropPlayerHandle.h"

// Sets default values
AGameplayInteropPlayerHandle::AGameplayInteropPlayerHandle()
{
	PrimaryActorTick.bCanEverTick = false;
	PrimaryActorTick.bTickEvenWhenPaused = false;
	PrimaryActorTick.bStartWithTickEnabled = false;
	bReplicates = true;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("GameplayInteropPlayerHandleRoot"));
	RootComponent = SceneRoot;
}

void AGameplayInteropPlayerHandle::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AGameplayInteropPlayerHandle, PlayerID);
}

#pragma region Variables - Set

#pragma region Single Variables

#pragma region Bool

void AGameplayInteropPlayerHandle::SetBool(AActor* Target, FName Name, bool Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSetBool(Target, Name, Value); }
}

void AGameplayInteropPlayerHandle::SetBoolUnreliable_Implementation(AActor* Target, FName Name, bool Value)
{
	SetBool(Target, Name, Value);
}

void AGameplayInteropPlayerHandle::SetBoolReliable_Implementation(AActor* Target, FName Name, bool Value)
{
	SetBool(Target, Name, Value);
}

#pragma endregion

#pragma region Byte

void AGameplayInteropPlayerHandle::SetByte(AActor* Target, FName Name, uint8 Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSetByte(Target, Name, Value); }
}

void AGameplayInteropPlayerHandle::SetByteUnreliable_Implementation(AActor* Target, FName Name, uint8 Value)
{
	SetByte(Target, Name, Value);
}

void AGameplayInteropPlayerHandle::SetByteReliable_Implementation(AActor* Target, FName Name, uint8 Value)
{
	SetByte(Target, Name, Value);
}

#pragma endregion

#pragma region Integer

void AGameplayInteropPlayerHandle::SetInteger(AActor* Target, FName Name, int32 Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSetInteger(Target, Name, Value); }
}

void AGameplayInteropPlayerHandle::SetIntegerUnreliable_Implementation(AActor* Target, FName Name, int32 Value)
{
	SetInteger(Target, Name, Value);
}

void AGameplayInteropPlayerHandle::SetIntegerReliable_Implementation(AActor* Target, FName Name, int32 Value)
{
	SetInteger(Target, Name, Value);
}

#pragma endregion

#pragma region Integer64

void AGameplayInteropPlayerHandle::SetInteger64(AActor* Target, FName Name, int64 Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSetInteger64(Target, Name, Value); }
}

void AGameplayInteropPlayerHandle::SetInteger64Unreliable_Implementation(AActor* Target, FName Name, int64 Value)
{
	SetInteger64(Target, Name, Value);
}

void AGameplayInteropPlayerHandle::SetInteger64Reliable_Implementation(AActor* Target, FName Name, int64 Value)
{
	SetInteger64(Target, Name, Value);
}

#pragma endregion

#pragma region Float

void AGameplayInteropPlayerHandle::SetFloat(AActor* Target, FName Name, double Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSetFloat(Target, Name, Value); }
}

void AGameplayInteropPlayerHandle::SetFloatUnreliable_Implementation(AActor* Target, FName Name, double Value)
{
	SetFloat(Target, Name, Value);
}

void AGameplayInteropPlayerHandle::SetFloatReliable_Implementation(AActor* Target, FName Name, double Value)
{
	SetFloat(Target, Name, Value);
}

#pragma endregion

#pragma region String

void AGameplayInteropPlayerHandle::SetString(AActor* Target, FName Name, const FString& Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSetString(Target, Name, Value); }
}

void AGameplayInteropPlayerHandle::SetStringUnreliable_Implementation(AActor* Target, FName Name, const FString& Value)
{
	SetString(Target, Name, Value);
}

void AGameplayInteropPlayerHandle::SetStringReliable_Implementation(AActor* Target, FName Name, const FString& Value)
{
	SetString(Target, Name, Value);
}

#pragma endregion

#pragma region Vector

void AGameplayInteropPlayerHandle::SetVector(AActor* Target, FName Name, FVector Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSetVector(Target, Name, Value); }
}

void AGameplayInteropPlayerHandle::SetVectorUnreliable_Implementation(AActor* Target, FName Name, FVector Value)
{
	SetVector(Target, Name, Value);
}

void AGameplayInteropPlayerHandle::SetVectorReliable_Implementation(AActor* Target, FName Name, FVector Value)
{
	SetVector(Target, Name, Value);
}

#pragma endregion

#pragma region Rotator

void AGameplayInteropPlayerHandle::SetRotator(AActor* Target, FName Name, FRotator Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSetRotator(Target, Name, Value); }
}

void AGameplayInteropPlayerHandle::SetRotatorUnreliable_Implementation(AActor* Target, FName Name, FRotator Value)
{
	SetRotator(Target, Name, Value);
}

void AGameplayInteropPlayerHandle::SetRotatorReliable_Implementation(AActor* Target, FName Name, FRotator Value)
{
	SetRotator(Target, Name, Value);
}

#pragma endregion

#pragma region Transform

void AGameplayInteropPlayerHandle::SetTransform(AActor* Target, FName Name, const FTransform& Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSetTransform(Target, Name, Value); }
}

void AGameplayInteropPlayerHandle::SetTransformUnreliable_Implementation(AActor* Target, FName Name, const FTransform& Value)
{
	SetTransform(Target, Name, Value);
}

void AGameplayInteropPlayerHandle::SetTransformReliable_Implementation(AActor* Target, FName Name, const FTransform& Value)
{
	SetTransform(Target, Name, Value);
}

#pragma endregion

#pragma region Vector2D

void AGameplayInteropPlayerHandle::SetVector2D(AActor* Target, FName Name, FVector2D Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSetVector2D(Target, Name, Value); }
}

void AGameplayInteropPlayerHandle::SetVector2DUnreliable_Implementation(AActor* Target, FName Name, FVector2D Value)
{
	SetVector2D(Target, Name, Value);
}

void AGameplayInteropPlayerHandle::SetVector2DReliable_Implementation(AActor* Target, FName Name, FVector2D Value)
{
	SetVector2D(Target, Name, Value);
}

#pragma endregion

#pragma region LinearColor

void AGameplayInteropPlayerHandle::SetLinearColor(AActor* Target, FName Name, const FLinearColor& Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSetLinearColor(Target, Name, Value); }
}

void AGameplayInteropPlayerHandle::SetLinearColorUnreliable_Implementation(AActor* Target, FName Name, const FLinearColor& Value)
{
	SetLinearColor(Target, Name, Value);
}

void AGameplayInteropPlayerHandle::SetLinearColorReliable_Implementation(AActor* Target, FName Name, const FLinearColor& Value)
{
	SetLinearColor(Target, Name, Value);
}

#pragma endregion

#pragma region ActorObjectReference

void AGameplayInteropPlayerHandle::SetActorObjectReference(AActor* Target, FName Name, AActor* Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSetActorObjectReference(Target, Name, Value); }
}

void AGameplayInteropPlayerHandle::SetActorObjectReferenceUnreliable_Implementation(AActor* Target, FName Name, AActor* Value)
{
	SetActorObjectReference(Target, Name, Value);
}

void AGameplayInteropPlayerHandle::SetActorObjectReferenceReliable_Implementation(AActor* Target, FName Name, AActor* Value)
{
	SetActorObjectReference(Target, Name, Value);
}

#pragma endregion

#pragma region ActorClassReference

void AGameplayInteropPlayerHandle::SetActorClassReference(AActor* Target, FName Name, TSubclassOf<AActor> Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSetActorClassReference(Target, Name, Value); }
}

void AGameplayInteropPlayerHandle::SetActorClassReferenceUnreliable_Implementation(AActor* Target, FName Name, TSubclassOf<AActor> Value)
{
	SetActorClassReference(Target, Name, Value);
}

void AGameplayInteropPlayerHandle::SetActorClassReferenceReliable_Implementation(AActor* Target, FName Name, TSubclassOf<AActor> Value)
{
	SetActorClassReference(Target, Name, Value);
}

#pragma endregion

#pragma region ObjectReference

void AGameplayInteropPlayerHandle::SetObjectReference(AActor* Target, FName Name, UObject* Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSetObjectReference(Target, Name, Value); }
}

void AGameplayInteropPlayerHandle::SetObjectReferenceUnreliable_Implementation(AActor* Target, FName Name, UObject* Value)
{
	SetObjectReference(Target, Name, Value);
}

void AGameplayInteropPlayerHandle::SetObjectReferenceReliable_Implementation(AActor* Target, FName Name, UObject* Value)
{
	SetObjectReference(Target, Name, Value);
}

#pragma endregion

#pragma region ObjectClassReference

void AGameplayInteropPlayerHandle::SetObjectClassReference(AActor* Target, FName Name, TSubclassOf<UObject> Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSetObjectClassReference(Target, Name, Value); }
}

void AGameplayInteropPlayerHandle::SetObjectClassReferenceUnreliable_Implementation(AActor* Target, FName Name, TSubclassOf<UObject> Value)
{
	SetObjectClassReference(Target, Name, Value);
}

void AGameplayInteropPlayerHandle::SetObjectClassReferenceReliable_Implementation(AActor* Target, FName Name, TSubclassOf<UObject> Value)
{
	SetObjectClassReference(Target, Name, Value);
}

#pragma endregion

#pragma region ActorComponentObjectReference

void AGameplayInteropPlayerHandle::SetActorComponentObjectReference(AActor* Target, FName Name, UActorComponent* Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSetActorComponentObjectReference(Target, Name, Value); }
}

void AGameplayInteropPlayerHandle::SetActorComponentObjectReferenceUnreliable_Implementation(AActor* Target, FName Name, UActorComponent* Value)
{
	SetActorComponentObjectReference(Target, Name, Value);
}

void AGameplayInteropPlayerHandle::SetActorComponentObjectReferenceReliable_Implementation(AActor* Target, FName Name, UActorComponent* Value)
{
	SetActorComponentObjectReference(Target, Name, Value);
}

#pragma endregion

#pragma region ActorComponentClassReference

void AGameplayInteropPlayerHandle::SetActorComponentClassReference(AActor* Target, FName Name, TSubclassOf<UActorComponent> Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSetActorComponentClassReference(Target, Name, Value); }
}

void AGameplayInteropPlayerHandle::SetActorComponentClassReferenceUnreliable_Implementation(AActor* Target, FName Name, TSubclassOf<UActorComponent> Value)
{
	SetActorComponentClassReference(Target, Name, Value);
}

void AGameplayInteropPlayerHandle::SetActorComponentClassReferenceReliable_Implementation(AActor* Target, FName Name, TSubclassOf<UActorComponent> Value)
{
	SetActorComponentClassReference(Target, Name, Value);
}

#pragma endregion

#pragma region Texture2DReference

void AGameplayInteropPlayerHandle::SetTexture2DReference(AActor* Target, FName Name, UTexture2D* Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSetTexture2DReference(Target, Name, Value); }
}

void AGameplayInteropPlayerHandle::SetTexture2DReferenceUnreliable_Implementation(AActor* Target, FName Name, UTexture2D* Value)
{
	SetTexture2DReference(Target, Name, Value);
}

void AGameplayInteropPlayerHandle::SetTexture2DReferenceReliable_Implementation(AActor* Target, FName Name, UTexture2D* Value)
{
	SetTexture2DReference(Target, Name, Value);
}

#pragma endregion

#pragma region MaterialReference

void AGameplayInteropPlayerHandle::SetMaterialReference(AActor* Target, FName Name, UMaterialInterface* Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSetMaterialReference(Target, Name, Value); }
}

void AGameplayInteropPlayerHandle::SetMaterialReferenceUnreliable_Implementation(AActor* Target, FName Name, UMaterialInterface* Value)
{
	SetMaterialReference(Target, Name, Value);
}

void AGameplayInteropPlayerHandle::SetMaterialReferenceReliable_Implementation(AActor* Target, FName Name, UMaterialInterface* Value)
{
	SetMaterialReference(Target, Name, Value);
}

#pragma endregion

#pragma region StaticMeshReference

void AGameplayInteropPlayerHandle::SetStaticMeshReference(AActor* Target, FName Name, UStaticMesh* Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSetStaticMeshReference(Target, Name, Value); }
}

void AGameplayInteropPlayerHandle::SetStaticMeshReferenceUnreliable_Implementation(AActor* Target, FName Name, UStaticMesh* Value)
{
	SetStaticMeshReference(Target, Name, Value);
}

void AGameplayInteropPlayerHandle::SetStaticMeshReferenceReliable_Implementation(AActor* Target, FName Name, UStaticMesh* Value)
{
	SetStaticMeshReference(Target, Name, Value);
}

#pragma endregion

#pragma region SkeletalMeshReference

void AGameplayInteropPlayerHandle::SetSkeletalMeshReference(AActor* Target, FName Name, USkeletalMesh* Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSetSkeletalMeshReference(Target, Name, Value); }
}

void AGameplayInteropPlayerHandle::SetSkeletalMeshReferenceUnreliable_Implementation(AActor* Target, FName Name, USkeletalMesh* Value)
{
	SetSkeletalMeshReference(Target, Name, Value);
}

void AGameplayInteropPlayerHandle::SetSkeletalMeshReferenceReliable_Implementation(AActor* Target, FName Name, USkeletalMesh* Value)
{
	SetSkeletalMeshReference(Target, Name, Value);
}

#pragma endregion

#pragma region SoundReference

void AGameplayInteropPlayerHandle::SetSoundReference(AActor* Target, FName Name, USoundBase* Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSetSoundReference(Target, Name, Value); }
}

void AGameplayInteropPlayerHandle::SetSoundReferenceUnreliable_Implementation(AActor* Target, FName Name, USoundBase* Value)
{
	SetSoundReference(Target, Name, Value);
}

void AGameplayInteropPlayerHandle::SetSoundReferenceReliable_Implementation(AActor* Target, FName Name, USoundBase* Value)
{
	SetSoundReference(Target, Name, Value);
}

#pragma endregion

#pragma region NiagaraSystemReference

void AGameplayInteropPlayerHandle::SetNiagaraSystemReference(AActor* Target, FName Name, UNiagaraSystem* Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSetNiagaraSystemReference(Target, Name, Value); }
}

void AGameplayInteropPlayerHandle::SetNiagaraSystemReferenceUnreliable_Implementation(AActor* Target, FName Name, UNiagaraSystem* Value)
{
	SetNiagaraSystemReference(Target, Name, Value);
}

void AGameplayInteropPlayerHandle::SetNiagaraSystemReferenceReliable_Implementation(AActor* Target, FName Name, UNiagaraSystem* Value)
{
	SetNiagaraSystemReference(Target, Name, Value);
}

#pragma endregion

#pragma endregion

#pragma region Array Variables

#pragma region BoolArray

void AGameplayInteropPlayerHandle::SetBoolArray(AActor* Target, FName Name, const TArray<bool>& Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSetBoolArray(Target, Name, Value); }
}

void AGameplayInteropPlayerHandle::SetBoolArrayUnreliable_Implementation(AActor* Target, FName Name, const TArray<bool>& Value)
{
	SetBoolArray(Target, Name, Value);
}

void AGameplayInteropPlayerHandle::SetBoolArrayReliable_Implementation(AActor* Target, FName Name, const TArray<bool>& Value)
{
	SetBoolArray(Target, Name, Value);
}

#pragma endregion

#pragma region ByteArray

void AGameplayInteropPlayerHandle::SetByteArray(AActor* Target, FName Name, const TArray<uint8>& Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSetByteArray(Target, Name, Value); }
}

void AGameplayInteropPlayerHandle::SetByteArrayUnreliable_Implementation(AActor* Target, FName Name, const TArray<uint8>& Value)
{
	SetByteArray(Target, Name, Value);
}

void AGameplayInteropPlayerHandle::SetByteArrayReliable_Implementation(AActor* Target, FName Name, const TArray<uint8>& Value)
{
	SetByteArray(Target, Name, Value);
}

#pragma endregion

#pragma region IntegerArray

void AGameplayInteropPlayerHandle::SetIntegerArray(AActor* Target, FName Name, const TArray<int32>& Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSetIntegerArray(Target, Name, Value); }
}

void AGameplayInteropPlayerHandle::SetIntegerArrayUnreliable_Implementation(AActor* Target, FName Name, const TArray<int32>& Value)
{
	SetIntegerArray(Target, Name, Value);
}

void AGameplayInteropPlayerHandle::SetIntegerArrayReliable_Implementation(AActor* Target, FName Name, const TArray<int32>& Value)
{
	SetIntegerArray(Target, Name, Value);
}

#pragma endregion

#pragma region Integer64Array

void AGameplayInteropPlayerHandle::SetInteger64Array(AActor* Target, FName Name, const TArray<int64>& Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSetInteger64Array(Target, Name, Value); }
}

void AGameplayInteropPlayerHandle::SetInteger64ArrayUnreliable_Implementation(AActor* Target, FName Name, const TArray<int64>& Value)
{
	SetInteger64Array(Target, Name, Value);
}

void AGameplayInteropPlayerHandle::SetInteger64ArrayReliable_Implementation(AActor* Target, FName Name, const TArray<int64>& Value)
{
	SetInteger64Array(Target, Name, Value);
}

#pragma endregion

#pragma region FloatArray

void AGameplayInteropPlayerHandle::SetFloatArray(AActor* Target, FName Name, const TArray<double>& Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSetFloatArray(Target, Name, Value); }
}

void AGameplayInteropPlayerHandle::SetFloatArrayUnreliable_Implementation(AActor* Target, FName Name, const TArray<double>& Value)
{
	SetFloatArray(Target, Name, Value);
}

void AGameplayInteropPlayerHandle::SetFloatArrayReliable_Implementation(AActor* Target, FName Name, const TArray<double>& Value)
{
	SetFloatArray(Target, Name, Value);
}

#pragma endregion

#pragma region StringArray

void AGameplayInteropPlayerHandle::SetStringArray(AActor* Target, FName Name, const TArray<FString>& Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSetStringArray(Target, Name, Value); }
}

void AGameplayInteropPlayerHandle::SetStringArrayUnreliable_Implementation(AActor* Target, FName Name, const TArray<FString>& Value)
{
	SetStringArray(Target, Name, Value);
}

void AGameplayInteropPlayerHandle::SetStringArrayReliable_Implementation(AActor* Target, FName Name, const TArray<FString>& Value)
{
	SetStringArray(Target, Name, Value);
}

#pragma endregion

#pragma region VectorArray

void AGameplayInteropPlayerHandle::SetVectorArray(AActor* Target, FName Name, const TArray<FVector>& Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSetVectorArray(Target, Name, Value); }
}

void AGameplayInteropPlayerHandle::SetVectorArrayUnreliable_Implementation(AActor* Target, FName Name, const TArray<FVector>& Value)
{
	SetVectorArray(Target, Name, Value);
}

void AGameplayInteropPlayerHandle::SetVectorArrayReliable_Implementation(AActor* Target, FName Name, const TArray<FVector>& Value)
{
	SetVectorArray(Target, Name, Value);
}

#pragma endregion

#pragma region RotatorArray

void AGameplayInteropPlayerHandle::SetRotatorArray(AActor* Target, FName Name, const TArray<FRotator>& Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSetRotatorArray(Target, Name, Value); }
}

void AGameplayInteropPlayerHandle::SetRotatorArrayUnreliable_Implementation(AActor* Target, FName Name, const TArray<FRotator>& Value)
{
	SetRotatorArray(Target, Name, Value);
}

void AGameplayInteropPlayerHandle::SetRotatorArrayReliable_Implementation(AActor* Target, FName Name, const TArray<FRotator>& Value)
{
	SetRotatorArray(Target, Name, Value);
}

#pragma endregion

#pragma region TransformArray

void AGameplayInteropPlayerHandle::SetTransformArray(AActor* Target, FName Name, const TArray<FTransform>& Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSetTransformArray(Target, Name, Value); }
}

void AGameplayInteropPlayerHandle::SetTransformArrayUnreliable_Implementation(AActor* Target, FName Name, const TArray<FTransform>& Value)
{
	SetTransformArray(Target, Name, Value);
}

void AGameplayInteropPlayerHandle::SetTransformArrayReliable_Implementation(AActor* Target, FName Name, const TArray<FTransform>& Value)
{
	SetTransformArray(Target, Name, Value);
}

#pragma endregion

#pragma region Vector2DArray

void AGameplayInteropPlayerHandle::SetVector2DArray(AActor* Target, FName Name, const TArray<FVector2D>& Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSetVector2DArray(Target, Name, Value); }
}

void AGameplayInteropPlayerHandle::SetVector2DArrayUnreliable_Implementation(AActor* Target, FName Name, const TArray<FVector2D>& Value)
{
	SetVector2DArray(Target, Name, Value);
}

void AGameplayInteropPlayerHandle::SetVector2DArrayReliable_Implementation(AActor* Target, FName Name, const TArray<FVector2D>& Value)
{
	SetVector2DArray(Target, Name, Value);
}

#pragma endregion

#pragma region LinearColorArray

void AGameplayInteropPlayerHandle::SetLinearColorArray(AActor* Target, FName Name, const TArray<FLinearColor>& Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSetLinearColorArray(Target, Name, Value); }
}

void AGameplayInteropPlayerHandle::SetLinearColorArrayUnreliable_Implementation(AActor* Target, FName Name, const TArray<FLinearColor>& Value)
{
	SetLinearColorArray(Target, Name, Value);
}

void AGameplayInteropPlayerHandle::SetLinearColorArrayReliable_Implementation(AActor* Target, FName Name, const TArray<FLinearColor>& Value)
{
	SetLinearColorArray(Target, Name, Value);
}

#pragma endregion

#pragma region ActorObjectReferenceArray

void AGameplayInteropPlayerHandle::SetActorObjectReferenceArray(AActor* Target, FName Name, const TArray<AActor*>& Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSetActorObjectReferenceArray(Target, Name, Value); }
}

void AGameplayInteropPlayerHandle::SetActorObjectReferenceArrayUnreliable_Implementation(AActor* Target, FName Name, const TArray<AActor*>& Value)
{
	SetActorObjectReferenceArray(Target, Name, Value);
}

void AGameplayInteropPlayerHandle::SetActorObjectReferenceArrayReliable_Implementation(AActor* Target, FName Name, const TArray<AActor*>& Value)
{
	SetActorObjectReferenceArray(Target, Name, Value);
}

#pragma endregion

#pragma region ActorClassReferenceArray

void AGameplayInteropPlayerHandle::SetActorClassReferenceArray(AActor* Target, FName Name, const TArray<TSubclassOf<AActor>>& Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSetActorClassReferenceArray(Target, Name, Value); }
}

void AGameplayInteropPlayerHandle::SetActorClassReferenceArrayUnreliable_Implementation(AActor* Target, FName Name, const TArray<TSubclassOf<AActor>>& Value)
{
	SetActorClassReferenceArray(Target, Name, Value);
}

void AGameplayInteropPlayerHandle::SetActorClassReferenceArrayReliable_Implementation(AActor* Target, FName Name, const TArray<TSubclassOf<AActor>>& Value)
{
	SetActorClassReferenceArray(Target, Name, Value);
}

#pragma endregion

#pragma region ObjectReferenceArray

void AGameplayInteropPlayerHandle::SetObjectReferenceArray(AActor* Target, FName Name, const TArray<UObject*>& Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSetObjectReferenceArray(Target, Name, Value); }
}

void AGameplayInteropPlayerHandle::SetObjectReferenceArrayUnreliable_Implementation(AActor* Target, FName Name, const TArray<UObject*>& Value)
{
	SetObjectReferenceArray(Target, Name, Value);
}

void AGameplayInteropPlayerHandle::SetObjectReferenceArrayReliable_Implementation(AActor* Target, FName Name, const TArray<UObject*>& Value)
{
	SetObjectReferenceArray(Target, Name, Value);
}

#pragma endregion

#pragma region ObjectClassReferenceArray

void AGameplayInteropPlayerHandle::SetObjectClassReferenceArray(AActor* Target, FName Name, const TArray<TSubclassOf<UObject>>& Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSetObjectClassReferenceArray(Target, Name, Value); }
}

void AGameplayInteropPlayerHandle::SetObjectClassReferenceArrayUnreliable_Implementation(AActor* Target, FName Name, const TArray<TSubclassOf<UObject>>& Value)
{
	SetObjectClassReferenceArray(Target, Name, Value);
}

void AGameplayInteropPlayerHandle::SetObjectClassReferenceArrayReliable_Implementation(AActor* Target, FName Name, const TArray<TSubclassOf<UObject>>& Value)
{
	SetObjectClassReferenceArray(Target, Name, Value);
}

#pragma endregion

#pragma region ActorComponentObjectReferenceArray

void AGameplayInteropPlayerHandle::SetActorComponentObjectReferenceArray(AActor* Target, FName Name, const TArray<UActorComponent*>& Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSetActorComponentObjectReferenceArray(Target, Name, Value); }
}

void AGameplayInteropPlayerHandle::SetActorComponentObjectReferenceArrayUnreliable_Implementation(AActor* Target, FName Name, const TArray<UActorComponent*>& Value)
{
	SetActorComponentObjectReferenceArray(Target, Name, Value);
}

void AGameplayInteropPlayerHandle::SetActorComponentObjectReferenceArrayReliable_Implementation(AActor* Target, FName Name, const TArray<UActorComponent*>& Value)
{
	SetActorComponentObjectReferenceArray(Target, Name, Value);
}

#pragma endregion

#pragma region ActorComponentClassReferenceArray

void AGameplayInteropPlayerHandle::SetActorComponentClassReferenceArray(AActor* Target, FName Name, const TArray<TSubclassOf<UActorComponent>>& Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSetActorComponentClassReferenceArray(Target, Name, Value); }
}

void AGameplayInteropPlayerHandle::SetActorComponentClassReferenceArrayUnreliable_Implementation(AActor* Target, FName Name, const TArray<TSubclassOf<UActorComponent>>& Value)
{
	SetActorComponentClassReferenceArray(Target, Name, Value);
}

void AGameplayInteropPlayerHandle::SetActorComponentClassReferenceArrayReliable_Implementation(AActor* Target, FName Name, const TArray<TSubclassOf<UActorComponent>>& Value)
{
	SetActorComponentClassReferenceArray(Target, Name, Value);
}

#pragma endregion

#pragma region Texture2DReferenceArray

void AGameplayInteropPlayerHandle::SetTexture2DReferenceArray(AActor* Target, FName Name, const TArray<UTexture2D*>& Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSetTexture2DReferenceArray(Target, Name, Value); }
}

void AGameplayInteropPlayerHandle::SetTexture2DReferenceArrayUnreliable_Implementation(AActor* Target, FName Name, const TArray<UTexture2D*>& Value)
{
	SetTexture2DReferenceArray(Target, Name, Value);
}

void AGameplayInteropPlayerHandle::SetTexture2DReferenceArrayReliable_Implementation(AActor* Target, FName Name, const TArray<UTexture2D*>& Value)
{
	SetTexture2DReferenceArray(Target, Name, Value);
}

#pragma endregion

#pragma region MaterialReferenceArray

void AGameplayInteropPlayerHandle::SetMaterialReferenceArray(AActor* Target, FName Name, const TArray<UMaterialInterface*>& Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSetMaterialReferenceArray(Target, Name, Value); }
}

void AGameplayInteropPlayerHandle::SetMaterialReferenceArrayUnreliable_Implementation(AActor* Target, FName Name, const TArray<UMaterialInterface*>& Value)
{
	SetMaterialReferenceArray(Target, Name, Value);
}

void AGameplayInteropPlayerHandle::SetMaterialReferenceArrayReliable_Implementation(AActor* Target, FName Name, const TArray<UMaterialInterface*>& Value)
{
	SetMaterialReferenceArray(Target, Name, Value);
}

#pragma endregion

#pragma region StaticMeshReferenceArray

void AGameplayInteropPlayerHandle::SetStaticMeshReferenceArray(AActor* Target, FName Name, const TArray<UStaticMesh*>& Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSetStaticMeshReferenceArray(Target, Name, Value); }
}

void AGameplayInteropPlayerHandle::SetStaticMeshReferenceArrayUnreliable_Implementation(AActor* Target, FName Name, const TArray<UStaticMesh*>& Value)
{
	SetStaticMeshReferenceArray(Target, Name, Value);
}

void AGameplayInteropPlayerHandle::SetStaticMeshReferenceArrayReliable_Implementation(AActor* Target, FName Name, const TArray<UStaticMesh*>& Value)
{
	SetStaticMeshReferenceArray(Target, Name, Value);
}

#pragma endregion

#pragma region SkeletalMeshReferenceArray

void AGameplayInteropPlayerHandle::SetSkeletalMeshReferenceArray(AActor* Target, FName Name, const TArray<USkeletalMesh*>& Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSetSkeletalMeshReferenceArray(Target, Name, Value); }
}

void AGameplayInteropPlayerHandle::SetSkeletalMeshReferenceArrayUnreliable_Implementation(AActor* Target, FName Name, const TArray<USkeletalMesh*>& Value)
{
	SetSkeletalMeshReferenceArray(Target, Name, Value);
}

void AGameplayInteropPlayerHandle::SetSkeletalMeshReferenceArrayReliable_Implementation(AActor* Target, FName Name, const TArray<USkeletalMesh*>& Value)
{
	SetSkeletalMeshReferenceArray(Target, Name, Value);
}

#pragma endregion

#pragma region SoundReferenceArray

void AGameplayInteropPlayerHandle::SetSoundReferenceArray(AActor* Target, FName Name, const TArray<USoundBase*>& Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSetSoundReferenceArray(Target, Name, Value); }
}

void AGameplayInteropPlayerHandle::SetSoundReferenceArrayUnreliable_Implementation(AActor* Target, FName Name, const TArray<USoundBase*>& Value)
{
	SetSoundReferenceArray(Target, Name, Value);
}

void AGameplayInteropPlayerHandle::SetSoundReferenceArrayReliable_Implementation(AActor* Target, FName Name, const TArray<USoundBase*>& Value)
{
	SetSoundReferenceArray(Target, Name, Value);
}

#pragma endregion

#pragma region NiagaraSystemReferenceArray

void AGameplayInteropPlayerHandle::SetNiagaraSystemReferenceArray(AActor* Target, FName Name, const TArray<UNiagaraSystem*>& Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSetNiagaraSystemReferenceArray(Target, Name, Value); }
}

void AGameplayInteropPlayerHandle::SetNiagaraSystemReferenceArrayUnreliable_Implementation(AActor* Target, FName Name, const TArray<UNiagaraSystem*>& Value)
{
	SetNiagaraSystemReferenceArray(Target, Name, Value);
}

void AGameplayInteropPlayerHandle::SetNiagaraSystemReferenceArrayReliable_Implementation(AActor* Target, FName Name, const TArray<UNiagaraSystem*>& Value)
{
	SetNiagaraSystemReferenceArray(Target, Name, Value);
}

#pragma endregion

#pragma endregion

#pragma endregion

#pragma region Variables - Clear

#pragma region Single Variables

#pragma region Bool

void AGameplayInteropPlayerHandle::ClearBool(AActor* Target, FName Name)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessClearBool(Target, Name); }
}

void AGameplayInteropPlayerHandle::ClearBoolUnreliable_Implementation(AActor* Target, FName Name)
{
	ClearBool(Target, Name);
}

void AGameplayInteropPlayerHandle::ClearBoolReliable_Implementation(AActor* Target, FName Name)
{
	ClearBool(Target, Name);
}

#pragma endregion

#pragma region Byte

void AGameplayInteropPlayerHandle::ClearByte(AActor* Target, FName Name)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessClearByte(Target, Name); }
}

void AGameplayInteropPlayerHandle::ClearByteUnreliable_Implementation(AActor* Target, FName Name)
{
	ClearByte(Target, Name);
}

void AGameplayInteropPlayerHandle::ClearByteReliable_Implementation(AActor* Target, FName Name)
{
	ClearByte(Target, Name);
}

#pragma endregion

#pragma region Integer

void AGameplayInteropPlayerHandle::ClearInteger(AActor* Target, FName Name)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessClearInteger(Target, Name); }
}

void AGameplayInteropPlayerHandle::ClearIntegerUnreliable_Implementation(AActor* Target, FName Name)
{
	ClearInteger(Target, Name);
}

void AGameplayInteropPlayerHandle::ClearIntegerReliable_Implementation(AActor* Target, FName Name)
{
	ClearInteger(Target, Name);
}

#pragma endregion

#pragma region Integer64

void AGameplayInteropPlayerHandle::ClearInteger64(AActor* Target, FName Name)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessClearInteger64(Target, Name); }
}

void AGameplayInteropPlayerHandle::ClearInteger64Unreliable_Implementation(AActor* Target, FName Name)
{
	ClearInteger64(Target, Name);
}

void AGameplayInteropPlayerHandle::ClearInteger64Reliable_Implementation(AActor* Target, FName Name)
{
	ClearInteger64(Target, Name);
}

#pragma endregion

#pragma region Float

void AGameplayInteropPlayerHandle::ClearFloat(AActor* Target, FName Name)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessClearFloat(Target, Name); }
}

void AGameplayInteropPlayerHandle::ClearFloatUnreliable_Implementation(AActor* Target, FName Name)
{
	ClearFloat(Target, Name);
}

void AGameplayInteropPlayerHandle::ClearFloatReliable_Implementation(AActor* Target, FName Name)
{
	ClearFloat(Target, Name);
}

#pragma endregion

#pragma region String

void AGameplayInteropPlayerHandle::ClearString(AActor* Target, FName Name)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessClearString(Target, Name); }
}

void AGameplayInteropPlayerHandle::ClearStringUnreliable_Implementation(AActor* Target, FName Name)
{
	ClearString(Target, Name);
}

void AGameplayInteropPlayerHandle::ClearStringReliable_Implementation(AActor* Target, FName Name)
{
	ClearString(Target, Name);
}

#pragma endregion

#pragma region Vector

void AGameplayInteropPlayerHandle::ClearVector(AActor* Target, FName Name)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessClearVector(Target, Name); }
}

void AGameplayInteropPlayerHandle::ClearVectorUnreliable_Implementation(AActor* Target, FName Name)
{
	ClearVector(Target, Name);
}

void AGameplayInteropPlayerHandle::ClearVectorReliable_Implementation(AActor* Target, FName Name)
{
	ClearVector(Target, Name);
}

#pragma endregion

#pragma region Rotator

void AGameplayInteropPlayerHandle::ClearRotator(AActor* Target, FName Name)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessClearRotator(Target, Name); }
}

void AGameplayInteropPlayerHandle::ClearRotatorUnreliable_Implementation(AActor* Target, FName Name)
{
	ClearRotator(Target, Name);
}

void AGameplayInteropPlayerHandle::ClearRotatorReliable_Implementation(AActor* Target, FName Name)
{
	ClearRotator(Target, Name);
}

#pragma endregion

#pragma region Transform

void AGameplayInteropPlayerHandle::ClearTransform(AActor* Target, FName Name)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessClearTransform(Target, Name); }
}

void AGameplayInteropPlayerHandle::ClearTransformUnreliable_Implementation(AActor* Target, FName Name)
{
	ClearTransform(Target, Name);
}

void AGameplayInteropPlayerHandle::ClearTransformReliable_Implementation(AActor* Target, FName Name)
{
	ClearTransform(Target, Name);
}

#pragma endregion

#pragma region Vector2D

void AGameplayInteropPlayerHandle::ClearVector2D(AActor* Target, FName Name)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessClearVector2D(Target, Name); }
}

void AGameplayInteropPlayerHandle::ClearVector2DUnreliable_Implementation(AActor* Target, FName Name)
{
	ClearVector2D(Target, Name);
}

void AGameplayInteropPlayerHandle::ClearVector2DReliable_Implementation(AActor* Target, FName Name)
{
	ClearVector2D(Target, Name);
}

#pragma endregion

#pragma region LinearColor

void AGameplayInteropPlayerHandle::ClearLinearColor(AActor* Target, FName Name)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessClearLinearColor(Target, Name); }
}

void AGameplayInteropPlayerHandle::ClearLinearColorUnreliable_Implementation(AActor* Target, FName Name)
{
	ClearLinearColor(Target, Name);
}

void AGameplayInteropPlayerHandle::ClearLinearColorReliable_Implementation(AActor* Target, FName Name)
{
	ClearLinearColor(Target, Name);
}

#pragma endregion

#pragma region ActorObjectReference

void AGameplayInteropPlayerHandle::ClearActorObjectReference(AActor* Target, FName Name)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessClearActorObjectReference(Target, Name); }
}

void AGameplayInteropPlayerHandle::ClearActorObjectReferenceUnreliable_Implementation(AActor* Target, FName Name)
{
	ClearActorObjectReference(Target, Name);
}

void AGameplayInteropPlayerHandle::ClearActorObjectReferenceReliable_Implementation(AActor* Target, FName Name)
{
	ClearActorObjectReference(Target, Name);
}

#pragma endregion

#pragma region ActorClassReference

void AGameplayInteropPlayerHandle::ClearActorClassReference(AActor* Target, FName Name)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessClearActorClassReference(Target, Name); }
}

void AGameplayInteropPlayerHandle::ClearActorClassReferenceUnreliable_Implementation(AActor* Target, FName Name)
{
	ClearActorClassReference(Target, Name);
}

void AGameplayInteropPlayerHandle::ClearActorClassReferenceReliable_Implementation(AActor* Target, FName Name)
{
	ClearActorClassReference(Target, Name);
}

#pragma endregion

#pragma region ObjectReference

void AGameplayInteropPlayerHandle::ClearObjectReference(AActor* Target, FName Name)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessClearObjectReference(Target, Name); }
}

void AGameplayInteropPlayerHandle::ClearObjectReferenceUnreliable_Implementation(AActor* Target, FName Name)
{
	ClearObjectReference(Target, Name);
}

void AGameplayInteropPlayerHandle::ClearObjectReferenceReliable_Implementation(AActor* Target, FName Name)
{
	ClearObjectReference(Target, Name);
}

#pragma endregion

#pragma region ObjectClassReference

void AGameplayInteropPlayerHandle::ClearObjectClassReference(AActor* Target, FName Name)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessClearObjectClassReference(Target, Name); }
}

void AGameplayInteropPlayerHandle::ClearObjectClassReferenceUnreliable_Implementation(AActor* Target, FName Name)
{
	ClearObjectClassReference(Target, Name);
}

void AGameplayInteropPlayerHandle::ClearObjectClassReferenceReliable_Implementation(AActor* Target, FName Name)
{
	ClearObjectClassReference(Target, Name);
}

#pragma endregion

#pragma region ActorComponentObjectReference

void AGameplayInteropPlayerHandle::ClearActorComponentObjectReference(AActor* Target, FName Name)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessClearActorComponentObjectReference(Target, Name); }
}

void AGameplayInteropPlayerHandle::ClearActorComponentObjectReferenceUnreliable_Implementation(AActor* Target, FName Name)
{
	ClearActorComponentObjectReference(Target, Name);
}

void AGameplayInteropPlayerHandle::ClearActorComponentObjectReferenceReliable_Implementation(AActor* Target, FName Name)
{
	ClearActorComponentObjectReference(Target, Name);
}

#pragma endregion

#pragma region ActorComponentClassReference

void AGameplayInteropPlayerHandle::ClearActorComponentClassReference(AActor* Target, FName Name)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessClearActorComponentClassReference(Target, Name); }
}

void AGameplayInteropPlayerHandle::ClearActorComponentClassReferenceUnreliable_Implementation(AActor* Target, FName Name)
{
	ClearActorComponentClassReference(Target, Name);
}

void AGameplayInteropPlayerHandle::ClearActorComponentClassReferenceReliable_Implementation(AActor* Target, FName Name)
{
	ClearActorComponentClassReference(Target, Name);
}

#pragma endregion

#pragma region Texture2DReference

void AGameplayInteropPlayerHandle::ClearTexture2DReference(AActor* Target, FName Name)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessClearTexture2DReference(Target, Name); }
}

void AGameplayInteropPlayerHandle::ClearTexture2DReferenceUnreliable_Implementation(AActor* Target, FName Name)
{
	ClearTexture2DReference(Target, Name);
}

void AGameplayInteropPlayerHandle::ClearTexture2DReferenceReliable_Implementation(AActor* Target, FName Name)
{
	ClearTexture2DReference(Target, Name);
}

#pragma endregion

#pragma region MaterialReference

void AGameplayInteropPlayerHandle::ClearMaterialReference(AActor* Target, FName Name)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessClearMaterialReference(Target, Name); }
}

void AGameplayInteropPlayerHandle::ClearMaterialReferenceUnreliable_Implementation(AActor* Target, FName Name)
{
	ClearMaterialReference(Target, Name);
}

void AGameplayInteropPlayerHandle::ClearMaterialReferenceReliable_Implementation(AActor* Target, FName Name)
{
	ClearMaterialReference(Target, Name);
}

#pragma endregion

#pragma region StaticMeshReference

void AGameplayInteropPlayerHandle::ClearStaticMeshReference(AActor* Target, FName Name)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessClearStaticMeshReference(Target, Name); }
}

void AGameplayInteropPlayerHandle::ClearStaticMeshReferenceUnreliable_Implementation(AActor* Target, FName Name)
{
	ClearStaticMeshReference(Target, Name);
}

void AGameplayInteropPlayerHandle::ClearStaticMeshReferenceReliable_Implementation(AActor* Target, FName Name)
{
	ClearStaticMeshReference(Target, Name);
}

#pragma endregion

#pragma region SkeletalMeshReference

void AGameplayInteropPlayerHandle::ClearSkeletalMeshReference(AActor* Target, FName Name)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessClearSkeletalMeshReference(Target, Name); }
}

void AGameplayInteropPlayerHandle::ClearSkeletalMeshReferenceUnreliable_Implementation(AActor* Target, FName Name)
{
	ClearSkeletalMeshReference(Target, Name);
}

void AGameplayInteropPlayerHandle::ClearSkeletalMeshReferenceReliable_Implementation(AActor* Target, FName Name)
{
	ClearSkeletalMeshReference(Target, Name);
}

#pragma endregion

#pragma region SoundReference

void AGameplayInteropPlayerHandle::ClearSoundReference(AActor* Target, FName Name)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessClearSoundReference(Target, Name); }
}

void AGameplayInteropPlayerHandle::ClearSoundReferenceUnreliable_Implementation(AActor* Target, FName Name)
{
	ClearSoundReference(Target, Name);
}

void AGameplayInteropPlayerHandle::ClearSoundReferenceReliable_Implementation(AActor* Target, FName Name)
{
	ClearSoundReference(Target, Name);
}

#pragma endregion

#pragma region NiagaraSystem

void AGameplayInteropPlayerHandle::ClearNiagaraSystemReference(AActor* Target, FName Name)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessClearNiagaraSystemReference(Target, Name); }
}

void AGameplayInteropPlayerHandle::ClearNiagaraSystemReferenceUnreliable_Implementation(AActor* Target, FName Name)
{
	ClearNiagaraSystemReference(Target, Name);
}

void AGameplayInteropPlayerHandle::ClearNiagaraSystemReferenceReliable_Implementation(AActor* Target, FName Name)
{
	ClearNiagaraSystemReference(Target, Name);
}

#pragma endregion

#pragma endregion

#pragma region Array Variables

#pragma region Bool

void AGameplayInteropPlayerHandle::ClearBoolArray(AActor* Target, FName Name)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessClearBool(Target, Name); }
}

void AGameplayInteropPlayerHandle::ClearBoolArrayUnreliable_Implementation(AActor* Target, FName Name)
{
	ClearBoolArray(Target, Name);
}

void AGameplayInteropPlayerHandle::ClearBoolArrayReliable_Implementation(AActor* Target, FName Name)
{
	ClearBoolArray(Target, Name);
}

#pragma endregion

#pragma region ByteArray

void AGameplayInteropPlayerHandle::ClearByteArray(AActor* Target, FName Name)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessClearByte(Target, Name); }
}

void AGameplayInteropPlayerHandle::ClearByteArrayUnreliable_Implementation(AActor* Target, FName Name)
{
	ClearByteArray(Target, Name);
}

void AGameplayInteropPlayerHandle::ClearByteArrayReliable_Implementation(AActor* Target, FName Name)
{
	ClearByteArray(Target, Name);
}

#pragma endregion

#pragma region IntegerArray

void AGameplayInteropPlayerHandle::ClearIntegerArray(AActor* Target, FName Name)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessClearInteger(Target, Name); }
}

void AGameplayInteropPlayerHandle::ClearIntegerArrayUnreliable_Implementation(AActor* Target, FName Name)
{
	ClearIntegerArray(Target, Name);
}

void AGameplayInteropPlayerHandle::ClearIntegerArrayReliable_Implementation(AActor* Target, FName Name)
{
	ClearIntegerArray(Target, Name);
}

#pragma endregion

#pragma region Integer64Array

void AGameplayInteropPlayerHandle::ClearInteger64Array(AActor* Target, FName Name)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessClearInteger64(Target, Name); }
}

void AGameplayInteropPlayerHandle::ClearInteger64ArrayUnreliable_Implementation(AActor* Target, FName Name)
{
	ClearInteger64Array(Target, Name);
}

void AGameplayInteropPlayerHandle::ClearInteger64ArrayReliable_Implementation(AActor* Target, FName Name)
{
	ClearInteger64Array(Target, Name);
}

#pragma endregion

#pragma region FloatArray

void AGameplayInteropPlayerHandle::ClearFloatArray(AActor* Target, FName Name)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessClearFloat(Target, Name); }
}

void AGameplayInteropPlayerHandle::ClearFloatArrayUnreliable_Implementation(AActor* Target, FName Name)
{
	ClearFloatArray(Target, Name);
}

void AGameplayInteropPlayerHandle::ClearFloatArrayReliable_Implementation(AActor* Target, FName Name)
{
	ClearFloatArray(Target, Name);
}

#pragma endregion

#pragma region StringArray

void AGameplayInteropPlayerHandle::ClearStringArray(AActor* Target, FName Name)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessClearString(Target, Name); }
}

void AGameplayInteropPlayerHandle::ClearStringArrayUnreliable_Implementation(AActor* Target, FName Name)
{
	ClearStringArray(Target, Name);
}

void AGameplayInteropPlayerHandle::ClearStringArrayReliable_Implementation(AActor* Target, FName Name)
{
	ClearStringArray(Target, Name);
}

#pragma endregion

#pragma region VectorArray

void AGameplayInteropPlayerHandle::ClearVectorArray(AActor* Target, FName Name)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessClearVector(Target, Name); }
}

void AGameplayInteropPlayerHandle::ClearVectorArrayUnreliable_Implementation(AActor* Target, FName Name)
{
	ClearVectorArray(Target, Name);
}

void AGameplayInteropPlayerHandle::ClearVectorArrayReliable_Implementation(AActor* Target, FName Name)
{
	ClearVectorArray(Target, Name);
}

#pragma endregion

#pragma region RotatorArray

void AGameplayInteropPlayerHandle::ClearRotatorArray(AActor* Target, FName Name)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessClearRotator(Target, Name); }
}

void AGameplayInteropPlayerHandle::ClearRotatorArrayUnreliable_Implementation(AActor* Target, FName Name)
{
	ClearRotatorArray(Target, Name);
}

void AGameplayInteropPlayerHandle::ClearRotatorArrayReliable_Implementation(AActor* Target, FName Name)
{
	ClearRotatorArray(Target, Name);
}

#pragma endregion

#pragma region TransformArray

void AGameplayInteropPlayerHandle::ClearTransformArray(AActor* Target, FName Name)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessClearTransform(Target, Name); }
}

void AGameplayInteropPlayerHandle::ClearTransformArrayUnreliable_Implementation(AActor* Target, FName Name)
{
	ClearTransformArray(Target, Name);
}

void AGameplayInteropPlayerHandle::ClearTransformArrayReliable_Implementation(AActor* Target, FName Name)
{
	ClearTransformArray(Target, Name);
}

#pragma endregion

#pragma region Vector2DArray

void AGameplayInteropPlayerHandle::ClearVector2DArray(AActor* Target, FName Name)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessClearVector2D(Target, Name); }
}

void AGameplayInteropPlayerHandle::ClearVector2DArrayUnreliable_Implementation(AActor* Target, FName Name)
{
	ClearVector2DArray(Target, Name);
}

void AGameplayInteropPlayerHandle::ClearVector2DArrayReliable_Implementation(AActor* Target, FName Name)
{
	ClearVector2DArray(Target, Name);
}

#pragma endregion

#pragma region LinearColorArray

void AGameplayInteropPlayerHandle::ClearLinearColorArray(AActor* Target, FName Name)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessClearLinearColor(Target, Name); }
}

void AGameplayInteropPlayerHandle::ClearLinearColorArrayUnreliable_Implementation(AActor* Target, FName Name)
{
	ClearLinearColorArray(Target, Name);
}

void AGameplayInteropPlayerHandle::ClearLinearColorArrayReliable_Implementation(AActor* Target, FName Name)
{
	ClearLinearColorArray(Target, Name);
}

#pragma endregion

#pragma region ActorObjectReferenceArray

void AGameplayInteropPlayerHandle::ClearActorObjectReferenceArray(AActor* Target, FName Name)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessClearActorObjectReference(Target, Name); }
}

void AGameplayInteropPlayerHandle::ClearActorObjectReferenceArrayUnreliable_Implementation(AActor* Target, FName Name)
{
	ClearActorObjectReferenceArray(Target, Name);
}

void AGameplayInteropPlayerHandle::ClearActorObjectReferenceArrayReliable_Implementation(AActor* Target, FName Name)
{
	ClearActorObjectReferenceArray(Target, Name);
}

#pragma endregion

#pragma region ActorClassReferenceArray

void AGameplayInteropPlayerHandle::ClearActorClassReferenceArray(AActor* Target, FName Name)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessClearActorClassReference(Target, Name); }
}

void AGameplayInteropPlayerHandle::ClearActorClassReferenceArrayUnreliable_Implementation(AActor* Target, FName Name)
{
	ClearActorClassReferenceArray(Target, Name);
}

void AGameplayInteropPlayerHandle::ClearActorClassReferenceArrayReliable_Implementation(AActor* Target, FName Name)
{
	ClearActorClassReferenceArray(Target, Name);
}

#pragma endregion

#pragma region ObjectReferenceArray

void AGameplayInteropPlayerHandle::ClearObjectReferenceArray(AActor* Target, FName Name)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessClearObjectReference(Target, Name); }
}

void AGameplayInteropPlayerHandle::ClearObjectReferenceArrayUnreliable_Implementation(AActor* Target, FName Name)
{
	ClearObjectReferenceArray(Target, Name);
}

void AGameplayInteropPlayerHandle::ClearObjectReferenceArrayReliable_Implementation(AActor* Target, FName Name)
{
	ClearObjectReferenceArray(Target, Name);
}

#pragma endregion

#pragma region ObjectClassReferenceArray

void AGameplayInteropPlayerHandle::ClearObjectClassReferenceArray(AActor* Target, FName Name)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessClearObjectClassReference(Target, Name); }
}

void AGameplayInteropPlayerHandle::ClearObjectClassReferenceArrayUnreliable_Implementation(AActor* Target, FName Name)
{
	ClearObjectClassReferenceArray(Target, Name);
}

void AGameplayInteropPlayerHandle::ClearObjectClassReferenceArrayReliable_Implementation(AActor* Target, FName Name)
{
	ClearObjectClassReferenceArray(Target, Name);
}

#pragma endregion

#pragma region ActorComponentObjectReferenceArray

void AGameplayInteropPlayerHandle::ClearActorComponentObjectReferenceArray(AActor* Target, FName Name)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessClearActorComponentObjectReference(Target, Name); }
}

void AGameplayInteropPlayerHandle::ClearActorComponentObjectReferenceArrayUnreliable_Implementation(AActor* Target, FName Name)
{
	ClearActorComponentObjectReferenceArray(Target, Name);
}

void AGameplayInteropPlayerHandle::ClearActorComponentObjectReferenceArrayReliable_Implementation(AActor* Target, FName Name)
{
	ClearActorComponentObjectReferenceArray(Target, Name);
}

#pragma endregion

#pragma region ActorComponentClassReferenceArray

void AGameplayInteropPlayerHandle::ClearActorComponentClassReferenceArray(AActor* Target, FName Name)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessClearActorComponentClassReference(Target, Name); }
}

void AGameplayInteropPlayerHandle::ClearActorComponentClassReferenceArrayUnreliable_Implementation(AActor* Target, FName Name)
{
	ClearActorComponentClassReferenceArray(Target, Name);
}

void AGameplayInteropPlayerHandle::ClearActorComponentClassReferenceArrayReliable_Implementation(AActor* Target, FName Name)
{
	ClearActorComponentClassReferenceArray(Target, Name);
}

#pragma endregion

#pragma region Texture2DArray

void AGameplayInteropPlayerHandle::ClearTexture2DReferenceArray(AActor* Target, FName Name)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessClearTexture2DReference(Target, Name); }
}

void AGameplayInteropPlayerHandle::ClearTexture2DReferenceArrayUnreliable_Implementation(AActor* Target, FName Name)
{
	ClearTexture2DReferenceArray(Target, Name);
}

void AGameplayInteropPlayerHandle::ClearTexture2DReferenceArrayReliable_Implementation(AActor* Target, FName Name)
{
	ClearTexture2DReferenceArray(Target, Name);
}

#pragma endregion

#pragma region MaterialArray

void AGameplayInteropPlayerHandle::ClearMaterialReferenceArray(AActor* Target, FName Name)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessClearMaterialReference(Target, Name); }
}

void AGameplayInteropPlayerHandle::ClearMaterialReferenceArrayUnreliable_Implementation(AActor* Target, FName Name)
{
	ClearMaterialReferenceArray(Target, Name);
}

void AGameplayInteropPlayerHandle::ClearMaterialReferenceArrayReliable_Implementation(AActor* Target, FName Name)
{
	ClearMaterialReferenceArray(Target, Name);
}

#pragma endregion

#pragma region StaticMeshArray

void AGameplayInteropPlayerHandle::ClearStaticMeshReferenceArray(AActor* Target, FName Name)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessClearStaticMeshReference(Target, Name); }
}

void AGameplayInteropPlayerHandle::ClearStaticMeshReferenceArrayUnreliable_Implementation(AActor* Target, FName Name)
{
	ClearStaticMeshReferenceArray(Target, Name);
}

void AGameplayInteropPlayerHandle::ClearStaticMeshReferenceArrayReliable_Implementation(AActor* Target, FName Name)
{
	ClearStaticMeshReferenceArray(Target, Name);
}

#pragma endregion

#pragma region SkeletalMeshArray

void AGameplayInteropPlayerHandle::ClearSkeletalMeshReferenceArray(AActor* Target, FName Name)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessClearSkeletalMeshReference(Target, Name); }
}

void AGameplayInteropPlayerHandle::ClearSkeletalMeshReferenceArrayUnreliable_Implementation(AActor* Target, FName Name)
{
	ClearSkeletalMeshReferenceArray(Target, Name);
}

void AGameplayInteropPlayerHandle::ClearSkeletalMeshReferenceArrayReliable_Implementation(AActor* Target, FName Name)
{
	ClearSkeletalMeshReferenceArray(Target, Name);
}

#pragma endregion

#pragma region SoundArray

void AGameplayInteropPlayerHandle::ClearSoundReferenceArray(AActor* Target, FName Name)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessClearSoundReference(Target, Name); }
}

void AGameplayInteropPlayerHandle::ClearSoundReferenceArrayUnreliable_Implementation(AActor* Target, FName Name)
{
	ClearSoundReferenceArray(Target, Name);
}

void AGameplayInteropPlayerHandle::ClearSoundReferenceArrayReliable_Implementation(AActor* Target, FName Name)
{
	ClearSoundReferenceArray(Target, Name);
}

#pragma endregion

#pragma region NiagaraSystemArray

void AGameplayInteropPlayerHandle::ClearNiagaraSystemReferenceArray(AActor* Target, FName Name)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessClearNiagaraSystemReference(Target, Name); }
}

void AGameplayInteropPlayerHandle::ClearNiagaraSystemReferenceArrayUnreliable_Implementation(AActor* Target, FName Name)
{
	ClearNiagaraSystemReferenceArray(Target, Name);
}

void AGameplayInteropPlayerHandle::ClearNiagaraSystemReferenceArrayReliable_Implementation(AActor* Target, FName Name)
{
	ClearNiagaraSystemReferenceArray(Target, Name);
}

#pragma endregion

#pragma endregion

#pragma endregion

#pragma region Communication - Send

#pragma region Command

void AGameplayInteropPlayerHandle::SendCommand(AActor* Target, UGameplayInteropComponent* Origin, FName Name)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSendCommand(Target, Name, Origin->GetOwner()); }
}

void AGameplayInteropPlayerHandle::SendCommandUnreliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name)
{
	SendCommand(Target, Origin, Name);
}

void AGameplayInteropPlayerHandle::SendCommandReliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name)
{
	SendCommand(Target, Origin, Name);
}

#pragma endregion

#pragma region Single Variable Parameters

#pragma region Bool

void AGameplayInteropPlayerHandle::SendBool(AActor* Target, UGameplayInteropComponent* Origin, FName Name, bool Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSendBool(Target, Name, Origin->GetOwner(), Value); }
}

void AGameplayInteropPlayerHandle::SendBoolUnreliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, bool Value)
{
	SendBool(Target, Origin, Name, Value);
}

void AGameplayInteropPlayerHandle::SendBoolReliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, bool Value)
{
	SendBool(Target, Origin, Name, Value);
}

#pragma endregion

#pragma region Byte

void AGameplayInteropPlayerHandle::SendByte(AActor* Target, UGameplayInteropComponent* Origin, FName Name, uint8 Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSendByte(Target, Name, Origin->GetOwner(), Value); }
}

void AGameplayInteropPlayerHandle::SendByteUnreliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, uint8 Value)
{
	SendByte(Target, Origin, Name, Value);
}

void AGameplayInteropPlayerHandle::SendByteReliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, uint8 Value)
{
	SendByte(Target, Origin, Name, Value);
}

#pragma endregion

#pragma region Integer

void AGameplayInteropPlayerHandle::SendInteger(AActor* Target, UGameplayInteropComponent* Origin, FName Name, int32 Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSendInteger(Target, Name, Origin->GetOwner(), Value); }
}

void AGameplayInteropPlayerHandle::SendIntegerUnreliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, int32 Value)
{
	SendInteger(Target, Origin, Name, Value);
}

void AGameplayInteropPlayerHandle::SendIntegerReliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, int32 Value)
{
	SendInteger(Target, Origin, Name, Value);
}

#pragma endregion

#pragma region Integer64

void AGameplayInteropPlayerHandle::SendInteger64(AActor* Target, UGameplayInteropComponent* Origin, FName Name, int64 Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSendInteger64(Target, Name, Origin->GetOwner(), Value); }
}

void AGameplayInteropPlayerHandle::SendInteger64Unreliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, int64 Value)
{
	SendInteger64(Target, Origin, Name, Value);
}

void AGameplayInteropPlayerHandle::SendInteger64Reliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, int64 Value)
{
	SendInteger64(Target, Origin, Name, Value);
}

#pragma endregion

#pragma region Float

void AGameplayInteropPlayerHandle::SendFloat(AActor* Target, UGameplayInteropComponent* Origin, FName Name, double Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSendFloat(Target, Name, Origin->GetOwner(), Value); }
}

void AGameplayInteropPlayerHandle::SendFloatUnreliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, double Value)
{
	SendFloat(Target, Origin, Name, Value);
}

void AGameplayInteropPlayerHandle::SendFloatReliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, double Value)
{
	SendFloat(Target, Origin, Name, Value);
}

#pragma endregion

#pragma region String

void AGameplayInteropPlayerHandle::SendString(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const FString& Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSendString(Target, Name, Origin->GetOwner(), Value); }
}

void AGameplayInteropPlayerHandle::SendStringUnreliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const FString& Value)
{
	SendString(Target, Origin, Name, Value);
}

void AGameplayInteropPlayerHandle::SendStringReliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const FString& Value)
{
	SendString(Target, Origin, Name, Value);
}

#pragma endregion

#pragma region Vector

void AGameplayInteropPlayerHandle::SendVector(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const FVector& Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSendVector(Target, Name, Origin->GetOwner(), Value); }
}

void AGameplayInteropPlayerHandle::SendVectorUnreliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const FVector& Value)
{
	SendVector(Target, Origin, Name, Value);
}

void AGameplayInteropPlayerHandle::SendVectorReliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const FVector& Value)
{
	SendVector(Target, Origin, Name, Value);
}

#pragma endregion

#pragma region Rotator

void AGameplayInteropPlayerHandle::SendRotator(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const FRotator& Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSendRotator(Target, Name, Origin->GetOwner(), Value); }
}

void AGameplayInteropPlayerHandle::SendRotatorUnreliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const FRotator& Value)
{
	SendRotator(Target, Origin, Name, Value);
}

void AGameplayInteropPlayerHandle::SendRotatorReliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const FRotator& Value)
{
	SendRotator(Target, Origin, Name, Value);
}

#pragma endregion

#pragma region Transform

void AGameplayInteropPlayerHandle::SendTransform(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const FTransform& Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSendTransform(Target, Name, Origin->GetOwner(), Value); }
}

void AGameplayInteropPlayerHandle::SendTransformUnreliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const FTransform& Value)
{
	SendTransform(Target, Origin, Name, Value);
}

void AGameplayInteropPlayerHandle::SendTransformReliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const FTransform& Value)
{
	SendTransform(Target, Origin, Name, Value);
}

#pragma endregion

#pragma region Vector2D

void AGameplayInteropPlayerHandle::SendVector2D(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const FVector2D& Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSendVector2D(Target, Name, Origin->GetOwner(), Value); }
}

void AGameplayInteropPlayerHandle::SendVector2DUnreliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const FVector2D& Value)
{
	SendVector2D(Target, Origin, Name, Value);
}

void AGameplayInteropPlayerHandle::SendVector2DReliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const FVector2D& Value)
{
	SendVector2D(Target, Origin, Name, Value);
}

#pragma endregion

#pragma region LinearColor

void AGameplayInteropPlayerHandle::SendLinearColor(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const FLinearColor& Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSendLinearColor(Target, Name, Origin->GetOwner(), Value); }
}

void AGameplayInteropPlayerHandle::SendLinearColorUnreliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const FLinearColor& Value)
{
	SendLinearColor(Target, Origin, Name, Value);
}

void AGameplayInteropPlayerHandle::SendLinearColorReliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const FLinearColor& Value)
{
	SendLinearColor(Target, Origin, Name, Value);
}

#pragma endregion

#pragma region ActorObjectReference

void AGameplayInteropPlayerHandle::SendActorObjectReference(AActor* Target, UGameplayInteropComponent* Origin, FName Name, AActor* Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSendActorObjectReference(Target, Name, Origin->GetOwner(), Value); }
}

void AGameplayInteropPlayerHandle::SendActorObjectReferenceUnreliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, AActor* Value)
{
	SendActorObjectReference(Target, Origin, Name, Value);
}

void AGameplayInteropPlayerHandle::SendActorObjectReferenceReliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, AActor* Value)
{
	SendActorObjectReference(Target, Origin, Name, Value);
}

#pragma endregion

#pragma region ActorClassReference

void AGameplayInteropPlayerHandle::SendActorClassReference(AActor* Target, UGameplayInteropComponent* Origin, FName Name, TSubclassOf<AActor> Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSendActorClassReference(Target, Name, Origin->GetOwner(), Value); }
}

void AGameplayInteropPlayerHandle::SendActorClassReferenceUnreliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, TSubclassOf<AActor> Value)
{
	SendActorClassReference(Target, Origin, Name, Value);
}

void AGameplayInteropPlayerHandle::SendActorClassReferenceReliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, TSubclassOf<AActor> Value)
{
	SendActorClassReference(Target, Origin, Name, Value);
}

#pragma endregion

#pragma region ObjectReference

void AGameplayInteropPlayerHandle::SendObjectReference(AActor* Target, UGameplayInteropComponent* Origin, FName Name, UObject* Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSendObjectReference(Target, Name, Origin->GetOwner(), Value); }
}

void AGameplayInteropPlayerHandle::SendObjectReferenceUnreliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, UObject* Value)
{
	SendObjectReference(Target, Origin, Name, Value);
}

void AGameplayInteropPlayerHandle::SendObjectReferenceReliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, UObject* Value)
{
	SendObjectReference(Target, Origin, Name, Value);
}

#pragma endregion

#pragma region ObjectClassReference

void AGameplayInteropPlayerHandle::SendObjectClassReference(AActor* Target, UGameplayInteropComponent* Origin, FName Name, TSubclassOf<UObject> Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSendObjectClassReference(Target, Name, Origin->GetOwner(), Value); }
}

void AGameplayInteropPlayerHandle::SendObjectClassReferenceUnreliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, TSubclassOf<UObject> Value)
{
	SendObjectClassReference(Target, Origin, Name, Value);
}

void AGameplayInteropPlayerHandle::SendObjectClassReferenceReliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, TSubclassOf<UObject> Value)
{
	SendObjectClassReference(Target, Origin, Name, Value);
}

#pragma endregion

#pragma region ActorComponentObjectReference

void AGameplayInteropPlayerHandle::SendActorComponentObjectReference(AActor* Target, UGameplayInteropComponent* Origin, FName Name, UActorComponent* Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSendActorComponentObjectReference(Target, Name, Origin->GetOwner(), Value); }
}

void AGameplayInteropPlayerHandle::SendActorComponentObjectReferenceUnreliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, UActorComponent* Value)
{
	SendActorComponentObjectReference(Target, Origin, Name, Value);
}

void AGameplayInteropPlayerHandle::SendActorComponentObjectReferenceReliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, UActorComponent* Value)
{
	SendActorComponentObjectReference(Target, Origin, Name, Value);
}

#pragma endregion

#pragma region ActorComponentClassReference

void AGameplayInteropPlayerHandle::SendActorComponentClassReference(AActor* Target, UGameplayInteropComponent* Origin, FName Name, TSubclassOf<UActorComponent> Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSendActorComponentClassReference(Target, Name, Origin->GetOwner(), Value); }
}

void AGameplayInteropPlayerHandle::SendActorComponentClassReferenceUnreliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, TSubclassOf<UActorComponent> Value)
{
	SendActorComponentClassReference(Target, Origin, Name, Value);
}

void AGameplayInteropPlayerHandle::SendActorComponentClassReferenceReliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, TSubclassOf<UActorComponent> Value)
{
	SendActorComponentClassReference(Target, Origin, Name, Value);
}

#pragma endregion

#pragma region Texture2D

void AGameplayInteropPlayerHandle::SendTexture2DReference(AActor* Target, UGameplayInteropComponent* Origin, FName Name, UTexture2D* Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSendTexture2DReference(Target, Name, Origin->GetOwner(), Value); }
}

void AGameplayInteropPlayerHandle::SendTexture2DReferenceUnreliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, UTexture2D* Value)
{
	SendTexture2DReference(Target, Origin, Name, Value);
}

void AGameplayInteropPlayerHandle::SendTexture2DReferenceReliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, UTexture2D* Value)
{
	SendTexture2DReference(Target, Origin, Name, Value);
}

#pragma endregion

#pragma region Material

void AGameplayInteropPlayerHandle::SendMaterialReference(AActor* Target, UGameplayInteropComponent* Origin, FName Name, UMaterialInterface* Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSendMaterialReference(Target, Name, Origin->GetOwner(), Value); }
}

void AGameplayInteropPlayerHandle::SendMaterialReferenceUnreliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, UMaterialInterface* Value)
{
	SendMaterialReference(Target, Origin, Name, Value);
}

void AGameplayInteropPlayerHandle::SendMaterialReferenceReliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, UMaterialInterface* Value)
{
	SendMaterialReference(Target, Origin, Name, Value);
}

#pragma endregion

#pragma region StaticMesh

void AGameplayInteropPlayerHandle::SendStaticMeshReference(AActor* Target, UGameplayInteropComponent* Origin, FName Name, UStaticMesh* Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSendStaticMeshReference(Target, Name, Origin->GetOwner(), Value); }
}

void AGameplayInteropPlayerHandle::SendStaticMeshReferenceUnreliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, UStaticMesh* Value)
{
	SendStaticMeshReference(Target, Origin, Name, Value);
}

void AGameplayInteropPlayerHandle::SendStaticMeshReferenceReliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, UStaticMesh* Value)
{
	SendStaticMeshReference(Target, Origin, Name, Value);
}

#pragma endregion

#pragma region SkeletalMesh

void AGameplayInteropPlayerHandle::SendSkeletalMeshReference(AActor* Target, UGameplayInteropComponent* Origin, FName Name, USkeletalMesh* Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSendSkeletalMeshReference(Target, Name, Origin->GetOwner(), Value); }
}

void AGameplayInteropPlayerHandle::SendSkeletalMeshReferenceUnreliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, USkeletalMesh* Value)
{
	SendSkeletalMeshReference(Target, Origin, Name, Value);
}

void AGameplayInteropPlayerHandle::SendSkeletalMeshReferenceReliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, USkeletalMesh* Value)
{
	SendSkeletalMeshReference(Target, Origin, Name, Value);
}

#pragma endregion

#pragma region Sound

void AGameplayInteropPlayerHandle::SendSoundReference(AActor* Target, UGameplayInteropComponent* Origin, FName Name, USoundBase* Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSendSoundReference(Target, Name, Origin->GetOwner(), Value); }
}

void AGameplayInteropPlayerHandle::SendSoundReferenceUnreliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, USoundBase* Value)
{
	SendSoundReference(Target, Origin, Name, Value);
}

void AGameplayInteropPlayerHandle::SendSoundReferenceReliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, USoundBase* Value)
{
	SendSoundReference(Target, Origin, Name, Value);
}

#pragma endregion

#pragma region NiagaraSystem

void AGameplayInteropPlayerHandle::SendNiagaraSystemReference(AActor* Target, UGameplayInteropComponent* Origin, FName Name, UNiagaraSystem* Value)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSendNiagaraSystemReference(Target, Name, Origin->GetOwner(), Value); }
}

void AGameplayInteropPlayerHandle::SendNiagaraSystemReferenceUnreliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, UNiagaraSystem* Value)
{
	SendNiagaraSystemReference(Target, Origin, Name, Value);
}

void AGameplayInteropPlayerHandle::SendNiagaraSystemReferenceReliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, UNiagaraSystem* Value)
{
	SendNiagaraSystemReference(Target, Origin, Name, Value);
}

#pragma endregion

#pragma endregion

#pragma region Array Variable Parameters

#pragma region Bool Array

void AGameplayInteropPlayerHandle::SendBoolArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<bool>& Values)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSendBoolArray(Target, Name, Origin->GetOwner(), Values); }
}

void AGameplayInteropPlayerHandle::SendBoolArrayUnreliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<bool>& Values)
{
	SendBoolArray(Target, Origin, Name, Values);
}

void AGameplayInteropPlayerHandle::SendBoolArrayReliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<bool>& Values)
{
	SendBoolArray(Target, Origin, Name, Values);
}

#pragma endregion

#pragma region Byte Array

void AGameplayInteropPlayerHandle::SendByteArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<uint8>& Values)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSendByteArray(Target, Name, Origin->GetOwner(), Values); }
}

void AGameplayInteropPlayerHandle::SendByteArrayUnreliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<uint8>& Values)
{
	SendByteArray(Target, Origin, Name, Values);
}

void AGameplayInteropPlayerHandle::SendByteArrayReliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<uint8>& Values)
{
	SendByteArray(Target, Origin, Name, Values);
}

#pragma endregion

#pragma region Integer Array

void AGameplayInteropPlayerHandle::SendIntegerArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<int32>& Values)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSendIntegerArray(Target, Name, Origin->GetOwner(), Values); }
}

void AGameplayInteropPlayerHandle::SendIntegerArrayUnreliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<int32>& Values)
{
	SendIntegerArray(Target, Origin, Name, Values);
}

void AGameplayInteropPlayerHandle::SendIntegerArrayReliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<int32>& Values)
{
	SendIntegerArray(Target, Origin, Name, Values);
}

#pragma endregion

#pragma region Integer64 Array

void AGameplayInteropPlayerHandle::SendInteger64Array(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<int64>& Values)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSendInteger64Array(Target, Name, Origin->GetOwner(), Values); }
}

void AGameplayInteropPlayerHandle::SendInteger64ArrayUnreliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<int64>& Values)
{
	SendInteger64Array(Target, Origin, Name, Values);
}

void AGameplayInteropPlayerHandle::SendInteger64ArrayReliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<int64>& Values)
{
	SendInteger64Array(Target, Origin, Name, Values);
}

#pragma endregion

#pragma region Float Array

void AGameplayInteropPlayerHandle::SendFloatArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<double>& Values)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSendFloatArray(Target, Name, Origin->GetOwner(), Values); }
}

void AGameplayInteropPlayerHandle::SendFloatArrayUnreliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<double>& Values)
{
	SendFloatArray(Target, Origin, Name, Values);
}

void AGameplayInteropPlayerHandle::SendFloatArrayReliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<double>& Values)
{
	SendFloatArray(Target, Origin, Name, Values);
}

#pragma endregion

#pragma region String Array

void AGameplayInteropPlayerHandle::SendStringArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<FString>& Values)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSendStringArray(Target, Name, Origin->GetOwner(), Values); }
}

void AGameplayInteropPlayerHandle::SendStringArrayUnreliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<FString>& Values)
{
	SendStringArray(Target, Origin, Name, Values);
}

void AGameplayInteropPlayerHandle::SendStringArrayReliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<FString>& Values)
{
	SendStringArray(Target, Origin, Name, Values);
}

#pragma endregion

#pragma region Vector Array

void AGameplayInteropPlayerHandle::SendVectorArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<FVector>& Values)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSendVectorArray(Target, Name, Origin->GetOwner(), Values); }
}

void AGameplayInteropPlayerHandle::SendVectorArrayUnreliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<FVector>& Values)
{
	SendVectorArray(Target, Origin, Name, Values);
}

void AGameplayInteropPlayerHandle::SendVectorArrayReliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<FVector>& Values)
{
	SendVectorArray(Target, Origin, Name, Values);
}

#pragma endregion

#pragma region Rotator Array

void AGameplayInteropPlayerHandle::SendRotatorArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<FRotator>& Values)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSendRotatorArray(Target, Name, Origin->GetOwner(), Values); }
}

void AGameplayInteropPlayerHandle::SendRotatorArrayUnreliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<FRotator>& Values)
{
	SendRotatorArray(Target, Origin, Name, Values);
}

void AGameplayInteropPlayerHandle::SendRotatorArrayReliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<FRotator>& Values)
{
	SendRotatorArray(Target, Origin, Name, Values);
}

#pragma endregion

#pragma region Transform Array

void AGameplayInteropPlayerHandle::SendTransformArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<FTransform>& Values)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSendTransformArray(Target, Name, Origin->GetOwner(), Values); }
}

void AGameplayInteropPlayerHandle::SendTransformArrayUnreliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<FTransform>& Values)
{
	SendTransformArray(Target, Origin, Name, Values);
}

void AGameplayInteropPlayerHandle::SendTransformArrayReliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<FTransform>& Values)
{
	SendTransformArray(Target, Origin, Name, Values);
}

#pragma endregion

#pragma region Vector2D Array

void AGameplayInteropPlayerHandle::SendVector2DArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<FVector2D>& Values)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSendVector2DArray(Target, Name, Origin->GetOwner(), Values); }
}

void AGameplayInteropPlayerHandle::SendVector2DArrayUnreliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<FVector2D>& Values)
{
	SendVector2DArray(Target, Origin, Name, Values);
}

void AGameplayInteropPlayerHandle::SendVector2DArrayReliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<FVector2D>& Values)
{
	SendVector2DArray(Target, Origin, Name, Values);
}

#pragma endregion

#pragma region LinearColor Array

void AGameplayInteropPlayerHandle::SendLinearColorArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<FLinearColor>& Values)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSendLinearColorArray(Target, Name, Origin->GetOwner(), Values); }
}

void AGameplayInteropPlayerHandle::SendLinearColorArrayUnreliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<FLinearColor>& Values)
{
	SendLinearColorArray(Target, Origin, Name, Values);
}

void AGameplayInteropPlayerHandle::SendLinearColorArrayReliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<FLinearColor>& Values)
{
	SendLinearColorArray(Target, Origin, Name, Values);
}

#pragma endregion

#pragma region ActorObjectReference Array

void AGameplayInteropPlayerHandle::SendActorObjectReferenceArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<AActor*>& Values)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSendActorObjectReferenceArray(Target, Name, Origin->GetOwner(), Values); }
}

void AGameplayInteropPlayerHandle::SendActorObjectReferenceArrayUnreliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<AActor*>& Values)
{
	SendActorObjectReferenceArray(Target, Origin, Name, Values);
}

void AGameplayInteropPlayerHandle::SendActorObjectReferenceArrayReliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<AActor*>& Values)
{
	SendActorObjectReferenceArray(Target, Origin, Name, Values);
}

#pragma endregion

#pragma region ActorClassReference Array

void AGameplayInteropPlayerHandle::SendActorClassReferenceArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<TSubclassOf<AActor>>& Values)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSendActorClassReferenceArray(Target, Name, Origin->GetOwner(), Values); }
}

void AGameplayInteropPlayerHandle::SendActorClassReferenceArrayUnreliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<TSubclassOf<AActor>>& Values)
{
	SendActorClassReferenceArray(Target, Origin, Name, Values);
}

void AGameplayInteropPlayerHandle::SendActorClassReferenceArrayReliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<TSubclassOf<AActor>>& Values)
{
	SendActorClassReferenceArray(Target, Origin, Name, Values);
}

#pragma endregion

#pragma region ObjectReference Array

void AGameplayInteropPlayerHandle::SendObjectReferenceArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<UObject*>& Values)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSendObjectReferenceArray(Target, Name, Origin->GetOwner(), Values); }
}

void AGameplayInteropPlayerHandle::SendObjectReferenceArrayUnreliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<UObject*>& Values)
{
	SendObjectReferenceArray(Target, Origin, Name, Values);
}

void AGameplayInteropPlayerHandle::SendObjectReferenceArrayReliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<UObject*>& Values)
{
	SendObjectReferenceArray(Target, Origin, Name, Values);
}

#pragma endregion

#pragma region ObjectClassReference Array

void AGameplayInteropPlayerHandle::SendObjectClassReferenceArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<TSubclassOf<UObject>>& Values)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSendObjectClassReferenceArray(Target, Name, Origin->GetOwner(), Values); }
}

void AGameplayInteropPlayerHandle::SendObjectClassReferenceArrayUnreliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<TSubclassOf<UObject>>& Values)
{
	SendObjectClassReferenceArray(Target, Origin, Name, Values);
}

void AGameplayInteropPlayerHandle::SendObjectClassReferenceArrayReliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<TSubclassOf<UObject>>& Values)
{
	SendObjectClassReferenceArray(Target, Origin, Name, Values);
}

#pragma endregion

#pragma region ActorComponentObjectReference Array

void AGameplayInteropPlayerHandle::SendActorComponentObjectReferenceArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<UActorComponent*>& Values)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSendActorComponentObjectReferenceArray(Target, Name, Origin->GetOwner(), Values); }
}

void AGameplayInteropPlayerHandle::SendActorComponentObjectReferenceArrayUnreliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<UActorComponent*>& Values)
{
	SendActorComponentObjectReferenceArray(Target, Origin, Name, Values);
}

void AGameplayInteropPlayerHandle::SendActorComponentObjectReferenceArrayReliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<UActorComponent*>& Values)
{
	SendActorComponentObjectReferenceArray(Target, Origin, Name, Values);
}

#pragma endregion

#pragma region ActorComponentClassReference Array

void AGameplayInteropPlayerHandle::SendActorComponentClassReferenceArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<TSubclassOf<UActorComponent>>& Values)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSendActorComponentClassReferenceArray(Target, Name, Origin->GetOwner(), Values); }
}

void AGameplayInteropPlayerHandle::SendActorComponentClassReferenceArrayUnreliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<TSubclassOf<UActorComponent>>& Values)
{
	SendActorComponentClassReferenceArray(Target, Origin, Name, Values);
}

void AGameplayInteropPlayerHandle::SendActorComponentClassReferenceArrayReliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<TSubclassOf<UActorComponent>>& Values)
{
	SendActorComponentClassReferenceArray(Target, Origin, Name, Values);
}

#pragma endregion

#pragma region Texture2DReference Array

void AGameplayInteropPlayerHandle::SendTexture2DReferenceArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<UTexture2D*>& Values)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSendTexture2DReferenceArray(Target, Name, Origin->GetOwner(), Values); }
}

void AGameplayInteropPlayerHandle::SendTexture2DReferenceArrayUnreliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<UTexture2D*>& Values)
{
	SendTexture2DReferenceArray(Target, Origin, Name, Values);
}

void AGameplayInteropPlayerHandle::SendTexture2DReferenceArrayReliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<UTexture2D*>& Values)
{
	SendTexture2DReferenceArray(Target, Origin, Name, Values);
}

#pragma endregion

#pragma region MaterialReference Array

void AGameplayInteropPlayerHandle::SendMaterialReferenceArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<UMaterialInterface*>& Values)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSendMaterialReferenceArray(Target, Name, Origin->GetOwner(), Values); }
}

void AGameplayInteropPlayerHandle::SendMaterialReferenceArrayUnreliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<UMaterialInterface*>& Values)
{
	SendMaterialReferenceArray(Target, Origin, Name, Values);
}

void AGameplayInteropPlayerHandle::SendMaterialReferenceArrayReliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<UMaterialInterface*>& Values)
{
	SendMaterialReferenceArray(Target, Origin, Name, Values);
}

#pragma endregion

#pragma region StaticMeshReference Array

void AGameplayInteropPlayerHandle::SendStaticMeshReferenceArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<UStaticMesh*>& Values)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSendStaticMeshReferenceArray(Target, Name, Origin->GetOwner(), Values); }
}

void AGameplayInteropPlayerHandle::SendStaticMeshReferenceArrayUnreliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<UStaticMesh*>& Values)
{
	SendStaticMeshReferenceArray(Target, Origin, Name, Values);
}

void AGameplayInteropPlayerHandle::SendStaticMeshReferenceArrayReliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<UStaticMesh*>& Values)
{
	SendStaticMeshReferenceArray(Target, Origin, Name, Values);
}

#pragma endregion

#pragma region SkeletalMeshReference Array

void AGameplayInteropPlayerHandle::SendSkeletalMeshReferenceArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<USkeletalMesh*>& Values)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSendSkeletalMeshReferenceArray(Target, Name, Origin->GetOwner(), Values); }
}

void AGameplayInteropPlayerHandle::SendSkeletalMeshReferenceArrayUnreliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<USkeletalMesh*>& Values)
{
	SendSkeletalMeshReferenceArray(Target, Origin, Name, Values);
}

void AGameplayInteropPlayerHandle::SendSkeletalMeshReferenceArrayReliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<USkeletalMesh*>& Values)
{
	SendSkeletalMeshReferenceArray(Target, Origin, Name, Values);
}

#pragma endregion

#pragma region SoundBaseReference Array

void AGameplayInteropPlayerHandle::SendSoundReferenceArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<USoundBase*>& Values)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager)) { GameplayInteropManager->ProcessSendSoundReferenceArray(Target, Name, Origin->GetOwner(), Values); }
}

void AGameplayInteropPlayerHandle::SendSoundReferenceArrayUnreliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<USoundBase*>& Values)
{
	SendSoundReferenceArray(Target, Origin, Name, Values);
}

void AGameplayInteropPlayerHandle::SendSoundReferenceArrayReliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<USoundBase*>& Values)
{
	SendSoundReferenceArray(Target, Origin, Name, Values);
}

#pragma endregion

#pragma region NiagaraSystemReference Array

void AGameplayInteropPlayerHandle::SendNiagaraSystemReferenceArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<UNiagaraSystem*>& Values)
{
	const TObjectPtr<AGameplayInteropManager> GameplayInteropManager = UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(Target);
	if (IsValid(GameplayInteropManager))
	{
		GameplayInteropManager->ProcessSendNiagaraSystemReferenceArray(Target, Name, Origin->GetOwner(), Values);
	}
}

void AGameplayInteropPlayerHandle::SendNiagaraSystemReferenceArrayUnreliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<UNiagaraSystem*>& Values)
{
	SendNiagaraSystemReferenceArray(Target, Origin, Name, Values);
}

void AGameplayInteropPlayerHandle::SendNiagaraSystemReferenceArrayReliable_Implementation(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<UNiagaraSystem*>& Values)
{
	SendNiagaraSystemReferenceArray(Target, Origin, Name, Values);
}

#pragma endregion

#pragma endregion

#pragma endregion