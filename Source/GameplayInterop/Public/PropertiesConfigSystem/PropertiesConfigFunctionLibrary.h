//	Copyright © 2027 Robin Hasenbach
//	SPDX-License-Identifier: Apache-2.0
//
//=============================================================================
//	PLUGIN:		GameplayInterop
//	MODULE:		GameplayInterop
//	FILE:		PropertiesConfigFunctionLibrary.h
//
//	DESCRIPTION:
//	Function Library providing utility functions for creating, configuring,
//	retrieving, and managing Property Configurations.
//=============================================================================

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "PropertiesConfigComponent.h"
#include "PropertiesConfigStructs.h"
#include "../GameplayInteropGeneralStructs.h"
#include "Kismet/GameplayStatics.h"
#include "Net/UnrealNetwork.h"
#include "EngineUtils.h"
#include "GameFramework/Actor.h"
#include "Engine/World.h"
#include "PropertiesConfigFunctionLibrary.generated.h"

/**
 * 
 */
UCLASS()
class GAMEPLAYINTEROP_API UPropertiesConfigFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UFUNCTION()
	static bool CheckForConfigComponent(const AActor* Actor);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Properties Config")
	static UPropertiesConfigComponent* GetConfigComponent(const AActor* Actor);

	UFUNCTION()
	static UPropertiesConfigComponent* EnsureSingleConfigComponent(AActor* Actor, bool AddConfigComponentIfMissing);

	UFUNCTION()
	static TArray<UPropertiesConfigComponent*> FindOtherConfigComponentsOnActor(UPropertiesConfigComponent* KnownConfigComponent, AActor* Actor);

	#pragma region Properties Config Create Functions

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Create")
	static bool CreatePropertyBool(const AActor* actor, FName name, const FPropertyConfig_Bool& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Create")
	static bool CreatePropertyByte(const AActor* actor, FName name, const FPropertyConfig_Byte& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Create")
	static bool CreatePropertyInteger(const AActor* actor, FName name, const FPropertyConfig_Integer& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Create")
	static bool CreatePropertyInteger64(const AActor* actor, FName name, const FPropertyConfig_Integer64& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Create")
	static bool CreatePropertyFloat(const AActor* actor, FName name, const FPropertyConfig_Float& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Create")
	static bool CreatePropertyString(const AActor* actor, FName name, const FPropertyConfig_String& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Create")
	static bool CreatePropertyVector(const AActor* actor, FName name, const FPropertyConfig_Vector& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Create")
	static bool CreatePropertyRotator(const AActor* actor, FName name, const FPropertyConfig_Rotator& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Create")
	static bool CreatePropertyTransform(const AActor* actor, FName name, const FPropertyConfig_Transform& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Create")
	static bool CreatePropertyVector2D(const AActor* actor, FName name, const FPropertyConfig_Vector2D& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Create")
	static bool CreatePropertyLinearColor(const AActor* actor, FName name, const FPropertyConfig_LinearColor& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Create")
	static bool CreatePropertyActorObjectReference(const AActor* actor, FName name, const FPropertyConfig_ActorObjectReference& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Create")
	static bool CreatePropertyActorClassReference(const AActor* actor, FName name, const FPropertyConfig_ActorClassReference& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Create")
	static bool CreatePropertyObjectClassReference(const AActor* actor, FName name, const FPropertyConfig_ObjectClassReference& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Create")
	static bool CreatePropertyActorComponentClassReference(const AActor* actor, FName name, const FPropertyConfig_ActorComponentClassReference& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Create")
	static bool CreatePropertyTexture2DReference(const AActor* actor, FName name, const FPropertyConfig_Texture2DReference& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Create")
	static bool CreatePropertyMaterialReference(const AActor* actor, FName name, const FPropertyConfig_MaterialReference& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Create")
	static bool CreatePropertyStaticMeshReference(const AActor* actor, FName name, const FPropertyConfig_StaticMeshReference& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Create")
	static bool CreatePropertySkeletalMeshReference(const AActor* actor, FName name, const FPropertyConfig_SkeletalMeshReference& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Create")
	static bool CreatePropertySoundReference(const AActor* actor, FName name, const FPropertyConfig_SoundReference& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Create")
	static bool CreatePropertyNiagaraSystemReference(const AActor* actor, FName name, const FPropertyConfig_NiagaraSystemReference& config);

	#pragma endregion

	#pragma region Properties Config Remove Functions

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Remove")
	static bool RemovePropertyBool(const AActor* actor, FName name);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Remove")
	static bool RemovePropertyByte(const AActor* actor, FName name);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Remove")
	static bool RemovePropertyInteger(const AActor* actor, FName name);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Remove")
	static bool RemovePropertyInteger64(const AActor* actor, FName name);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Remove")
	static bool RemovePropertyFloat(const AActor* actor, FName name);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Remove")
	static bool RemovePropertyString(const AActor* actor, FName name);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Remove")
	static bool RemovePropertyVector(const AActor* actor, FName name);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Remove")
	static bool RemovePropertyRotator(const AActor* actor, FName name);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Remove")
	static bool RemovePropertyTransform(const AActor* actor, FName name);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Remove")
	static bool RemovePropertyVector2D(const AActor* actor, FName name);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Remove")
	static bool RemovePropertyLinearColor(const AActor* actor, FName name);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Remove")
	static bool RemovePropertyActorObjectReference(const AActor* actor, FName name);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Remove")
	static bool RemovePropertyActorClassReference(const AActor* actor, FName name);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Remove")
	static bool RemovePropertyObjectClassReference(const AActor* actor, FName name);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Remove")
	static bool RemovePropertyActorComponentClassReference(const AActor* actor, FName name);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Remove")
	static bool RemovePropertyTexture2DReference(const AActor* actor, FName name);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Remove")
	static bool RemovePropertyMaterialReference(const AActor* actor, FName name);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Remove")
	static bool RemovePropertyStaticMeshReference(const AActor* actor, FName name);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Remove")
	static bool RemovePropertySkeletalMeshReference(const AActor* actor, FName name);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Remove")
	static bool RemovePropertySoundReference(const AActor* actor, FName name);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Remove")
	static bool RemovePropertyNiagaraSystemReference(const AActor* actor, FName name);

	#pragma endregion

	#pragma region Properties Config Get Functions

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Get")
	static bool GetConfigBool(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_Bool& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Get")
	static bool GetConfigByte(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_Byte& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Get")
	static bool GetConfigInteger(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_Integer& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Get")
	static bool GetConfigInteger64(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_Integer64& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Get")
	static bool GetConfigFloat(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_Float& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Get")
	static bool GetConfigString(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_String& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Get")
	static bool GetConfigVector(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_Vector& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Get")
	static bool GetConfigRotator(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_Rotator& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Get")
	static bool GetConfigTransform(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_Transform& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Get")
	static bool GetConfigVector2D(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_Vector2D& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Get")
	static bool GetConfigLinearColor(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_LinearColor& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Get")
	static bool GetConfigActorObjectReference(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_ActorObjectReference& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Get")
	static bool GetConfigActorClassReference(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_ActorClassReference& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Get")
	static bool GetConfigObjectClassReference(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_ObjectClassReference& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Get")
	static bool GetConfigActorComponentClassReference(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_ActorComponentClassReference& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Get")
	static bool GetConfigTexture2DReference(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_Texture2DReference& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Get")
	static bool GetConfigMaterialReference(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_MaterialReference& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Get")
	static bool GetConfigStaticMeshReference(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_StaticMeshReference& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Get")
	static bool GetConfigSkeletalMeshReference(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_SkeletalMeshReference& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Get")
	static bool GetConfigSoundReference(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_SoundReference& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Get")
	static bool GetConfigNiagaraSystemReference(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_NiagaraSystemReference& config);

	#pragma endregion

	#pragma region Properties Config Make Functions

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Properties Config|Make|Single Property")
	static FPropertyConfig_Bool MakeConfigBool(bool value, TEnumAsByte<EGameplayInteropBooleanType> type, const FPropertyConfigInfo& info);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Properties Config|Make|Array Property")
	static FPropertyConfig_Bool MakeConfigBoolArray(const TArray<bool>& values, TEnumAsByte<EGameplayInteropBooleanType> type, const FPropertyConfigInfo& info);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Properties Config|Make|Single Property")
	static FPropertyConfig_Byte MakeConfigByte(uint8 value, TEnumAsByte<EGameplayInteropUnitsOfMeasurement> unit, bool clampMinimum, uint8 minimumValue, bool clampMaximum, uint8 maximumValue, bool useAsEnum, const TMap<uint8, FString>& enumOptions, const FPropertyConfigInfo& info);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Properties Config|Make|Array Property")
	static FPropertyConfig_Byte MakeConfigByteArray(const TArray<uint8>& values, TEnumAsByte<EGameplayInteropUnitsOfMeasurement> unit, bool clampMinimum, uint8 minimumValue, bool clampMaximum, uint8 maximumValue, bool useAsEnum, const TMap<uint8, FString>& enumOptions, const FPropertyConfigInfo& info);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Properties Config|Make|Single Property")
	static FPropertyConfig_Integer MakeConfigInteger(int32 value, TEnumAsByte<EGameplayInteropUnitsOfMeasurement> unit, bool clampMinimum, int32 minimumValue, bool clampMaximum, int32 maximumValue, const FPropertyConfigInfo& info);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Properties Config|Make|Array Property")
	static FPropertyConfig_Integer MakeConfigIntegerArray(const TArray<int32>& values, TEnumAsByte<EGameplayInteropUnitsOfMeasurement> unit, bool clampMinimum, int32 minimumValue, bool clampMaximum, int32 maximumValue, const FPropertyConfigInfo& info);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Properties Config|Make|Single Property")
	static FPropertyConfig_Integer64 MakeConfigInteger64(int64 value, TEnumAsByte<EGameplayInteropUnitsOfMeasurement> unit, bool clampMinimum, int64 minimumValue, bool clampMaximum, int64 maximumValue, const FPropertyConfigInfo& info);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Properties Config|Make|Array Property")
	static FPropertyConfig_Integer64 MakeConfigInteger64Array(const TArray<int64>& values, TEnumAsByte<EGameplayInteropUnitsOfMeasurement> unit, bool clampMinimum, int64 minimumValue, bool clampMaximum, int64 maximumValue, const FPropertyConfigInfo& info);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Properties Config|Make|Single Property")
	static FPropertyConfig_Float MakeConfigFloat(double value, TEnumAsByte<EGameplayInteropUnitsOfMeasurement> unit, bool clampMinimum, double minimumValue, bool clampMaximum, double maximumValue, const FPropertyConfigInfo& info);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Properties Config|Make|Array Property")
	static FPropertyConfig_Float MakeConfigFloatArray(const TArray<double>& values, TEnumAsByte<EGameplayInteropUnitsOfMeasurement> unit, bool clampMinimum, double minimumValue, bool clampMaximum, double maximumValue, const FPropertyConfigInfo& info);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Properties Config|Make|Single Property")
	static FPropertyConfig_String MakeConfigString(const FString& value, bool allowUppercaseLetters, bool allowLowercaseLetters, bool allowNumerics, bool allowSpaces, bool allowDots, bool allowCommas, bool allowQuestionMarks, bool allowExclamationMarks, bool allowOtherSpecialCharacters, bool limitToAvailableOptions, const TSet<FString>& availableOptions, const FPropertyConfigInfo& info);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Properties Config|Make|Array Property")
	static FPropertyConfig_String MakeConfigStringArray(const TArray<FString>& values, bool allowUppercaseLetters, bool allowLowercaseLetters, bool allowNumerics, bool allowSpaces, bool allowDots, bool allowCommas, bool allowQuestionMarks, bool allowExclamationMarks, bool allowOtherSpecialCharacters, bool limitToAvailableOptions, const TSet<FString>& availableOptions, const FPropertyConfigInfo& info);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Properties Config|Make|Single Property")
	static FPropertyConfig_Vector MakeConfigVector(const FVector& value, const FPropertyConfigInfo& info);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Properties Config|Make|Array Property")
	static FPropertyConfig_Vector MakeConfigVectorArray(const TArray<FVector>& values, const FPropertyConfigInfo& info);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Properties Config|Make|Single Property")
	static FPropertyConfig_Rotator MakeConfigRotator(const FRotator& value, const FPropertyConfigInfo& info);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Properties Config|Make|Array Property")
	static FPropertyConfig_Rotator MakeConfigRotatorArray(const TArray<FRotator>& values, const FPropertyConfigInfo& info);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Properties Config|Make|Single Property")
	static FPropertyConfig_Transform MakeConfigTransform(const FTransform& value, const FPropertyConfigInfo& info);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Properties Config|Make|Array Property")
	static FPropertyConfig_Transform MakeConfigTransformArray(const TArray<FTransform>& values, const FPropertyConfigInfo& info);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Properties Config|Make|Single Property")
	static FPropertyConfig_Vector2D MakeConfigVector2D(const FVector2D& value, const FPropertyConfigInfo& info);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Properties Config|Make|Array Property")
	static FPropertyConfig_Vector2D MakeConfigVector2DArray(const TArray<FVector2D>& values, const FPropertyConfigInfo& info);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Properties Config|Make|Single Property")
	static FPropertyConfig_LinearColor MakeConfigLinearColor(const FLinearColor& value, const FPropertyConfigInfo& info);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Properties Config|Make|Array Property")
	static FPropertyConfig_LinearColor MakeConfigLinearColorArray(const TArray<FLinearColor>& values, const FPropertyConfigInfo& info);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Properties Config|Make|Single Property")
	static FPropertyConfig_ActorClassReference MakeConfigActorClassReference(const TSubclassOf<AActor>& value, const TSoftClassPtr<AActor>& baseClass, const FPropertyConfigInfo& info);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Properties Config|Make|Array Property")
	static FPropertyConfig_ActorClassReference MakeConfigActorClassReferenceArray(const TArray<TSubclassOf<AActor>>& values, const TSoftClassPtr<AActor>& baseClass, const FPropertyConfigInfo& info);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Properties Config|Make|Single Property")
	static FPropertyConfig_ObjectClassReference MakeConfigObjectClassReference(const TSubclassOf<UObject>& value, const FPropertyConfigInfo& info);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Properties Config|Make|Array Property")
	static FPropertyConfig_ObjectClassReference MakeConfigObjectClassReferenceArray(const TArray<TSubclassOf<UObject>>& values, const FPropertyConfigInfo& info);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Properties Config|Make|Single Property")
	static FPropertyConfig_ActorComponentClassReference MakeConfigActorComponentClassReference(const TSubclassOf<UActorComponent>& value, const FPropertyConfigInfo& info);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Properties Config|Make|Array Property")
	static FPropertyConfig_ActorComponentClassReference MakeConfigActorComponentClassReferenceArray(const TArray<TSubclassOf<UActorComponent>>& values, const FPropertyConfigInfo& info);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Properties Config|Make|Single Property")
	static FPropertyConfig_Texture2DReference MakeConfigTexture2DReference(UTexture2D* value, const FPropertyConfigInfo& info);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Properties Config|Make|Array Property")
	static FPropertyConfig_Texture2DReference MakeConfigTexture2DReferenceArray(const TArray<UTexture2D*>& values, const FPropertyConfigInfo& info);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Properties Config|Make|Single Property")
	static FPropertyConfig_MaterialReference MakeConfigMaterialReference(UMaterialInterface* value, const FPropertyConfigInfo& info);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Properties Config|Make|Array Property")
	static FPropertyConfig_MaterialReference MakeConfigMaterialReferenceArray(const TArray<UMaterialInterface*>& values, const FPropertyConfigInfo& info);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Properties Config|Make|Single Property")
	static FPropertyConfig_StaticMeshReference MakeConfigStaticMeshReference(UStaticMesh* value, const FPropertyConfigInfo& info);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Properties Config|Make|Array Property")
	static FPropertyConfig_StaticMeshReference MakeConfigStaticMeshReferenceArray(const TArray<UStaticMesh*>& values, const FPropertyConfigInfo& info);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Properties Config|Make|Single Property")
	static FPropertyConfig_SkeletalMeshReference MakeConfigSkeletalMeshReference(USkeletalMesh* value, const FPropertyConfigInfo& info);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Properties Config|Make|Array Property")
	static FPropertyConfig_SkeletalMeshReference MakeConfigSkeletalMeshReferenceArray(const TArray<USkeletalMesh*>& values, const FPropertyConfigInfo& info);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Properties Config|Make|Single Property")
	static FPropertyConfig_SoundReference MakeConfigSoundReference(USoundBase* value, const FPropertyConfigInfo& info);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Properties Config|Make|Array Property")
	static FPropertyConfig_SoundReference MakeConfigSoundReferenceArray(const TArray<USoundBase*>& values, const FPropertyConfigInfo& info);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Properties Config|Make|Single Property")
	static FPropertyConfig_NiagaraSystemReference MakeConfigNiagaraSystemReference(UNiagaraSystem* value, const FPropertyConfigInfo& info);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Properties Config|Make|Array Property")
	static FPropertyConfig_NiagaraSystemReference MakeConfigNiagaraSystemReferenceArray(const TArray<UNiagaraSystem*>& values, const FPropertyConfigInfo& info);

	#pragma endregion

	#pragma region Properties Config Set Functions

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Set")
	static bool SetConfigBool(const AActor* actor, FName name, const FPropertyConfig_Bool& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Set")
	static bool SetConfigByte(const AActor* actor, FName name, const FPropertyConfig_Byte& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Set")
	static bool SetConfigInteger(const AActor* actor, FName name, const FPropertyConfig_Integer& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Set")
	static bool SetConfigInteger64(const AActor* actor, FName name, const FPropertyConfig_Integer64& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Set")
	static bool SetConfigFloat(const AActor* actor, FName name, const FPropertyConfig_Float& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Set")
	static bool SetConfigString(const AActor* actor, FName name, const FPropertyConfig_String& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Set")
	static bool SetConfigVector(const AActor* actor, FName name, const FPropertyConfig_Vector& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Set")
	static bool SetConfigRotator(const AActor* actor, FName name, const FPropertyConfig_Rotator& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Set")
	static bool SetConfigTransform(const AActor* actor, FName name, const FPropertyConfig_Transform& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Set")
	static bool SetConfigVector2D(const AActor* actor, FName name, const FPropertyConfig_Vector2D& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Set")
	static bool SetConfigLinearColor(const AActor* actor, FName name, const FPropertyConfig_LinearColor& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Set")
	static bool SetConfigActorObjectReference(const AActor* actor, FName name, const FPropertyConfig_ActorObjectReference& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Set")
	static bool SetConfigActorClassReference(const AActor* actor, FName name, const FPropertyConfig_ActorClassReference& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Set")
	static bool SetConfigObjectClassReference(const AActor* actor, FName name, const FPropertyConfig_ObjectClassReference& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Set")
	static bool SetConfigActorComponentClassReference(const AActor* actor, FName name, const FPropertyConfig_ActorComponentClassReference& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Set")
	static bool SetConfigTexture2DReference(const AActor* actor, FName name, const FPropertyConfig_Texture2DReference& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Set")
	static bool SetConfigMaterialReference(const AActor* actor, FName name, const FPropertyConfig_MaterialReference& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Set")
	static bool SetConfigStaticMeshReference(const AActor* actor, FName name, const FPropertyConfig_StaticMeshReference& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Set")
	static bool SetConfigSkeletalMeshReference(const AActor* actor, FName name, const FPropertyConfig_SkeletalMeshReference& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Set")
	static bool SetConfigSoundReference(const AActor* actor, FName name, const FPropertyConfig_SoundReference& config);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Set")
	static bool SetConfigNiagaraSystemReference(const AActor* actor, FName name, const FPropertyConfig_NiagaraSystemReference& config);

	#pragma endregion

	#pragma region Properties Config Collection Functions

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config")
	static bool GatherPropertyConfigAsCollection(UPropertiesConfigComponent* configComponent, FPropertyConfigCollection& configCollection);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config")
	static bool AddPropertyConfigFromCollection(UPropertiesConfigComponent* configComponent, const FPropertyConfigCollection& configCollection, bool bOverrideProperties);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config", meta = (WorldContext = "worldContextObject"))
	static TArray<AActor*> GetAllActorsContainingPropertiesConfigComponent(UObject* worldContextObject);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config", meta = (DisplayName = "Has Property Config"))
	static bool HasPropertyConfig(const UPropertiesConfigComponent* configComponent, const FPropertyConfigEntry& configEntry);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config", meta = (WorldContext = "worldContextObject"))
	static TMap<FName, FPropertyConfigCollection> GatherPropertyConfigCollectionsForAllActors(UObject* worldContextObject, TMap<FName, TSoftClassPtr<AActor>>& actorClasses);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config")
	static TArray<FPropertyConfigEntry> GatherConfigEntriesFromConfigCollection(const FPropertyConfigCollection& configCollection);

	#pragma endregion

	#pragma region Property Config Entry Conversion

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Conversion")
	static bool ConvertPropertyConfigEntryToPropertyConfigBool(const FPropertyConfigEntry& propertyConfigEntry, FPropertyConfig_Bool& propertyConfig);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Conversion")
	static bool ConvertPropertyConfigEntryToPropertyConfigByte(const FPropertyConfigEntry& propertyConfigEntry, FPropertyConfig_Byte& propertyConfig);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Conversion")
	static bool ConvertPropertyConfigEntryToPropertyConfigInteger(const FPropertyConfigEntry& propertyConfigEntry, FPropertyConfig_Integer& propertyConfig);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Conversion")
	static bool ConvertPropertyConfigEntryToPropertyConfigInteger64(const FPropertyConfigEntry& propertyConfigEntry, FPropertyConfig_Integer64& propertyConfig);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Conversion")
	static bool ConvertPropertyConfigEntryToPropertyConfigFloat(const FPropertyConfigEntry& propertyConfigEntry, FPropertyConfig_Float& propertyConfig);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Conversion")
	static bool ConvertPropertyConfigEntryToPropertyConfigString(const FPropertyConfigEntry& propertyConfigEntry, FPropertyConfig_String& propertyConfig);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Conversion")
	static bool ConvertPropertyConfigEntryToPropertyConfigVector(const FPropertyConfigEntry& propertyConfigEntry, FPropertyConfig_Vector& propertyConfig);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Conversion")
	static bool ConvertPropertyConfigEntryToPropertyConfigRotator(const FPropertyConfigEntry& propertyConfigEntry, FPropertyConfig_Rotator& propertyConfig);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Conversion")
	static bool ConvertPropertyConfigEntryToPropertyConfigTransform(const FPropertyConfigEntry& propertyConfigEntry, FPropertyConfig_Transform& propertyConfig);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Conversion")
	static bool ConvertPropertyConfigEntryToPropertyConfigVector2D(const FPropertyConfigEntry& propertyConfigEntry, FPropertyConfig_Vector2D& propertyConfig);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Conversion")
	static bool ConvertPropertyConfigEntryToPropertyConfigLinearColor(const FPropertyConfigEntry& propertyConfigEntry, FPropertyConfig_LinearColor& propertyConfig);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Conversion")
	static bool ConvertPropertyConfigEntryToPropertyConfigActorObjectReference(const FPropertyConfigEntry& propertyConfigEntry, FPropertyConfig_ActorObjectReference& propertyConfig);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Conversion")
	static bool ConvertPropertyConfigEntryToPropertyConfigActorClassReference(const FPropertyConfigEntry& propertyConfigEntry, FPropertyConfig_ActorClassReference& propertyConfig);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Conversion")
	static bool ConvertPropertyConfigEntryToPropertyConfigObjectClassReference(const FPropertyConfigEntry& propertyConfigEntry, FPropertyConfig_ObjectClassReference& propertyConfig);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Conversion")
	static bool ConvertPropertyConfigEntryToPropertyConfigActorComponentClassReference(const FPropertyConfigEntry& propertyConfigEntry, FPropertyConfig_ActorComponentClassReference& propertyConfig);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Conversion")
	static bool ConvertPropertyConfigEntryToPropertyConfigTexture2DReference(const FPropertyConfigEntry& propertyConfigEntry, FPropertyConfig_Texture2DReference& propertyConfig);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Conversion")
	static bool ConvertPropertyConfigEntryToPropertyConfigMaterialReference(const FPropertyConfigEntry& propertyConfigEntry, FPropertyConfig_MaterialReference& propertyConfig);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Conversion")
	static bool ConvertPropertyConfigEntryToPropertyConfigStaticMeshReference(const FPropertyConfigEntry& propertyConfigEntry, FPropertyConfig_StaticMeshReference& propertyConfig);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Conversion")
	static bool ConvertPropertyConfigEntryToPropertyConfigSkeletalMeshReference(const FPropertyConfigEntry& propertyConfigEntry, FPropertyConfig_SkeletalMeshReference& propertyConfig);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Conversion")
	static bool ConvertPropertyConfigEntryToPropertyConfigSoundReference(const FPropertyConfigEntry& propertyConfigEntry, FPropertyConfig_SoundReference& propertyConfig);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Conversion")
	static bool ConvertPropertyConfigEntryToPropertyConfigNiagaraSystemReference(const FPropertyConfigEntry& propertyConfigEntry, FPropertyConfig_NiagaraSystemReference& propertyConfig);

	#pragma endregion

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config|Conversion")
	static bool GetGameplayInteropDataTypeFromObjectPath(const FString& objectPath, TEnumAsByte<EGameplayInteropDataType>& dataType);
};
