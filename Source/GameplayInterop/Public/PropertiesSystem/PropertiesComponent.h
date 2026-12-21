//	Copyright © 2027 Robin Hasenbach
//	SPDX-License-Identifier: Apache-2.0
//
//=============================================================================
//	PLUGIN:		GameplayInterop
//	MODULE:		GameplayInterop
//	FILE:		PropertiesComponent.h
//
//	DESCRIPTION:
//	Component providing Actors with runtime Properties,
//	allowing Property values to be stored, retrieved, modified, and replicated.
//=============================================================================

#pragma once

#include "CoreMinimal.h"
#include "Net/UnrealNetwork.h"
#include "Components/ActorComponent.h"
#include "GameplayInteropEnums.h"
#include "PropertiesStructs.h"
#include "PropertiesComponent.generated.h"

class UTexture2D;
class UMaterialInterface;
class UStaticMesh;
class USkeletalMesh;
class USoundBase;
class UNiagaraSystem;

#pragma region Delegates

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FPropertiesDelegateNoParams);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPropertiesDelegateBool, FName, Name, bool, NewValue, bool, OldValue, bool, Exists);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPropertiesDelegateBoolArray, FName, Name, TArray<bool>, NewValues, TArray<bool>, OldValues, bool, Exists);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPropertiesDelegateByte, FName, Name, uint8, NewValue, uint8, OldValue, bool, Exists);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPropertiesDelegateByteArray, FName, Name, TArray<uint8>, NewValues, TArray<uint8>, OldValues, bool, Exists);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPropertiesDelegateInteger, FName, Name, int32, NewValue, int32, OldValue, bool, Exists);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPropertiesDelegateIntegerArray, FName, Name, TArray<int32>, NewValues, TArray<int32>, OldValues, bool, Exists);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPropertiesDelegateInteger64, FName, Name, int64, NewValue, int64, OldValue, bool, Exists);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPropertiesDelegateInteger64Array, FName, Name, TArray<int64>, NewValues, TArray<int64>, OldValues, bool, Exists);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPropertiesDelegateFloat, FName, Name, double, NewValue, double, OldValue, bool, Exists);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPropertiesDelegateFloatArray, FName, Name, TArray<double>, NewValues, TArray<double>, OldValues, bool, Exists);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPropertiesDelegateString, FName, Name, FString, NewValue, FString, OldValue, bool, Exists);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPropertiesDelegateStringArray, FName, Name, TArray<FString>, NewValues, TArray<FString>, OldValues, bool, Exists);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPropertiesDelegateVector, FName, Name, FVector, NewValue, FVector, OldValue, bool, Exists);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPropertiesDelegateVectorArray, FName, Name, TArray<FVector>, NewValues, TArray<FVector>, OldValues, bool, Exists);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPropertiesDelegateRotator, FName, Name, FRotator, NewValue, FRotator, OldValue, bool, Exists);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPropertiesDelegateRotatorArray, FName, Name, TArray<FRotator>, NewValues, TArray<FRotator>, OldValues, bool, Exists);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPropertiesDelegateTransform, FName, Name, FTransform, NewValue, FTransform, OldValue, bool, Exists);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPropertiesDelegateTransformArray, FName, Name, TArray<FTransform>, NewValues, TArray<FTransform>, OldValues, bool, Exists);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPropertiesDelegateVector2D, FName, Name, FVector2D, NewValue, FVector2D, OldValue, bool, Exists);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPropertiesDelegateVector2DArray, FName, Name, TArray<FVector2D>, NewValues, TArray<FVector2D>, OldValues, bool, Exists);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPropertiesDelegateLinearColor, FName, Name, FLinearColor, NewValue, FLinearColor, OldValue, bool, Exists);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPropertiesDelegateLinearColorArray, FName, Name, TArray<FLinearColor>, NewValues, TArray<FLinearColor>, OldValues, bool, Exists);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPropertiesDelegateActorObjectReference, FName, Name, AActor*, NewValue, AActor*, OldValue, bool, Exists);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPropertiesDelegateActorObjectReferenceArray, FName, Name, TArray<AActor*>, NewValues, TArray<AActor*>, OldValues, bool, Exists);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPropertiesDelegateActorClassReference, FName, Name, TSubclassOf<AActor>, NewValue, TSubclassOf<AActor>, OldValue, bool, Exists);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPropertiesDelegateActorClassReferenceArray, FName, Name, TArray<TSubclassOf<AActor>>, NewValues, TArray<TSubclassOf<AActor>>, OldValues, bool, Exists);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPropertiesDelegateObjectReference, FName, Name, UObject*, NewValue, UObject*, OldValue, bool, Exists);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPropertiesDelegateObjectReferenceArray, FName, Name, TArray<UObject*>, NewValues, TArray<UObject*>, OldValues, bool, Exists);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPropertiesDelegateObjectClassReference, FName, Name, TSubclassOf<UObject>, NewValue, TSubclassOf<UObject>, OldValue, bool, Exists);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPropertiesDelegateObjectClassReferenceArray, FName, Name, TArray<TSubclassOf<UObject>>, NewValues, TArray<TSubclassOf<UObject>>, OldValues, bool, Exists);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPropertiesDelegateActorComponentObjectReference, FName, Name, UActorComponent*, NewValue, UActorComponent*, OldValue, bool, Exists);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPropertiesDelegateActorComponentObjectReferenceArray, FName, Name, TArray<UActorComponent*>, NewValues, TArray<UActorComponent*>, OldValues, bool, Exists);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPropertiesDelegateActorComponentClassReference, FName, Name, TSubclassOf<UActorComponent>, NewValue, TSubclassOf<UActorComponent>, OldValue, bool, Exists);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPropertiesDelegateActorComponentClassReferenceArray, FName, Name, TArray<TSubclassOf<UActorComponent>>, NewValues, TArray<TSubclassOf<UActorComponent>>, OldValues, bool, Exists);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPropertiesDelegateTexture2DReference, FName, Name, UTexture2D*, NewValue, UTexture2D*, OldValue, bool, Exists);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPropertiesDelegateTexture2DReferenceArray, FName, Name, TArray<UTexture2D*>, NewValues, TArray<UTexture2D*>, OldValues, bool, Exists);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPropertiesDelegateMaterialReference, FName, Name, UMaterialInterface*, NewValue, UMaterialInterface*, OldValue, bool, Exists);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPropertiesDelegateMaterialReferenceArray, FName, Name, TArray<UMaterialInterface*>, NewValues, TArray<UMaterialInterface*>, OldValues, bool, Exists);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPropertiesDelegateStaticMeshReference, FName, Name, UStaticMesh*, NewValue, UStaticMesh*, OldValue, bool, Exists);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPropertiesDelegateStaticMeshReferenceArray, FName, Name, TArray<UStaticMesh*>, NewValues, TArray<UStaticMesh*>, OldValues, bool, Exists);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPropertiesDelegateSkeletalMeshReference, FName, Name, USkeletalMesh*, NewValue, USkeletalMesh*, OldValue, bool, Exists);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPropertiesDelegateSkeletalMeshReferenceArray, FName, Name, TArray<USkeletalMesh*>, NewValues, TArray<USkeletalMesh*>, OldValues, bool, Exists);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPropertiesDelegateSoundReference, FName, Name, USoundBase*, NewValue, USoundBase*, OldValue, bool, Exists);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPropertiesDelegateSoundReferenceArray, FName, Name, TArray<USoundBase*>, NewValues, TArray<USoundBase*>, OldValues, bool, Exists);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPropertiesDelegateNiagaraSystemReference, FName, Name, UNiagaraSystem*, NewValue, UNiagaraSystem*, OldValue, bool, Exists);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPropertiesDelegateNiagaraSystemReferenceArray, FName, Name, TArray<UNiagaraSystem*>, NewValues, TArray<UNiagaraSystem*>, OldValues, bool, Exists);

#pragma endregion

UCLASS(BlueprintType, DisplayName = "Properties Component", ClassGroup = ("GameplayInterop"), meta = (BlueprintSpawnableComponent, Tooltip = "Component for modular storing of Properties!"))
class GAMEPLAYINTEROP_API UPropertiesComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPropertiesComponent();

	virtual void InitializeComponent() override;
	virtual void BeginPlay() override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

#pragma region Properties

	UPROPERTY(VisibleAnywhere, Replicated, Category = "GameplayInterop|Properties")
	TArray<FProperty_Bool> Properties_Bool;

	UPROPERTY(VisibleAnywhere, Replicated, Category = "GameplayInterop|Properties")
	TArray<FProperty_Byte> Properties_Byte;

	UPROPERTY(VisibleAnywhere, Replicated, Category = "GameplayInterop|Properties")
	TArray<FProperty_Integer> Properties_Integer;

	UPROPERTY(VisibleAnywhere, Replicated, Category = "GameplayInterop|Properties")
	TArray<FProperty_Integer64> Properties_Integer64;

	UPROPERTY(VisibleAnywhere, Replicated, Category = "GameplayInterop|Properties")
	TArray<FProperty_Float> Properties_Float;

	UPROPERTY(VisibleAnywhere, Replicated, Category = "GameplayInterop|Properties")
	TArray<FProperty_String> Properties_String;

	UPROPERTY(VisibleAnywhere, Replicated, Category = "GameplayInterop|Properties")
	TArray<FProperty_Vector> Properties_Vector;

	UPROPERTY(VisibleAnywhere, Replicated, Category = "GameplayInterop|Properties")
	TArray<FProperty_Rotator> Properties_Rotator;

	UPROPERTY(VisibleAnywhere, Replicated, Category = "GameplayInterop|Properties")
	TArray<FProperty_Transform> Properties_Transform;

	UPROPERTY(VisibleAnywhere, Replicated, Category = "GameplayInterop|Properties")
	TArray<FProperty_Vector2D> Properties_Vector2D;

	UPROPERTY(VisibleAnywhere, Replicated, Category = "GameplayInterop|Properties")
	TArray<FProperty_LinearColor> Properties_LinearColor;

	UPROPERTY(VisibleAnywhere, Replicated, Category = "GameplayInterop|Properties")
	TArray<FProperty_ActorObjectReference> Properties_ActorObjectReference;

	UPROPERTY(VisibleAnywhere, Replicated, Category = "GameplayInterop|Properties")
	TArray<FProperty_ActorClassReference> Properties_ActorClassReference;

	UPROPERTY(VisibleAnywhere, Replicated, Category = "GameplayInterop|Properties")
	TArray<FProperty_ObjectReference> Properties_ObjectReference;

	UPROPERTY(VisibleAnywhere, Replicated, Category = "GameplayInterop|Properties")
	TArray<FProperty_ObjectClassReference> Properties_ObjectClassReference;

	UPROPERTY(VisibleAnywhere, Replicated, Category = "GameplayInterop|Properties")
	TArray<FProperty_ActorComponentObjectReference> Properties_ActorComponentObjectReference;

	UPROPERTY(VisibleAnywhere, Replicated, Category = "GameplayInterop|Properties")
	TArray<FProperty_ActorComponentClassReference> Properties_ActorComponentClassReference;

	UPROPERTY(VisibleAnywhere, Replicated, Category = "GameplayInterop|Properties")
	TArray<FProperty_Texture2DReference> Properties_Texture2DReference;

	UPROPERTY(VisibleAnywhere, Replicated, Category = "GameplayInterop|Properties")
	TArray<FProperty_MaterialReference> Properties_MaterialReference;

	UPROPERTY(VisibleAnywhere, Replicated, Category = "GameplayInterop|Properties")
	TArray<FProperty_StaticMeshReference> Properties_StaticMeshReference;

	UPROPERTY(VisibleAnywhere, Replicated, Category = "GameplayInterop|Properties")
	TArray<FProperty_SkeletalMeshReference> Properties_SkeletalMeshReference;

	UPROPERTY(VisibleAnywhere, Replicated, Category = "GameplayInterop|Properties")
	TArray<FProperty_SoundReference> Properties_SoundReference;

	UPROPERTY(VisibleAnywhere, Replicated, Category = "GameplayInterop|Properties")
	TArray<FProperty_NiagaraSystemReference> Properties_NiagaraSystemReference;

#pragma endregion

public:
	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Properties|Events", meta = (DisplayName = "On Config Initialized (Server)"))
	FPropertiesDelegateNoParams OnConfigInitialized_Server;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Properties|Events", meta = (DisplayName = "On Config Initialized (Multicast)"))
	FPropertiesDelegateNoParams OnConfigInitialized_Multicast;

	UFUNCTION(NetMulticast, Reliable)
	void CallOnConfigInitializedMulticast();

	UFUNCTION()
	void HandleConfigInitializedOnServer();

	UFUNCTION(Category = "GameplayInterop|Properties")
	bool IsPropertyReadOnly(FName Name, EGameplayInteropDataType DataType, bool IsArray) const;

	UFUNCTION(Category = "GameplayInterop|Properties")
	bool HasAnyProperties() const;

	// Bool
	UFUNCTION()
	int32 GetBoolIndex(FName Name) const;
	UFUNCTION(Category = "GameplayInterop|Properties|Get|Single")
	void GetBool(FName Name, bool& Exists, bool& Value);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Set|Single")
	void SetBool(FName Name, bool Value);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Clear|Single")
	void ClearBool(FName Name);
	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Properties|Events")
	FPropertiesDelegateBool OnPropertySetOrClear_Bool;

	UFUNCTION()
	int32 GetBoolArrayIndex(FName Name) const;
	UFUNCTION(Category = "GameplayInterop|Properties|Get|Array")
	void GetBoolArray(FName Name, bool& Exists, TArray<bool>& Values);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Set|Array")
	void SetBoolArray(FName Name, const TArray<bool>& Values);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Clear|Array")
	void ClearBoolArray(FName Name);
	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Properties|Events")
	FPropertiesDelegateBoolArray OnPropertySetOrClear_BoolArray;
	// Byte
	UFUNCTION()
	int32 GetByteIndex(FName Name) const;
	UFUNCTION(Category = "GameplayInterop|Properties|Get|Single")
	void GetByte(FName Name, bool& Exists, uint8& Value);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Set|Single")
	void SetByte(FName Name, uint8 Value);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Clear|Single")
	void ClearByte(FName Name);
	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Properties|Events")
	FPropertiesDelegateByte OnPropertySetOrClear_Byte;

	UFUNCTION()
	int32 GetByteArrayIndex(FName Name) const;
	UFUNCTION(Category = "GameplayInterop|Properties|Get|Array")
	void GetByteArray(FName Name, bool& Exists, TArray<uint8>& Values);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Set|Array")
	void SetByteArray(FName Name, const TArray<uint8>& Values);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Clear|Array")
	void ClearByteArray(FName Name);
	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Properties|Events")
	FPropertiesDelegateByteArray OnPropertySetOrClear_ByteArray;
	// Integer
	UFUNCTION()
	int32 GetIntegerIndex(FName Name) const;
	UFUNCTION(Category = "GameplayInterop|Properties|Get|Single")
	void GetInteger(FName Name, bool& Exists, int32& Value);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Set|Single")
	void SetInteger(FName Name, int32 Value);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Clear|Single")
	void ClearInteger(FName Name);
	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Properties|Events")
	FPropertiesDelegateInteger OnPropertySetOrClear_Integer;

	UFUNCTION()
	int32 GetIntegerArrayIndex(FName Name) const;
	UFUNCTION(Category = "GameplayInterop|Properties|Get|Array")
	void GetIntegerArray(FName Name, bool& Exists, TArray<int32>& Values);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Set|Array")
	void SetIntegerArray(FName Name, const TArray<int32>& Values);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Clear|Array")
	void ClearIntegerArray(FName Name);
	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Properties|Events")
	FPropertiesDelegateIntegerArray OnPropertySetOrClear_IntegerArray;
	// Integer64
	UFUNCTION()
	int32 GetInteger64Index(FName Name) const;
	UFUNCTION(Category = "GameplayInterop|Properties|Get|Single")
	void GetInteger64(FName Name, bool& Exists, int64& Value);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Set|Single")
	void SetInteger64(FName Name, int64 Value);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Clear|Single")
	void ClearInteger64(FName Name);
	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Properties|Events")
	FPropertiesDelegateInteger64 OnPropertySetOrClear_Integer64;

	UFUNCTION()
	int32 GetInteger64ArrayIndex(FName Name) const;
	UFUNCTION(Category = "GameplayInterop|Properties|Get|Array")
	void GetInteger64Array(FName Name, bool& Exists, TArray<int64>& Values);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Set|Array")
	void SetInteger64Array(FName Name, const TArray<int64>& Values);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Clear|Array")
	void ClearInteger64Array(FName Name);
	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Properties|Events")
	FPropertiesDelegateInteger64Array OnPropertySetOrClear_Integer64Array;
	// Float
	UFUNCTION()
	int32 GetFloatIndex(FName Name) const;
	UFUNCTION(Category = "GameplayInterop|Properties|Get|Single")
	void GetFloat(FName Name, bool& Exists, double& Value);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Set|Single")
	void SetFloat(FName Name, double Value);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Clear|Single")
	void ClearFloat(FName Name);
	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Properties|Events")
	FPropertiesDelegateFloat OnPropertySetOrClear_Float;

	UFUNCTION()
	int32 GetFloatArrayIndex(FName Name) const;
	UFUNCTION(Category = "GameplayInterop|Properties|Get|Array")
	void GetFloatArray(FName Name, bool& Exists, TArray<double>& Values);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Set|Array")
	void SetFloatArray(FName Name, const TArray<double>& Values);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Clear|Array")
	void ClearFloatArray(FName Name);
	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Properties|Events")
	FPropertiesDelegateFloatArray OnPropertySetOrClear_FloatArray;
	// String
	UFUNCTION()
	int32 GetStringIndex(FName Name) const;
	UFUNCTION(Category = "GameplayInterop|Properties|Get|Single")
	void GetString(FName Name, bool& Exists, FString& Value);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Set|Single")
	void SetString(FName Name, const FString& Value);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Clear|Single")
	void ClearString(FName Name);
	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Properties|Events")
	FPropertiesDelegateString OnPropertySetOrClear_String;

	UFUNCTION()
	int32 GetStringArrayIndex(FName Name) const;
	UFUNCTION(Category = "GameplayInterop|Properties|Get|Array")
	void GetStringArray(FName Name, bool& Exists, TArray<FString>& Values);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Set|Array")
	void SetStringArray(FName Name, const TArray<FString>& Values);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Clear|Array")
	void ClearStringArray(FName Name);
	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Properties|Events")
	FPropertiesDelegateStringArray OnPropertySetOrClear_StringArray;
	// Vector
	UFUNCTION()
	int32 GetVectorIndex(FName Name) const;
	UFUNCTION(Category = "GameplayInterop|Properties|Get|Single")
	void GetVector(FName Name, bool& Exists, FVector& Value);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Set|Single")
	void SetVector(FName Name, FVector Value);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Clear|Single")
	void ClearVector(FName Name);
	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Properties|Events")
	FPropertiesDelegateVector OnPropertySetOrClear_Vector;

	UFUNCTION()
	int32 GetVectorArrayIndex(FName Name) const;
	UFUNCTION(Category = "GameplayInterop|Properties|Get|Array")
	void GetVectorArray(FName Name, bool& Exists, TArray<FVector>& Values);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Set|Array")
	void SetVectorArray(FName Name, const TArray<FVector>& Values);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Clear|Array")
	void ClearVectorArray(FName Name);
	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Properties|Events")
	FPropertiesDelegateVectorArray OnPropertySetOrClear_VectorArray;
	// Rotator
	UFUNCTION()
	int32 GetRotatorIndex(FName Name) const;
	UFUNCTION(Category = "GameplayInterop|Properties|Get|Single")
	void GetRotator(FName Name, bool& Exists, FRotator& Value);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Set|Single")
	void SetRotator(FName Name, FRotator Value);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Clear|Single")
	void ClearRotator(FName Name);
	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Properties|Events")
	FPropertiesDelegateRotator OnPropertySetOrClear_Rotator;

	UFUNCTION()
	int32 GetRotatorArrayIndex(FName Name) const;
	UFUNCTION(Category = "GameplayInterop|Properties|Get|Array")
	void GetRotatorArray(FName Name, bool& Exists, TArray<FRotator>& Values);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Set|Array")
	void SetRotatorArray(FName Name, const TArray<FRotator>& Values);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Clear|Array")
	void ClearRotatorArray(FName Name);
	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Properties|Events")
	FPropertiesDelegateRotatorArray OnPropertySetOrClear_RotatorArray;
	// Transform
	UFUNCTION()
	int32 GetTransformIndex(FName Name) const;
	UFUNCTION(Category = "GameplayInterop|Properties|Get|Single")
	void GetTransform(FName Name, bool& Exists, FTransform& Value);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Set|Single")
	void SetTransform(FName Name, FTransform Value);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Clear|Single")
	void ClearTransform(FName Name);
	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Properties|Events")
	FPropertiesDelegateTransform OnPropertySetOrClear_Transform;

	UFUNCTION()
	int32 GetTransformArrayIndex(FName Name) const;
	UFUNCTION(Category = "GameplayInterop|Properties|Get|Array")
	void GetTransformArray(FName Name, bool& Exists, TArray<FTransform>& Values);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Set|Array")
	void SetTransformArray(FName Name, const TArray<FTransform>& Values);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Clear|Array")
	void ClearTransformArray(FName Name);
	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Properties|Events")
	FPropertiesDelegateTransformArray OnPropertySetOrClear_TransformArray;
	// Vector2D
	UFUNCTION()
	int32 GetVector2DIndex(FName Name) const;
	UFUNCTION(Category = "GameplayInterop|Properties|Get|Single")
	void GetVector2D(FName Name, bool& Exists, FVector2D& Value);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Set|Single")
	void SetVector2D(FName Name, FVector2D Value);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Clear|Single")
	void ClearVector2D(FName Name);
	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Properties|Events")
	FPropertiesDelegateVector2D OnPropertySetOrClear_Vector2D;

	UFUNCTION()
	int32 GetVector2DArrayIndex(FName Name) const;
	UFUNCTION(Category = "GameplayInterop|Properties|Get|Array")
	void GetVector2DArray(FName Name, bool& Exists, TArray<FVector2D>& Values);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Set|Array")
	void SetVector2DArray(FName Name, const TArray<FVector2D>& Values);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Clear|Array")
	void ClearVector2DArray(FName Name);
	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Properties|Events")
	FPropertiesDelegateVector2DArray OnPropertySetOrClear_Vector2DArray;
	// LinearColor
	UFUNCTION()
	int32 GetLinearColorIndex(FName Name) const;
	UFUNCTION(Category = "GameplayInterop|Properties|Get|Single")
	void GetLinearColor(FName Name, bool& Exists, FLinearColor& Value);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Set|Single")
	void SetLinearColor(FName Name, FLinearColor Value);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Clear|Single")
	void ClearLinearColor(FName Name);
	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Properties|Events")
	FPropertiesDelegateLinearColor OnPropertySetOrClear_LinearColor;

	UFUNCTION()
	int32 GetLinearColorArrayIndex(FName Name) const;
	UFUNCTION(Category = "GameplayInterop|Properties|Get|Array")
	void GetLinearColorArray(FName Name, bool& Exists, TArray<FLinearColor>& Values);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Set|Array")
	void SetLinearColorArray(FName Name, const TArray<FLinearColor>& Values);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Clear|Array")
	void ClearLinearColorArray(FName Name);
	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Properties|Events")
	FPropertiesDelegateLinearColorArray OnPropertySetOrClear_LinearColorArray;
	// ActorObjectReference
	UFUNCTION()
	int32 GetActorObjectReferenceIndex(FName Name) const;
	UFUNCTION(Category = "GameplayInterop|Properties|Get|Single")
	AActor* GetActorObjectReference(FName Name, bool& Exists);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Set|Single")
	void SetActorObjectReference(FName Name, AActor* Value);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Clear|Single")
	void ClearActorObjectReference(FName Name);
	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Properties|Events")
	FPropertiesDelegateActorObjectReference OnPropertySetOrClear_ActorObjectReference;

	UFUNCTION()
	int32 GetActorObjectReferenceArrayIndex(FName Name) const;
	UFUNCTION(Category = "GameplayInterop|Properties|Get|Array")
	void GetActorObjectReferenceArray(FName Name, bool& Exists, TArray<AActor*>& Values);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Set|Array")
	void SetActorObjectReferenceArray(FName Name, const TArray<AActor*>& Values);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Clear|Array")
	void ClearActorObjectReferenceArray(FName Name);
	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Properties|Events")
	FPropertiesDelegateActorObjectReferenceArray OnPropertySetOrClear_ActorObjectReferenceArray;
	// ActorClassReference
	UFUNCTION()
	int32 GetActorClassReferenceIndex(FName Name) const;
	UFUNCTION(Category = "GameplayInterop|Properties|Get|Single")
	TSubclassOf<AActor> GetActorClassReference(FName Name, bool& Exists);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Set|Single")
	void SetActorClassReference(FName Name, TSubclassOf<AActor> Value);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Clear|Single")
	void ClearActorClassReference(FName Name);
	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Properties|Events")
	FPropertiesDelegateActorClassReference OnPropertySetOrClear_ActorClassReference;

	UFUNCTION()
	int32 GetActorClassReferenceArrayIndex(FName Name) const;
	UFUNCTION(Category = "GameplayInterop|Properties|Get|Array")
	void GetActorClassReferenceArray(FName Name, bool& Exists, TArray<TSubclassOf<AActor>>& Values);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Set|Array")
	void SetActorClassReferenceArray(FName Name, const TArray<TSubclassOf<AActor>>& Values);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Clear|Array")
	void ClearActorClassReferenceArray(FName Name);
	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Properties|Events")
	FPropertiesDelegateActorClassReferenceArray OnPropertySetOrClear_ActorClassReferenceArray;
	// ObjectReference
	UFUNCTION()
	int32 GetObjectReferenceIndex(FName Name) const;
	UFUNCTION(Category = "GameplayInterop|Properties|Get|Single")
	UObject* GetObjectReference(FName Name, bool& Exists);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Set|Single")
	void SetObjectReference(FName Name, UObject* Value);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Clear|Single")
	void ClearObjectReference(FName Name);
	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Properties|Events")
	FPropertiesDelegateObjectReference OnPropertySetOrClear_ObjectReference;

	UFUNCTION()
	int32 GetObjectReferenceArrayIndex(FName Name) const;
	UFUNCTION(Category = "GameplayInterop|Properties|Get|Array")
	void GetObjectReferenceArray(FName Name, bool& Exists, TArray<UObject*>& Values);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Set|Array")
	void SetObjectReferenceArray(FName Name, const TArray<UObject*>& Values);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Clear|Array")
	void ClearObjectReferenceArray(FName Name);
	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Properties|Events")
	FPropertiesDelegateObjectReferenceArray OnPropertySetOrClear_ObjectReferenceArray;
	// ObjectClassReference
	UFUNCTION()
	int32 GetObjectClassReferenceIndex(FName Name) const;
	UFUNCTION(Category = "GameplayInterop|Properties|Get|Single")
	TSubclassOf<UObject> GetObjectClassReference(FName Name, bool& Exists);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Set|Single")
	void SetObjectClassReference(FName Name, TSubclassOf<UObject> Value);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Clear|Single")
	void ClearObjectClassReference(FName Name);
	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Properties|Events")
	FPropertiesDelegateObjectClassReference OnPropertySetOrClear_ObjectClassReference;

	UFUNCTION()
	int32 GetObjectClassReferenceArrayIndex(FName Name) const;
	UFUNCTION(Category = "GameplayInterop|Properties|Get|Array")
	void GetObjectClassReferenceArray(FName Name, bool& Exists, TArray<TSubclassOf<UObject>>& Values);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Set|Array")
	void SetObjectClassReferenceArray(FName Name, const TArray<TSubclassOf<UObject>>& Values);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Clear|Array")
	void ClearObjectClassReferenceArray(FName Name);
	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Properties|Events")
	FPropertiesDelegateObjectClassReferenceArray OnPropertySetOrClear_ObjectClassReferenceArray;
	// ActorComponentObjectReference
	UFUNCTION()
	int32 GetActorComponentObjectReferenceIndex(FName Name) const;
	UFUNCTION(Category = "GameplayInterop|Properties|Get|Single")
	UActorComponent* GetActorComponentObjectReference(FName Name, bool& Exists);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Set|Single")
	void SetActorComponentObjectReference(FName Name, UActorComponent* Value);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Clear|Single")
	void ClearActorComponentObjectReference(FName Name);
	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Properties|Events")
	FPropertiesDelegateActorComponentObjectReference OnPropertySetOrClear_ActorComponentObjectReference;

	UFUNCTION()
	int32 GetActorComponentObjectReferenceArrayIndex(FName Name) const;
	UFUNCTION(Category = "GameplayInterop|Properties|Get|Array")
	void GetActorComponentObjectReferenceArray(FName Name, bool& Exists, TArray<UActorComponent*>& Values);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Set|Array")
	void SetActorComponentObjectReferenceArray(FName Name, const TArray<UActorComponent*>& Values);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Clear|Array")
	void ClearActorComponentObjectReferenceArray(FName Name);
	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Properties|Events")
	FPropertiesDelegateActorComponentObjectReferenceArray OnPropertySetOrClear_ActorComponentObjectReferenceArray;
	// ActorComponentClassReference
	UFUNCTION()
	int32 GetActorComponentClassReferenceIndex(FName Name) const;
	UFUNCTION(Category = "GameplayInterop|Properties|Get|Single")
	TSubclassOf<UActorComponent> GetActorComponentClassReference(FName Name, bool& Exists);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Set|Single")
	void SetActorComponentClassReference(FName Name, TSubclassOf<UActorComponent> Value);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Clear|Single")
	void ClearActorComponentClassReference(FName Name);
	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Properties|Events")
	FPropertiesDelegateActorComponentClassReference OnPropertySetOrClear_ActorComponentClassReference;

	UFUNCTION()
	int32 GetActorComponentClassReferenceArrayIndex(FName Name) const;
	UFUNCTION(Category = "GameplayInterop|Properties|Get|Array")
	void GetActorComponentClassReferenceArray(FName Name, bool& Exists, TArray<TSubclassOf<UActorComponent>>& Values);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Set|Array")
	void SetActorComponentClassReferenceArray(FName Name, const TArray<TSubclassOf<UActorComponent>>& Values);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Clear|Array")
	void ClearActorComponentClassReferenceArray(FName Name);
	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Properties|Events")
	FPropertiesDelegateActorComponentClassReferenceArray OnPropertySetOrClear_ActorComponentClassReferenceArray;
	// Texture2DReference
	UFUNCTION()
	int32 GetTexture2DReferenceIndex(FName Name) const;
	UFUNCTION(Category = "GameplayInterop|Properties|Get|Single")
	UTexture2D* GetTexture2DReference(FName Name, bool& Exists);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Set|Single")
	void SetTexture2DReference(FName Name, UTexture2D* Value);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Clear|Single")
	void ClearTexture2DReference(FName Name);
	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Properties|Events")
	FPropertiesDelegateTexture2DReference OnPropertySetOrClear_Texture2DReference;

	UFUNCTION()
	int32 GetTexture2DReferenceArrayIndex(FName Name) const;
	UFUNCTION(Category = "GameplayInterop|Properties|Get|Array")
	void GetTexture2DReferenceArray(FName Name, bool& Exists, TArray<UTexture2D*>& Values);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Set|Array")
	void SetTexture2DReferenceArray(FName Name, const TArray<UTexture2D*>& Values);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Clear|Array")
	void ClearTexture2DReferenceArray(FName Name);
	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Properties|Events")
	FPropertiesDelegateTexture2DReferenceArray OnPropertySetOrClear_Texture2DReferenceArray;
	// MaterialReference
	UFUNCTION()
	int32 GetMaterialReferenceIndex(FName Name) const;
	UFUNCTION(Category = "GameplayInterop|Properties|Get|Single")
	UMaterialInterface* GetMaterialReference(FName Name, bool& Exists);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Set|Single")
	void SetMaterialReference(FName Name, UMaterialInterface* Value);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Clear|Single")
	void ClearMaterialReference(FName Name);
	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Properties|Events")
	FPropertiesDelegateMaterialReference OnPropertySetOrClear_MaterialReference;

	UFUNCTION()
	int32 GetMaterialReferenceArrayIndex(FName Name) const;
	UFUNCTION(Category = "GameplayInterop|Properties|Get|Array")
	void GetMaterialReferenceArray(FName Name, bool& Exists, TArray<UMaterialInterface*>& Values);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Set|Array")
	void SetMaterialReferenceArray(FName Name, const TArray<UMaterialInterface*>& Values);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Clear|Array")
	void ClearMaterialReferenceArray(FName Name);
	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Properties|Events")
	FPropertiesDelegateMaterialReferenceArray OnPropertySetOrClear_MaterialReferenceArray;
	// StaticMeshReference
	UFUNCTION()
	int32 GetStaticMeshReferenceIndex(FName Name) const;
	UFUNCTION(Category = "GameplayInterop|Properties|Get|Single")
	UStaticMesh* GetStaticMeshReference(FName Name, bool& Exists);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Set|Single")
	void SetStaticMeshReference(FName Name, UStaticMesh* Value);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Clear|Single")
	void ClearStaticMeshReference(FName Name);
	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Properties|Events")
	FPropertiesDelegateStaticMeshReference OnPropertySetOrClear_StaticMeshReference;

	UFUNCTION()
	int32 GetStaticMeshReferenceArrayIndex(FName Name) const;
	UFUNCTION(Category = "GameplayInterop|Properties|Get|Array")
	void GetStaticMeshReferenceArray(FName Name, bool& Exists, TArray<UStaticMesh*>& Values);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Set|Array")
	void SetStaticMeshReferenceArray(FName Name, const TArray<UStaticMesh*>& Values);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Clear|Array")
	void ClearStaticMeshReferenceArray(FName Name);
	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Properties|Events")
	FPropertiesDelegateStaticMeshReferenceArray OnPropertySetOrClear_StaticMeshReferenceArray;
	// SkeletalMeshReference
	UFUNCTION()
	int32 GetSkeletalMeshReferenceIndex(FName Name) const;
	UFUNCTION(Category = "GameplayInterop|Properties|Get|Single")
	USkeletalMesh* GetSkeletalMeshReference(FName Name, bool& Exists);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Set|Single")
	void SetSkeletalMeshReference(FName Name, USkeletalMesh* Value);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Clear|Single")
	void ClearSkeletalMeshReference(FName Name);
	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Properties|Events")
	FPropertiesDelegateSkeletalMeshReference OnPropertySetOrClear_SkeletalMeshReference;

	UFUNCTION()
	int32 GetSkeletalMeshReferenceArrayIndex(FName Name) const;
	UFUNCTION(Category = "GameplayInterop|Properties|Get|Array")
	void GetSkeletalMeshReferenceArray(FName Name, bool& Exists, TArray<USkeletalMesh*>& Values);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Set|Array")
	void SetSkeletalMeshReferenceArray(FName Name, const TArray<USkeletalMesh*>& Values);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Clear|Array")
	void ClearSkeletalMeshReferenceArray(FName Name);
	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Properties|Events")
	FPropertiesDelegateSkeletalMeshReferenceArray OnPropertySetOrClear_SkeletalMeshReferenceArray;
	// SoundReference
	UFUNCTION()
	int32 GetSoundReferenceIndex(FName Name) const;
	UFUNCTION(Category = "GameplayInterop|Properties|Get|Single")
	USoundBase* GetSoundReference(FName Name, bool& Exists);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Set|Single")
	void SetSoundReference(FName Name, USoundBase* Value);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Clear|Single")
	void ClearSoundReference(FName Name);
	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Properties|Events")
	FPropertiesDelegateSoundReference OnPropertySetOrClear_SoundReference;

	UFUNCTION()
	int32 GetSoundReferenceArrayIndex(FName Name) const;
	UFUNCTION(Category = "GameplayInterop|Properties|Get|Array")
	void GetSoundReferenceArray(FName Name, bool& Exists, TArray<USoundBase*>& Values);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Set|Array")
	void SetSoundReferenceArray(FName Name, const TArray<USoundBase*>& Values);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Clear|Array")
	void ClearSoundReferenceArray(FName Name);
	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Properties|Events")
	FPropertiesDelegateSoundReferenceArray OnPropertySetOrClear_SoundReferenceArray;
	// NiagaraSystemReference
	UFUNCTION()
	int32 GetNiagaraSystemReferenceIndex(FName Name) const;
	UFUNCTION(Category = "GameplayInterop|Properties|Get|Single")
	UNiagaraSystem* GetNiagaraSystemReference(FName Name, bool& Exists);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Set|Single")
	void SetNiagaraSystemReference(FName Name, UNiagaraSystem* Value);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Clear|Single")
	void ClearNiagaraSystemReference(FName Name);
	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Properties|Events")
	FPropertiesDelegateNiagaraSystemReference OnPropertySetOrClear_NiagaraSystemReference;

	UFUNCTION()
	int32 GetNiagaraSystemReferenceArrayIndex(FName Name) const;
	UFUNCTION(Category = "GameplayInterop|Properties|Get|Array")
	void GetNiagaraSystemReferenceArray(FName Name, bool& Exists, TArray<UNiagaraSystem*>& Values);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Set|Array")
	void SetNiagaraSystemReferenceArray(FName Name, const TArray<UNiagaraSystem*>& Values);
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Properties|Clear|Array")
	void ClearNiagaraSystemReferenceArray(FName Name);
	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Properties|Events")
	FPropertiesDelegateNiagaraSystemReferenceArray OnPropertySetOrClear_NiagaraSystemReferenceArray;
};