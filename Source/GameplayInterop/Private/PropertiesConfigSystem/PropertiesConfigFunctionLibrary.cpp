//	Copyright © 2027 Robin Hasenbach
//	SPDX-License-Identifier: Apache-2.0
//
//=============================================================================
//	PLUGIN:		GameplayInterop
//	MODULE:		GameplayInterop
//	FILE:		PropertiesConfigFunctionLibrary.cpp
//
//	DESCRIPTION:
//	Implements utility functions for creating, retrieving, converting,
//	and managing Property Configurations.
//=============================================================================

#include "PropertiesConfigSystem/PropertiesConfigFunctionLibrary.h"
#include "Engine/World.h"
#include "EngineUtils.h"

bool UPropertiesConfigFunctionLibrary::CheckForConfigComponent(const AActor* Actor)
{
	if (!IsValid(Actor))
	{
		return false;
	}

	return IsValid(Actor->FindComponentByClass<UPropertiesConfigComponent>());
}

UPropertiesConfigComponent* UPropertiesConfigFunctionLibrary::GetConfigComponent(const AActor* Actor)
{
	if (!IsValid(Actor))
	{
		return nullptr;
	}

	return Actor->FindComponentByClass<UPropertiesConfigComponent>();
}

UPropertiesConfigComponent* UPropertiesConfigFunctionLibrary::EnsureSingleConfigComponent(AActor* Actor, bool AddConfigComponentIfMissing)
{
	if (!IsValid(Actor))
	{
		return nullptr;
	}

	if (!Actor->GetIsReplicated())
	{
		Actor->SetReplicates(true);
	}

	TArray<UPropertiesConfigComponent*> Components;
	Actor->GetComponents<UPropertiesConfigComponent>(Components);
	Components.RemoveAll([](const UPropertiesConfigComponent* Comp) { return !IsValid(Comp); });

	UPropertiesConfigComponent* Active = nullptr;

	if (Components.Num() == 0)
	{
		if (!AddConfigComponentIfMissing)
		{
			return nullptr;
		}

		Active = Cast<UPropertiesConfigComponent>(
			Actor->AddComponentByClass(UPropertiesConfigComponent::StaticClass(), false, FTransform::Identity, true));
		if (IsValid(Active))
		{
			Active->bActiveConfigComponent = true;
			Actor->FinishAddComponent(Active, false, FTransform::Identity);
		}
		return Active;
	}

	for (UPropertiesConfigComponent* Comp : Components)
	{
		if (Comp->bActiveConfigComponent)
		{
			Active = Comp;
			break;
		}
	}

	if (!IsValid(Active))
	{
		Active = Components[0];
	}

	for (UPropertiesConfigComponent* Comp : Components)
	{
		if (Comp != Active)
		{
			Comp->DestroyComponent(false);
		}
	}

	Active->bActiveConfigComponent = true;
	return Active;
}

TArray<UPropertiesConfigComponent*> UPropertiesConfigFunctionLibrary::FindOtherConfigComponentsOnActor(UPropertiesConfigComponent* KnownConfigComponent, AActor* Actor)
{
	TArray<UPropertiesConfigComponent*> Result;
	if (!IsValid(Actor))
	{
		return Result;
	}

	TArray<UPropertiesConfigComponent*> Components;
	Actor->GetComponents<UPropertiesConfigComponent>(Components);
	for (UPropertiesConfigComponent* Comp : Components)
	{
		if (IsValid(Comp) && Comp != KnownConfigComponent)
		{
			Result.Add(Comp);
		}
	}
	return Result;
}

#pragma region Properties Config Create Functions

bool UPropertiesConfigFunctionLibrary::CreatePropertyBool(const AActor* actor, FName name, const FPropertyConfig_Bool& config)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone() || Comp->Configs_Bool.Contains(name)) { return false; }
	Comp->Configs_Bool.Add(name, config);
	return true;
}

bool UPropertiesConfigFunctionLibrary::CreatePropertyByte(const AActor* actor, FName name, const FPropertyConfig_Byte& config)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone() || Comp->Configs_Byte.Contains(name)) { return false; }
	Comp->Configs_Byte.Add(name, config);
	return true;
}

bool UPropertiesConfigFunctionLibrary::CreatePropertyInteger(const AActor* actor, FName name, const FPropertyConfig_Integer& config)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone() || Comp->Configs_Integer.Contains(name)) { return false; }
	Comp->Configs_Integer.Add(name, config);
	return true;
}

bool UPropertiesConfigFunctionLibrary::CreatePropertyInteger64(const AActor* actor, FName name, const FPropertyConfig_Integer64& config)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone() || Comp->Configs_Integer64.Contains(name)) { return false; }
	Comp->Configs_Integer64.Add(name, config);
	return true;
}

bool UPropertiesConfigFunctionLibrary::CreatePropertyFloat(const AActor* actor, FName name, const FPropertyConfig_Float& config)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone() || Comp->Configs_Float.Contains(name)) { return false; }
	Comp->Configs_Float.Add(name, config);
	return true;
}

bool UPropertiesConfigFunctionLibrary::CreatePropertyString(const AActor* actor, FName name, const FPropertyConfig_String& config)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone() || Comp->Configs_String.Contains(name)) { return false; }
	Comp->Configs_String.Add(name, config);
	return true;
}

bool UPropertiesConfigFunctionLibrary::CreatePropertyVector(const AActor* actor, FName name, const FPropertyConfig_Vector& config)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone() || Comp->Configs_Vector.Contains(name)) { return false; }
	Comp->Configs_Vector.Add(name, config);
	return true;
}

bool UPropertiesConfigFunctionLibrary::CreatePropertyRotator(const AActor* actor, FName name, const FPropertyConfig_Rotator& config)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone() || Comp->Configs_Rotator.Contains(name)) { return false; }
	Comp->Configs_Rotator.Add(name, config);
	return true;
}

bool UPropertiesConfigFunctionLibrary::CreatePropertyTransform(const AActor* actor, FName name, const FPropertyConfig_Transform& config)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone() || Comp->Configs_Transform.Contains(name)) { return false; }
	Comp->Configs_Transform.Add(name, config);
	return true;
}

bool UPropertiesConfigFunctionLibrary::CreatePropertyVector2D(const AActor* actor, FName name, const FPropertyConfig_Vector2D& config)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone() || Comp->Configs_Vector2D.Contains(name)) { return false; }
	Comp->Configs_Vector2D.Add(name, config);
	return true;
}

bool UPropertiesConfigFunctionLibrary::CreatePropertyLinearColor(const AActor* actor, FName name, const FPropertyConfig_LinearColor& config)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone() || Comp->Configs_LinearColor.Contains(name)) { return false; }
	Comp->Configs_LinearColor.Add(name, config);
	return true;
}

bool UPropertiesConfigFunctionLibrary::CreatePropertyActorObjectReference(const AActor* actor, FName name, const FPropertyConfig_ActorObjectReference& config)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone() || Comp->Configs_ActorObjectReference.Contains(name)) { return false; }
	Comp->Configs_ActorObjectReference.Add(name, config);
	return true;
}

bool UPropertiesConfigFunctionLibrary::CreatePropertyActorClassReference(const AActor* actor, FName name, const FPropertyConfig_ActorClassReference& config)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone() || Comp->Configs_ActorClassReference.Contains(name)) { return false; }
	Comp->Configs_ActorClassReference.Add(name, config);
	return true;
}

bool UPropertiesConfigFunctionLibrary::CreatePropertyObjectClassReference(const AActor* actor, FName name, const FPropertyConfig_ObjectClassReference& config)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone() || Comp->Configs_ObjectClassReference.Contains(name)) { return false; }
	Comp->Configs_ObjectClassReference.Add(name, config);
	return true;
}

bool UPropertiesConfigFunctionLibrary::CreatePropertyActorComponentClassReference(const AActor* actor, FName name, const FPropertyConfig_ActorComponentClassReference& config)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone() || Comp->Configs_ActorComponentClassReference.Contains(name)) { return false; }
	Comp->Configs_ActorComponentClassReference.Add(name, config);
	return true;
}

bool UPropertiesConfigFunctionLibrary::CreatePropertyTexture2DReference(const AActor* actor, FName name, const FPropertyConfig_Texture2DReference& config)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone() || Comp->Configs_Texture2DReference.Contains(name)) { return false; }
	Comp->Configs_Texture2DReference.Add(name, config);
	return true;
}

bool UPropertiesConfigFunctionLibrary::CreatePropertyMaterialReference(const AActor* actor, FName name, const FPropertyConfig_MaterialReference& config)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone() || Comp->Configs_MaterialReference.Contains(name)) { return false; }
	Comp->Configs_MaterialReference.Add(name, config);
	return true;
}

bool UPropertiesConfigFunctionLibrary::CreatePropertyStaticMeshReference(const AActor* actor, FName name, const FPropertyConfig_StaticMeshReference& config)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone() || Comp->Configs_StaticMeshReference.Contains(name)) { return false; }
	Comp->Configs_StaticMeshReference.Add(name, config);
	return true;
}

bool UPropertiesConfigFunctionLibrary::CreatePropertySkeletalMeshReference(const AActor* actor, FName name, const FPropertyConfig_SkeletalMeshReference& config)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone() || Comp->Configs_SkeletalMeshReference.Contains(name)) { return false; }
	Comp->Configs_SkeletalMeshReference.Add(name, config);
	return true;
}

bool UPropertiesConfigFunctionLibrary::CreatePropertySoundReference(const AActor* actor, FName name, const FPropertyConfig_SoundReference& config)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone() || Comp->Configs_SoundReference.Contains(name)) { return false; }
	Comp->Configs_SoundReference.Add(name, config);
	return true;
}

bool UPropertiesConfigFunctionLibrary::CreatePropertyNiagaraSystemReference(const AActor* actor, FName name, const FPropertyConfig_NiagaraSystemReference& config)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone() || Comp->Configs_NiagaraSystemReference.Contains(name)) { return false; }
	Comp->Configs_NiagaraSystemReference.Add(name, config);
	return true;
}

#pragma endregion

#pragma region Properties Config Remove Functions

bool UPropertiesConfigFunctionLibrary::RemovePropertyBool(const AActor* actor, FName name)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone()) { return false; }
	return Comp->Configs_Bool.Remove(name) > 0;
}

bool UPropertiesConfigFunctionLibrary::RemovePropertyByte(const AActor* actor, FName name)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone()) { return false; }
	return Comp->Configs_Byte.Remove(name) > 0;
}

bool UPropertiesConfigFunctionLibrary::RemovePropertyInteger(const AActor* actor, FName name)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone()) { return false; }
	return Comp->Configs_Integer.Remove(name) > 0;
}

bool UPropertiesConfigFunctionLibrary::RemovePropertyInteger64(const AActor* actor, FName name)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone()) { return false; }
	return Comp->Configs_Integer64.Remove(name) > 0;
}

bool UPropertiesConfigFunctionLibrary::RemovePropertyFloat(const AActor* actor, FName name)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone()) { return false; }
	return Comp->Configs_Float.Remove(name) > 0;
}

bool UPropertiesConfigFunctionLibrary::RemovePropertyString(const AActor* actor, FName name)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone()) { return false; }
	return Comp->Configs_String.Remove(name) > 0;
}

bool UPropertiesConfigFunctionLibrary::RemovePropertyVector(const AActor* actor, FName name)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone()) { return false; }
	return Comp->Configs_Vector.Remove(name) > 0;
}

bool UPropertiesConfigFunctionLibrary::RemovePropertyRotator(const AActor* actor, FName name)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone()) { return false; }
	return Comp->Configs_Rotator.Remove(name) > 0;
}

bool UPropertiesConfigFunctionLibrary::RemovePropertyTransform(const AActor* actor, FName name)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone()) { return false; }
	return Comp->Configs_Transform.Remove(name) > 0;
}

bool UPropertiesConfigFunctionLibrary::RemovePropertyVector2D(const AActor* actor, FName name)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone()) { return false; }
	return Comp->Configs_Vector2D.Remove(name) > 0;
}

bool UPropertiesConfigFunctionLibrary::RemovePropertyLinearColor(const AActor* actor, FName name)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone()) { return false; }
	return Comp->Configs_LinearColor.Remove(name) > 0;
}

bool UPropertiesConfigFunctionLibrary::RemovePropertyActorObjectReference(const AActor* actor, FName name)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone()) { return false; }
	return Comp->Configs_ActorObjectReference.Remove(name) > 0;
}

bool UPropertiesConfigFunctionLibrary::RemovePropertyActorClassReference(const AActor* actor, FName name)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone()) { return false; }
	return Comp->Configs_ActorClassReference.Remove(name) > 0;
}

bool UPropertiesConfigFunctionLibrary::RemovePropertyObjectClassReference(const AActor* actor, FName name)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone()) { return false; }
	return Comp->Configs_ObjectClassReference.Remove(name) > 0;
}

bool UPropertiesConfigFunctionLibrary::RemovePropertyActorComponentClassReference(const AActor* actor, FName name)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone()) { return false; }
	return Comp->Configs_ActorComponentClassReference.Remove(name) > 0;
}

bool UPropertiesConfigFunctionLibrary::RemovePropertyTexture2DReference(const AActor* actor, FName name)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone()) { return false; }
	return Comp->Configs_Texture2DReference.Remove(name) > 0;
}

bool UPropertiesConfigFunctionLibrary::RemovePropertyMaterialReference(const AActor* actor, FName name)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone()) { return false; }
	return Comp->Configs_MaterialReference.Remove(name) > 0;
}

bool UPropertiesConfigFunctionLibrary::RemovePropertyStaticMeshReference(const AActor* actor, FName name)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone()) { return false; }
	return Comp->Configs_StaticMeshReference.Remove(name) > 0;
}

bool UPropertiesConfigFunctionLibrary::RemovePropertySkeletalMeshReference(const AActor* actor, FName name)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone()) { return false; }
	return Comp->Configs_SkeletalMeshReference.Remove(name) > 0;
}

bool UPropertiesConfigFunctionLibrary::RemovePropertySoundReference(const AActor* actor, FName name)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone()) { return false; }
	return Comp->Configs_SoundReference.Remove(name) > 0;
}

bool UPropertiesConfigFunctionLibrary::RemovePropertyNiagaraSystemReference(const AActor* actor, FName name)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone()) { return false; }
	return Comp->Configs_NiagaraSystemReference.Remove(name) > 0;
}

#pragma endregion

#pragma region Properties Config Get Functions

bool UPropertiesConfigFunctionLibrary::GetConfigBool(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_Bool& config)
{
	const UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone()) { return false; }
	const FPropertyConfig_Bool* Found = Comp->Configs_Bool.Find(name);
	if (!Found || Found->IsArray != bIsArray) { return false; }
	config = *Found;
	return true;
}

bool UPropertiesConfigFunctionLibrary::GetConfigByte(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_Byte& config)
{
	const UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone()) { return false; }
	const FPropertyConfig_Byte* Found = Comp->Configs_Byte.Find(name);
	if (!Found || Found->IsArray != bIsArray) { return false; }
	config = *Found;
	return true;
}

bool UPropertiesConfigFunctionLibrary::GetConfigInteger(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_Integer& config)
{
	const UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone()) { return false; }
	const FPropertyConfig_Integer* Found = Comp->Configs_Integer.Find(name);
	if (!Found || Found->IsArray != bIsArray) { return false; }
	config = *Found;
	return true;
}

bool UPropertiesConfigFunctionLibrary::GetConfigInteger64(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_Integer64& config)
{
	const UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone()) { return false; }
	const FPropertyConfig_Integer64* Found = Comp->Configs_Integer64.Find(name);
	if (!Found || Found->IsArray != bIsArray) { return false; }
	config = *Found;
	return true;
}

bool UPropertiesConfigFunctionLibrary::GetConfigFloat(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_Float& config)
{
	const UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone()) { return false; }
	const FPropertyConfig_Float* Found = Comp->Configs_Float.Find(name);
	if (!Found || Found->IsArray != bIsArray) { return false; }
	config = *Found;
	return true;
}

bool UPropertiesConfigFunctionLibrary::GetConfigString(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_String& config)
{
	const UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone()) { return false; }
	const FPropertyConfig_String* Found = Comp->Configs_String.Find(name);
	if (!Found || Found->IsArray != bIsArray) { return false; }
	config = *Found;
	return true;
}

bool UPropertiesConfigFunctionLibrary::GetConfigVector(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_Vector& config)
{
	const UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone()) { return false; }
	const FPropertyConfig_Vector* Found = Comp->Configs_Vector.Find(name);
	if (!Found || Found->IsArray != bIsArray) { return false; }
	config = *Found;
	return true;
}

bool UPropertiesConfigFunctionLibrary::GetConfigRotator(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_Rotator& config)
{
	const UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone()) { return false; }
	const FPropertyConfig_Rotator* Found = Comp->Configs_Rotator.Find(name);
	if (!Found || Found->IsArray != bIsArray) { return false; }
	config = *Found;
	return true;
}

bool UPropertiesConfigFunctionLibrary::GetConfigTransform(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_Transform& config)
{
	const UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone()) { return false; }
	const FPropertyConfig_Transform* Found = Comp->Configs_Transform.Find(name);
	if (!Found || Found->IsArray != bIsArray) { return false; }
	config = *Found;
	return true;
}

bool UPropertiesConfigFunctionLibrary::GetConfigVector2D(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_Vector2D& config)
{
	const UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone()) { return false; }
	const FPropertyConfig_Vector2D* Found = Comp->Configs_Vector2D.Find(name);
	if (!Found || Found->IsArray != bIsArray) { return false; }
	config = *Found;
	return true;
}

bool UPropertiesConfigFunctionLibrary::GetConfigLinearColor(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_LinearColor& config)
{
	const UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone()) { return false; }
	const FPropertyConfig_LinearColor* Found = Comp->Configs_LinearColor.Find(name);
	if (!Found || Found->IsArray != bIsArray) { return false; }
	config = *Found;
	return true;
}

bool UPropertiesConfigFunctionLibrary::GetConfigActorObjectReference(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_ActorObjectReference& config)
{
	const UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone()) { return false; }
	const FPropertyConfig_ActorObjectReference* Found = Comp->Configs_ActorObjectReference.Find(name);
	if (!Found || Found->IsArray != bIsArray) { return false; }
	config = *Found;
	return true;
}

bool UPropertiesConfigFunctionLibrary::GetConfigActorClassReference(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_ActorClassReference& config)
{
	const UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone()) { return false; }
	const FPropertyConfig_ActorClassReference* Found = Comp->Configs_ActorClassReference.Find(name);
	if (!Found || Found->IsArray != bIsArray) { return false; }
	config = *Found;
	return true;
}

bool UPropertiesConfigFunctionLibrary::GetConfigObjectClassReference(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_ObjectClassReference& config)
{
	const UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone()) { return false; }
	const FPropertyConfig_ObjectClassReference* Found = Comp->Configs_ObjectClassReference.Find(name);
	if (!Found || Found->IsArray != bIsArray) { return false; }
	config = *Found;
	return true;
}

bool UPropertiesConfigFunctionLibrary::GetConfigActorComponentClassReference(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_ActorComponentClassReference& config)
{
	const UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone()) { return false; }
	const FPropertyConfig_ActorComponentClassReference* Found = Comp->Configs_ActorComponentClassReference.Find(name);
	if (!Found || Found->IsArray != bIsArray) { return false; }
	config = *Found;
	return true;
}

bool UPropertiesConfigFunctionLibrary::GetConfigTexture2DReference(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_Texture2DReference& config)
{
	const UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone()) { return false; }
	const FPropertyConfig_Texture2DReference* Found = Comp->Configs_Texture2DReference.Find(name);
	if (!Found || Found->IsArray != bIsArray) { return false; }
	config = *Found;
	return true;
}

bool UPropertiesConfigFunctionLibrary::GetConfigMaterialReference(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_MaterialReference& config)
{
	const UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone()) { return false; }
	const FPropertyConfig_MaterialReference* Found = Comp->Configs_MaterialReference.Find(name);
	if (!Found || Found->IsArray != bIsArray) { return false; }
	config = *Found;
	return true;
}

bool UPropertiesConfigFunctionLibrary::GetConfigStaticMeshReference(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_StaticMeshReference& config)
{
	const UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone()) { return false; }
	const FPropertyConfig_StaticMeshReference* Found = Comp->Configs_StaticMeshReference.Find(name);
	if (!Found || Found->IsArray != bIsArray) { return false; }
	config = *Found;
	return true;
}

bool UPropertiesConfigFunctionLibrary::GetConfigSkeletalMeshReference(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_SkeletalMeshReference& config)
{
	const UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone()) { return false; }
	const FPropertyConfig_SkeletalMeshReference* Found = Comp->Configs_SkeletalMeshReference.Find(name);
	if (!Found || Found->IsArray != bIsArray) { return false; }
	config = *Found;
	return true;
}

bool UPropertiesConfigFunctionLibrary::GetConfigSoundReference(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_SoundReference& config)
{
	const UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone()) { return false; }
	const FPropertyConfig_SoundReference* Found = Comp->Configs_SoundReference.Find(name);
	if (!Found || Found->IsArray != bIsArray) { return false; }
	config = *Found;
	return true;
}

bool UPropertiesConfigFunctionLibrary::GetConfigNiagaraSystemReference(const AActor* actor, FName name, bool bIsArray, FPropertyConfig_NiagaraSystemReference& config)
{
	const UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone()) { return false; }
	const FPropertyConfig_NiagaraSystemReference* Found = Comp->Configs_NiagaraSystemReference.Find(name);
	if (!Found || Found->IsArray != bIsArray) { return false; }
	config = *Found;
	return true;
}

#pragma endregion

#pragma region Properties Config Make Functions

FPropertyConfig_Bool UPropertiesConfigFunctionLibrary::MakeConfigBool(bool value, TEnumAsByte<EGameplayInteropBooleanType> type, const FPropertyConfigInfo& info)
{
	FPropertyConfig_Bool Out;
	Out.Info = info;
	Out.Value = value;
	Out.Type = type;
	Out.IsArray = false;
	return Out;
}

FPropertyConfig_Bool UPropertiesConfigFunctionLibrary::MakeConfigBoolArray(const TArray<bool>& values, TEnumAsByte<EGameplayInteropBooleanType> type, const FPropertyConfigInfo& info)
{
	FPropertyConfig_Bool Out;
	Out.Info = info;
	Out.Values = values;
	Out.Type = type;
	Out.IsArray = true;
	return Out;
}

FPropertyConfig_Byte UPropertiesConfigFunctionLibrary::MakeConfigByte(uint8 value, TEnumAsByte<EGameplayInteropUnitsOfMeasurement> unit, bool clampMinimum, uint8 minimumValue, bool clampMaximum, uint8 maximumValue, bool useAsEnum, const TMap<uint8, FString>& enumOptions, const FPropertyConfigInfo& info)
{
	FPropertyConfig_Byte Out;
	Out.Info = info;
	Out.Value = value;
	if (clampMinimum) { Out.Value = FMath::Max(Out.Value, minimumValue); }
	if (clampMaximum) { Out.Value = FMath::Min(Out.Value, maximumValue); }

	Out.UnitType = GameplayInteropUnits::GetUnitType(unit);
	Out.UnitRatio = GameplayInteropUnits::GetUnitForRatio(unit);
	Out.UnitTime = GameplayInteropUnits::GetUnitForTime(unit);
	Out.UnitDistanceAndLength = GameplayInteropUnits::GetUnitForDistanceAndLength(unit);
	Out.UnitVelocityAndSpeed = GameplayInteropUnits::GetUnitForVelocityAndSpeed(unit);
	Out.UnitAcceleration = GameplayInteropUnits::GetUnitForAcceleration(unit);
	Out.UnitAngles = GameplayInteropUnits::GetUnitForAngles(unit);
	Out.UnitAngularVelocity = GameplayInteropUnits::GetUnitForAngularVelocity(unit);
	Out.UnitLuminousFlux = GameplayInteropUnits::GetUnitForLuminousFlux(unit);
	Out.UnitLuminousIntensity = GameplayInteropUnits::GetUnitForLuminousIntensity(unit);
	Out.UnitIlluminance = GameplayInteropUnits::GetUnitForIlluminance(unit);
	Out.UnitLuminance = GameplayInteropUnits::GetUnitForLuminance(unit);
	Out.UnitTemperature = GameplayInteropUnits::GetUnitForTemperature(unit);
	Out.UnitMass = GameplayInteropUnits::GetUnitForMass(unit);
	Out.UnitDensity = GameplayInteropUnits::GetUnitForDensity(unit);
	Out.UnitPressure = GameplayInteropUnits::GetUnitForPressure(unit);
	Out.UnitDigitalInformation = GameplayInteropUnits::GetUnitForDigitalInformation(unit);
	Out.UnitFrequency = GameplayInteropUnits::GetUnitForFrequency(unit);
	Out.UnitElectricalCurrent = GameplayInteropUnits::GetUnitForElectricalCurrent(unit);
	Out.UnitElectricalVoltage = GameplayInteropUnits::GetUnitForElectricalVoltage(unit);
	Out.UnitElectricalResistance = GameplayInteropUnits::GetUnitForElectricalResistance(unit);
	Out.UnitElectricalPower = GameplayInteropUnits::GetUnitForElectricalPower(unit);
	Out.UnitElectricalCharge = GameplayInteropUnits::GetUnitForElectricalCharge(unit);
	Out.UnitElectricalEnergy = GameplayInteropUnits::GetUnitForElectricalEnergy(unit);
	Out.UnitElectricalPowerConsumption = GameplayInteropUnits::GetUnitForElectricalPowerConsumption(unit);

	Out.ClampMinimum = clampMinimum;
	Out.MinimumValue = minimumValue;
	Out.ClampMaximum = clampMaximum;
	Out.MaximumValue = maximumValue;
	Out.UseAsEnum = useAsEnum;
	Out.EnumOptions = enumOptions;
	Out.IsArray = false;

	return Out;
}

FPropertyConfig_Byte UPropertiesConfigFunctionLibrary::MakeConfigByteArray(const TArray<uint8>& values, TEnumAsByte<EGameplayInteropUnitsOfMeasurement> unit, bool clampMinimum, uint8 minimumValue, bool clampMaximum, uint8 maximumValue, bool useAsEnum, const TMap<uint8, FString>& enumOptions, const FPropertyConfigInfo& info)
{
	FPropertyConfig_Byte Out;
	Out.Info = info;
	Out.Values = values;

	Out.UnitType = GameplayInteropUnits::GetUnitType(unit);
	Out.UnitRatio = GameplayInteropUnits::GetUnitForRatio(unit);
	Out.UnitTime = GameplayInteropUnits::GetUnitForTime(unit);
	Out.UnitDistanceAndLength = GameplayInteropUnits::GetUnitForDistanceAndLength(unit);
	Out.UnitVelocityAndSpeed = GameplayInteropUnits::GetUnitForVelocityAndSpeed(unit);
	Out.UnitAcceleration = GameplayInteropUnits::GetUnitForAcceleration(unit);
	Out.UnitAngles = GameplayInteropUnits::GetUnitForAngles(unit);
	Out.UnitAngularVelocity = GameplayInteropUnits::GetUnitForAngularVelocity(unit);
	Out.UnitLuminousFlux = GameplayInteropUnits::GetUnitForLuminousFlux(unit);
	Out.UnitLuminousIntensity = GameplayInteropUnits::GetUnitForLuminousIntensity(unit);
	Out.UnitIlluminance = GameplayInteropUnits::GetUnitForIlluminance(unit);
	Out.UnitLuminance = GameplayInteropUnits::GetUnitForLuminance(unit);
	Out.UnitTemperature = GameplayInteropUnits::GetUnitForTemperature(unit);
	Out.UnitMass = GameplayInteropUnits::GetUnitForMass(unit);
	Out.UnitDensity = GameplayInteropUnits::GetUnitForDensity(unit);
	Out.UnitPressure = GameplayInteropUnits::GetUnitForPressure(unit);
	Out.UnitDigitalInformation = GameplayInteropUnits::GetUnitForDigitalInformation(unit);
	Out.UnitFrequency = GameplayInteropUnits::GetUnitForFrequency(unit);
	Out.UnitElectricalCurrent = GameplayInteropUnits::GetUnitForElectricalCurrent(unit);
	Out.UnitElectricalVoltage = GameplayInteropUnits::GetUnitForElectricalVoltage(unit);
	Out.UnitElectricalResistance = GameplayInteropUnits::GetUnitForElectricalResistance(unit);
	Out.UnitElectricalPower = GameplayInteropUnits::GetUnitForElectricalPower(unit);
	Out.UnitElectricalCharge = GameplayInteropUnits::GetUnitForElectricalCharge(unit);
	Out.UnitElectricalEnergy = GameplayInteropUnits::GetUnitForElectricalEnergy(unit);
	Out.UnitElectricalPowerConsumption = GameplayInteropUnits::GetUnitForElectricalPowerConsumption(unit);

	Out.ClampMinimum = clampMinimum;
	Out.MinimumValue = minimumValue;
	Out.ClampMaximum = clampMaximum;
	Out.MaximumValue = maximumValue;
	Out.UseAsEnum = useAsEnum;
	Out.EnumOptions = enumOptions;
	Out.IsArray = true;

	return Out;
}

FPropertyConfig_Integer UPropertiesConfigFunctionLibrary::MakeConfigInteger(int32 value, TEnumAsByte<EGameplayInteropUnitsOfMeasurement> unit, bool clampMinimum, int32 minimumValue, bool clampMaximum, int32 maximumValue, const FPropertyConfigInfo& info)
{
	FPropertyConfig_Integer Out;
	Out.Info = info;
	Out.Value = value;
	if (clampMinimum) { Out.Value = FMath::Max(Out.Value, minimumValue); }
	if (clampMaximum) { Out.Value = FMath::Min(Out.Value, maximumValue); }

	Out.UnitType = GameplayInteropUnits::GetUnitType(unit);
	Out.UnitRatio = GameplayInteropUnits::GetUnitForRatio(unit);
	Out.UnitTime = GameplayInteropUnits::GetUnitForTime(unit);
	Out.UnitDistanceAndLength = GameplayInteropUnits::GetUnitForDistanceAndLength(unit);
	Out.UnitVelocityAndSpeed = GameplayInteropUnits::GetUnitForVelocityAndSpeed(unit);
	Out.UnitAcceleration = GameplayInteropUnits::GetUnitForAcceleration(unit);
	Out.UnitAngles = GameplayInteropUnits::GetUnitForAngles(unit);
	Out.UnitAngularVelocity = GameplayInteropUnits::GetUnitForAngularVelocity(unit);
	Out.UnitLuminousFlux = GameplayInteropUnits::GetUnitForLuminousFlux(unit);
	Out.UnitLuminousIntensity = GameplayInteropUnits::GetUnitForLuminousIntensity(unit);
	Out.UnitIlluminance = GameplayInteropUnits::GetUnitForIlluminance(unit);
	Out.UnitLuminance = GameplayInteropUnits::GetUnitForLuminance(unit);
	Out.UnitTemperature = GameplayInteropUnits::GetUnitForTemperature(unit);
	Out.UnitMass = GameplayInteropUnits::GetUnitForMass(unit);
	Out.UnitDensity = GameplayInteropUnits::GetUnitForDensity(unit);
	Out.UnitPressure = GameplayInteropUnits::GetUnitForPressure(unit);
	Out.UnitDigitalInformation = GameplayInteropUnits::GetUnitForDigitalInformation(unit);
	Out.UnitFrequency = GameplayInteropUnits::GetUnitForFrequency(unit);
	Out.UnitElectricalCurrent = GameplayInteropUnits::GetUnitForElectricalCurrent(unit);
	Out.UnitElectricalVoltage = GameplayInteropUnits::GetUnitForElectricalVoltage(unit);
	Out.UnitElectricalResistance = GameplayInteropUnits::GetUnitForElectricalResistance(unit);
	Out.UnitElectricalPower = GameplayInteropUnits::GetUnitForElectricalPower(unit);
	Out.UnitElectricalCharge = GameplayInteropUnits::GetUnitForElectricalCharge(unit);
	Out.UnitElectricalEnergy = GameplayInteropUnits::GetUnitForElectricalEnergy(unit);
	Out.UnitElectricalPowerConsumption = GameplayInteropUnits::GetUnitForElectricalPowerConsumption(unit);

	Out.ClampMinimum = clampMinimum;
	Out.MinimumValue = minimumValue;
	Out.ClampMaximum = clampMaximum;
	Out.MaximumValue = maximumValue;
	Out.IsArray = false;

	return Out;
}

FPropertyConfig_Integer UPropertiesConfigFunctionLibrary::MakeConfigIntegerArray(const TArray<int32>& values, TEnumAsByte<EGameplayInteropUnitsOfMeasurement> unit, bool clampMinimum, int32 minimumValue, bool clampMaximum, int32 maximumValue, const FPropertyConfigInfo& info)
{
	FPropertyConfig_Integer Out;
	Out.Info = info;
	Out.Values = values;

	Out.UnitType = GameplayInteropUnits::GetUnitType(unit);
	Out.UnitRatio = GameplayInteropUnits::GetUnitForRatio(unit);
	Out.UnitTime = GameplayInteropUnits::GetUnitForTime(unit);
	Out.UnitDistanceAndLength = GameplayInteropUnits::GetUnitForDistanceAndLength(unit);
	Out.UnitVelocityAndSpeed = GameplayInteropUnits::GetUnitForVelocityAndSpeed(unit);
	Out.UnitAcceleration = GameplayInteropUnits::GetUnitForAcceleration(unit);
	Out.UnitAngles = GameplayInteropUnits::GetUnitForAngles(unit);
	Out.UnitAngularVelocity = GameplayInteropUnits::GetUnitForAngularVelocity(unit);
	Out.UnitLuminousFlux = GameplayInteropUnits::GetUnitForLuminousFlux(unit);
	Out.UnitLuminousIntensity = GameplayInteropUnits::GetUnitForLuminousIntensity(unit);
	Out.UnitIlluminance = GameplayInteropUnits::GetUnitForIlluminance(unit);
	Out.UnitLuminance = GameplayInteropUnits::GetUnitForLuminance(unit);
	Out.UnitTemperature = GameplayInteropUnits::GetUnitForTemperature(unit);
	Out.UnitMass = GameplayInteropUnits::GetUnitForMass(unit);
	Out.UnitDensity = GameplayInteropUnits::GetUnitForDensity(unit);
	Out.UnitPressure = GameplayInteropUnits::GetUnitForPressure(unit);
	Out.UnitDigitalInformation = GameplayInteropUnits::GetUnitForDigitalInformation(unit);
	Out.UnitFrequency = GameplayInteropUnits::GetUnitForFrequency(unit);
	Out.UnitElectricalCurrent = GameplayInteropUnits::GetUnitForElectricalCurrent(unit);
	Out.UnitElectricalVoltage = GameplayInteropUnits::GetUnitForElectricalVoltage(unit);
	Out.UnitElectricalResistance = GameplayInteropUnits::GetUnitForElectricalResistance(unit);
	Out.UnitElectricalPower = GameplayInteropUnits::GetUnitForElectricalPower(unit);
	Out.UnitElectricalCharge = GameplayInteropUnits::GetUnitForElectricalCharge(unit);
	Out.UnitElectricalEnergy = GameplayInteropUnits::GetUnitForElectricalEnergy(unit);
	Out.UnitElectricalPowerConsumption = GameplayInteropUnits::GetUnitForElectricalPowerConsumption(unit);

	Out.ClampMinimum = clampMinimum;
	Out.MinimumValue = minimumValue;
	Out.ClampMaximum = clampMaximum;
	Out.MaximumValue = maximumValue;
	Out.IsArray = true;

	return Out;
}

FPropertyConfig_Integer64 UPropertiesConfigFunctionLibrary::MakeConfigInteger64(int64 value, TEnumAsByte<EGameplayInteropUnitsOfMeasurement> unit, bool clampMinimum, int64 minimumValue, bool clampMaximum, int64 maximumValue, const FPropertyConfigInfo& info)
{
	FPropertyConfig_Integer64 Out;
	Out.Info = info;
	Out.Value = value;
	if (clampMinimum) { Out.Value = FMath::Max(Out.Value, minimumValue); }
	if (clampMaximum) { Out.Value = FMath::Min(Out.Value, maximumValue); }

	Out.UnitType = GameplayInteropUnits::GetUnitType(unit);
	Out.UnitRatio = GameplayInteropUnits::GetUnitForRatio(unit);
	Out.UnitTime = GameplayInteropUnits::GetUnitForTime(unit);
	Out.UnitDistanceAndLength = GameplayInteropUnits::GetUnitForDistanceAndLength(unit);
	Out.UnitVelocityAndSpeed = GameplayInteropUnits::GetUnitForVelocityAndSpeed(unit);
	Out.UnitAcceleration = GameplayInteropUnits::GetUnitForAcceleration(unit);
	Out.UnitAngles = GameplayInteropUnits::GetUnitForAngles(unit);
	Out.UnitAngularVelocity = GameplayInteropUnits::GetUnitForAngularVelocity(unit);
	Out.UnitLuminousFlux = GameplayInteropUnits::GetUnitForLuminousFlux(unit);
	Out.UnitLuminousIntensity = GameplayInteropUnits::GetUnitForLuminousIntensity(unit);
	Out.UnitIlluminance = GameplayInteropUnits::GetUnitForIlluminance(unit);
	Out.UnitLuminance = GameplayInteropUnits::GetUnitForLuminance(unit);
	Out.UnitTemperature = GameplayInteropUnits::GetUnitForTemperature(unit);
	Out.UnitMass = GameplayInteropUnits::GetUnitForMass(unit);
	Out.UnitDensity = GameplayInteropUnits::GetUnitForDensity(unit);
	Out.UnitPressure = GameplayInteropUnits::GetUnitForPressure(unit);
	Out.UnitDigitalInformation = GameplayInteropUnits::GetUnitForDigitalInformation(unit);
	Out.UnitFrequency = GameplayInteropUnits::GetUnitForFrequency(unit);
	Out.UnitElectricalCurrent = GameplayInteropUnits::GetUnitForElectricalCurrent(unit);
	Out.UnitElectricalVoltage = GameplayInteropUnits::GetUnitForElectricalVoltage(unit);
	Out.UnitElectricalResistance = GameplayInteropUnits::GetUnitForElectricalResistance(unit);
	Out.UnitElectricalPower = GameplayInteropUnits::GetUnitForElectricalPower(unit);
	Out.UnitElectricalCharge = GameplayInteropUnits::GetUnitForElectricalCharge(unit);
	Out.UnitElectricalEnergy = GameplayInteropUnits::GetUnitForElectricalEnergy(unit);
	Out.UnitElectricalPowerConsumption = GameplayInteropUnits::GetUnitForElectricalPowerConsumption(unit);

	Out.ClampMinimum = clampMinimum;
	Out.MinimumValue = minimumValue;
	Out.ClampMaximum = clampMaximum;
	Out.MaximumValue = maximumValue;
	Out.IsArray = false;

	return Out;
}

FPropertyConfig_Integer64 UPropertiesConfigFunctionLibrary::MakeConfigInteger64Array(const TArray<int64>& values, TEnumAsByte<EGameplayInteropUnitsOfMeasurement> unit, bool clampMinimum, int64 minimumValue, bool clampMaximum, int64 maximumValue, const FPropertyConfigInfo& info)
{
	FPropertyConfig_Integer64 Out;
	Out.Info = info;
	Out.Values = values;

	Out.UnitType = GameplayInteropUnits::GetUnitType(unit);
	Out.UnitRatio = GameplayInteropUnits::GetUnitForRatio(unit);
	Out.UnitTime = GameplayInteropUnits::GetUnitForTime(unit);
	Out.UnitDistanceAndLength = GameplayInteropUnits::GetUnitForDistanceAndLength(unit);
	Out.UnitVelocityAndSpeed = GameplayInteropUnits::GetUnitForVelocityAndSpeed(unit);
	Out.UnitAcceleration = GameplayInteropUnits::GetUnitForAcceleration(unit);
	Out.UnitAngles = GameplayInteropUnits::GetUnitForAngles(unit);
	Out.UnitAngularVelocity = GameplayInteropUnits::GetUnitForAngularVelocity(unit);
	Out.UnitLuminousFlux = GameplayInteropUnits::GetUnitForLuminousFlux(unit);
	Out.UnitLuminousIntensity = GameplayInteropUnits::GetUnitForLuminousIntensity(unit);
	Out.UnitIlluminance = GameplayInteropUnits::GetUnitForIlluminance(unit);
	Out.UnitLuminance = GameplayInteropUnits::GetUnitForLuminance(unit);
	Out.UnitTemperature = GameplayInteropUnits::GetUnitForTemperature(unit);
	Out.UnitMass = GameplayInteropUnits::GetUnitForMass(unit);
	Out.UnitDensity = GameplayInteropUnits::GetUnitForDensity(unit);
	Out.UnitPressure = GameplayInteropUnits::GetUnitForPressure(unit);
	Out.UnitDigitalInformation = GameplayInteropUnits::GetUnitForDigitalInformation(unit);
	Out.UnitFrequency = GameplayInteropUnits::GetUnitForFrequency(unit);
	Out.UnitElectricalCurrent = GameplayInteropUnits::GetUnitForElectricalCurrent(unit);
	Out.UnitElectricalVoltage = GameplayInteropUnits::GetUnitForElectricalVoltage(unit);
	Out.UnitElectricalResistance = GameplayInteropUnits::GetUnitForElectricalResistance(unit);
	Out.UnitElectricalPower = GameplayInteropUnits::GetUnitForElectricalPower(unit);
	Out.UnitElectricalCharge = GameplayInteropUnits::GetUnitForElectricalCharge(unit);
	Out.UnitElectricalEnergy = GameplayInteropUnits::GetUnitForElectricalEnergy(unit);
	Out.UnitElectricalPowerConsumption = GameplayInteropUnits::GetUnitForElectricalPowerConsumption(unit);

	Out.ClampMinimum = clampMinimum;
	Out.MinimumValue = minimumValue;
	Out.ClampMaximum = clampMaximum;
	Out.MaximumValue = maximumValue;
	Out.IsArray = true;

	return Out;
}

FPropertyConfig_Float UPropertiesConfigFunctionLibrary::MakeConfigFloat(double value, TEnumAsByte<EGameplayInteropUnitsOfMeasurement> unit, bool clampMinimum, double minimumValue, bool clampMaximum, double maximumValue, const FPropertyConfigInfo& info)
{
	FPropertyConfig_Float Out;
	Out.Info = info;
	Out.Value = value;
	if (clampMinimum) { Out.Value = FMath::Max(Out.Value, minimumValue); }
	if (clampMaximum) { Out.Value = FMath::Min(Out.Value, maximumValue); }

	Out.UnitType = GameplayInteropUnits::GetUnitType(unit);
	Out.UnitRatio = GameplayInteropUnits::GetUnitForRatio(unit);
	Out.UnitTime = GameplayInteropUnits::GetUnitForTime(unit);
	Out.UnitDistanceAndLength = GameplayInteropUnits::GetUnitForDistanceAndLength(unit);
	Out.UnitVelocityAndSpeed = GameplayInteropUnits::GetUnitForVelocityAndSpeed(unit);
	Out.UnitAcceleration = GameplayInteropUnits::GetUnitForAcceleration(unit);
	Out.UnitAngles = GameplayInteropUnits::GetUnitForAngles(unit);
	Out.UnitAngularVelocity = GameplayInteropUnits::GetUnitForAngularVelocity(unit);
	Out.UnitLuminousFlux = GameplayInteropUnits::GetUnitForLuminousFlux(unit);
	Out.UnitLuminousIntensity = GameplayInteropUnits::GetUnitForLuminousIntensity(unit);
	Out.UnitIlluminance = GameplayInteropUnits::GetUnitForIlluminance(unit);
	Out.UnitLuminance = GameplayInteropUnits::GetUnitForLuminance(unit);
	Out.UnitTemperature = GameplayInteropUnits::GetUnitForTemperature(unit);
	Out.UnitMass = GameplayInteropUnits::GetUnitForMass(unit);
	Out.UnitDensity = GameplayInteropUnits::GetUnitForDensity(unit);
	Out.UnitPressure = GameplayInteropUnits::GetUnitForPressure(unit);
	Out.UnitDigitalInformation = GameplayInteropUnits::GetUnitForDigitalInformation(unit);
	Out.UnitFrequency = GameplayInteropUnits::GetUnitForFrequency(unit);
	Out.UnitElectricalCurrent = GameplayInteropUnits::GetUnitForElectricalCurrent(unit);
	Out.UnitElectricalVoltage = GameplayInteropUnits::GetUnitForElectricalVoltage(unit);
	Out.UnitElectricalResistance = GameplayInteropUnits::GetUnitForElectricalResistance(unit);
	Out.UnitElectricalPower = GameplayInteropUnits::GetUnitForElectricalPower(unit);
	Out.UnitElectricalCharge = GameplayInteropUnits::GetUnitForElectricalCharge(unit);
	Out.UnitElectricalEnergy = GameplayInteropUnits::GetUnitForElectricalEnergy(unit);
	Out.UnitElectricalPowerConsumption = GameplayInteropUnits::GetUnitForElectricalPowerConsumption(unit);

	Out.ClampMinimum = clampMinimum;
	Out.MinimumValue = minimumValue;
	Out.ClampMaximum = clampMaximum;
	Out.MaximumValue = maximumValue;
	Out.IsArray = false;

	return Out;
}

FPropertyConfig_Float UPropertiesConfigFunctionLibrary::MakeConfigFloatArray(const TArray<double>& values, TEnumAsByte<EGameplayInteropUnitsOfMeasurement> unit, bool clampMinimum, double minimumValue, bool clampMaximum, double maximumValue, const FPropertyConfigInfo& info)
{
	FPropertyConfig_Float Out;
	Out.Info = info;
	Out.Values = values;

	Out.UnitType = GameplayInteropUnits::GetUnitType(unit);
	Out.UnitRatio = GameplayInteropUnits::GetUnitForRatio(unit);
	Out.UnitTime = GameplayInteropUnits::GetUnitForTime(unit);
	Out.UnitDistanceAndLength = GameplayInteropUnits::GetUnitForDistanceAndLength(unit);
	Out.UnitVelocityAndSpeed = GameplayInteropUnits::GetUnitForVelocityAndSpeed(unit);
	Out.UnitAcceleration = GameplayInteropUnits::GetUnitForAcceleration(unit);
	Out.UnitAngles = GameplayInteropUnits::GetUnitForAngles(unit);
	Out.UnitAngularVelocity = GameplayInteropUnits::GetUnitForAngularVelocity(unit);
	Out.UnitLuminousFlux = GameplayInteropUnits::GetUnitForLuminousFlux(unit);
	Out.UnitLuminousIntensity = GameplayInteropUnits::GetUnitForLuminousIntensity(unit);
	Out.UnitIlluminance = GameplayInteropUnits::GetUnitForIlluminance(unit);
	Out.UnitLuminance = GameplayInteropUnits::GetUnitForLuminance(unit);
	Out.UnitTemperature = GameplayInteropUnits::GetUnitForTemperature(unit);
	Out.UnitMass = GameplayInteropUnits::GetUnitForMass(unit);
	Out.UnitDensity = GameplayInteropUnits::GetUnitForDensity(unit);
	Out.UnitPressure = GameplayInteropUnits::GetUnitForPressure(unit);
	Out.UnitDigitalInformation = GameplayInteropUnits::GetUnitForDigitalInformation(unit);
	Out.UnitFrequency = GameplayInteropUnits::GetUnitForFrequency(unit);
	Out.UnitElectricalCurrent = GameplayInteropUnits::GetUnitForElectricalCurrent(unit);
	Out.UnitElectricalVoltage = GameplayInteropUnits::GetUnitForElectricalVoltage(unit);
	Out.UnitElectricalResistance = GameplayInteropUnits::GetUnitForElectricalResistance(unit);
	Out.UnitElectricalPower = GameplayInteropUnits::GetUnitForElectricalPower(unit);
	Out.UnitElectricalCharge = GameplayInteropUnits::GetUnitForElectricalCharge(unit);
	Out.UnitElectricalEnergy = GameplayInteropUnits::GetUnitForElectricalEnergy(unit);
	Out.UnitElectricalPowerConsumption = GameplayInteropUnits::GetUnitForElectricalPowerConsumption(unit);

	Out.ClampMinimum = clampMinimum;
	Out.MinimumValue = minimumValue;
	Out.ClampMaximum = clampMaximum;
	Out.MaximumValue = maximumValue;
	Out.IsArray = true;

	return Out;
}

FPropertyConfig_String UPropertiesConfigFunctionLibrary::MakeConfigString(const FString& value, bool allowUppercaseLetters, bool allowLowercaseLetters, bool allowNumerics, bool allowSpaces, bool allowDots, bool allowCommas, bool allowQuestionMarks, bool allowExclamationMarks, bool allowOtherSpecialCharacters, bool limitToAvailableOptions, const TSet<FString>& availableOptions, const FPropertyConfigInfo& info)
{
	FPropertyConfig_String Out;
	Out.Info = info;
	Out.Value = value;
	Out.AllowUppercaseLetters = allowUppercaseLetters;
	Out.AllowLowercaseLetters = allowLowercaseLetters;
	Out.AllowNumerics = allowNumerics;
	Out.AllowSpaces = allowSpaces;
	Out.AllowDots = allowDots;
	Out.AllowCommas = allowCommas;
	Out.AllowQuestionMarks = allowQuestionMarks;
	Out.AllowExclamationMarks = allowExclamationMarks;
	Out.AllowOtherSpecialCharacters = allowOtherSpecialCharacters;
	Out.LimitToAvailableOptions = limitToAvailableOptions;
	Out.AvailableOptions = availableOptions;
	Out.IsArray = false;
	return Out;
}

FPropertyConfig_String UPropertiesConfigFunctionLibrary::MakeConfigStringArray(const TArray<FString>& values, bool allowUppercaseLetters, bool allowLowercaseLetters, bool allowNumerics, bool allowSpaces, bool allowDots, bool allowCommas, bool allowQuestionMarks, bool allowExclamationMarks, bool allowOtherSpecialCharacters, bool limitToAvailableOptions, const TSet<FString>& availableOptions, const FPropertyConfigInfo& info)
{
	FPropertyConfig_String Out;
	Out.Info = info;
	Out.Values = values;
	Out.AllowUppercaseLetters = allowUppercaseLetters;
	Out.AllowLowercaseLetters = allowLowercaseLetters;
	Out.AllowNumerics = allowNumerics;
	Out.AllowSpaces = allowSpaces;
	Out.AllowDots = allowDots;
	Out.AllowCommas = allowCommas;
	Out.AllowQuestionMarks = allowQuestionMarks;
	Out.AllowExclamationMarks = allowExclamationMarks;
	Out.AllowOtherSpecialCharacters = allowOtherSpecialCharacters;
	Out.LimitToAvailableOptions = limitToAvailableOptions;
	Out.AvailableOptions = availableOptions;
	Out.IsArray = true;
	return Out;
}

FPropertyConfig_Vector UPropertiesConfigFunctionLibrary::MakeConfigVector(const FVector& value, const FPropertyConfigInfo& info) { FPropertyConfig_Vector Out; Out.Info = info; Out.Value = value; Out.IsArray = false; return Out; }
FPropertyConfig_Vector UPropertiesConfigFunctionLibrary::MakeConfigVectorArray(const TArray<FVector>& values, const FPropertyConfigInfo& info) { FPropertyConfig_Vector Out; Out.Info = info; Out.Values = values; Out.IsArray = true; return Out; }
FPropertyConfig_Rotator UPropertiesConfigFunctionLibrary::MakeConfigRotator(const FRotator& value, const FPropertyConfigInfo& info) { FPropertyConfig_Rotator Out; Out.Info = info; Out.Value = value; Out.IsArray = false; return Out; }
FPropertyConfig_Rotator UPropertiesConfigFunctionLibrary::MakeConfigRotatorArray(const TArray<FRotator>& values, const FPropertyConfigInfo& info) { FPropertyConfig_Rotator Out; Out.Info = info; Out.Values = values; Out.IsArray = true; return Out; }
FPropertyConfig_Transform UPropertiesConfigFunctionLibrary::MakeConfigTransform(const FTransform& value, const FPropertyConfigInfo& info) { FPropertyConfig_Transform Out; Out.Info = info; Out.Value = value; Out.IsArray = false; return Out; }
FPropertyConfig_Transform UPropertiesConfigFunctionLibrary::MakeConfigTransformArray(const TArray<FTransform>& values, const FPropertyConfigInfo& info) { FPropertyConfig_Transform Out; Out.Info = info; Out.Values = values; Out.IsArray = true; return Out; }
FPropertyConfig_Vector2D UPropertiesConfigFunctionLibrary::MakeConfigVector2D(const FVector2D& value, const FPropertyConfigInfo& info) { FPropertyConfig_Vector2D Out; Out.Info = info; Out.Value = value; Out.IsArray = false; return Out; }
FPropertyConfig_Vector2D UPropertiesConfigFunctionLibrary::MakeConfigVector2DArray(const TArray<FVector2D>& values, const FPropertyConfigInfo& info) { FPropertyConfig_Vector2D Out; Out.Info = info; Out.Values = values; Out.IsArray = true; return Out; }
FPropertyConfig_LinearColor UPropertiesConfigFunctionLibrary::MakeConfigLinearColor(const FLinearColor& value, const FPropertyConfigInfo& info) { FPropertyConfig_LinearColor Out; Out.Info = info; Out.Value = value; Out.IsArray = false; return Out; }
FPropertyConfig_LinearColor UPropertiesConfigFunctionLibrary::MakeConfigLinearColorArray(const TArray<FLinearColor>& values, const FPropertyConfigInfo& info) { FPropertyConfig_LinearColor Out; Out.Info = info; Out.Values = values; Out.IsArray = true; return Out; }

FPropertyConfig_ActorClassReference UPropertiesConfigFunctionLibrary::MakeConfigActorClassReference(const TSubclassOf<AActor>& value, const TSoftClassPtr<AActor>& baseClass, const FPropertyConfigInfo& info)
{
	FPropertyConfig_ActorClassReference Out;
	Out.Info = info;
	Out.Value = value;
	Out.BaseClass = baseClass;
	Out.IsArray = false;
	return Out;
}

FPropertyConfig_ActorClassReference UPropertiesConfigFunctionLibrary::MakeConfigActorClassReferenceArray(const TArray<TSubclassOf<AActor>>& values, const TSoftClassPtr<AActor>& baseClass, const FPropertyConfigInfo& info)
{
	FPropertyConfig_ActorClassReference Out;
	Out.Info = info;
	Out.Values = values;
	Out.BaseClass = baseClass;
	Out.IsArray = true;
	return Out;
}

FPropertyConfig_ObjectClassReference UPropertiesConfigFunctionLibrary::MakeConfigObjectClassReference(const TSubclassOf<UObject>& value, const FPropertyConfigInfo& info) { FPropertyConfig_ObjectClassReference Out; Out.Info = info; Out.Value = value; Out.IsArray = false; return Out; }
FPropertyConfig_ObjectClassReference UPropertiesConfigFunctionLibrary::MakeConfigObjectClassReferenceArray(const TArray<TSubclassOf<UObject>>& values, const FPropertyConfigInfo& info) { FPropertyConfig_ObjectClassReference Out; Out.Info = info; Out.Values = values; Out.IsArray = true; return Out; }
FPropertyConfig_ActorComponentClassReference UPropertiesConfigFunctionLibrary::MakeConfigActorComponentClassReference(const TSubclassOf<UActorComponent>& value, const FPropertyConfigInfo& info) { FPropertyConfig_ActorComponentClassReference Out; Out.Info = info; Out.Value = value; Out.IsArray = false; return Out; }
FPropertyConfig_ActorComponentClassReference UPropertiesConfigFunctionLibrary::MakeConfigActorComponentClassReferenceArray(const TArray<TSubclassOf<UActorComponent>>& values, const FPropertyConfigInfo& info) { FPropertyConfig_ActorComponentClassReference Out; Out.Info = info; Out.Values = values; Out.IsArray = true; return Out; }
FPropertyConfig_Texture2DReference UPropertiesConfigFunctionLibrary::MakeConfigTexture2DReference(UTexture2D* value, const FPropertyConfigInfo& info) { FPropertyConfig_Texture2DReference Out; Out.Info = info; Out.Value = value; Out.IsArray = false; return Out; }
FPropertyConfig_Texture2DReference UPropertiesConfigFunctionLibrary::MakeConfigTexture2DReferenceArray(const TArray<UTexture2D*>& values, const FPropertyConfigInfo& info) { FPropertyConfig_Texture2DReference Out; Out.Info = info; Out.Values = values; Out.IsArray = true; return Out; }
FPropertyConfig_MaterialReference UPropertiesConfigFunctionLibrary::MakeConfigMaterialReference(UMaterialInterface* value, const FPropertyConfigInfo& info) { FPropertyConfig_MaterialReference Out; Out.Info = info; Out.Value = value; Out.IsArray = false; return Out; }
FPropertyConfig_MaterialReference UPropertiesConfigFunctionLibrary::MakeConfigMaterialReferenceArray(const TArray<UMaterialInterface*>& values, const FPropertyConfigInfo& info) { FPropertyConfig_MaterialReference Out; Out.Info = info; Out.Values = values; Out.IsArray = true; return Out; }
FPropertyConfig_StaticMeshReference UPropertiesConfigFunctionLibrary::MakeConfigStaticMeshReference(UStaticMesh* value, const FPropertyConfigInfo& info) { FPropertyConfig_StaticMeshReference Out; Out.Info = info; Out.Value = value; Out.IsArray = false; return Out; }
FPropertyConfig_StaticMeshReference UPropertiesConfigFunctionLibrary::MakeConfigStaticMeshReferenceArray(const TArray<UStaticMesh*>& values, const FPropertyConfigInfo& info) { FPropertyConfig_StaticMeshReference Out; Out.Info = info; Out.Values = values; Out.IsArray = true; return Out; }
FPropertyConfig_SkeletalMeshReference UPropertiesConfigFunctionLibrary::MakeConfigSkeletalMeshReference(USkeletalMesh* value, const FPropertyConfigInfo& info) { FPropertyConfig_SkeletalMeshReference Out; Out.Info = info; Out.Value = value; Out.IsArray = false; return Out; }
FPropertyConfig_SkeletalMeshReference UPropertiesConfigFunctionLibrary::MakeConfigSkeletalMeshReferenceArray(const TArray<USkeletalMesh*>& values, const FPropertyConfigInfo& info) { FPropertyConfig_SkeletalMeshReference Out; Out.Info = info; Out.Values = values; Out.IsArray = true; return Out; }
FPropertyConfig_SoundReference UPropertiesConfigFunctionLibrary::MakeConfigSoundReference(USoundBase* value, const FPropertyConfigInfo& info) { FPropertyConfig_SoundReference Out; Out.Info = info; Out.Value = value; Out.IsArray = false; return Out; }
FPropertyConfig_SoundReference UPropertiesConfigFunctionLibrary::MakeConfigSoundReferenceArray(const TArray<USoundBase*>& values, const FPropertyConfigInfo& info) { FPropertyConfig_SoundReference Out; Out.Info = info; Out.Values = values; Out.IsArray = true; return Out; }
FPropertyConfig_NiagaraSystemReference UPropertiesConfigFunctionLibrary::MakeConfigNiagaraSystemReference(UNiagaraSystem* value, const FPropertyConfigInfo& info) { FPropertyConfig_NiagaraSystemReference Out; Out.Info = info; Out.Value = value; Out.IsArray = false; return Out; }
FPropertyConfig_NiagaraSystemReference UPropertiesConfigFunctionLibrary::MakeConfigNiagaraSystemReferenceArray(const TArray<UNiagaraSystem*>& values, const FPropertyConfigInfo& info) { FPropertyConfig_NiagaraSystemReference Out; Out.Info = info; Out.Values = values; Out.IsArray = true; return Out; }

#pragma endregion

#pragma region Properties Config Set Functions

bool UPropertiesConfigFunctionLibrary::SetConfigBool(const AActor* actor, FName name, const FPropertyConfig_Bool& config)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone())
	{
		return false;
	}

	Comp->Configs_Bool.Add(name, config);
	return true;
}

bool UPropertiesConfigFunctionLibrary::SetConfigByte(const AActor* actor, FName name, const FPropertyConfig_Byte& config)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone())
	{
		return false;
	}

	Comp->Configs_Byte.Add(name, config);
	return true;
}

bool UPropertiesConfigFunctionLibrary::SetConfigInteger(const AActor* actor, FName name, const FPropertyConfig_Integer& config)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone())
	{
		return false;
	}

	Comp->Configs_Integer.Add(name, config);
	return true;
}

bool UPropertiesConfigFunctionLibrary::SetConfigInteger64(const AActor* actor, FName name, const FPropertyConfig_Integer64& config)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone())
	{
		return false;
	}

	Comp->Configs_Integer64.Add(name, config);
	return true;
}

bool UPropertiesConfigFunctionLibrary::SetConfigFloat(const AActor* actor, FName name, const FPropertyConfig_Float& config)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone())
	{
		return false;
	}

	Comp->Configs_Float.Add(name, config);
	return true;
}

bool UPropertiesConfigFunctionLibrary::SetConfigString(const AActor* actor, FName name, const FPropertyConfig_String& config)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone())
	{
		return false;
	}

	Comp->Configs_String.Add(name, config);
	return true;
}

bool UPropertiesConfigFunctionLibrary::SetConfigVector(const AActor* actor, FName name, const FPropertyConfig_Vector& config)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone())
	{
		return false;
	}

	Comp->Configs_Vector.Add(name, config);
	return true;
}

bool UPropertiesConfigFunctionLibrary::SetConfigRotator(const AActor* actor, FName name, const FPropertyConfig_Rotator& config)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone())
	{
		return false;
	}

	Comp->Configs_Rotator.Add(name, config);
	return true;
}

bool UPropertiesConfigFunctionLibrary::SetConfigTransform(const AActor* actor, FName name, const FPropertyConfig_Transform& config)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone())
	{
		return false;
	}

	Comp->Configs_Transform.Add(name, config);
	return true;
}

bool UPropertiesConfigFunctionLibrary::SetConfigVector2D(const AActor* actor, FName name, const FPropertyConfig_Vector2D& config)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone())
	{
		return false;
	}

	Comp->Configs_Vector2D.Add(name, config);
	return true;
}

bool UPropertiesConfigFunctionLibrary::SetConfigLinearColor(const AActor* actor, FName name, const FPropertyConfig_LinearColor& config)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone())
	{
		return false;
	}

	Comp->Configs_LinearColor.Add(name, config);
	return true;
}

bool UPropertiesConfigFunctionLibrary::SetConfigActorObjectReference(const AActor* actor, FName name, const FPropertyConfig_ActorObjectReference& config)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone())
	{
		return false;
	}

	Comp->Configs_ActorObjectReference.Add(name, config);
	return true;
}

bool UPropertiesConfigFunctionLibrary::SetConfigActorClassReference(const AActor* actor, FName name, const FPropertyConfig_ActorClassReference& config)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone())
	{
		return false;
	}

	Comp->Configs_ActorClassReference.Add(name, config);
	return true;
}

bool UPropertiesConfigFunctionLibrary::SetConfigObjectClassReference(const AActor* actor, FName name, const FPropertyConfig_ObjectClassReference& config)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone())
	{
		return false;
	}

	Comp->Configs_ObjectClassReference.Add(name, config);
	return true;
}

bool UPropertiesConfigFunctionLibrary::SetConfigActorComponentClassReference(const AActor* actor, FName name, const FPropertyConfig_ActorComponentClassReference& config)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone())
	{
		return false;
	}

	Comp->Configs_ActorComponentClassReference.Add(name, config);
	return true;
}

bool UPropertiesConfigFunctionLibrary::SetConfigTexture2DReference(const AActor* actor, FName name, const FPropertyConfig_Texture2DReference& config)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone())
	{
		return false;
	}

	Comp->Configs_Texture2DReference.Add(name, config);
	return true;
}

bool UPropertiesConfigFunctionLibrary::SetConfigMaterialReference(const AActor* actor, FName name, const FPropertyConfig_MaterialReference& config)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone())
	{
		return false;
	}

	Comp->Configs_MaterialReference.Add(name, config);
	return true;
}

bool UPropertiesConfigFunctionLibrary::SetConfigStaticMeshReference(const AActor* actor, FName name, const FPropertyConfig_StaticMeshReference& config)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone())
	{
		return false;
	}

	Comp->Configs_StaticMeshReference.Add(name, config);
	return true;
}

bool UPropertiesConfigFunctionLibrary::SetConfigSkeletalMeshReference(const AActor* actor, FName name, const FPropertyConfig_SkeletalMeshReference& config)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone())
	{
		return false;
	}

	Comp->Configs_SkeletalMeshReference.Add(name, config);
	return true;
}

bool UPropertiesConfigFunctionLibrary::SetConfigSoundReference(const AActor* actor, FName name, const FPropertyConfig_SoundReference& config)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone())
	{
		return false;
	}

	Comp->Configs_SoundReference.Add(name, config);
	return true;
}

bool UPropertiesConfigFunctionLibrary::SetConfigNiagaraSystemReference(const AActor* actor, FName name, const FPropertyConfig_NiagaraSystemReference& config)
{
	UPropertiesConfigComponent* Comp = GetConfigComponent(actor);
	if (!IsValid(Comp) || name.IsNone())
	{
		return false;
	}

	Comp->Configs_NiagaraSystemReference.Add(name, config);
	return true;
}

#pragma endregion

#pragma region Properties Config Collection Functions

bool UPropertiesConfigFunctionLibrary::GatherPropertyConfigAsCollection(UPropertiesConfigComponent* configComponent, FPropertyConfigCollection& configCollection)
{
	if (!IsValid(configComponent))
	{
		return false;
	}

	configCollection = FPropertyConfigCollection();
	configCollection.Bools = configComponent->Configs_Bool;
	configCollection.Bytes = configComponent->Configs_Byte;
	configCollection.Integers = configComponent->Configs_Integer;
	configCollection.Integer64s = configComponent->Configs_Integer64;
	configCollection.Floats = configComponent->Configs_Float;
	configCollection.Strings = configComponent->Configs_String;
	configCollection.Vectors = configComponent->Configs_Vector;
	configCollection.Rotators = configComponent->Configs_Rotator;
	configCollection.Transforms = configComponent->Configs_Transform;
	configCollection.Vector2Ds = configComponent->Configs_Vector2D;
	configCollection.LinearColors = configComponent->Configs_LinearColor;
	configCollection.ActorObjectReferences = configComponent->Configs_ActorObjectReference;
	configCollection.ActorClassReferences = configComponent->Configs_ActorClassReference;
	configCollection.ObjectClassReferences = configComponent->Configs_ObjectClassReference;
	configCollection.ActorComponentClassReferences = configComponent->Configs_ActorComponentClassReference;
	configCollection.Texture2DReferences = configComponent->Configs_Texture2DReference;
	configCollection.MaterialReferences = configComponent->Configs_MaterialReference;
	configCollection.StaticMeshReferences = configComponent->Configs_StaticMeshReference;
	configCollection.SkeletalMeshReferences = configComponent->Configs_SkeletalMeshReference;
	configCollection.SoundReferences = configComponent->Configs_SoundReference;
	configCollection.NiagaraSystemReferences = configComponent->Configs_NiagaraSystemReference;
	return true;
}

bool UPropertiesConfigFunctionLibrary::AddPropertyConfigFromCollection(UPropertiesConfigComponent* configComponent, const FPropertyConfigCollection& configCollection, bool bOverrideProperties)
{
	if (!IsValid(configComponent))
	{
		return false;
	}

	for (const TPair<FName, FPropertyConfig_Bool>& Pair : configCollection.Bools) { if (bOverrideProperties || !configComponent->Configs_Bool.Contains(Pair.Key)) { configComponent->Configs_Bool.Add(Pair.Key, Pair.Value); } }
	for (const TPair<FName, FPropertyConfig_Byte>& Pair : configCollection.Bytes) { if (bOverrideProperties || !configComponent->Configs_Byte.Contains(Pair.Key)) { configComponent->Configs_Byte.Add(Pair.Key, Pair.Value); } }
	for (const TPair<FName, FPropertyConfig_Integer>& Pair : configCollection.Integers) { if (bOverrideProperties || !configComponent->Configs_Integer.Contains(Pair.Key)) { configComponent->Configs_Integer.Add(Pair.Key, Pair.Value); } }
	for (const TPair<FName, FPropertyConfig_Integer64>& Pair : configCollection.Integer64s) { if (bOverrideProperties || !configComponent->Configs_Integer64.Contains(Pair.Key)) { configComponent->Configs_Integer64.Add(Pair.Key, Pair.Value); } }
	for (const TPair<FName, FPropertyConfig_Float>& Pair : configCollection.Floats) { if (bOverrideProperties || !configComponent->Configs_Float.Contains(Pair.Key)) { configComponent->Configs_Float.Add(Pair.Key, Pair.Value); } }
	for (const TPair<FName, FPropertyConfig_String>& Pair : configCollection.Strings) { if (bOverrideProperties || !configComponent->Configs_String.Contains(Pair.Key)) { configComponent->Configs_String.Add(Pair.Key, Pair.Value); } }
	for (const TPair<FName, FPropertyConfig_Vector>& Pair : configCollection.Vectors) { if (bOverrideProperties || !configComponent->Configs_Vector.Contains(Pair.Key)) { configComponent->Configs_Vector.Add(Pair.Key, Pair.Value); } }
	for (const TPair<FName, FPropertyConfig_Rotator>& Pair : configCollection.Rotators) { if (bOverrideProperties || !configComponent->Configs_Rotator.Contains(Pair.Key)) { configComponent->Configs_Rotator.Add(Pair.Key, Pair.Value); } }
	for (const TPair<FName, FPropertyConfig_Transform>& Pair : configCollection.Transforms) { if (bOverrideProperties || !configComponent->Configs_Transform.Contains(Pair.Key)) { configComponent->Configs_Transform.Add(Pair.Key, Pair.Value); } }
	for (const TPair<FName, FPropertyConfig_Vector2D>& Pair : configCollection.Vector2Ds) { if (bOverrideProperties || !configComponent->Configs_Vector2D.Contains(Pair.Key)) { configComponent->Configs_Vector2D.Add(Pair.Key, Pair.Value); } }
	for (const TPair<FName, FPropertyConfig_LinearColor>& Pair : configCollection.LinearColors) { if (bOverrideProperties || !configComponent->Configs_LinearColor.Contains(Pair.Key)) { configComponent->Configs_LinearColor.Add(Pair.Key, Pair.Value); } }
	for (const TPair<FName, FPropertyConfig_ActorObjectReference>& Pair : configCollection.ActorObjectReferences) { if (bOverrideProperties || !configComponent->Configs_ActorObjectReference.Contains(Pair.Key)) { configComponent->Configs_ActorObjectReference.Add(Pair.Key, Pair.Value); } }
	for (const TPair<FName, FPropertyConfig_ActorClassReference>& Pair : configCollection.ActorClassReferences) { if (bOverrideProperties || !configComponent->Configs_ActorClassReference.Contains(Pair.Key)) { configComponent->Configs_ActorClassReference.Add(Pair.Key, Pair.Value); } }
	for (const TPair<FName, FPropertyConfig_ObjectClassReference>& Pair : configCollection.ObjectClassReferences) { if (bOverrideProperties || !configComponent->Configs_ObjectClassReference.Contains(Pair.Key)) { configComponent->Configs_ObjectClassReference.Add(Pair.Key, Pair.Value); } }
	for (const TPair<FName, FPropertyConfig_ActorComponentClassReference>& Pair : configCollection.ActorComponentClassReferences) { if (bOverrideProperties || !configComponent->Configs_ActorComponentClassReference.Contains(Pair.Key)) { configComponent->Configs_ActorComponentClassReference.Add(Pair.Key, Pair.Value); } }
	for (const TPair<FName, FPropertyConfig_Texture2DReference>& Pair : configCollection.Texture2DReferences) { if (bOverrideProperties || !configComponent->Configs_Texture2DReference.Contains(Pair.Key)) { configComponent->Configs_Texture2DReference.Add(Pair.Key, Pair.Value); } }
	for (const TPair<FName, FPropertyConfig_MaterialReference>& Pair : configCollection.MaterialReferences) { if (bOverrideProperties || !configComponent->Configs_MaterialReference.Contains(Pair.Key)) { configComponent->Configs_MaterialReference.Add(Pair.Key, Pair.Value); } }
	for (const TPair<FName, FPropertyConfig_StaticMeshReference>& Pair : configCollection.StaticMeshReferences) { if (bOverrideProperties || !configComponent->Configs_StaticMeshReference.Contains(Pair.Key)) { configComponent->Configs_StaticMeshReference.Add(Pair.Key, Pair.Value); } }
	for (const TPair<FName, FPropertyConfig_SkeletalMeshReference>& Pair : configCollection.SkeletalMeshReferences) { if (bOverrideProperties || !configComponent->Configs_SkeletalMeshReference.Contains(Pair.Key)) { configComponent->Configs_SkeletalMeshReference.Add(Pair.Key, Pair.Value); } }
	for (const TPair<FName, FPropertyConfig_SoundReference>& Pair : configCollection.SoundReferences) { if (bOverrideProperties || !configComponent->Configs_SoundReference.Contains(Pair.Key)) { configComponent->Configs_SoundReference.Add(Pair.Key, Pair.Value); } }
	for (const TPair<FName, FPropertyConfig_NiagaraSystemReference>& Pair : configCollection.NiagaraSystemReferences) { if (bOverrideProperties || !configComponent->Configs_NiagaraSystemReference.Contains(Pair.Key)) { configComponent->Configs_NiagaraSystemReference.Add(Pair.Key, Pair.Value); } }
	return true;
}

TArray<AActor*> UPropertiesConfigFunctionLibrary::GetAllActorsContainingPropertiesConfigComponent(UObject* worldContextObject)
{
	TArray<AActor*> Result;
	UWorld* World = IsValid(worldContextObject) && GEngine
		? GEngine->GetWorldFromContextObject(worldContextObject, EGetWorldErrorMode::ReturnNull)
		: nullptr;
	if (!IsValid(World))
	{
		return Result;
	}

	for (TActorIterator<AActor> It(World); It; ++It)
	{
		AActor* Actor = *It;
		if (IsValid(Actor) && CheckForConfigComponent(Actor))
		{
			Result.Add(Actor);
		}
	}
	return Result;
}

bool UPropertiesConfigFunctionLibrary::HasPropertyConfig(const UPropertiesConfigComponent* configComponent, const FPropertyConfigEntry& configEntry)
{
	if (!IsValid(configComponent) || configEntry.PropertyInfo.Name.IsNone())
	{
		return false;
	}

	switch (configEntry.PropertyInfo.DataType)
	{
	case EGameplayInteropDataType::Boolean: return configComponent->Configs_Bool.Contains(configEntry.PropertyInfo.Name);
	case EGameplayInteropDataType::Byte: return configComponent->Configs_Byte.Contains(configEntry.PropertyInfo.Name);
	case EGameplayInteropDataType::Integer: return configComponent->Configs_Integer.Contains(configEntry.PropertyInfo.Name);
	case EGameplayInteropDataType::Integer64: return configComponent->Configs_Integer64.Contains(configEntry.PropertyInfo.Name);
	case EGameplayInteropDataType::Float: return configComponent->Configs_Float.Contains(configEntry.PropertyInfo.Name);
	case EGameplayInteropDataType::String: return configComponent->Configs_String.Contains(configEntry.PropertyInfo.Name);
	case EGameplayInteropDataType::Vector: return configComponent->Configs_Vector.Contains(configEntry.PropertyInfo.Name);
	case EGameplayInteropDataType::Rotator: return configComponent->Configs_Rotator.Contains(configEntry.PropertyInfo.Name);
	case EGameplayInteropDataType::Transform: return configComponent->Configs_Transform.Contains(configEntry.PropertyInfo.Name);
	case EGameplayInteropDataType::Vector2D: return configComponent->Configs_Vector2D.Contains(configEntry.PropertyInfo.Name);
	case EGameplayInteropDataType::LinearColor: return configComponent->Configs_LinearColor.Contains(configEntry.PropertyInfo.Name);
	case EGameplayInteropDataType::ActorObjectReference: return configComponent->Configs_ActorObjectReference.Contains(configEntry.PropertyInfo.Name);
	case EGameplayInteropDataType::ActorClassReference: return configComponent->Configs_ActorClassReference.Contains(configEntry.PropertyInfo.Name);
	case EGameplayInteropDataType::ObjectClassReference: return configComponent->Configs_ObjectClassReference.Contains(configEntry.PropertyInfo.Name);
	case EGameplayInteropDataType::ActorComponentClassReference: return configComponent->Configs_ActorComponentClassReference.Contains(configEntry.PropertyInfo.Name);
	case EGameplayInteropDataType::Texture2DReference: return configComponent->Configs_Texture2DReference.Contains(configEntry.PropertyInfo.Name);
	case EGameplayInteropDataType::MaterialReference: return configComponent->Configs_MaterialReference.Contains(configEntry.PropertyInfo.Name);
	case EGameplayInteropDataType::StaticMeshReference: return configComponent->Configs_StaticMeshReference.Contains(configEntry.PropertyInfo.Name);
	case EGameplayInteropDataType::SkeletalMeshReference: return configComponent->Configs_SkeletalMeshReference.Contains(configEntry.PropertyInfo.Name);
	case EGameplayInteropDataType::SoundReference: return configComponent->Configs_SoundReference.Contains(configEntry.PropertyInfo.Name);
	case EGameplayInteropDataType::NiagaraSystemReference: return configComponent->Configs_NiagaraSystemReference.Contains(configEntry.PropertyInfo.Name);
	default: return false;
	}
}

TMap<FName, FPropertyConfigCollection> UPropertiesConfigFunctionLibrary::GatherPropertyConfigCollectionsForAllActors(UObject* worldContextObject, TMap<FName, TSoftClassPtr<AActor>>& actorClasses)
{
	TMap<FName, FPropertyConfigCollection> Result;
	for (AActor* Actor : GetAllActorsContainingPropertiesConfigComponent(worldContextObject))
	{
		UPropertiesConfigComponent* Comp = GetConfigComponent(Actor);
		FPropertyConfigCollection Collection;
		if (GatherPropertyConfigAsCollection(Comp, Collection))
		{
			const FName Key = Actor->GetFName();
			Result.Add(Key, Collection);
			actorClasses.Add(Key, TSoftClassPtr<AActor>(Actor->GetClass()));
		}
	}
	return Result;
}

TArray<FPropertyConfigEntry> UPropertiesConfigFunctionLibrary::GatherConfigEntriesFromConfigCollection(const FPropertyConfigCollection& configCollection)
{
	TArray<FPropertyConfigEntry> Entries;

	auto AddEntry = [&Entries](FName Key, EGameplayInteropDataType Type, bool bArray, const FPropertyConfigInfo& Info)
		{
			FPropertyConfigEntry Entry;
			Entry.PropertyInfo = FPropertyInfo(Key, Type, bArray);
			Entry.ConfigInfo = Info;
			Entries.Add(Entry);
		};

	for (const auto& Pair : configCollection.Bools) { AddEntry(Pair.Key, EGameplayInteropDataType::Boolean, Pair.Value.IsArray, Pair.Value.Info); }
	for (const auto& Pair : configCollection.Bytes) { AddEntry(Pair.Key, EGameplayInteropDataType::Byte, Pair.Value.IsArray, Pair.Value.Info); }
	for (const auto& Pair : configCollection.Integers) { AddEntry(Pair.Key, EGameplayInteropDataType::Integer, Pair.Value.IsArray, Pair.Value.Info); }
	for (const auto& Pair : configCollection.Integer64s) { AddEntry(Pair.Key, EGameplayInteropDataType::Integer64, Pair.Value.IsArray, Pair.Value.Info); }
	for (const auto& Pair : configCollection.Floats) { AddEntry(Pair.Key, EGameplayInteropDataType::Float, Pair.Value.IsArray, Pair.Value.Info); }
	for (const auto& Pair : configCollection.Strings) { AddEntry(Pair.Key, EGameplayInteropDataType::String, Pair.Value.IsArray, Pair.Value.Info); }
	for (const auto& Pair : configCollection.Vectors) { AddEntry(Pair.Key, EGameplayInteropDataType::Vector, Pair.Value.IsArray, Pair.Value.Info); }
	for (const auto& Pair : configCollection.Rotators) { AddEntry(Pair.Key, EGameplayInteropDataType::Rotator, Pair.Value.IsArray, Pair.Value.Info); }
	for (const auto& Pair : configCollection.Transforms) { AddEntry(Pair.Key, EGameplayInteropDataType::Transform, Pair.Value.IsArray, Pair.Value.Info); }
	for (const auto& Pair : configCollection.Vector2Ds) { AddEntry(Pair.Key, EGameplayInteropDataType::Vector2D, Pair.Value.IsArray, Pair.Value.Info); }
	for (const auto& Pair : configCollection.LinearColors) { AddEntry(Pair.Key, EGameplayInteropDataType::LinearColor, Pair.Value.IsArray, Pair.Value.Info); }
	for (const auto& Pair : configCollection.ActorObjectReferences) { AddEntry(Pair.Key, EGameplayInteropDataType::ActorObjectReference, Pair.Value.IsArray, Pair.Value.Info); }
	for (const auto& Pair : configCollection.ActorClassReferences) { AddEntry(Pair.Key, EGameplayInteropDataType::ActorClassReference, Pair.Value.IsArray, Pair.Value.Info); }
	for (const auto& Pair : configCollection.ObjectClassReferences) { AddEntry(Pair.Key, EGameplayInteropDataType::ObjectClassReference, Pair.Value.IsArray, Pair.Value.Info); }
	for (const auto& Pair : configCollection.ActorComponentClassReferences) { AddEntry(Pair.Key, EGameplayInteropDataType::ActorComponentClassReference, Pair.Value.IsArray, Pair.Value.Info); }
	for (const auto& Pair : configCollection.Texture2DReferences) { AddEntry(Pair.Key, EGameplayInteropDataType::Texture2DReference, Pair.Value.IsArray, Pair.Value.Info); }
	for (const auto& Pair : configCollection.MaterialReferences) { AddEntry(Pair.Key, EGameplayInteropDataType::MaterialReference, Pair.Value.IsArray, Pair.Value.Info); }
	for (const auto& Pair : configCollection.StaticMeshReferences) { AddEntry(Pair.Key, EGameplayInteropDataType::StaticMeshReference, Pair.Value.IsArray, Pair.Value.Info); }
	for (const auto& Pair : configCollection.SkeletalMeshReferences) { AddEntry(Pair.Key, EGameplayInteropDataType::SkeletalMeshReference, Pair.Value.IsArray, Pair.Value.Info); }
	for (const auto& Pair : configCollection.SoundReferences) { AddEntry(Pair.Key, EGameplayInteropDataType::SoundReference, Pair.Value.IsArray, Pair.Value.Info); }
	for (const auto& Pair : configCollection.NiagaraSystemReferences) { AddEntry(Pair.Key, EGameplayInteropDataType::NiagaraSystemReference, Pair.Value.IsArray, Pair.Value.Info); }
	return Entries;
}

#pragma endregion

#pragma region Property Config Entry Conversion

bool UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigBool(
	const FPropertyConfigEntry& propertyConfigEntry,
	FPropertyConfig_Bool& propertyConfig)
{
	if (propertyConfigEntry.PropertyInfo.DataType != EGameplayInteropDataType::Boolean)
	{
		return false;
	}

	propertyConfig = FPropertyConfig_Bool();
	propertyConfig.IsArray = propertyConfigEntry.PropertyInfo.IsArray;
	propertyConfig.Type = propertyConfigEntry.BoolType;
	propertyConfig.Info = propertyConfigEntry.ConfigInfo;

	if (propertyConfigEntry.Values.Num() > 0)
	{
		if (propertyConfig.IsArray)
		{
			for (const FString& Str : propertyConfigEntry.Values)
			{
				propertyConfig.Values.Add(Str.ToBool());
			}
		}
		else
		{
			propertyConfig.Value = propertyConfigEntry.Values[0].ToBool();
		}
	}

	return true;
}

bool UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigByte(
	const FPropertyConfigEntry& propertyConfigEntry,
	FPropertyConfig_Byte& propertyConfig)
{
	if (propertyConfigEntry.PropertyInfo.DataType != EGameplayInteropDataType::Byte)
	{
		return false;
	}

	propertyConfig = FPropertyConfig_Byte();
	propertyConfig.IsArray = propertyConfigEntry.PropertyInfo.IsArray;
	propertyConfig.UnitType = propertyConfigEntry.UnitType;
	propertyConfig.UnitRatio = propertyConfigEntry.UnitRatio;
	propertyConfig.UnitTime = propertyConfigEntry.UnitTime;
	propertyConfig.UnitDistanceAndLength = propertyConfigEntry.UnitDistanceAndLength;
	propertyConfig.UnitVelocityAndSpeed = propertyConfigEntry.UnitVelocityAndSpeed;
	propertyConfig.UnitAcceleration = propertyConfigEntry.UnitAcceleration;
	propertyConfig.UnitAngles = propertyConfigEntry.UnitAngles;
	propertyConfig.UnitAngularVelocity = propertyConfigEntry.UnitAngularVelocity;
	propertyConfig.UnitLuminousFlux = propertyConfigEntry.UnitLuminousFlux;
	propertyConfig.UnitLuminousIntensity = propertyConfigEntry.UnitLuminousIntensity;
	propertyConfig.UnitIlluminance = propertyConfigEntry.UnitIlluminance;
	propertyConfig.UnitLuminance = propertyConfigEntry.UnitLuminance;
	propertyConfig.UnitTemperature = propertyConfigEntry.UnitTemperature;
	propertyConfig.UnitMass = propertyConfigEntry.UnitMass;
	propertyConfig.UnitDensity = propertyConfigEntry.UnitDensity;
	propertyConfig.UnitPressure = propertyConfigEntry.UnitPressure;
	propertyConfig.UnitDigitalInformation = propertyConfigEntry.UnitDigitalInformation;
	propertyConfig.UnitFrequency = propertyConfigEntry.UnitFrequency;
	propertyConfig.UnitElectricalCurrent = propertyConfigEntry.UnitElectricalCurrent;
	propertyConfig.UnitElectricalVoltage = propertyConfigEntry.UnitElectricalVoltage;
	propertyConfig.UnitElectricalResistance = propertyConfigEntry.UnitElectricalResistance;
	propertyConfig.UnitElectricalPower = propertyConfigEntry.UnitElectricalPower;
	propertyConfig.UnitElectricalCharge = propertyConfigEntry.UnitElectricalCharge;
	propertyConfig.UnitElectricalEnergy = propertyConfigEntry.UnitElectricalEnergy;
	propertyConfig.UnitElectricalPowerConsumption = propertyConfigEntry.UnitElectricalPowerConsumption;
	propertyConfig.ClampMinimum = propertyConfigEntry.bClampMin;
	propertyConfig.ClampMaximum = propertyConfigEntry.bClampMax;
	propertyConfig.UseAsEnum = propertyConfigEntry.bUseAsEnum;
	propertyConfig.Info = propertyConfigEntry.ConfigInfo;

	return true;
}

bool UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigInteger(
	const FPropertyConfigEntry& propertyConfigEntry,
	FPropertyConfig_Integer& propertyConfig)
{
	if (propertyConfigEntry.PropertyInfo.DataType != EGameplayInteropDataType::Integer)
	{
		return false;
	}

	propertyConfig = FPropertyConfig_Integer();
	propertyConfig.IsArray = propertyConfigEntry.PropertyInfo.IsArray;
	propertyConfig.UnitType = propertyConfigEntry.UnitType;
	propertyConfig.UnitRatio = propertyConfigEntry.UnitRatio;
	propertyConfig.UnitTime = propertyConfigEntry.UnitTime;
	propertyConfig.UnitDistanceAndLength = propertyConfigEntry.UnitDistanceAndLength;
	propertyConfig.UnitVelocityAndSpeed = propertyConfigEntry.UnitVelocityAndSpeed;
	propertyConfig.UnitAcceleration = propertyConfigEntry.UnitAcceleration;
	propertyConfig.UnitAngles = propertyConfigEntry.UnitAngles;
	propertyConfig.UnitAngularVelocity = propertyConfigEntry.UnitAngularVelocity;
	propertyConfig.UnitLuminousFlux = propertyConfigEntry.UnitLuminousFlux;
	propertyConfig.UnitLuminousIntensity = propertyConfigEntry.UnitLuminousIntensity;
	propertyConfig.UnitIlluminance = propertyConfigEntry.UnitIlluminance;
	propertyConfig.UnitLuminance = propertyConfigEntry.UnitLuminance;
	propertyConfig.UnitTemperature = propertyConfigEntry.UnitTemperature;
	propertyConfig.UnitMass = propertyConfigEntry.UnitMass;
	propertyConfig.UnitDensity = propertyConfigEntry.UnitDensity;
	propertyConfig.UnitPressure = propertyConfigEntry.UnitPressure;
	propertyConfig.UnitDigitalInformation = propertyConfigEntry.UnitDigitalInformation;
	propertyConfig.UnitFrequency = propertyConfigEntry.UnitFrequency;
	propertyConfig.UnitElectricalCurrent = propertyConfigEntry.UnitElectricalCurrent;
	propertyConfig.UnitElectricalVoltage = propertyConfigEntry.UnitElectricalVoltage;
	propertyConfig.UnitElectricalResistance = propertyConfigEntry.UnitElectricalResistance;
	propertyConfig.UnitElectricalPower = propertyConfigEntry.UnitElectricalPower;
	propertyConfig.UnitElectricalCharge = propertyConfigEntry.UnitElectricalCharge;
	propertyConfig.UnitElectricalEnergy = propertyConfigEntry.UnitElectricalEnergy;
	propertyConfig.UnitElectricalPowerConsumption = propertyConfigEntry.UnitElectricalPowerConsumption;
	propertyConfig.ClampMinimum = propertyConfigEntry.bClampMin;
	propertyConfig.ClampMaximum = propertyConfigEntry.bClampMax;
	propertyConfig.Info = propertyConfigEntry.ConfigInfo;

	if (propertyConfigEntry.Values.Num() > 0)
	{
		if (propertyConfig.IsArray)
		{
			for (const FString& Str : propertyConfigEntry.Values)
			{
				propertyConfig.Values.Add(FCString::Atoi(*Str));
			}
		}
		else
		{
			propertyConfig.Value = FCString::Atoi(*propertyConfigEntry.Values[0]);
		}
	}

	return true;
}

bool UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigInteger64(
	const FPropertyConfigEntry& propertyConfigEntry,
	FPropertyConfig_Integer64& propertyConfig)
{
	if (propertyConfigEntry.PropertyInfo.DataType != EGameplayInteropDataType::Integer64)
	{
		return false;
	}

	propertyConfig = FPropertyConfig_Integer64();
	propertyConfig.IsArray = propertyConfigEntry.PropertyInfo.IsArray;
	propertyConfig.UnitType = propertyConfigEntry.UnitType;
	propertyConfig.UnitRatio = propertyConfigEntry.UnitRatio;
	propertyConfig.UnitTime = propertyConfigEntry.UnitTime;
	propertyConfig.UnitDistanceAndLength = propertyConfigEntry.UnitDistanceAndLength;
	propertyConfig.UnitVelocityAndSpeed = propertyConfigEntry.UnitVelocityAndSpeed;
	propertyConfig.UnitAcceleration = propertyConfigEntry.UnitAcceleration;
	propertyConfig.UnitAngles = propertyConfigEntry.UnitAngles;
	propertyConfig.UnitAngularVelocity = propertyConfigEntry.UnitAngularVelocity;
	propertyConfig.UnitLuminousFlux = propertyConfigEntry.UnitLuminousFlux;
	propertyConfig.UnitLuminousIntensity = propertyConfigEntry.UnitLuminousIntensity;
	propertyConfig.UnitIlluminance = propertyConfigEntry.UnitIlluminance;
	propertyConfig.UnitLuminance = propertyConfigEntry.UnitLuminance;
	propertyConfig.UnitTemperature = propertyConfigEntry.UnitTemperature;
	propertyConfig.UnitMass = propertyConfigEntry.UnitMass;
	propertyConfig.UnitDensity = propertyConfigEntry.UnitDensity;
	propertyConfig.UnitPressure = propertyConfigEntry.UnitPressure;
	propertyConfig.UnitDigitalInformation = propertyConfigEntry.UnitDigitalInformation;
	propertyConfig.UnitFrequency = propertyConfigEntry.UnitFrequency;
	propertyConfig.UnitElectricalCurrent = propertyConfigEntry.UnitElectricalCurrent;
	propertyConfig.UnitElectricalVoltage = propertyConfigEntry.UnitElectricalVoltage;
	propertyConfig.UnitElectricalResistance = propertyConfigEntry.UnitElectricalResistance;
	propertyConfig.UnitElectricalPower = propertyConfigEntry.UnitElectricalPower;
	propertyConfig.UnitElectricalCharge = propertyConfigEntry.UnitElectricalCharge;
	propertyConfig.UnitElectricalEnergy = propertyConfigEntry.UnitElectricalEnergy;
	propertyConfig.UnitElectricalPowerConsumption = propertyConfigEntry.UnitElectricalPowerConsumption;
	propertyConfig.ClampMinimum = propertyConfigEntry.bClampMin;
	propertyConfig.ClampMaximum = propertyConfigEntry.bClampMax;
	propertyConfig.Info = propertyConfigEntry.ConfigInfo;

	if (propertyConfigEntry.Values.Num() > 0)
	{
		if (propertyConfig.IsArray)
		{
			for (const FString& Str : propertyConfigEntry.Values)
			{
				propertyConfig.Values.Add(FCString::Atoi64(*Str));
			}
		}
		else
		{
			propertyConfig.Value = FCString::Atoi64(*propertyConfigEntry.Values[0]);
		}
	}

	return true;
}

bool UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigFloat(
	const FPropertyConfigEntry& propertyConfigEntry,
	FPropertyConfig_Float& propertyConfig)
{
	if (propertyConfigEntry.PropertyInfo.DataType != EGameplayInteropDataType::Float)
	{
		return false;
	}

	propertyConfig = FPropertyConfig_Float();
	propertyConfig.IsArray = propertyConfigEntry.PropertyInfo.IsArray;
	propertyConfig.UnitType = propertyConfigEntry.UnitType;
	propertyConfig.UnitRatio = propertyConfigEntry.UnitRatio;
	propertyConfig.UnitTime = propertyConfigEntry.UnitTime;
	propertyConfig.UnitDistanceAndLength = propertyConfigEntry.UnitDistanceAndLength;
	propertyConfig.UnitVelocityAndSpeed = propertyConfigEntry.UnitVelocityAndSpeed;
	propertyConfig.UnitAcceleration = propertyConfigEntry.UnitAcceleration;
	propertyConfig.UnitAngles = propertyConfigEntry.UnitAngles;
	propertyConfig.UnitAngularVelocity = propertyConfigEntry.UnitAngularVelocity;
	propertyConfig.UnitLuminousFlux = propertyConfigEntry.UnitLuminousFlux;
	propertyConfig.UnitLuminousIntensity = propertyConfigEntry.UnitLuminousIntensity;
	propertyConfig.UnitIlluminance = propertyConfigEntry.UnitIlluminance;
	propertyConfig.UnitLuminance = propertyConfigEntry.UnitLuminance;
	propertyConfig.UnitTemperature = propertyConfigEntry.UnitTemperature;
	propertyConfig.UnitMass = propertyConfigEntry.UnitMass;
	propertyConfig.UnitDensity = propertyConfigEntry.UnitDensity;
	propertyConfig.UnitPressure = propertyConfigEntry.UnitPressure;
	propertyConfig.UnitDigitalInformation = propertyConfigEntry.UnitDigitalInformation;
	propertyConfig.UnitFrequency = propertyConfigEntry.UnitFrequency;
	propertyConfig.UnitElectricalCurrent = propertyConfigEntry.UnitElectricalCurrent;
	propertyConfig.UnitElectricalVoltage = propertyConfigEntry.UnitElectricalVoltage;
	propertyConfig.UnitElectricalResistance = propertyConfigEntry.UnitElectricalResistance;
	propertyConfig.UnitElectricalPower = propertyConfigEntry.UnitElectricalPower;
	propertyConfig.UnitElectricalCharge = propertyConfigEntry.UnitElectricalCharge;
	propertyConfig.UnitElectricalEnergy = propertyConfigEntry.UnitElectricalEnergy;
	propertyConfig.UnitElectricalPowerConsumption = propertyConfigEntry.UnitElectricalPowerConsumption;
	propertyConfig.ClampMinimum = propertyConfigEntry.bClampMin;
	propertyConfig.ClampMaximum = propertyConfigEntry.bClampMax;
	propertyConfig.Info = propertyConfigEntry.ConfigInfo;

	if (propertyConfigEntry.Values.Num() > 0)
	{
		if (propertyConfig.IsArray)
		{
			for (const FString& Str : propertyConfigEntry.Values)
			{
				propertyConfig.Values.Add(FCString::Atod(*Str));
			}
		}
		else
		{
			propertyConfig.Value = FCString::Atod(*propertyConfigEntry.Values[0]);
		}
	}

	return true;
}

bool UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigString(
	const FPropertyConfigEntry& propertyConfigEntry,
	FPropertyConfig_String& propertyConfig)
{
	if (propertyConfigEntry.PropertyInfo.DataType != EGameplayInteropDataType::String)
	{
		return false;
	}

	propertyConfig = FPropertyConfig_String();
	propertyConfig.IsArray = propertyConfigEntry.PropertyInfo.IsArray;
	propertyConfig.AllowUppercaseLetters = propertyConfigEntry.AllowUppercaseLetters;
	propertyConfig.AllowLowercaseLetters = propertyConfigEntry.AllowLowercaseLetters;
	propertyConfig.AllowNumerics = propertyConfigEntry.AllowNumerics;
	propertyConfig.AllowSpaces = propertyConfigEntry.AllowSpaces;
	propertyConfig.AllowDots = propertyConfigEntry.AllowDots;
	propertyConfig.AllowCommas = propertyConfigEntry.AllowCommas;
	propertyConfig.AllowQuestionMarks = propertyConfigEntry.AllowQuestionMarks;
	propertyConfig.AllowExclamationMarks = propertyConfigEntry.AllowExclamationMarks;
	propertyConfig.AllowOtherSpecialCharacters = propertyConfigEntry.AllowOtherSpecialCharacters;
	propertyConfig.LimitToAvailableOptions = propertyConfigEntry.LimitToAvailableOptions;
	propertyConfig.AvailableOptions = propertyConfigEntry.AvailableOptions;
	propertyConfig.Info = propertyConfigEntry.ConfigInfo;

	if (propertyConfigEntry.Values.Num() > 0)
	{
		if (propertyConfig.IsArray)
		{
			propertyConfig.Values = propertyConfigEntry.Values;
		}
		else
		{
			propertyConfig.Value = propertyConfigEntry.Values[0];
		}
	}

	return true;
}

bool UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigVector(
	const FPropertyConfigEntry& propertyConfigEntry,
	FPropertyConfig_Vector& propertyConfig)
{
	if (propertyConfigEntry.PropertyInfo.DataType != EGameplayInteropDataType::Vector)
	{
		return false;
	}

	propertyConfig = FPropertyConfig_Vector();
	propertyConfig.IsArray = propertyConfigEntry.PropertyInfo.IsArray;
	propertyConfig.Info = propertyConfigEntry.ConfigInfo;

	if (propertyConfigEntry.Values.Num() > 0)
	{
		if (propertyConfig.IsArray)
		{
			for (const FString& Str : propertyConfigEntry.Values)
			{
				FVector V;
				V.InitFromString(Str);
				propertyConfig.Values.Add(V);
			}
		}
		else
		{
			propertyConfig.Value.InitFromString(propertyConfigEntry.Values[0]);
		}
	}

	return true;
}

bool UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigRotator(
	const FPropertyConfigEntry& propertyConfigEntry,
	FPropertyConfig_Rotator& propertyConfig)
{
	if (propertyConfigEntry.PropertyInfo.DataType != EGameplayInteropDataType::Rotator)
	{
		return false;
	}

	propertyConfig = FPropertyConfig_Rotator();
	propertyConfig.IsArray = propertyConfigEntry.PropertyInfo.IsArray;
	propertyConfig.Info = propertyConfigEntry.ConfigInfo;

	if (propertyConfigEntry.Values.Num() > 0)
	{
		if (propertyConfig.IsArray)
		{
			for (const FString& Str : propertyConfigEntry.Values)
			{
				FRotator R;
				R.InitFromString(Str);
				propertyConfig.Values.Add(R);
			}
		}
		else
		{
			propertyConfig.Value.InitFromString(propertyConfigEntry.Values[0]);
		}
	}

	return true;
}

bool UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigTransform(
	const FPropertyConfigEntry& propertyConfigEntry,
	FPropertyConfig_Transform& propertyConfig)
{
	if (propertyConfigEntry.PropertyInfo.DataType != EGameplayInteropDataType::Transform)
	{
		return false;
	}

	propertyConfig = FPropertyConfig_Transform();
	propertyConfig.IsArray = propertyConfigEntry.PropertyInfo.IsArray;
	propertyConfig.Info = propertyConfigEntry.ConfigInfo;

	if (propertyConfigEntry.Values.Num() > 0)
	{
		if (propertyConfig.IsArray)
		{
			for (const FString& Str : propertyConfigEntry.Values)
			{
				FTransform T;
				T.InitFromString(Str);
				propertyConfig.Values.Add(T);
			}
		}
		else
		{
			propertyConfig.Value.InitFromString(propertyConfigEntry.Values[0]);
		}
	}

	return true;
}

bool UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigVector2D(
	const FPropertyConfigEntry& propertyConfigEntry,
	FPropertyConfig_Vector2D& propertyConfig)
{
	if (propertyConfigEntry.PropertyInfo.DataType != EGameplayInteropDataType::Vector2D)
	{
		return false;
	}

	propertyConfig = FPropertyConfig_Vector2D();
	propertyConfig.IsArray = propertyConfigEntry.PropertyInfo.IsArray;
	propertyConfig.Info = propertyConfigEntry.ConfigInfo;

	if (propertyConfigEntry.Values.Num() > 0)
	{
		if (propertyConfig.IsArray)
		{
			for (const FString& Str : propertyConfigEntry.Values)
			{
				FVector2D V;
				V.InitFromString(Str);
				propertyConfig.Values.Add(V);
			}
		}
		else
		{
			propertyConfig.Value.InitFromString(propertyConfigEntry.Values[0]);
		}
	}

	return true;
}

bool UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigLinearColor(
	const FPropertyConfigEntry& propertyConfigEntry,
	FPropertyConfig_LinearColor& propertyConfig)
{
	if (propertyConfigEntry.PropertyInfo.DataType != EGameplayInteropDataType::LinearColor)
	{
		return false;
	}

	propertyConfig = FPropertyConfig_LinearColor();
	propertyConfig.IsArray = propertyConfigEntry.PropertyInfo.IsArray;
	propertyConfig.Info = propertyConfigEntry.ConfigInfo;

	if (propertyConfigEntry.Values.Num() > 0)
	{
		if (propertyConfig.IsArray)
		{
			for (const FString& Str : propertyConfigEntry.Values)
			{
				FLinearColor C;
				C.InitFromString(Str);
				propertyConfig.Values.Add(C);
			}
		}
		else
		{
			propertyConfig.Value.InitFromString(propertyConfigEntry.Values[0]);
		}
	}

	return true;
}

bool UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigActorObjectReference(
	const FPropertyConfigEntry& propertyConfigEntry,
	FPropertyConfig_ActorObjectReference& propertyConfig)
{
	if (propertyConfigEntry.PropertyInfo.DataType != EGameplayInteropDataType::ActorObjectReference)
	{
		return false;
	}

	propertyConfig = FPropertyConfig_ActorObjectReference();
	propertyConfig.IsArray = propertyConfigEntry.PropertyInfo.IsArray;
	propertyConfig.Info = propertyConfigEntry.ConfigInfo;

	return true;
}

bool UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigActorClassReference(
	const FPropertyConfigEntry& propertyConfigEntry,
	FPropertyConfig_ActorClassReference& propertyConfig)
{
	if (propertyConfigEntry.PropertyInfo.DataType != EGameplayInteropDataType::ActorClassReference)
	{
		return false;
	}

	propertyConfig = FPropertyConfig_ActorClassReference();
	propertyConfig.IsArray = propertyConfigEntry.PropertyInfo.IsArray;
	propertyConfig.Info = propertyConfigEntry.ConfigInfo;

	if (propertyConfigEntry.Values.Num() > 0)
	{
		if (propertyConfig.IsArray)
		{
			for (const FString& Str : propertyConfigEntry.Values)
			{
				UClass* Loaded = LoadClass<AActor>(nullptr, *Str);
				propertyConfig.Values.Add(Loaded);
			}
		}
		else
		{
			propertyConfig.Value = LoadClass<AActor>(nullptr, *propertyConfigEntry.Values[0]);
		}
	}

	return true;
}

bool UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigObjectClassReference(
	const FPropertyConfigEntry& propertyConfigEntry,
	FPropertyConfig_ObjectClassReference& propertyConfig)
{
	if (propertyConfigEntry.PropertyInfo.DataType != EGameplayInteropDataType::ObjectClassReference)
	{
		return false;
	}

	propertyConfig = FPropertyConfig_ObjectClassReference();
	propertyConfig.IsArray = propertyConfigEntry.PropertyInfo.IsArray;
	propertyConfig.Info = propertyConfigEntry.ConfigInfo;

	if (propertyConfigEntry.Values.Num() > 0)
	{
		if (propertyConfig.IsArray)
		{
			for (const FString& Str : propertyConfigEntry.Values)
			{
				UClass* Loaded = LoadClass<UObject>(nullptr, *Str);
				propertyConfig.Values.Add(Loaded);
			}
		}
		else
		{
			propertyConfig.Value = LoadClass<UObject>(nullptr, *propertyConfigEntry.Values[0]);
		}
	}

	return true;
}

bool UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigActorComponentClassReference(
	const FPropertyConfigEntry& propertyConfigEntry,
	FPropertyConfig_ActorComponentClassReference& propertyConfig)
{
	if (propertyConfigEntry.PropertyInfo.DataType != EGameplayInteropDataType::ActorComponentClassReference)
	{
		return false;
	}

	propertyConfig = FPropertyConfig_ActorComponentClassReference();
	propertyConfig.IsArray = propertyConfigEntry.PropertyInfo.IsArray;
	propertyConfig.Info = propertyConfigEntry.ConfigInfo;

	if (propertyConfigEntry.Values.Num() > 0)
	{
		if (propertyConfig.IsArray)
		{
			for (const FString& Str : propertyConfigEntry.Values)
			{
				UClass* Loaded = LoadClass<UActorComponent>(nullptr, *Str);
				propertyConfig.Values.Add(Loaded);
			}
		}
		else
		{
			propertyConfig.Value = LoadClass<UActorComponent>(nullptr, *propertyConfigEntry.Values[0]);
		}
	}

	return true;
}

bool UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigTexture2DReference(
	const FPropertyConfigEntry& propertyConfigEntry,
	FPropertyConfig_Texture2DReference& propertyConfig)
{
	if (propertyConfigEntry.PropertyInfo.DataType != EGameplayInteropDataType::Texture2DReference)
	{
		return false;
	}

	propertyConfig = FPropertyConfig_Texture2DReference();
	propertyConfig.IsArray = propertyConfigEntry.PropertyInfo.IsArray;
	propertyConfig.Info = propertyConfigEntry.ConfigInfo;

	if (propertyConfigEntry.Values.Num() > 0)
	{
		if (propertyConfig.IsArray)
		{
			for (const FString& Str : propertyConfigEntry.Values)
			{
				propertyConfig.Values.Add(Cast<UTexture2D>(StaticLoadObject(UTexture2D::StaticClass(), nullptr, *Str)));
			}
		}
		else
		{
			propertyConfig.Value = Cast<UTexture2D>(StaticLoadObject(UTexture2D::StaticClass(), nullptr, *propertyConfigEntry.Values[0]));
		}
	}

	return true;
}

bool UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigMaterialReference(
	const FPropertyConfigEntry& propertyConfigEntry,
	FPropertyConfig_MaterialReference& propertyConfig)
{
	if (propertyConfigEntry.PropertyInfo.DataType != EGameplayInteropDataType::MaterialReference)
	{
		return false;
	}

	propertyConfig = FPropertyConfig_MaterialReference();
	propertyConfig.IsArray = propertyConfigEntry.PropertyInfo.IsArray;
	propertyConfig.Info = propertyConfigEntry.ConfigInfo;

	if (propertyConfigEntry.Values.Num() > 0)
	{
		if (propertyConfig.IsArray)
		{
			for (const FString& Str : propertyConfigEntry.Values)
			{
				propertyConfig.Values.Add(Cast<UMaterialInterface>(StaticLoadObject(UMaterialInterface::StaticClass(), nullptr, *Str)));
			}
		}
		else
		{
			propertyConfig.Value = Cast<UMaterialInterface>(StaticLoadObject(UMaterialInterface::StaticClass(), nullptr, *propertyConfigEntry.Values[0]));
		}
	}

	return true;
}

bool UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigStaticMeshReference(
	const FPropertyConfigEntry& propertyConfigEntry,
	FPropertyConfig_StaticMeshReference& propertyConfig)
{
	if (propertyConfigEntry.PropertyInfo.DataType != EGameplayInteropDataType::StaticMeshReference)
	{
		return false;
	}

	propertyConfig = FPropertyConfig_StaticMeshReference();
	propertyConfig.IsArray = propertyConfigEntry.PropertyInfo.IsArray;
	propertyConfig.Info = propertyConfigEntry.ConfigInfo;

	if (propertyConfigEntry.Values.Num() > 0)
	{
		if (propertyConfig.IsArray)
		{
			for (const FString& Str : propertyConfigEntry.Values)
			{
				propertyConfig.Values.Add(Cast<UStaticMesh>(StaticLoadObject(UStaticMesh::StaticClass(), nullptr, *Str)));
			}
		}
		else
		{
			propertyConfig.Value = Cast<UStaticMesh>(StaticLoadObject(UStaticMesh::StaticClass(), nullptr, *propertyConfigEntry.Values[0]));
		}
	}

	return true;
}

bool UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigSkeletalMeshReference(
	const FPropertyConfigEntry& propertyConfigEntry,
	FPropertyConfig_SkeletalMeshReference& propertyConfig)
{
	if (propertyConfigEntry.PropertyInfo.DataType != EGameplayInteropDataType::SkeletalMeshReference)
	{
		return false;
	}

	propertyConfig = FPropertyConfig_SkeletalMeshReference();
	propertyConfig.IsArray = propertyConfigEntry.PropertyInfo.IsArray;
	propertyConfig.Info = propertyConfigEntry.ConfigInfo;

	if (propertyConfigEntry.Values.Num() > 0)
	{
		if (propertyConfig.IsArray)
		{
			for (const FString& Str : propertyConfigEntry.Values)
			{
				propertyConfig.Values.Add(Cast<USkeletalMesh>(StaticLoadObject(USkeletalMesh::StaticClass(), nullptr, *Str)));
			}
		}
		else
		{
			propertyConfig.Value = Cast<USkeletalMesh>(StaticLoadObject(USkeletalMesh::StaticClass(), nullptr, *propertyConfigEntry.Values[0]));
		}
	}

	return true;
}

bool UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigSoundReference(
	const FPropertyConfigEntry& propertyConfigEntry,
	FPropertyConfig_SoundReference& propertyConfig)
{
	if (propertyConfigEntry.PropertyInfo.DataType != EGameplayInteropDataType::SoundReference)
	{
		return false;
	}

	propertyConfig = FPropertyConfig_SoundReference();
	propertyConfig.IsArray = propertyConfigEntry.PropertyInfo.IsArray;
	propertyConfig.Info = propertyConfigEntry.ConfigInfo;

	if (propertyConfigEntry.Values.Num() > 0)
	{
		if (propertyConfig.IsArray)
		{
			for (const FString& Str : propertyConfigEntry.Values)
			{
				propertyConfig.Values.Add(Cast<USoundBase>(StaticLoadObject(USoundBase::StaticClass(), nullptr, *Str)));
			}
		}
		else
		{
			propertyConfig.Value = Cast<USoundBase>(StaticLoadObject(USoundBase::StaticClass(), nullptr, *propertyConfigEntry.Values[0]));
		}
	}

	return true;
}

bool UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigNiagaraSystemReference(
	const FPropertyConfigEntry& propertyConfigEntry,
	FPropertyConfig_NiagaraSystemReference& propertyConfig)
{
	if (propertyConfigEntry.PropertyInfo.DataType != EGameplayInteropDataType::NiagaraSystemReference)
	{
		return false;
	}

	propertyConfig = FPropertyConfig_NiagaraSystemReference();
	propertyConfig.IsArray = propertyConfigEntry.PropertyInfo.IsArray;
	propertyConfig.Info = propertyConfigEntry.ConfigInfo;

	if (propertyConfigEntry.Values.Num() > 0)
	{
		if (propertyConfig.IsArray)
		{
			for (const FString& Str : propertyConfigEntry.Values)
			{
				propertyConfig.Values.Add(Cast<UNiagaraSystem>(StaticLoadObject(UNiagaraSystem::StaticClass(), nullptr, *Str)));
			}
		}
		else
		{
			propertyConfig.Value = Cast<UNiagaraSystem>(StaticLoadObject(UNiagaraSystem::StaticClass(), nullptr, *propertyConfigEntry.Values[0]));
		}
	}

	return true;
}

#pragma endregion

bool UPropertiesConfigFunctionLibrary::GetGameplayInteropDataTypeFromObjectPath(const FString& objectPath, TEnumAsByte<EGameplayInteropDataType>& dataType)
{
	if (objectPath.IsEmpty())
	{
		return false;
	}

	const FString Lower = objectPath.ToLower();
	if (Lower.Contains(TEXT("niagara"))) { dataType = EGameplayInteropDataType::NiagaraSystemReference; return true; }
	if (Lower.Contains(TEXT("sound")) || Lower.Contains(TEXT("audio"))) { dataType = EGameplayInteropDataType::SoundReference; return true; }
	if (Lower.Contains(TEXT("skeletalmesh"))) { dataType = EGameplayInteropDataType::SkeletalMeshReference; return true; }
	if (Lower.Contains(TEXT("staticmesh"))) { dataType = EGameplayInteropDataType::StaticMeshReference; return true; }
	if (Lower.Contains(TEXT("material"))) { dataType = EGameplayInteropDataType::MaterialReference; return true; }
	if (Lower.Contains(TEXT("texture2d"))) { dataType = EGameplayInteropDataType::Texture2DReference; return true; }
	return false;
}