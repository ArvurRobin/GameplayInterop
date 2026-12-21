//	Copyright © 2027 Robin Hasenbach
//	SPDX-License-Identifier: Apache-2.0
//
//=============================================================================
//	PLUGIN:		GameplayInterop
//	MODULE:		GameplayInterop
//	FILE:		PropertiesFunctionLibrary.h
//
//	DESCRIPTION:
//	Function Library providing utility functions for creating, retrieving,
//	modifying, and managing Actor Properties.
//=============================================================================

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "PropertiesComponent.h"
#include "PropertiesFunctionLibrary.generated.h"

class AActor;
class UActorComponent;
class UMaterialInterface;
class UNiagaraSystem;
class UObject;
class USkeletalMesh;
class USoundBase;
class UStaticMesh;
class UTexture2D;
class AGameplayInteropPlayerHandle;

UCLASS()
class GAMEPLAYINTEROP_API UPropertiesFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	#pragma region Component Helpers

	UFUNCTION(BlueprintPure, Category = "Properties|Component")
	static bool HasPropertiesComponent(const AActor* Actor);

	UFUNCTION(BlueprintPure, Category = "Properties|Component")
	static UPropertiesComponent* GetPropertiesComponent(const AActor* Actor);

	UFUNCTION(BlueprintCallable, Category = "Properties|Component")
	static UPropertiesComponent* EnsureSinglePropertiesComponent(AActor* Actor, bool bAddComponentIfMissing);

	UFUNCTION(BlueprintPure, Category = "Properties|Component", meta = (WorldContext = "WorldContextObject"))
	static TArray<FPropertyInfo> GetProperties(AActor* Actor);

	#pragma endregion

	#pragma region Properties - Get (Single)

	UFUNCTION(BlueprintPure, Category = "Properties|Get|Single")
	static void GetBool(AActor* Actor, FName Name, bool& bExists, bool& Value);

	UFUNCTION(BlueprintPure, Category = "Properties|Get|Single")
	static void GetByte(AActor* Actor, FName Name, bool& bExists, uint8& Value);

	UFUNCTION(BlueprintPure, Category = "Properties|Get|Single")
	static void GetInteger(AActor* Actor, FName Name, bool& bExists, int32& Value);

	UFUNCTION(BlueprintPure, Category = "Properties|Get|Single")
	static void GetInteger64(AActor* Actor, FName Name, bool& bExists, int64& Value);

	UFUNCTION(BlueprintPure, Category = "Properties|Get|Single")
	static void GetFloat(AActor* Actor, FName Name, bool& bExists, double& Value);

	UFUNCTION(BlueprintPure, Category = "Properties|Get|Single")
	static void GetString(AActor* Actor, FName Name, bool& bExists, FString& Value);

	UFUNCTION(BlueprintPure, Category = "Properties|Get|Single")
	static void GetVector(AActor* Actor, FName Name, bool& bExists, FVector& Value);

	UFUNCTION(BlueprintPure, Category = "Properties|Get|Single")
	static void GetRotator(AActor* Actor, FName Name, bool& bExists, FRotator& Value);

	UFUNCTION(BlueprintPure, Category = "Properties|Get|Single")
	static void GetTransform(AActor* Actor, FName Name, bool& bExists, FTransform& Value);

	UFUNCTION(BlueprintPure, Category = "Properties|Get|Single")
	static void GetVector2D(AActor* Actor, FName Name, bool& bExists, FVector2D& Value);

	UFUNCTION(BlueprintPure, Category = "Properties|Get|Single")
	static void GetLinearColor(AActor* Actor, FName Name, bool& bExists, FLinearColor& Value);

	UFUNCTION(BlueprintPure, Category = "Properties|Get|Single")
	static AActor* GetActorObjectReference(AActor* Actor, FName Name, bool& bExists);

	UFUNCTION(BlueprintPure, Category = "Properties|Get|Single")
	static TSubclassOf<AActor> GetActorClassReference(AActor* Actor, FName Name, bool& bExists);

	UFUNCTION(BlueprintPure, Category = "Properties|Get|Single")
	static UObject* GetObjectReference(AActor* Actor, FName Name, bool& bExists);

	UFUNCTION(BlueprintPure, Category = "Properties|Get|Single")
	static TSubclassOf<UObject> GetObjectClassReference(AActor* Actor, FName Name, bool& bExists);

	UFUNCTION(BlueprintPure, Category = "Properties|Get|Single")
	static UActorComponent* GetActorComponentObjectReference(AActor* Actor, FName Name, bool& bExists);

	UFUNCTION(BlueprintPure, Category = "Properties|Get|Single")
	static TSubclassOf<UActorComponent> GetActorComponentClassReference(AActor* Actor, FName Name, bool& bExists);

	UFUNCTION(BlueprintPure, Category = "Properties|Get|Single")
	static UTexture2D* GetTexture2DReference(AActor* Actor, FName Name, bool& bExists);

	UFUNCTION(BlueprintPure, Category = "Properties|Get|Single")
	static UMaterialInterface* GetMaterialReference(AActor* Actor, FName Name, bool& bExists);

	UFUNCTION(BlueprintPure, Category = "Properties|Get|Single")
	static UStaticMesh* GetStaticMeshReference(AActor* Actor, FName Name, bool& bExists);

	UFUNCTION(BlueprintPure, Category = "Properties|Get|Single")
	static USkeletalMesh* GetSkeletalMeshReference(AActor* Actor, FName Name, bool& bExists);

	UFUNCTION(BlueprintPure, Category = "Properties|Get|Single")
	static USoundBase* GetSoundReference(AActor* Actor, FName Name, bool& bExists);

	UFUNCTION(BlueprintPure, Category = "Properties|Get|Single")
	static UNiagaraSystem* GetNiagaraSystemReference(AActor* Actor, FName Name, bool& bExists);

	#pragma endregion

	#pragma region Properties - Get (Arrays)

	UFUNCTION(BlueprintPure, Category = "Properties|Get|Arrays")
	static void GetBoolArray(AActor* Actor, FName Name, bool& bExists, TArray<bool>& Values);

	UFUNCTION(BlueprintPure, Category = "Properties|Get|Arrays")
	static void GetByteArray(AActor* Actor, FName Name, bool& bExists, TArray<uint8>& Values);

	UFUNCTION(BlueprintPure, Category = "Properties|Get|Arrays")
	static void GetIntegerArray(AActor* Actor, FName Name, bool& bExists, TArray<int32>& Values);

	UFUNCTION(BlueprintPure, Category = "Properties|Get|Arrays")
	static void GetInteger64Array(AActor* Actor, FName Name, bool& bExists, TArray<int64>& Values);

	UFUNCTION(BlueprintPure, Category = "Properties|Get|Arrays")
	static void GetFloatArray(AActor* Actor, FName Name, bool& bExists, TArray<double>& Values);

	UFUNCTION(BlueprintPure, Category = "Properties|Get|Arrays")
	static void GetStringArray(AActor* Actor, FName Name, bool& bExists, TArray<FString>& Values);

	UFUNCTION(BlueprintPure, Category = "Properties|Get|Arrays")
	static void GetVectorArray(AActor* Actor, FName Name, bool& bExists, TArray<FVector>& Values);

	UFUNCTION(BlueprintPure, Category = "Properties|Get|Arrays")
	static void GetRotatorArray(AActor* Actor, FName Name, bool& bExists, TArray<FRotator>& Values);

	UFUNCTION(BlueprintPure, Category = "Properties|Get|Arrays")
	static void GetTransformArray(AActor* Actor, FName Name, bool& bExists, TArray<FTransform>& Values);

	UFUNCTION(BlueprintPure, Category = "Properties|Get|Arrays")
	static void GetVector2DArray(AActor* Actor, FName Name, bool& bExists, TArray<FVector2D>& Values);

	UFUNCTION(BlueprintPure, Category = "Properties|Get|Arrays")
	static void GetLinearColorArray(AActor* Actor, FName Name, bool& bExists, TArray<FLinearColor>& Values);

	UFUNCTION(BlueprintPure, Category = "Properties|Get|Arrays")
	static void GetActorObjectReferenceArray(AActor* Actor, FName Name, bool& bExists, TArray<AActor*>& Values);

	UFUNCTION(BlueprintPure, Category = "Properties|Get|Arrays")
	static void GetActorClassReferenceArray(AActor* Actor, FName Name, bool& bExists, TArray<TSubclassOf<AActor>>& Values);

	UFUNCTION(BlueprintPure, Category = "Properties|Get|Arrays")
	static void GetObjectReferenceArray(AActor* Actor, FName Name, bool& bExists, TArray<UObject*>& Values);

	UFUNCTION(BlueprintPure, Category = "Properties|Get|Arrays")
	static void GetObjectClassReferenceArray(AActor* Actor, FName Name, bool& bExists, TArray<TSubclassOf<UObject>>& Values);

	UFUNCTION(BlueprintPure, Category = "Properties|Get|Arrays")
	static void GetActorComponentObjectReferenceArray(AActor* Actor, FName Name, bool& bExists, TArray<UActorComponent*>& Values);

	UFUNCTION(BlueprintPure, Category = "Properties|Get|Arrays")
	static void GetActorComponentClassReferenceArray(AActor* Actor, FName Name, bool& bExists, TArray<TSubclassOf<UActorComponent>>& Values);

	UFUNCTION(BlueprintPure, Category = "Properties|Get|Arrays")
	static void GetTexture2DReferenceArray(AActor* Actor, FName Name, bool& bExists, TArray<UTexture2D*>& Values);

	UFUNCTION(BlueprintPure, Category = "Properties|Get|Arrays")
	static void GetMaterialReferenceArray(AActor* Actor, FName Name, bool& bExists, TArray<UMaterialInterface*>& Values);

	UFUNCTION(BlueprintPure, Category = "Properties|Get|Arrays")
	static void GetStaticMeshReferenceArray(AActor* Actor, FName Name, bool& bExists, TArray<UStaticMesh*>& Values);

	UFUNCTION(BlueprintPure, Category = "Properties|Get|Arrays")
	static void GetSkeletalMeshReferenceArray(AActor* Actor, FName Name, bool& bExists, TArray<USkeletalMesh*>& Values);

	UFUNCTION(BlueprintPure, Category = "Properties|Get|Arrays")
	static void GetSoundReferenceArray(AActor* Actor, FName Name, bool& bExists, TArray<USoundBase*>& Values);

	UFUNCTION(BlueprintPure, Category = "Properties|Get|Arrays")
	static void GetNiagaraSystemReferenceArray(AActor* Actor, FName Name, bool& bExists, TArray<UNiagaraSystem*>& Values);

	#pragma endregion

	#pragma region Properties - Set (Single)

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties|Set|Single")
	static bool SetBool(AActor* Target, FName PropertyName, bool Value, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties|Set|Single")
	static bool SetByte(AActor* Target, FName PropertyName, uint8 Value, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties|Set|Single")
	static bool SetInteger(AActor* Target, FName PropertyName, int32 Value, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties|Set|Single")
	static bool SetInteger64(AActor* Target, FName PropertyName, int64 Value, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties|Set|Single")
	static bool SetFloat(AActor* Target, FName PropertyName, double Value, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties|Set|Single")
	static bool SetString(AActor* Target, FName PropertyName, const FString& Value, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties|Set|Single")
	static bool SetVector(AActor* Target, FName PropertyName, const FVector& Value, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties|Set|Single")
	static bool SetRotator(AActor* Target, FName PropertyName, const FRotator& Value, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties|Set|Single")
	static bool SetTransform(AActor* Target, FName PropertyName, const FTransform& Value, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties|Set|Single")
	static bool SetVector2D(AActor* Target, FName PropertyName, const FVector2D& Value, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties|Set|Single")
	static bool SetLinearColor(AActor* Target, FName PropertyName, const FLinearColor& Value, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties|Set|Single")
	static bool SetActorObjectReference(AActor* Target, FName PropertyName, AActor* Value, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties|Set|Single")
	static bool SetActorClassReference(AActor* Target, FName PropertyName, TSubclassOf<AActor> Value, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties|Set|Single")
	static bool SetObjectReference(AActor* Target, FName PropertyName, UObject* Value, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties|Set|Single")
	static bool SetObjectClassReference(AActor* Target, FName PropertyName, TSubclassOf<UObject> Value, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties|Set|Single")
	static bool SetActorComponentObjectReference(AActor* Target, FName PropertyName, UActorComponent* Value, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties|Set|Single")
	static bool SetActorComponentClassReference(AActor* Target, FName PropertyName, TSubclassOf<UActorComponent> Value, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties|Set|Single")
	static bool SetTexture2DReference(AActor* Target, FName PropertyName, UTexture2D* Value, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties|Set|Single")
	static bool SetMaterialReference(AActor* Target, FName PropertyName, UMaterialInterface* Value, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties|Set|Single")
	static bool SetStaticMeshReference(AActor* Target, FName PropertyName, UStaticMesh* Value, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties|Set|Single")
	static bool SetSkeletalMeshReference(AActor* Target, FName PropertyName, USkeletalMesh* Value, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties|Set|Single")
	static bool SetSoundReference(AActor* Target, FName PropertyName, USoundBase* Value, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties|Set|Single")
	static bool SetNiagaraSystemReference(AActor* Target, FName PropertyName, UNiagaraSystem* Value, bool bReliable, FString& Message);

	#pragma endregion

	#pragma region Properties - Set (Arrays)

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties|Set|Arrays")
	static bool SetBoolArray(AActor* Target, FName PropertyName, const TArray<bool>& Values, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties|Set|Arrays")
	static bool SetByteArray(AActor* Target, FName PropertyName, const TArray<uint8>& Values, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties|Set|Arrays")
	static bool SetIntegerArray(AActor* Target, FName PropertyName, const TArray<int32>& Values, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties|Set|Arrays")
	static bool SetInteger64Array(AActor* Target, FName PropertyName, const TArray<int64>& Values, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties|Set|Arrays")
	static bool SetFloatArray(AActor* Target, FName PropertyName, const TArray<double>& Values, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties|Set|Arrays")
	static bool SetStringArray(AActor* Target, FName PropertyName, const TArray<FString>& Values, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties|Set|Arrays")
	static bool SetVectorArray(AActor* Target, FName PropertyName, const TArray<FVector>& Values, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties|Set|Arrays")
	static bool SetRotatorArray(AActor* Target, FName PropertyName, const TArray<FRotator>& Values, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties|Set|Arrays")
	static bool SetTransformArray(AActor* Target, FName PropertyName, const TArray<FTransform>& Values, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties|Set|Arrays")
	static bool SetVector2DArray(AActor* Target, FName PropertyName, const TArray<FVector2D>& Values, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties|Set|Arrays")
	static bool SetLinearColorArray(AActor* Target, FName PropertyName, const TArray<FLinearColor>& Values, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties|Set|Arrays")
	static bool SetActorObjectReferenceArray(AActor* Target, FName PropertyName, const TArray<AActor*>& Values, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties|Set|Arrays")
	static bool SetActorClassReferenceArray(AActor* Target, FName PropertyName, const TArray<TSubclassOf<AActor>>& Values, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties|Set|Arrays")
	static bool SetObjectReferenceArray(AActor* Target, FName PropertyName, const TArray<UObject*>& Values, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties|Set|Arrays")
	static bool SetObjectClassReferenceArray(AActor* Target, FName PropertyName, const TArray<TSubclassOf<UObject>>& Values, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties|Set|Arrays")
	static bool SetActorComponentObjectReferenceArray(AActor* Target, FName PropertyName, const TArray<UActorComponent*>& Values, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties|Set|Arrays")
	static bool SetActorComponentClassReferenceArray(AActor* Target, FName PropertyName, const TArray<TSubclassOf<UActorComponent>>& Values, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties|Set|Arrays")
	static bool SetTexture2DReferenceArray(AActor* Target, FName PropertyName, const TArray<UTexture2D*>& Values, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties|Set|Arrays")
	static bool SetMaterialReferenceArray(AActor* Target, FName PropertyName, const TArray<UMaterialInterface*>& Values, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties|Set|Arrays")
	static bool SetStaticMeshReferenceArray(AActor* Target, FName PropertyName, const TArray<UStaticMesh*>& Values, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties|Set|Arrays")
	static bool SetSkeletalMeshReferenceArray(AActor* Target, FName PropertyName, const TArray<USkeletalMesh*>& Values, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties|Set|Arrays")
	static bool SetSoundReferenceArray(AActor* Target, FName PropertyName, const TArray<USoundBase*>& Values, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties|Set|Arrays")
	static bool SetNiagaraSystemReferenceArray(AActor* Target, FName PropertyName, const TArray<UNiagaraSystem*>& Values, bool bReliable, FString& Message);

	#pragma endregion

	#pragma region Properties - Clear (Single)

	UFUNCTION(BlueprintCallable, Category = "Properties|Clear|Single")
	static bool ClearBool(AActor* Target, FName Name, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "Properties|Clear|Single")
	static bool ClearByte(AActor* Target, FName Name, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "Properties|Clear|Single")
	static bool ClearInteger(AActor* Target, FName Name, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "Properties|Clear|Single")
	static bool ClearInteger64(AActor* Target, FName Name, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "Properties|Clear|Single")
	static bool ClearFloat(AActor* Target, FName Name, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "Properties|Clear|Single")
	static bool ClearString(AActor* Target, FName Name, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "Properties|Clear|Single")
	static bool ClearVector(AActor* Target, FName Name, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "Properties|Clear|Single")
	static bool ClearRotator(AActor* Target, FName Name, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "Properties|Clear|Single")
	static bool ClearTransform(AActor* Target, FName Name, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "Properties|Clear|Single")
	static bool ClearVector2D(AActor* Target, FName Name, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "Properties|Clear|Single")
	static bool ClearLinearColor(AActor* Target, FName Name, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "Properties|Clear|Single")
	static bool ClearActorObjectReference(AActor* Target, FName Name, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "Properties|Clear|Single")
	static bool ClearActorClassReference(AActor* Target, FName Name, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "Properties|Clear|Single")
	static bool ClearObjectReference(AActor* Target, FName Name, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "Properties|Clear|Single")
	static bool ClearObjectClassReference(AActor* Target, FName Name, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "Properties|Clear|Single")
	static bool ClearActorComponentObjectReference(AActor* Target, FName Name, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "Properties|Clear|Single")
	static bool ClearActorComponentClassReference(AActor* Target, FName Name, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "Properties|Clear|Single")
	static bool ClearTexture2DReference(AActor* Target, FName Name, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "Properties|Clear|Single")
	static bool ClearMaterialReference(AActor* Target, FName Name, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "Properties|Clear|Single")
	static bool ClearStaticMeshReference(AActor* Target, FName Name, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "Properties|Clear|Single")
	static bool ClearSkeletalMeshReference(AActor* Target, FName Name, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "Properties|Clear|Single")
	static bool ClearSoundReference(AActor* Target, FName Name, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "Properties|Clear|Single")
	static bool ClearNiagaraSystemReference(AActor* Target, FName Name, bool bReliable, FString& Message);

	#pragma endregion

	#pragma region Properties - Clear (Arrays)

	UFUNCTION(BlueprintCallable, Category = "Properties|Clear|Arrays")
	static bool ClearBoolArray(AActor* Target, FName Name, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "Properties|Clear|Arrays")
	static bool ClearByteArray(AActor* Target, FName Name, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "Properties|Clear|Arrays")
	static bool ClearIntegerArray(AActor* Target, FName Name, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "Properties|Clear|Arrays")
	static bool ClearInteger64Array(AActor* Target, FName Name, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "Properties|Clear|Arrays")
	static bool ClearFloatArray(AActor* Target, FName Name, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "Properties|Clear|Arrays")
	static bool ClearStringArray(AActor* Target, FName Name, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "Properties|Clear|Arrays")
	static bool ClearVectorArray(AActor* Target, FName Name, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "Properties|Clear|Arrays")
	static bool ClearRotatorArray(AActor* Target, FName Name, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "Properties|Clear|Arrays")
	static bool ClearTransformArray(AActor* Target, FName Name, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "Properties|Clear|Arrays")
	static bool ClearVector2DArray(AActor* Target, FName Name, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "Properties|Clear|Arrays")
	static bool ClearLinearColorArray(AActor* Target, FName Name, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "Properties|Clear|Arrays")
	static bool ClearActorObjectReferenceArray(AActor* Target, FName Name, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "Properties|Clear|Arrays")
	static bool ClearActorClassReferenceArray(AActor* Target, FName Name, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "Properties|Clear|Arrays")
	static bool ClearObjectReferenceArray(AActor* Target, FName Name, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "Properties|Clear|Arrays")
	static bool ClearObjectClassReferenceArray(AActor* Target, FName Name, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "Properties|Clear|Arrays")
	static bool ClearActorComponentObjectReferenceArray(AActor* Target, FName Name, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "Properties|Clear|Arrays")
	static bool ClearActorComponentClassReferenceArray(AActor* Target, FName Name, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "Properties|Clear|Arrays")
	static bool ClearTexture2DReferenceArray(AActor* Target, FName Name, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "Properties|Clear|Arrays")
	static bool ClearMaterialReferenceArray(AActor* Target, FName Name, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "Properties|Clear|Arrays")
	static bool ClearStaticMeshReferenceArray(AActor* Target, FName Name, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "Properties|Clear|Arrays")
	static bool ClearSkeletalMeshReferenceArray(AActor* Target, FName Name, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "Properties|Clear|Arrays")
	static bool ClearSoundReferenceArray(AActor* Target, FName Name, bool bReliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "Properties|Clear|Arrays")
	static bool ClearNiagaraSystemReferenceArray(AActor* Target, FName Name, bool bReliable, FString& Message);

	#pragma endregion
};