/*
Copyright © 2027 Arvur GmbH / Robin Hasenbach.
*/

#include "PropertiesConfigSystem/PropertiesConfigFunctionLibrary.h"

bool UPropertiesConfigFunctionLibrary::CheckForConfigComponent(const AActor* Actor)
{
	if (!Actor)
	{
		return false;
	}

	if (!Actor->GetComponentByClass<UPropertiesConfigComponent>())
	{
		return false;
	}

	return true;
}

UPropertiesConfigComponent* UPropertiesConfigFunctionLibrary::GetConfigComponent(const AActor* Actor)
{
	if (!Actor)
	{
		return nullptr;
	}

	return Actor->FindComponentByClass<UPropertiesConfigComponent>();
}

UPropertiesConfigComponent* UPropertiesConfigFunctionLibrary::EnsureSingleConfigComponent(AActor* Actor, bool AddConfigComponentIfMissing)
{
	return nullptr;
}

TArray<UPropertiesConfigComponent*> UPropertiesConfigFunctionLibrary::FindOtherConfigComponentsOnActor(UPropertiesConfigComponent* KnownConfigComponent, AActor* Actor)
{
	return TArray<UPropertiesConfigComponent*>();
}

#pragma region Properties Config Create Functions

bool UPropertiesConfigFunctionLibrary::CreatePropertyBool(const AActor* actor, FName name, const FPropertyConfig_Bool& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::CreatePropertyByte(const AActor* actor, FName name, const FPropertyConfig_Byte& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::CreatePropertyInteger(const AActor* actor, FName name, const FPropertyConfig_Integer& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::CreatePropertyInteger64(const AActor* actor, FName name, const FPropertyConfig_Integer64& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::CreatePropertyFloat(const AActor* actor, FName name, const FPropertyConfig_Float& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::CreatePropertyString(const AActor* actor, FName name, const FPropertyConfig_String& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::CreatePropertyVector(const AActor* actor, FName name, const FPropertyConfig_Vector& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::CreatePropertyRotator(const AActor* actor, FName name, const FPropertyConfig_Rotator& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::CreatePropertyTransform(const AActor* actor, FName name, const FPropertyConfig_Transform& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::CreatePropertyVector2D(const AActor* actor, FName name, const FPropertyConfig_Vector2D& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::CreatePropertyLinearColor(const AActor* actor, FName name, const FPropertyConfig_LinearColor& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::CreatePropertyActorObjectReference(const AActor* actor, FName name, const FPropertyConfig_ActorObjectReference& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::CreatePropertyActorClassReference(const AActor* actor, FName name, const FPropertyConfig_ActorClassReference& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::CreatePropertyObjectClassReference(const AActor* actor, FName name, const FPropertyConfig_ObjectClassReference& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::CreatePropertyActorComponentClassReference(const AActor* actor, FName name, const FPropertyConfig_ActorComponentClassReference& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::CreatePropertyTexture2DReference(const AActor* actor, FName name, const FPropertyConfig_Texture2DReference& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::CreatePropertyMaterialReference(const AActor* actor, FName name, const FPropertyConfig_MaterialReference& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::CreatePropertyStaticMeshReference(const AActor* actor, FName name, const FPropertyConfig_StaticMeshReference& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::CreatePropertySkeletalMeshReference(const AActor* actor, FName name, const FPropertyConfig_SkeletalMeshReference& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::CreatePropertySoundReference(const AActor* actor, FName name, const FPropertyConfig_SoundReference& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::CreatePropertyNiagaraSystemReference(const AActor* actor, FName name, const FPropertyConfig_NiagaraSystemReference& config)
{
	return false;
}

#pragma endregion

#pragma region Properties Config Remove Functions

bool UPropertiesConfigFunctionLibrary::RemovePropertyBool(const AActor* actor, FName name)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::RemovePropertyByte(const AActor* actor, FName name)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::RemovePropertyInteger(const AActor* actor, FName name)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::RemovePropertyInteger64(const AActor* actor, FName name)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::RemovePropertyFloat(const AActor* actor, FName name)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::RemovePropertyString(const AActor* actor, FName name)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::RemovePropertyVector(const AActor* actor, FName name)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::RemovePropertyRotator(const AActor* actor, FName name)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::RemovePropertyTransform(const AActor* actor, FName name)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::RemovePropertyVector2D(const AActor* actor, FName name)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::RemovePropertyLinearColor(const AActor* actor, FName name)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::RemovePropertyActorObjectReference(const AActor* actor, FName name)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::RemovePropertyActorClassReference(const AActor* actor, FName name)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::RemovePropertyObjectClassReference(const AActor* actor, FName name)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::RemovePropertyActorComponentClassReference(const AActor* actor, FName name)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::RemovePropertyTexture2DReference(const AActor* actor, FName name)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::RemovePropertyMaterialReference(const AActor* actor, FName name)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::RemovePropertyStaticMeshReference(const AActor* actor, FName name)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::RemovePropertySkeletalMeshReference(const AActor* actor, FName name)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::RemovePropertySoundReference(const AActor* actor, FName name)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::RemovePropertyNiagaraSystemReference(const AActor* actor, FName name)
{
	return false;
}

#pragma endregion

#pragma region Properties Config Get Functions

bool UPropertiesConfigFunctionLibrary::GetConfigBool(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_Bool& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::GetConfigByte(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_Byte& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::GetConfigInteger(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_Integer& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::GetConfigInteger64(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_Integer64& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::GetConfigFloat(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_Float& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::GetConfigString(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_String& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::GetConfigVector(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_Vector& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::GetConfigRotator(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_Rotator& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::GetConfigTransform(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_Transform& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::GetConfigVector2D(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_Vector2D& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::GetConfigLinearColor(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_LinearColor& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::GetConfigActorObjectReference(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_ActorObjectReference& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::GetConfigActorClassReference(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_ActorClassReference& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::GetConfigObjectClassReference(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_ObjectClassReference& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::GetConfigActorComponentClassReference(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_ActorComponentClassReference& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::GetConfigTexture2DReference(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_Texture2DReference& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::GetConfigMaterialReference(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_MaterialReference& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::GetConfigStaticMeshReference(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_StaticMeshReference& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::GetConfigSkeletalMeshReference(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_SkeletalMeshReference& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::GetConfigSoundReference(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_SoundReference& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::GetConfigNiagaraSystemReference(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_NiagaraSystemReference& config)
{
	return false;
}

#pragma endregion

#pragma region Properties Config Make Functions

FPropertyConfig_Bool UPropertiesConfigFunctionLibrary::MakeConfigBool(bool value, TEnumAsByte<EGameplayInteropBooleanType> type, const FPropertyConfigInfo& info)
{
	return FPropertyConfig_Bool();
}

FPropertyConfig_Bool UPropertiesConfigFunctionLibrary::MakeConfigBoolArray(const TArray<bool>& values, TEnumAsByte<EGameplayInteropBooleanType> type, const FPropertyConfigInfo& info)
{
	return FPropertyConfig_Bool();
}

FPropertyConfig_Byte UPropertiesConfigFunctionLibrary::MakeConfigByte(uint8 value, TEnumAsByte<EGameplayInteropUnitsOfMeasurement> unit, bool clampMinimum, uint8 minimumValue, bool clampMaximum, uint8 maximumValue, bool useAsEnum, const TMap<uint8, FString>& enumOptions, const FPropertyConfigInfo& info)
{
	return FPropertyConfig_Byte();
}

FPropertyConfig_Byte UPropertiesConfigFunctionLibrary::MakeConfigByteArray(const TArray<uint8>& values, TEnumAsByte<EGameplayInteropUnitsOfMeasurement> unit, bool clampMinimum, uint8 minimumValue, bool clampMaximum, uint8 maximumValue, bool useAsEnum, const TMap<uint8, FString>& enumOptions, const FPropertyConfigInfo& info)
{
	return FPropertyConfig_Byte();
}

FPropertyConfig_Integer UPropertiesConfigFunctionLibrary::MakeConfigInteger(int32 value, TEnumAsByte<EGameplayInteropUnitsOfMeasurement> unit, bool clampMinimum, int32 minimumValue, bool clampMaximum, int32 maximumValue, const FPropertyConfigInfo& info)
{
	return FPropertyConfig_Integer();
}

FPropertyConfig_Integer UPropertiesConfigFunctionLibrary::MakeConfigIntegerArray(const TArray<int32>& values, TEnumAsByte<EGameplayInteropUnitsOfMeasurement> unit, bool clampMinimum, int32 minimumValue, bool clampMaximum, int32 maximumValue, const FPropertyConfigInfo& info)
{
	return FPropertyConfig_Integer();
}

FPropertyConfig_Integer64 UPropertiesConfigFunctionLibrary::MakeConfigInteger64(int64 value, TEnumAsByte<EGameplayInteropUnitsOfMeasurement> unit, bool clampMinimum, int64 minimumValue, bool clampMaximum, int64 maximumValue, const FPropertyConfigInfo& info)
{
	return FPropertyConfig_Integer64();
}

FPropertyConfig_Integer64 UPropertiesConfigFunctionLibrary::MakeConfigInteger64Array(const TArray<int64>& values, TEnumAsByte<EGameplayInteropUnitsOfMeasurement> unit, bool clampMinimum, int64 minimumValue, bool clampMaximum, int64 maximumValue, const FPropertyConfigInfo& info)
{
	return FPropertyConfig_Integer64();
}

FPropertyConfig_Float UPropertiesConfigFunctionLibrary::MakeConfigFloat(double value, TEnumAsByte<EGameplayInteropUnitsOfMeasurement> unit, bool clampMinimum, double minimumValue, bool clampMaximum, double maximumValue, const FPropertyConfigInfo& info)
{
	return FPropertyConfig_Float();
}

FPropertyConfig_Float UPropertiesConfigFunctionLibrary::MakeConfigFloatArray(const TArray<double>& values, TEnumAsByte<EGameplayInteropUnitsOfMeasurement> unit, bool clampMinimum, double minimumValue, bool clampMaximum, double maximumValue, const FPropertyConfigInfo& info)
{
	return FPropertyConfig_Float();
}

FPropertyConfig_String UPropertiesConfigFunctionLibrary::MakeConfigString(const FString& value, bool allowUppercaseLetters, bool allowLowercaseLetters, bool allowNumerics, bool allowSpaces, bool allowDots, bool allowCommas, bool allowQuestionMarks, bool allowExclamationMarks, bool allowOtherSpecialCharacters, bool limitToAvailableOptions, const TSet<FString>& availableOptions, const FPropertyConfigInfo& info)
{
	return FPropertyConfig_String();
}

FPropertyConfig_String UPropertiesConfigFunctionLibrary::MakeConfigStringArray(const TArray<FString>& values, bool allowUppercaseLetters, bool allowLowercaseLetters, bool allowNumerics, bool allowSpaces, bool allowDots, bool allowCommas, bool allowQuestionMarks, bool allowExclamationMarks, bool allowOtherSpecialCharacters, bool limitToAvailableOptions, const TSet<FString>& availableOptions, const FPropertyConfigInfo& info)
{
	return FPropertyConfig_String();
}

FPropertyConfig_Vector UPropertiesConfigFunctionLibrary::MakeConfigVector(const FVector& value, const FPropertyConfigInfo& info)
{
	return FPropertyConfig_Vector();
}

FPropertyConfig_Vector UPropertiesConfigFunctionLibrary::MakeConfigVectorArray(const TArray<FVector>& values, const FPropertyConfigInfo& info)
{
	return FPropertyConfig_Vector();
}

FPropertyConfig_Rotator UPropertiesConfigFunctionLibrary::MakeConfigRotator(const FRotator& value, const FPropertyConfigInfo& info)
{
	return FPropertyConfig_Rotator();
}

FPropertyConfig_Rotator UPropertiesConfigFunctionLibrary::MakeConfigRotatorArray(const TArray<FRotator>& values, const FPropertyConfigInfo& info)
{
	return FPropertyConfig_Rotator();
}

FPropertyConfig_Transform UPropertiesConfigFunctionLibrary::MakeConfigTransform(const FTransform& value, const FPropertyConfigInfo& info)
{
	return FPropertyConfig_Transform();
}

FPropertyConfig_Transform UPropertiesConfigFunctionLibrary::MakeConfigTransformArray(const TArray<FTransform>& values, const FPropertyConfigInfo& info)
{
	return FPropertyConfig_Transform();
}

FPropertyConfig_Vector2D UPropertiesConfigFunctionLibrary::MakeConfigVector2D(const FVector2D& value, const FPropertyConfigInfo& info)
{
	return FPropertyConfig_Vector2D();
}

FPropertyConfig_Vector2D UPropertiesConfigFunctionLibrary::MakeConfigVector2DArray(const TArray<FVector2D>& values, const FPropertyConfigInfo& info)
{
	return FPropertyConfig_Vector2D();
}

FPropertyConfig_LinearColor UPropertiesConfigFunctionLibrary::MakeConfigLinearColor(const FLinearColor& value, const FPropertyConfigInfo& info)
{
	return FPropertyConfig_LinearColor();
}

FPropertyConfig_LinearColor UPropertiesConfigFunctionLibrary::MakeConfigLinearColorArray(const TArray<FLinearColor>& values, const FPropertyConfigInfo& info)
{
	return FPropertyConfig_LinearColor();
}

FPropertyConfig_ActorClassReference UPropertiesConfigFunctionLibrary::MakeConfigActorClassReference(const TSubclassOf<AActor>& value, const TSoftClassPtr<AActor>& baseClass, const FPropertyConfigInfo& info)
{
	return FPropertyConfig_ActorClassReference();
}

FPropertyConfig_ActorClassReference UPropertiesConfigFunctionLibrary::MakeConfigActorClassReferenceArray(const TArray<TSubclassOf<AActor>>& values, const TSoftClassPtr<AActor>& baseClass, const FPropertyConfigInfo& info)
{
	return FPropertyConfig_ActorClassReference();
}

FPropertyConfig_ObjectClassReference UPropertiesConfigFunctionLibrary::MakeConfigObjectClassReference(const TSubclassOf<UObject>& value, const FPropertyConfigInfo& info)
{
	return FPropertyConfig_ObjectClassReference();
}

FPropertyConfig_ObjectClassReference UPropertiesConfigFunctionLibrary::MakeConfigObjectClassReferenceArray(const TArray<TSubclassOf<UObject>>& values, const FPropertyConfigInfo& info)
{
	return FPropertyConfig_ObjectClassReference();
}

FPropertyConfig_ActorComponentClassReference UPropertiesConfigFunctionLibrary::MakeConfigActorComponentClassReference(const TSubclassOf<UActorComponent>& value, const FPropertyConfigInfo& info)
{
	return FPropertyConfig_ActorComponentClassReference();
}

FPropertyConfig_ActorComponentClassReference UPropertiesConfigFunctionLibrary::MakeConfigActorComponentClassReferenceArray(const TArray<TSubclassOf<UActorComponent>>& values, const FPropertyConfigInfo& info)
{
	return FPropertyConfig_ActorComponentClassReference();
}

FPropertyConfig_Texture2DReference UPropertiesConfigFunctionLibrary::MakeConfigTexture2DReference(UTexture2D* value, const FPropertyConfigInfo& info)
{
	return FPropertyConfig_Texture2DReference();
}

FPropertyConfig_Texture2DReference UPropertiesConfigFunctionLibrary::MakeConfigTexture2DReferenceArray(const TArray<UTexture2D*>& values, const FPropertyConfigInfo& info)
{
	return FPropertyConfig_Texture2DReference();
}

FPropertyConfig_MaterialReference UPropertiesConfigFunctionLibrary::MakeConfigMaterialReference(UMaterialInterface* value, const FPropertyConfigInfo& info)
{
	return FPropertyConfig_MaterialReference();
}

FPropertyConfig_MaterialReference UPropertiesConfigFunctionLibrary::MakeConfigMaterialReferenceArray(const TArray<UMaterialInterface*>& values, const FPropertyConfigInfo& info)
{
	return FPropertyConfig_MaterialReference();
}

FPropertyConfig_StaticMeshReference UPropertiesConfigFunctionLibrary::MakeConfigStaticMeshReference(UStaticMesh* value, const FPropertyConfigInfo& info)
{
	return FPropertyConfig_StaticMeshReference();
}

FPropertyConfig_StaticMeshReference UPropertiesConfigFunctionLibrary::MakeConfigStaticMeshReferenceArray(const TArray<UStaticMesh*>& values, const FPropertyConfigInfo& info)
{
	return FPropertyConfig_StaticMeshReference();
}

FPropertyConfig_SkeletalMeshReference UPropertiesConfigFunctionLibrary::MakeConfigSkeletalMeshReference(USkeletalMesh* value, const FPropertyConfigInfo& info)
{
	return FPropertyConfig_SkeletalMeshReference();
}

FPropertyConfig_SkeletalMeshReference UPropertiesConfigFunctionLibrary::MakeConfigSkeletalMeshReferenceArray(const TArray<USkeletalMesh*>& values, const FPropertyConfigInfo& info)
{
	return FPropertyConfig_SkeletalMeshReference();
}

FPropertyConfig_SoundReference UPropertiesConfigFunctionLibrary::MakeConfigSoundReference(USoundBase* value, const FPropertyConfigInfo& info)
{
	return FPropertyConfig_SoundReference();
}

FPropertyConfig_SoundReference UPropertiesConfigFunctionLibrary::MakeConfigSoundReferenceArray(const TArray<USoundBase*>& values, const FPropertyConfigInfo& info)
{
	return FPropertyConfig_SoundReference();
}

FPropertyConfig_NiagaraSystemReference UPropertiesConfigFunctionLibrary::MakeConfigNiagaraSystemReference(UNiagaraSystem* value, const FPropertyConfigInfo& info)
{
	return FPropertyConfig_NiagaraSystemReference();
}

FPropertyConfig_NiagaraSystemReference UPropertiesConfigFunctionLibrary::MakeConfigNiagaraSystemReferenceArray(const TArray<UNiagaraSystem*>& values, const FPropertyConfigInfo& info)
{
	return FPropertyConfig_NiagaraSystemReference();
}

#pragma endregion

#pragma region Properties Config Set Functions

bool UPropertiesConfigFunctionLibrary::SetConfigBool(const AActor* actor, FName name, const FPropertyConfig_Bool& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::SetConfigByte(const AActor* actor, FName name, const FPropertyConfig_Byte& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::SetConfigInteger(const AActor* actor, FName name, const FPropertyConfig_Integer& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::SetConfigInteger64(const AActor* actor, FName name, const FPropertyConfig_Integer64& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::SetConfigFloat(const AActor* actor, FName name, const FPropertyConfig_Float& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::SetConfigString(const AActor* actor, FName name, const FPropertyConfig_String& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::SetConfigVector(const AActor* actor, FName name, const FPropertyConfig_Vector& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::SetConfigRotator(const AActor* actor, FName name, const FPropertyConfig_Rotator& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::SetConfigTransform(const AActor* actor, FName name, const FPropertyConfig_Transform& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::SetConfigVector2D(const AActor* actor, FName name, const FPropertyConfig_Vector2D& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::SetConfigLinearColor(const AActor* actor, FName name, const FPropertyConfig_LinearColor& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::SetConfigActorObjectReference(const AActor* actor, FName name, const FPropertyConfig_ActorObjectReference& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::SetConfigActorClassReference(const AActor* actor, FName name, const FPropertyConfig_ActorClassReference& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::SetConfigObjectClassReference(const AActor* actor, FName name, const FPropertyConfig_ObjectClassReference& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::SetConfigActorComponentClassReference(const AActor* actor, FName name, const FPropertyConfig_ActorComponentClassReference& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::SetConfigTexture2DReference(const AActor* actor, FName name, const FPropertyConfig_Texture2DReference& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::SetConfigMaterialReference(const AActor* actor, FName name, const FPropertyConfig_MaterialReference& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::SetConfigStaticMeshReference(const AActor* actor, FName name, const FPropertyConfig_StaticMeshReference& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::SetConfigSkeletalMeshReference(const AActor* actor, FName name, const FPropertyConfig_SkeletalMeshReference& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::SetConfigSoundReference(const AActor* actor, FName name, const FPropertyConfig_SoundReference& config)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::SetConfigNiagaraSystemReference(const AActor* actor, FName name, const FPropertyConfig_NiagaraSystemReference& config)
{
	return false;
}

#pragma endregion

#pragma region Properties Config Collection Functions

bool UPropertiesConfigFunctionLibrary::GatherPropertyConfigAsCollection(UPropertiesConfigComponent* configComponent, FPropertyConfigCollection& configCollection)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::AddPropertyConfigFromCollection(UPropertiesConfigComponent* configComponent, const FPropertyConfigCollection& configCollection, bool bOverrideProperties)
{
	return false;
}

TArray<AActor*> UPropertiesConfigFunctionLibrary::GetAllActorsContainingPropertiesConfigComponent(UObject* worldContextObject)
{
	return TArray<AActor*>();
}

bool UPropertiesConfigFunctionLibrary::HasPropertyConfig(const UPropertiesConfigComponent* configComponent, const FPropertyConfigEntry& configEntry)
{
	return false;
}

TMap<FName, FPropertyConfigCollection> UPropertiesConfigFunctionLibrary::GatherPropertyConfigCollectionsForAllActors(UObject* worldContextObject, TMap<FName, TSoftClassPtr<AActor>>& actorClasses)
{
	return TMap<FName, FPropertyConfigCollection>();
}

TArray<FPropertyConfigEntry> UPropertiesConfigFunctionLibrary::GatherConfigEntriesFromConfigCollection(const FPropertyConfigCollection& configCollection)
{
	return TArray<FPropertyConfigEntry>();
}

#pragma endregion

#pragma region Property Config Entry Conversion

bool UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigBool(const FPropertyConfigEntry& propertyConfigEntry, FPropertyConfig_Bool& propertyConfig)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigByte(const FPropertyConfigEntry& propertyConfigEntry, FPropertyConfig_Byte& propertyConfig)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigInteger(const FPropertyConfigEntry& propertyConfigEntry, FPropertyConfig_Integer& propertyConfig)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigInteger64(const FPropertyConfigEntry& propertyConfigEntry, FPropertyConfig_Integer64& propertyConfig)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigFloat(const FPropertyConfigEntry& propertyConfigEntry, FPropertyConfig_Float& propertyConfig)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigString(const FPropertyConfigEntry& propertyConfigEntry, FPropertyConfig_String& propertyConfig)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigVector(const FPropertyConfigEntry& propertyConfigEntry, FPropertyConfig_Vector& propertyConfig)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigRotator(const FPropertyConfigEntry& propertyConfigEntry, FPropertyConfig_Rotator& propertyConfig)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigTransform(const FPropertyConfigEntry& propertyConfigEntry, FPropertyConfig_Transform& propertyConfig)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigVector2D(const FPropertyConfigEntry& propertyConfigEntry, FPropertyConfig_Vector2D& propertyConfig)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigLinearColor(const FPropertyConfigEntry& propertyConfigEntry, FPropertyConfig_LinearColor& propertyConfig)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigActorObjectReference(const FPropertyConfigEntry& propertyConfigEntry, FPropertyConfig_ActorObjectReference& propertyConfig)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigActorClassReference(const FPropertyConfigEntry& propertyConfigEntry, FPropertyConfig_ActorClassReference& propertyConfig)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigObjectClassReference(const FPropertyConfigEntry& propertyConfigEntry, FPropertyConfig_ObjectClassReference& propertyConfig)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigActorComponentClassReference(const FPropertyConfigEntry& propertyConfigEntry, FPropertyConfig_ActorComponentClassReference& propertyConfig)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigTexture2DReference(const FPropertyConfigEntry& propertyConfigEntry, FPropertyConfig_Texture2DReference& propertyConfig)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigMaterialReference(const FPropertyConfigEntry& propertyConfigEntry, FPropertyConfig_MaterialReference& propertyConfig)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigStaticMeshReference(const FPropertyConfigEntry& propertyConfigEntry, FPropertyConfig_StaticMeshReference& propertyConfig)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigSkeletalMeshReference(const FPropertyConfigEntry& propertyConfigEntry, FPropertyConfig_SkeletalMeshReference& propertyConfig)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigSoundReference(const FPropertyConfigEntry& propertyConfigEntry, FPropertyConfig_SoundReference& propertyConfig)
{
	return false;
}

bool UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigNiagaraSystemReference(const FPropertyConfigEntry& propertyConfigEntry, FPropertyConfig_NiagaraSystemReference& propertyConfig)
{
	return false;
}

#pragma endregion

bool UPropertiesConfigFunctionLibrary::GetGameplayInteropDataTypeFromObjectPath(const FString& objectPath, TEnumAsByte<EGameplayInteropDataType>& dataType)
{
	return false;
}