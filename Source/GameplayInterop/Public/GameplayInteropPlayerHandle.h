//	Copyright © 2027 Robin Hasenbach
//	SPDX-License-Identifier: Apache-2.0
//
//=============================================================================
//	PLUGIN:		GameplayInterop
//	MODULE:		GameplayInterop
//	FILE:		GameplayInteropPlayerHandle.h
//
//	DESCRIPTION:
//	Defines the Player Handle used to route GameplayInterop requests
//	through a Player-controlled network connection.
//=============================================================================

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Net/UnrealNetwork.h"
#include "Kismet/GameplayStatics.h"
#include "GameplayInteropSystem/GameplayInteropComponent.h"
#include "GameplayInteropManager.h"
#include "GameplayInteropGeneralFunctionLibrary.h"
#include "GameplayInteropPlayerHandle.generated.h"

UCLASS()
class GAMEPLAYINTEROP_API AGameplayInteropPlayerHandle : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AGameplayInteropPlayerHandle();

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	USceneComponent* SceneRoot;

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Replicated)
	int32 PlayerID = -1;

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

#pragma region Properties - Set

#pragma region Single Properties

#pragma region Bool

protected:
	UFUNCTION()
	void SetBool(AActor* Target, FName Name, bool Value);

public:
	UFUNCTION(Server, Unreliable)
	void SetBoolUnreliable(AActor* Target, FName Name, bool Value);

	UFUNCTION(Server, Reliable)
	void SetBoolReliable(AActor* Target, FName Name, bool Value);

#pragma endregion

#pragma region Byte

protected:
	UFUNCTION()
	void SetByte(AActor* Target, FName Name, uint8 Value);

public:
	UFUNCTION(Server, Unreliable)
	void SetByteUnreliable(AActor* Target, FName Name, uint8 Value);

	UFUNCTION(Server, Reliable)
	void SetByteReliable(AActor* Target, FName Name, uint8 Value);

#pragma endregion

#pragma region Integer

protected:
	UFUNCTION()
	void SetInteger(AActor* Target, FName Name, int32 Value);

public:
	UFUNCTION(Server, Unreliable)
	void SetIntegerUnreliable(AActor* Target, FName Name, int32 Value);

	UFUNCTION(Server, Reliable)
	void SetIntegerReliable(AActor* Target, FName Name, int32 Value);

#pragma endregion

#pragma region Integer64

protected:
	UFUNCTION()
	void SetInteger64(AActor* Target, FName Name, int64 Value);

public:
	UFUNCTION(Server, Unreliable)
	void SetInteger64Unreliable(AActor* Target, FName Name, int64 Value);

	UFUNCTION(Server, Reliable)
	void SetInteger64Reliable(AActor* Target, FName Name, int64 Value);

#pragma endregion

#pragma region Float

protected:
	UFUNCTION()
	void SetFloat(AActor* Target, FName Name, double Value);

public:
	UFUNCTION(Server, Unreliable)
	void SetFloatUnreliable(AActor* Target, FName Name, double Value);

	UFUNCTION(Server, Reliable)
	void SetFloatReliable(AActor* Target, FName Name, double Value);

#pragma endregion

#pragma region String

protected:
	UFUNCTION()
	void SetString(AActor* Target, FName Name, const FString& Value);

public:
	UFUNCTION(Server, Unreliable)
	void SetStringUnreliable(AActor* Target, FName Name, const FString& Value);

	UFUNCTION(Server, Reliable)
	void SetStringReliable(AActor* Target, FName Name, const FString& Value);

#pragma endregion

#pragma region Vector

protected:
	UFUNCTION()
	void SetVector(AActor* Target, FName Name, FVector Value);

public:
	UFUNCTION(Server, Unreliable)
	void SetVectorUnreliable(AActor* Target, FName Name, FVector Value);

	UFUNCTION(Server, Reliable)
	void SetVectorReliable(AActor* Target, FName Name, FVector Value);

#pragma endregion

#pragma region Rotator

protected:
	UFUNCTION()
	void SetRotator(AActor* Target, FName Name, FRotator Value);

public:
	UFUNCTION(Server, Unreliable)
	void SetRotatorUnreliable(AActor* Target, FName Name, FRotator Value);

	UFUNCTION(Server, Reliable)
	void SetRotatorReliable(AActor* Target, FName Name, FRotator Value);

#pragma endregion

#pragma region Transform

protected:
	UFUNCTION()
	void SetTransform(AActor* Target, FName Name, const FTransform& Value);

public:
	UFUNCTION(Server, Unreliable)
	void SetTransformUnreliable(AActor* Target, FName Name, const FTransform& Value);

	UFUNCTION(Server, Reliable)
	void SetTransformReliable(AActor* Target, FName Name, const FTransform& Value);

#pragma endregion

#pragma region Vector2D

protected:
	UFUNCTION()
	void SetVector2D(AActor* Target, FName Name, FVector2D Value);

public:
	UFUNCTION(Server, Unreliable)
	void SetVector2DUnreliable(AActor* Target, FName Name, FVector2D Value);

	UFUNCTION(Server, Reliable)
	void SetVector2DReliable(AActor* Target, FName Name, FVector2D Value);

#pragma endregion

#pragma region LinearColor

protected:
	UFUNCTION()
	void SetLinearColor(AActor* Target, FName Name, const FLinearColor& Value);

public:
	UFUNCTION(Server, Unreliable)
	void SetLinearColorUnreliable(AActor* Target, FName Name, const FLinearColor& Value);

	UFUNCTION(Server, Reliable)
	void SetLinearColorReliable(AActor* Target, FName Name, const FLinearColor& Value);

#pragma endregion

#pragma region ActorObjectReference

protected:
	UFUNCTION()
	void SetActorObjectReference(AActor* Target, FName Name, AActor* Value);

public:
	UFUNCTION(Server, Unreliable)
	void SetActorObjectReferenceUnreliable(AActor* Target, FName Name, AActor* Value);

	UFUNCTION(Server, Reliable)
	void SetActorObjectReferenceReliable(AActor* Target, FName Name, AActor* Value);

#pragma endregion

#pragma region ActorClassReference

protected:
	UFUNCTION()
	void SetActorClassReference(AActor* Target, FName Name, TSubclassOf<AActor> Value);

public:
	UFUNCTION(Server, Unreliable)
	void SetActorClassReferenceUnreliable(AActor* Target, FName Name, TSubclassOf<AActor> Value);

	UFUNCTION(Server, Reliable)
	void SetActorClassReferenceReliable(AActor* Target, FName Name, TSubclassOf<AActor> Value);

#pragma endregion

#pragma region ObjectReference

protected:
	UFUNCTION()
	void SetObjectReference(AActor* Target, FName Name, UObject* Value);

public:
	UFUNCTION(Server, Unreliable)
	void SetObjectReferenceUnreliable(AActor* Target, FName Name, UObject* Value);

	UFUNCTION(Server, Reliable)
	void SetObjectReferenceReliable(AActor* Target, FName Name, UObject* Value);

#pragma endregion

#pragma region ObjectClassReference

protected:
	UFUNCTION()
	void SetObjectClassReference(AActor* Target, FName Name, TSubclassOf<UObject> Value);

public:
	UFUNCTION(Server, Unreliable)
	void SetObjectClassReferenceUnreliable(AActor* Target, FName Name, TSubclassOf<UObject> Value);

	UFUNCTION(Server, Reliable)
	void SetObjectClassReferenceReliable(AActor* Target, FName Name, TSubclassOf<UObject> Value);

#pragma endregion

#pragma region ActorComponentObjectReference

protected:
	UFUNCTION()
	void SetActorComponentObjectReference(AActor* Target, FName Name, UActorComponent* Value);

public:
	UFUNCTION(Server, Unreliable)
	void SetActorComponentObjectReferenceUnreliable(AActor* Target, FName Name, UActorComponent* Value);

	UFUNCTION(Server, Reliable)
	void SetActorComponentObjectReferenceReliable(AActor* Target, FName Name, UActorComponent* Value);

#pragma endregion

#pragma region ActorComponentClassReference

protected:
	UFUNCTION()
	void SetActorComponentClassReference(AActor* Target, FName Name, TSubclassOf<UActorComponent> Value);

public:
	UFUNCTION(Server, Unreliable)
	void SetActorComponentClassReferenceUnreliable(AActor* Target, FName Name, TSubclassOf<UActorComponent> Value);

	UFUNCTION(Server, Reliable)
	void SetActorComponentClassReferenceReliable(AActor* Target, FName Name, TSubclassOf<UActorComponent> Value);

#pragma endregion

#pragma region Texture2DReference

protected:
	UFUNCTION()
	void SetTexture2DReference(AActor* Target, FName Name, UTexture2D* Value);

public:
	UFUNCTION(Server, Unreliable)
	void SetTexture2DReferenceUnreliable(AActor* Target, FName Name, UTexture2D* Value);

	UFUNCTION(Server, Reliable)
	void SetTexture2DReferenceReliable(AActor* Target, FName Name, UTexture2D* Value);

#pragma endregion

#pragma region MaterialReference

protected:
	UFUNCTION()
	void SetMaterialReference(AActor* Target, FName Name, UMaterialInterface* Value);

public:
	UFUNCTION(Server, Unreliable)
	void SetMaterialReferenceUnreliable(AActor* Target, FName Name, UMaterialInterface* Value);

	UFUNCTION(Server, Reliable)
	void SetMaterialReferenceReliable(AActor* Target, FName Name, UMaterialInterface* Value);

#pragma endregion

#pragma region StaticMeshReference

protected:
	UFUNCTION()
	void SetStaticMeshReference(AActor* Target, FName Name, UStaticMesh* Value);

public:
	UFUNCTION(Server, Unreliable)
	void SetStaticMeshReferenceUnreliable(AActor* Target, FName Name, UStaticMesh* Value);

	UFUNCTION(Server, Reliable)
	void SetStaticMeshReferenceReliable(AActor* Target, FName Name, UStaticMesh* Value);

#pragma endregion

#pragma region SkeletalMeshReference

protected:
	UFUNCTION()
	void SetSkeletalMeshReference(AActor* Target, FName Name, USkeletalMesh* Value);

public:
	UFUNCTION(Server, Unreliable)
	void SetSkeletalMeshReferenceUnreliable(AActor* Target, FName Name, USkeletalMesh* Value);

	UFUNCTION(Server, Reliable)
	void SetSkeletalMeshReferenceReliable(AActor* Target, FName Name, USkeletalMesh* Value);

#pragma endregion

#pragma region SoundReference

protected:
	UFUNCTION()
	void SetSoundReference(AActor* Target, FName Name, USoundBase* Value);

public:
	UFUNCTION(Server, Unreliable)
	void SetSoundReferenceUnreliable(AActor* Target, FName Name, USoundBase* Value);

	UFUNCTION(Server, Reliable)
	void SetSoundReferenceReliable(AActor* Target, FName Name, USoundBase* Value);

#pragma endregion

#pragma region NiagaraSystemReference

protected:
	UFUNCTION()
	void SetNiagaraSystemReference(AActor* Target, FName Name, UNiagaraSystem* Value);

public:
	UFUNCTION(Server, Unreliable)
	void SetNiagaraSystemReferenceUnreliable(AActor* Target, FName Name, UNiagaraSystem* Value);

	UFUNCTION(Server, Reliable)
	void SetNiagaraSystemReferenceReliable(AActor* Target, FName Name, UNiagaraSystem* Value);

#pragma endregion

#pragma endregion

#pragma region Array Properties

#pragma region BooleanArray

protected:
	UFUNCTION()
	void SetBoolArray(AActor* Target, FName Name, const TArray<bool>& Value);

public:
	UFUNCTION(Server, Unreliable)
	void SetBoolArrayUnreliable(AActor* Target, FName Name, const TArray<bool>& Value);

	UFUNCTION(Server, Reliable)
	void SetBoolArrayReliable(AActor* Target, FName Name, const TArray<bool>& Value);

#pragma endregion

#pragma region ByteArray

protected:
	UFUNCTION()
	void SetByteArray(AActor* Target, FName Name, const TArray<uint8>& Value);

public:
	UFUNCTION(Server, Unreliable)
	void SetByteArrayUnreliable(AActor* Target, FName Name, const TArray<uint8>& Value);

	UFUNCTION(Server, Reliable)
	void SetByteArrayReliable(AActor* Target, FName Name, const TArray<uint8>& Value);

#pragma endregion

#pragma region IntegerArray

protected:
	UFUNCTION()
	void SetIntegerArray(AActor* Target, FName Name, const TArray<int32>& Value);

public:
	UFUNCTION(Server, Unreliable)
	void SetIntegerArrayUnreliable(AActor* Target, FName Name, const TArray<int32>& Value);

	UFUNCTION(Server, Reliable)
	void SetIntegerArrayReliable(AActor* Target, FName Name, const TArray<int32>& Value);

#pragma endregion

#pragma region Integer64Array

protected:
	UFUNCTION()
	void SetInteger64Array(AActor* Target, FName Name, const TArray<int64>& Value);

public:
	UFUNCTION(Server, Unreliable)
	void SetInteger64ArrayUnreliable(AActor* Target, FName Name, const TArray<int64>& Value);

	UFUNCTION(Server, Reliable)
	void SetInteger64ArrayReliable(AActor* Target, FName Name, const TArray<int64>& Value);

#pragma endregion

#pragma region FloatArray

protected:
	UFUNCTION()
	void SetFloatArray(AActor* Target, FName Name, const TArray<double>& Value);

public:
	UFUNCTION(Server, Unreliable)
	void SetFloatArrayUnreliable(AActor* Target, FName Name, const TArray<double>& Value);

	UFUNCTION(Server, Reliable)
	void SetFloatArrayReliable(AActor* Target, FName Name, const TArray<double>& Value);

#pragma endregion

#pragma region StringArray

protected:
	UFUNCTION()
	void SetStringArray(AActor* Target, FName Name, const TArray<FString>& Value);

public:
	UFUNCTION(Server, Unreliable)
	void SetStringArrayUnreliable(AActor* Target, FName Name, const TArray<FString>& Value);

	UFUNCTION(Server, Reliable)
	void SetStringArrayReliable(AActor* Target, FName Name, const TArray<FString>& Value);

#pragma endregion

#pragma region VectorArray

protected:
	UFUNCTION()
	void SetVectorArray(AActor* Target, FName Name, const TArray<FVector>& Value);

public:
	UFUNCTION(Server, Unreliable)
	void SetVectorArrayUnreliable(AActor* Target, FName Name, const TArray<FVector>& Value);

	UFUNCTION(Server, Reliable)
	void SetVectorArrayReliable(AActor* Target, FName Name, const TArray<FVector>& Value);

#pragma endregion

#pragma region RotatorArray

protected:
	UFUNCTION()
	void SetRotatorArray(AActor* Target, FName Name, const TArray<FRotator>& Value);

public:
	UFUNCTION(Server, Unreliable)
	void SetRotatorArrayUnreliable(AActor* Target, FName Name, const TArray<FRotator>& Value);

	UFUNCTION(Server, Reliable)
	void SetRotatorArrayReliable(AActor* Target, FName Name, const TArray<FRotator>& Value);

#pragma endregion

#pragma region TransformArray

protected:
	UFUNCTION()
	void SetTransformArray(AActor* Target, FName Name, const TArray<FTransform>& Value);

public:
	UFUNCTION(Server, Unreliable)
	void SetTransformArrayUnreliable(AActor* Target, FName Name, const TArray<FTransform>& Value);

	UFUNCTION(Server, Reliable)
	void SetTransformArrayReliable(AActor* Target, FName Name, const TArray<FTransform>& Value);

#pragma endregion

#pragma region Vector2DArray

protected:
	UFUNCTION()
	void SetVector2DArray(AActor* Target, FName Name, const TArray<FVector2D>& Value);

public:
	UFUNCTION(Server, Unreliable)
	void SetVector2DArrayUnreliable(AActor* Target, FName Name, const TArray<FVector2D>& Value);

	UFUNCTION(Server, Reliable)
	void SetVector2DArrayReliable(AActor* Target, FName Name, const TArray<FVector2D>& Value);

#pragma endregion

#pragma region LinearColorArray

protected:
	UFUNCTION()
	void SetLinearColorArray(AActor* Target, FName Name, const TArray<FLinearColor>& Value);

public:
	UFUNCTION(Server, Unreliable)
	void SetLinearColorArrayUnreliable(AActor* Target, FName Name, const TArray<FLinearColor>& Value);

	UFUNCTION(Server, Reliable)
	void SetLinearColorArrayReliable(AActor* Target, FName Name, const TArray<FLinearColor>& Value);

#pragma endregion

#pragma region ActorObjectReferenceArray

protected:
	UFUNCTION()
	void SetActorObjectReferenceArray(AActor* Target, FName Name, const TArray<AActor*>& Value);

public:
	UFUNCTION(Server, Unreliable)
	void SetActorObjectReferenceArrayUnreliable(AActor* Target, FName Name, const TArray<AActor*>& Value);

	UFUNCTION(Server, Reliable)
	void SetActorObjectReferenceArrayReliable(AActor* Target, FName Name, const TArray<AActor*>& Value);

#pragma endregion

#pragma region ActorClassReferenceArray

protected:
	UFUNCTION()
	void SetActorClassReferenceArray(AActor* Target, FName Name, const TArray<TSubclassOf<AActor>>& Value);

public:
	UFUNCTION(Server, Unreliable)
	void SetActorClassReferenceArrayUnreliable(AActor* Target, FName Name, const TArray<TSubclassOf<AActor>>& Value);

	UFUNCTION(Server, Reliable)
	void SetActorClassReferenceArrayReliable(AActor* Target, FName Name, const TArray<TSubclassOf<AActor>>& Value);

#pragma endregion

#pragma region ObjectReferenceArray

protected:
	UFUNCTION()
	void SetObjectReferenceArray(AActor* Target, FName Name, const TArray<UObject*>& Value);

public:
	UFUNCTION(Server, Unreliable)
	void SetObjectReferenceArrayUnreliable(AActor* Target, FName Name, const TArray<UObject*>& Value);

	UFUNCTION(Server, Reliable)
	void SetObjectReferenceArrayReliable(AActor* Target, FName Name, const TArray<UObject*>& Value);

#pragma endregion

#pragma region ObjectClassReferenceArray

protected:
	UFUNCTION()
	void SetObjectClassReferenceArray(AActor* Target, FName Name, const TArray<TSubclassOf<UObject>>& Value);

public:
	UFUNCTION(Server, Unreliable)
	void SetObjectClassReferenceArrayUnreliable(AActor* Target, FName Name, const TArray<TSubclassOf<UObject>>& Value);

	UFUNCTION(Server, Reliable)
	void SetObjectClassReferenceArrayReliable(AActor* Target, FName Name, const TArray<TSubclassOf<UObject>>& Value);

#pragma endregion

#pragma region ActorComponentObjectReferenceArray

protected:
	UFUNCTION()
	void SetActorComponentObjectReferenceArray(AActor* Target, FName Name, const TArray<UActorComponent*>& Value);

public:
	UFUNCTION(Server, Unreliable)
	void SetActorComponentObjectReferenceArrayUnreliable(AActor* Target, FName Name, const TArray<UActorComponent*>& Value);

	UFUNCTION(Server, Reliable)
	void SetActorComponentObjectReferenceArrayReliable(AActor* Target, FName Name, const TArray<UActorComponent*>& Value);

#pragma endregion

#pragma region ActorComponentClassReferenceArray

protected:
	UFUNCTION()
	void SetActorComponentClassReferenceArray(AActor* Target, FName Name, const TArray<TSubclassOf<UActorComponent>>& Value);

public:
	UFUNCTION(Server, Unreliable)
	void SetActorComponentClassReferenceArrayUnreliable(AActor* Target, FName Name, const TArray<TSubclassOf<UActorComponent>>& Value);

	UFUNCTION(Server, Reliable)
	void SetActorComponentClassReferenceArrayReliable(AActor* Target, FName Name, const TArray<TSubclassOf<UActorComponent>>& Value);

#pragma endregion

#pragma region Texture2DReferenceArray

protected:
	UFUNCTION()
	void SetTexture2DReferenceArray(AActor* Target, FName Name, const TArray<UTexture2D*>& Value);

public:
	UFUNCTION(Server, Unreliable)
	void SetTexture2DReferenceArrayUnreliable(AActor* Target, FName Name, const TArray<UTexture2D*>& Value);

	UFUNCTION(Server, Reliable)
	void SetTexture2DReferenceArrayReliable(AActor* Target, FName Name, const TArray<UTexture2D*>& Value);

#pragma endregion

#pragma region MaterialReferenceArray

protected:
	UFUNCTION()
	void SetMaterialReferenceArray(AActor* Target, FName Name, const TArray<UMaterialInterface*>& Value);

public:
	UFUNCTION(Server, Unreliable)
	void SetMaterialReferenceArrayUnreliable(AActor* Target, FName Name, const TArray<UMaterialInterface*>& Value);

	UFUNCTION(Server, Reliable)
	void SetMaterialReferenceArrayReliable(AActor* Target, FName Name, const TArray<UMaterialInterface*>& Value);

#pragma endregion

#pragma region StaticMeshReferenceArray

protected:
	UFUNCTION()
	void SetStaticMeshReferenceArray(AActor* Target, FName Name, const TArray<UStaticMesh*>& Value);

public:
	UFUNCTION(Server, Unreliable)
	void SetStaticMeshReferenceArrayUnreliable(AActor* Target, FName Name, const TArray<UStaticMesh*>& Value);

	UFUNCTION(Server, Reliable)
	void SetStaticMeshReferenceArrayReliable(AActor* Target, FName Name, const TArray<UStaticMesh*>& Value);

#pragma endregion

#pragma region SkeletalMeshReferenceArray

protected:
	UFUNCTION()
	void SetSkeletalMeshReferenceArray(AActor* Target, FName Name, const TArray<USkeletalMesh*>& Value);

public:
	UFUNCTION(Server, Unreliable)
	void SetSkeletalMeshReferenceArrayUnreliable(AActor* Target, FName Name, const TArray<USkeletalMesh*>& Value);

	UFUNCTION(Server, Reliable)
	void SetSkeletalMeshReferenceArrayReliable(AActor* Target, FName Name, const TArray<USkeletalMesh*>& Value);

#pragma endregion

#pragma region SoundReferenceArray

protected:
	UFUNCTION()
	void SetSoundReferenceArray(AActor* Target, FName Name, const TArray<USoundBase*>& Value);

public:
	UFUNCTION(Server, Unreliable)
	void SetSoundReferenceArrayUnreliable(AActor* Target, FName Name, const TArray<USoundBase*>& Value);

	UFUNCTION(Server, Reliable)
	void SetSoundReferenceArrayReliable(AActor* Target, FName Name, const TArray<USoundBase*>& Value);

#pragma endregion

#pragma region NiagaraSystemReferenceArray

protected:
	UFUNCTION()
	void SetNiagaraSystemReferenceArray(AActor* Target, FName Name, const TArray<UNiagaraSystem*>& Value);

public:
	UFUNCTION(Server, Unreliable)
	void SetNiagaraSystemReferenceArrayUnreliable(AActor* Target, FName Name, const TArray<UNiagaraSystem*>& Value);

	UFUNCTION(Server, Reliable)
	void SetNiagaraSystemReferenceArrayReliable(AActor* Target, FName Name, const TArray<UNiagaraSystem*>& Value);

#pragma endregion

#pragma endregion

#pragma endregion

#pragma region Properties - Clear

#pragma region Single Properties

#pragma region Bool

protected:
	UFUNCTION()
	void ClearBool(AActor* Target, FName Name);

public:
	UFUNCTION(Server, Unreliable)
	void ClearBoolUnreliable(AActor* Target, FName Name);

	UFUNCTION(Server, Reliable)
	void ClearBoolReliable(AActor* Target, FName Name);

#pragma endregion

#pragma region Byte

protected:
	UFUNCTION()
	void ClearByte(AActor* Target, FName Name);

public:
	UFUNCTION(Server, Unreliable)
	void ClearByteUnreliable(AActor* Target, FName Name);

	UFUNCTION(Server, Reliable)
	void ClearByteReliable(AActor* Target, FName Name);

#pragma endregion

#pragma region Integer

protected:
	UFUNCTION()
	void ClearInteger(AActor* Target, FName Name);

public:
	UFUNCTION(Server, Unreliable)
	void ClearIntegerUnreliable(AActor* Target, FName Name);

	UFUNCTION(Server, Reliable)
	void ClearIntegerReliable(AActor* Target, FName Name);

#pragma endregion

#pragma region Integer64

protected:
	UFUNCTION()
	void ClearInteger64(AActor* Target, FName Name);

public:
	UFUNCTION(Server, Unreliable)
	void ClearInteger64Unreliable(AActor* Target, FName Name);

	UFUNCTION(Server, Reliable)
	void ClearInteger64Reliable(AActor* Target, FName Name);

#pragma endregion

#pragma region Float

protected:
	UFUNCTION()
	void ClearFloat(AActor* Target, FName Name);

public:
	UFUNCTION(Server, Unreliable)
	void ClearFloatUnreliable(AActor* Target, FName Name);

	UFUNCTION(Server, Reliable)
	void ClearFloatReliable(AActor* Target, FName Name);

#pragma endregion

#pragma region String

protected:
	UFUNCTION()
	void ClearString(AActor* Target, FName Name);

public:
	UFUNCTION(Server, Unreliable)
	void ClearStringUnreliable(AActor* Target, FName Name);

	UFUNCTION(Server, Reliable)
	void ClearStringReliable(AActor* Target, FName Name);

#pragma endregion

#pragma region Vector

protected:
	UFUNCTION()
	void ClearVector(AActor* Target, FName Name);

public:
	UFUNCTION(Server, Unreliable)
	void ClearVectorUnreliable(AActor* Target, FName Name);

	UFUNCTION(Server, Reliable)
	void ClearVectorReliable(AActor* Target, FName Name);

#pragma endregion

#pragma region Rotator

protected:
	UFUNCTION()
	void ClearRotator(AActor* Target, FName Name);

public:
	UFUNCTION(Server, Unreliable)
	void ClearRotatorUnreliable(AActor* Target, FName Name);

	UFUNCTION(Server, Reliable)
	void ClearRotatorReliable(AActor* Target, FName Name);

#pragma endregion

#pragma region Transform

protected:
	UFUNCTION()
	void ClearTransform(AActor* Target, FName Name);

public:
	UFUNCTION(Server, Unreliable)
	void ClearTransformUnreliable(AActor* Target, FName Name);

	UFUNCTION(Server, Reliable)
	void ClearTransformReliable(AActor* Target, FName Name);

#pragma endregion

#pragma region Vector2D

protected:
	UFUNCTION()
	void ClearVector2D(AActor* Target, FName Name);

public:
	UFUNCTION(Server, Unreliable)
	void ClearVector2DUnreliable(AActor* Target, FName Name);

	UFUNCTION(Server, Reliable)
	void ClearVector2DReliable(AActor* Target, FName Name);

#pragma endregion

#pragma region LinearColor

protected:
	UFUNCTION()
	void ClearLinearColor(AActor* Target, FName Name);

public:
	UFUNCTION(Server, Unreliable)
	void ClearLinearColorUnreliable(AActor* Target, FName Name);

	UFUNCTION(Server, Reliable)
	void ClearLinearColorReliable(AActor* Target, FName Name);

#pragma endregion

#pragma region ActorObjectReference

protected:
	UFUNCTION()
	void ClearActorObjectReference(AActor* Target, FName Name);

public:
	UFUNCTION(Server, Unreliable)
	void ClearActorObjectReferenceUnreliable(AActor* Target, FName Name);

	UFUNCTION(Server, Reliable)
	void ClearActorObjectReferenceReliable(AActor* Target, FName Name);

#pragma endregion

#pragma region ActorClassReference

protected:
	UFUNCTION()
	void ClearActorClassReference(AActor* Target, FName Name);

public:
	UFUNCTION(Server, Unreliable)
	void ClearActorClassReferenceUnreliable(AActor* Target, FName Name);

	UFUNCTION(Server, Reliable)
	void ClearActorClassReferenceReliable(AActor* Target, FName Name);

#pragma endregion

#pragma region ObjectReference

protected:
	UFUNCTION()
	void ClearObjectReference(AActor* Target, FName Name);

public:
	UFUNCTION(Server, Unreliable)
	void ClearObjectReferenceUnreliable(AActor* Target, FName Name);

	UFUNCTION(Server, Reliable)
	void ClearObjectReferenceReliable(AActor* Target, FName Name);

#pragma endregion

#pragma region ObjectClassReference

protected:
	UFUNCTION()
	void ClearObjectClassReference(AActor* Target, FName Name);

public:
	UFUNCTION(Server, Unreliable)
	void ClearObjectClassReferenceUnreliable(AActor* Target, FName Name);

	UFUNCTION(Server, Reliable)
	void ClearObjectClassReferenceReliable(AActor* Target, FName Name);

#pragma endregion

#pragma region ActorComponentObjectReference

protected:
	UFUNCTION()
	void ClearActorComponentObjectReference(AActor* Target, FName Name);

public:
	UFUNCTION(Server, Unreliable)
	void ClearActorComponentObjectReferenceUnreliable(AActor* Target, FName Name);

	UFUNCTION(Server, Reliable)
	void ClearActorComponentObjectReferenceReliable(AActor* Target, FName Name);

#pragma endregion

#pragma region ActorComponentClassReference

protected:
	UFUNCTION()
	void ClearActorComponentClassReference(AActor* Target, FName Name);

public:
	UFUNCTION(Server, Unreliable)
	void ClearActorComponentClassReferenceUnreliable(AActor* Target, FName Name);

	UFUNCTION(Server, Reliable)
	void ClearActorComponentClassReferenceReliable(AActor* Target, FName Name);

#pragma endregion

#pragma region Texture2D

protected:
	UFUNCTION()
	void ClearTexture2DReference(AActor* Target, FName Name);

public:
	UFUNCTION(Server, Unreliable)
	void ClearTexture2DReferenceUnreliable(AActor* Target, FName Name);

	UFUNCTION(Server, Reliable)
	void ClearTexture2DReferenceReliable(AActor* Target, FName Name);

#pragma endregion

#pragma region Material

protected:
	UFUNCTION()
	void ClearMaterialReference(AActor* Target, FName Name);

public:
	UFUNCTION(Server, Unreliable)
	void ClearMaterialReferenceUnreliable(AActor* Target, FName Name);

	UFUNCTION(Server, Reliable)
	void ClearMaterialReferenceReliable(AActor* Target, FName Name);

#pragma endregion

#pragma region StaticMesh

protected:
	UFUNCTION()
	void ClearStaticMeshReference(AActor* Target, FName Name);

public:
	UFUNCTION(Server, Unreliable)
	void ClearStaticMeshReferenceUnreliable(AActor* Target, FName Name);

	UFUNCTION(Server, Reliable)
	void ClearStaticMeshReferenceReliable(AActor* Target, FName Name);

#pragma endregion

#pragma region SkeletalMesh

protected:
	UFUNCTION()
	void ClearSkeletalMeshReference(AActor* Target, FName Name);

public:
	UFUNCTION(Server, Unreliable)
	void ClearSkeletalMeshReferenceUnreliable(AActor* Target, FName Name);

	UFUNCTION(Server, Reliable)
	void ClearSkeletalMeshReferenceReliable(AActor* Target, FName Name);

#pragma endregion

#pragma region Sound

protected:
	UFUNCTION()
	void ClearSoundReference(AActor* Target, FName Name);

public:
	UFUNCTION(Server, Unreliable)
	void ClearSoundReferenceUnreliable(AActor* Target, FName Name);

	UFUNCTION(Server, Reliable)
	void ClearSoundReferenceReliable(AActor* Target, FName Name);

#pragma endregion

#pragma region NiagaraSystem

protected:
	UFUNCTION()
	void ClearNiagaraSystemReference(AActor* Target, FName Name);

public:
	UFUNCTION(Server, Unreliable)
	void ClearNiagaraSystemReferenceUnreliable(AActor* Target, FName Name);

	UFUNCTION(Server, Reliable)
	void ClearNiagaraSystemReferenceReliable(AActor* Target, FName Name);

#pragma endregion

#pragma endregion

#pragma region Array Properties

#pragma region BoolArray

protected:
	UFUNCTION()
	void ClearBoolArray(AActor* Target, FName Name);

public:
	UFUNCTION(Server, Unreliable)
	void ClearBoolArrayUnreliable(AActor* Target, FName Name);

	UFUNCTION(Server, Reliable)
	void ClearBoolArrayReliable(AActor* Target, FName Name);

#pragma endregion

#pragma region ByteArray

protected:
	UFUNCTION()
	void ClearByteArray(AActor* Target, FName Name);

public:
	UFUNCTION(Server, Unreliable)
	void ClearByteArrayUnreliable(AActor* Target, FName Name);

	UFUNCTION(Server, Reliable)
	void ClearByteArrayReliable(AActor* Target, FName Name);

#pragma endregion

#pragma region IntegerArray

protected:
	UFUNCTION()
	void ClearIntegerArray(AActor* Target, FName Name);

public:
	UFUNCTION(Server, Unreliable)
	void ClearIntegerArrayUnreliable(AActor* Target, FName Name);

	UFUNCTION(Server, Reliable)
	void ClearIntegerArrayReliable(AActor* Target, FName Name);

#pragma endregion

#pragma region Integer64Array

protected:
	UFUNCTION()
	void ClearInteger64Array(AActor* Target, FName Name);

public:
	UFUNCTION(Server, Unreliable)
	void ClearInteger64ArrayUnreliable(AActor* Target, FName Name);

	UFUNCTION(Server, Reliable)
	void ClearInteger64ArrayReliable(AActor* Target, FName Name);

#pragma endregion

#pragma region FloatArray

protected:
	UFUNCTION()
	void ClearFloatArray(AActor* Target, FName Name);

public:
	UFUNCTION(Server, Unreliable)
	void ClearFloatArrayUnreliable(AActor* Target, FName Name);

	UFUNCTION(Server, Reliable)
	void ClearFloatArrayReliable(AActor* Target, FName Name);

#pragma endregion

#pragma region StringArray

protected:
	UFUNCTION()
	void ClearStringArray(AActor* Target, FName Name);

public:
	UFUNCTION(Server, Unreliable)
	void ClearStringArrayUnreliable(AActor* Target, FName Name);

	UFUNCTION(Server, Reliable)
	void ClearStringArrayReliable(AActor* Target, FName Name);

#pragma endregion

#pragma region VectorArray

protected:
	UFUNCTION()
	void ClearVectorArray(AActor* Target, FName Name);

public:
	UFUNCTION(Server, Unreliable)
	void ClearVectorArrayUnreliable(AActor* Target, FName Name);

	UFUNCTION(Server, Reliable)
	void ClearVectorArrayReliable(AActor* Target, FName Name);

#pragma endregion

#pragma region RotatorArray

protected:
	UFUNCTION()
	void ClearRotatorArray(AActor* Target, FName Name);

public:
	UFUNCTION(Server, Unreliable)
	void ClearRotatorArrayUnreliable(AActor* Target, FName Name);

	UFUNCTION(Server, Reliable)
	void ClearRotatorArrayReliable(AActor* Target, FName Name);

#pragma endregion

#pragma region TransformArray

protected:
	UFUNCTION()
	void ClearTransformArray(AActor* Target, FName Name);

public:
	UFUNCTION(Server, Unreliable)
	void ClearTransformArrayUnreliable(AActor* Target, FName Name);

	UFUNCTION(Server, Reliable)
	void ClearTransformArrayReliable(AActor* Target, FName Name);

#pragma endregion

#pragma region Vector2DArray

protected:
	UFUNCTION()
	void ClearVector2DArray(AActor* Target, FName Name);

public:
	UFUNCTION(Server, Unreliable)
	void ClearVector2DArrayUnreliable(AActor* Target, FName Name);

	UFUNCTION(Server, Reliable)
	void ClearVector2DArrayReliable(AActor* Target, FName Name);

#pragma endregion

#pragma region LinearColorArray

protected:
	UFUNCTION()
	void ClearLinearColorArray(AActor* Target, FName Name);

public:
	UFUNCTION(Server, Unreliable)
	void ClearLinearColorArrayUnreliable(AActor* Target, FName Name);

	UFUNCTION(Server, Reliable)
	void ClearLinearColorArrayReliable(AActor* Target, FName Name);

#pragma endregion

#pragma region ActorObjectReferenceArray

protected:
	UFUNCTION()
	void ClearActorObjectReferenceArray(AActor* Target, FName Name);

public:
	UFUNCTION(Server, Unreliable)
	void ClearActorObjectReferenceArrayUnreliable(AActor* Target, FName Name);

	UFUNCTION(Server, Reliable)
	void ClearActorObjectReferenceArrayReliable(AActor* Target, FName Name);

#pragma endregion

#pragma region ActorClassReferenceArray

protected:
	UFUNCTION()
	void ClearActorClassReferenceArray(AActor* Target, FName Name);

public:
	UFUNCTION(Server, Unreliable)
	void ClearActorClassReferenceArrayUnreliable(AActor* Target, FName Name);

	UFUNCTION(Server, Reliable)
	void ClearActorClassReferenceArrayReliable(AActor* Target, FName Name);

#pragma endregion

#pragma region ObjectReferenceArray

protected:
	UFUNCTION()
	void ClearObjectReferenceArray(AActor* Target, FName Name);

public:
	UFUNCTION(Server, Unreliable)
	void ClearObjectReferenceArrayUnreliable(AActor* Target, FName Name);

	UFUNCTION(Server, Reliable)
	void ClearObjectReferenceArrayReliable(AActor* Target, FName Name);

#pragma endregion

#pragma region ObjectClassReferenceArray

protected:
	UFUNCTION()
	void ClearObjectClassReferenceArray(AActor* Target, FName Name);

public:
	UFUNCTION(Server, Unreliable)
	void ClearObjectClassReferenceArrayUnreliable(AActor* Target, FName Name);

	UFUNCTION(Server, Reliable)
	void ClearObjectClassReferenceArrayReliable(AActor* Target, FName Name);

#pragma endregion

#pragma region ActorComponentObjectReferenceArray

protected:
	UFUNCTION()
	void ClearActorComponentObjectReferenceArray(AActor* Target, FName Name);

public:
	UFUNCTION(Server, Unreliable)
	void ClearActorComponentObjectReferenceArrayUnreliable(AActor* Target, FName Name);

	UFUNCTION(Server, Reliable)
	void ClearActorComponentObjectReferenceArrayReliable(AActor* Target, FName Name);

#pragma endregion

#pragma region ActorComponentClassReferenceArray

protected:
	UFUNCTION()
	void ClearActorComponentClassReferenceArray(AActor* Target, FName Name);

public:
	UFUNCTION(Server, Unreliable)
	void ClearActorComponentClassReferenceArrayUnreliable(AActor* Target, FName Name);

	UFUNCTION(Server, Reliable)
	void ClearActorComponentClassReferenceArrayReliable(AActor* Target, FName Name);

#pragma endregion

#pragma region Texture2DArray

protected:
	UFUNCTION()
	void ClearTexture2DReferenceArray(AActor* Target, FName Name);

public:
	UFUNCTION(Server, Unreliable)
	void ClearTexture2DReferenceArrayUnreliable(AActor* Target, FName Name);

	UFUNCTION(Server, Reliable)
	void ClearTexture2DReferenceArrayReliable(AActor* Target, FName Name);

#pragma endregion

#pragma region MaterialArray

protected:
	UFUNCTION()
	void ClearMaterialReferenceArray(AActor* Target, FName Name);

public:
	UFUNCTION(Server, Unreliable)
	void ClearMaterialReferenceArrayUnreliable(AActor* Target, FName Name);

	UFUNCTION(Server, Reliable)
	void ClearMaterialReferenceArrayReliable(AActor* Target, FName Name);

#pragma endregion

#pragma region StaticMeshArray

protected:
	UFUNCTION()
	void ClearStaticMeshReferenceArray(AActor* Target, FName Name);

public:
	UFUNCTION(Server, Unreliable)
	void ClearStaticMeshReferenceArrayUnreliable(AActor* Target, FName Name);

	UFUNCTION(Server, Reliable)
	void ClearStaticMeshReferenceArrayReliable(AActor* Target, FName Name);

#pragma endregion

#pragma region SkeletalMeshArray

protected:
	UFUNCTION()
	void ClearSkeletalMeshReferenceArray(AActor* Target, FName Name);

public:
	UFUNCTION(Server, Unreliable)
	void ClearSkeletalMeshReferenceArrayUnreliable(AActor* Target, FName Name);

	UFUNCTION(Server, Reliable)
	void ClearSkeletalMeshReferenceArrayReliable(AActor* Target, FName Name);

#pragma endregion

#pragma region SoundArray

protected:
	UFUNCTION()
	void ClearSoundReferenceArray(AActor* Target, FName Name);

public:
	UFUNCTION(Server, Unreliable)
	void ClearSoundReferenceArrayUnreliable(AActor* Target, FName Name);

	UFUNCTION(Server, Reliable)
	void ClearSoundReferenceArrayReliable(AActor* Target, FName Name);

#pragma endregion

#pragma region NiagaraSystemArray

protected:
	UFUNCTION()
	void ClearNiagaraSystemReferenceArray(AActor* Target, FName Name);

public:
	UFUNCTION(Server, Unreliable)
	void ClearNiagaraSystemReferenceArrayUnreliable(AActor* Target, FName Name);

	UFUNCTION(Server, Reliable)
	void ClearNiagaraSystemReferenceArrayReliable(AActor* Target, FName Name);

#pragma endregion

#pragma endregion

#pragma endregion

#pragma region Actions - Send

protected:
	UFUNCTION()
	void SendAction(AActor* Target, AActor* ActionSource, FName ActionName, const FPropertiesCollection& Payload);

public:
	UFUNCTION(Server, Unreliable)
	void SendActionUnreliable(AActor* Target, AActor* ActionSource, FName ActionName, const FPropertiesCollection& Payload);

	UFUNCTION(Server, Reliable)
	void SendActionReliable(AActor* Target, AActor* ActionSource, FName ActionName, const FPropertiesCollection& Payload);

protected:
	UFUNCTION()
	void SendCommonAction(AActor* Target, AActor* ActionSource, EGameplayInteropCommonActions Action, const FPropertiesCollection& Payload);

public:
	UFUNCTION(Server, Unreliable)
	void SendCommonActionUnreliable(AActor* Target, AActor* ActionSource, EGameplayInteropCommonActions Action, const FPropertiesCollection& Payload);

	UFUNCTION(Server, Reliable)
	void SendCommonActionReliable(AActor* Target, AActor* ActionSource, EGameplayInteropCommonActions Action, const FPropertiesCollection& Payload);

#pragma endregion
};