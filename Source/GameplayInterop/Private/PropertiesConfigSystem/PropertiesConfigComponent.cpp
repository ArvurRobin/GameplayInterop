/*
Copyright © 2027 Arvur GmbH / Robin Hasenbach.
*/

#include "PropertiesConfigSystem/PropertiesConfigComponent.h"
#include "PropertiesConfigSystem/PropertiesConfigFunctionLibrary.h"
#include "Net/UnrealNetwork.h"

// Sets default values for this component's properties
UPropertiesConfigComponent::UPropertiesConfigComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	PrimaryComponentTick.bTickEvenWhenPaused = false;
	PrimaryComponentTick.bStartWithTickEnabled = false;
	SetIsReplicatedByDefault(true);
	SetAutoActivate(true);
	bWantsInitializeComponent = true;
}

void UPropertiesConfigComponent::GetLifetimeReplicatedProps(
	TArray<FLifetimeProperty>& OutLifetimeProps
) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(UPropertiesConfigComponent, bConfigChanged);
}

// Called after all Components are set up on the owning Actor but before BeginPlay
void UPropertiesConfigComponent::InitializeComponent()
{
	Super::InitializeComponent();

	AActor* Owner = GetOwner();
	if (!IsValid(Owner))
	{
		return;
	}

	TArray<UPropertiesConfigComponent*> OtherConfigComponents =
		UPropertiesConfigFunctionLibrary::FindOtherConfigComponentsOnActor(this, Owner);

	if (!OtherConfigComponents.IsEmpty())
	{
		for (UPropertiesConfigComponent* Config : OtherConfigComponents)
		{
			if (!IsValid(Config))
			{
				continue;
			}

			FPropertyConfigCollection Collection;
			if (UPropertiesConfigFunctionLibrary::GatherPropertyConfigAsCollection(Config, Collection))
			{
				UPropertiesConfigFunctionLibrary::AddPropertyConfigFromCollection(this, Collection, false);
			}
			Config->DestroyComponent();
		}
	}

	InitializeConfigToPropertiesComponent(false);
}

void UPropertiesConfigComponent::BeginPlay()
{
	Super::BeginPlay();
}

void UPropertiesConfigComponent::ApplyConfigEntry(const FPropertyConfigEntry& ConfigEntry)
{
	const FName PropertyName = ConfigEntry.PropertyInfo.Name;
	if (PropertyName.IsNone())
	{
		return;
	}

	switch (ConfigEntry.PropertyInfo.DataType)
	{
	case EGameplayInteropDataType::Boolean:
	{
		FPropertyConfig_Bool ConfigVariable;
		if (UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigBool(ConfigEntry, ConfigVariable))
		{
			Configs_Bool.Add(PropertyName, ConfigVariable);
		}
		break;
	}
	case EGameplayInteropDataType::Byte:
	{
		FPropertyConfig_Byte ConfigVariable;
		if (UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigByte(ConfigEntry, ConfigVariable))
		{
			Configs_Byte.Add(PropertyName, ConfigVariable);
		}
		break;
	}
	case EGameplayInteropDataType::Integer:
	{
		FPropertyConfig_Integer ConfigVariable;
		if (UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigInteger(ConfigEntry, ConfigVariable))
		{
			Configs_Integer.Add(PropertyName, ConfigVariable);
		}
		break;
	}
	case EGameplayInteropDataType::Integer64:
	{
		FPropertyConfig_Integer64 ConfigVariable;
		if (UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigInteger64(ConfigEntry, ConfigVariable))
		{
			Configs_Integer64.Add(PropertyName, ConfigVariable);
		}
		break;
	}
	case EGameplayInteropDataType::Float:
	{
		FPropertyConfig_Float ConfigVariable;
		if (UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigFloat(ConfigEntry, ConfigVariable))
		{
			Configs_Float.Add(PropertyName, ConfigVariable);
		}
		break;
	}
	case EGameplayInteropDataType::String:
	{
		FPropertyConfig_String ConfigVariable;
		if (UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigString(ConfigEntry, ConfigVariable))
		{
			Configs_String.Add(PropertyName, ConfigVariable);
		}
		break;
	}
	case EGameplayInteropDataType::Vector:
	{
		FPropertyConfig_Vector ConfigVariable;
		if (UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigVector(ConfigEntry, ConfigVariable))
		{
			Configs_Vector.Add(PropertyName, ConfigVariable);
		}
		break;
	}
	case EGameplayInteropDataType::Rotator:
	{
		FPropertyConfig_Rotator ConfigVariable;
		if (UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigRotator(ConfigEntry, ConfigVariable))
		{
			Configs_Rotator.Add(PropertyName, ConfigVariable);
		}
		break;
	}
	case EGameplayInteropDataType::Transform:
	{
		FPropertyConfig_Transform ConfigVariable;
		if (UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigTransform(ConfigEntry, ConfigVariable))
		{
			Configs_Transform.Add(PropertyName, ConfigVariable);
		}
		break;
	}
	case EGameplayInteropDataType::Vector2D:
	{
		FPropertyConfig_Vector2D ConfigVariable;
		if (UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigVector2D(ConfigEntry, ConfigVariable))
		{
			Configs_Vector2D.Add(PropertyName, ConfigVariable);
		}
		break;
	}
	case EGameplayInteropDataType::LinearColor:
	{
		FPropertyConfig_LinearColor ConfigVariable;
		if (UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigLinearColor(ConfigEntry, ConfigVariable))
		{
			Configs_LinearColor.Add(PropertyName, ConfigVariable);
		}
		break;
	}
	case EGameplayInteropDataType::ActorClassReference:
	{
		FPropertyConfig_ActorClassReference ConfigVariable;
		if (UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigActorClassReference(ConfigEntry, ConfigVariable))
		{
			Configs_ActorClassReference.Add(PropertyName, ConfigVariable);
		}
		break;
	}
	case EGameplayInteropDataType::ActorObjectReference:
	{
		FPropertyConfig_ActorObjectReference ConfigVariable;
		if (UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigActorObjectReference(ConfigEntry, ConfigVariable))
		{
			Configs_ActorObjectReference.Add(PropertyName, ConfigVariable);
		}
		break;
	}
	case EGameplayInteropDataType::ObjectClassReference:
	{
		FPropertyConfig_ObjectClassReference ConfigVariable;
		if (UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigObjectClassReference(ConfigEntry, ConfigVariable))
		{
			Configs_ObjectClassReference.Add(PropertyName, ConfigVariable);
		}
		break;
	}
	case EGameplayInteropDataType::ActorComponentClassReference:
	{
		FPropertyConfig_ActorComponentClassReference ConfigVariable;
		if (UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigActorComponentClassReference(ConfigEntry, ConfigVariable))
		{
			Configs_ActorComponentClassReference.Add(PropertyName, ConfigVariable);
		}
		break;
	}
	case EGameplayInteropDataType::Texture2DReference:
	{
		FPropertyConfig_Texture2DReference ConfigVariable;
		if (UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigTexture2DReference(ConfigEntry, ConfigVariable))
		{
			Configs_Texture2DReference.Add(PropertyName, ConfigVariable);
		}
		break;
	}
	case EGameplayInteropDataType::MaterialReference:
	{
		FPropertyConfig_MaterialReference ConfigVariable;
		if (UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigMaterialReference(ConfigEntry, ConfigVariable))
		{
			Configs_MaterialReference.Add(PropertyName, ConfigVariable);
		}
		break;
	}
	case EGameplayInteropDataType::StaticMeshReference:
	{
		FPropertyConfig_StaticMeshReference ConfigVariable;
		if (UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigStaticMeshReference(ConfigEntry, ConfigVariable))
		{
			Configs_StaticMeshReference.Add(PropertyName, ConfigVariable);
		}
		break;
	}
	case EGameplayInteropDataType::SkeletalMeshReference:
	{
		FPropertyConfig_SkeletalMeshReference ConfigVariable;
		if (UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigSkeletalMeshReference(ConfigEntry, ConfigVariable))
		{
			Configs_SkeletalMeshReference.Add(PropertyName, ConfigVariable);
		}
		break;
	}
	case EGameplayInteropDataType::SoundReference:
	{
		FPropertyConfig_SoundReference ConfigVariable;
		if (UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigSoundReference(ConfigEntry, ConfigVariable))
		{
			Configs_SoundReference.Add(PropertyName, ConfigVariable);
		}
		break;
	}
	case EGameplayInteropDataType::NiagaraSystemReference:
	{
		FPropertyConfig_NiagaraSystemReference ConfigVariable;
		if (UPropertiesConfigFunctionLibrary::ConvertPropertyConfigEntryToPropertyConfigNiagaraSystemReference(ConfigEntry, ConfigVariable))
		{
			Configs_NiagaraSystemReference.Add(PropertyName, ConfigVariable);
		}
		break;
	}
	default:
		break;
	}
}

void UPropertiesConfigComponent::InitializeConfigToPropertiesComponent(bool overrideProperties)
{
	AActor* Owner = GetOwner();
	if (!IsValid(Owner) || !Owner->HasAuthority())
	{
		return;
	}

	// TODO: Replace UPropertiesComponent / setter names if your PropertiesSystem refactor uses different identifiers.
	UPropertiesComponent* PropertiesComponent = Owner->FindComponentByClass<UPropertiesComponent>();
	if (!IsValid(PropertiesComponent))
	{
		return;
	}

	TArray<UActorComponent*> OwnerComponents;
	Owner->GetComponents(OwnerComponents, false);

	TArray<UPropertiesComponent*> PropertiesComponents;
	for (UActorComponent* Component : OwnerComponents)
	{
		if (UPropertiesComponent* Existing = Cast<UPropertiesComponent>(Component))
		{
			PropertiesComponents.Add(Existing);
		}
	}

	if (PropertiesComponents.Num() > 1)
	{
		for (int32 i = PropertiesComponents.Num() - 1; i > 0; --i)
		{
			PropertiesComponents[i]->DestroyComponent(false);
		}
	}

	PropertiesComponent = Owner->FindComponentByClass<UPropertiesComponent>();
	if (!IsValid(PropertiesComponent))
	{
		return;
	}

	if (!overrideProperties && PropertiesComponent->HasAnyVariables())
	{
		return;
	}

	for (const TPair<FName, FPropertyConfig_Bool>& Entry : Configs_Bool)
	{
		Entry.Value.IsArray
			? PropertiesComponent->SetBoolArray(Entry.Key, Entry.Value.Values)
			: PropertiesComponent->SetBool(Entry.Key, Entry.Value.Value);
	}

	for (const TPair<FName, FPropertyConfig_Byte>& Entry : Configs_Byte)
	{
		Entry.Value.IsArray
			? PropertiesComponent->SetByteArray(Entry.Key, Entry.Value.Values)
			: PropertiesComponent->SetByte(Entry.Key, Entry.Value.Value);
	}

	for (const TPair<FName, FPropertyConfig_Integer>& Entry : Configs_Integer)
	{
		Entry.Value.IsArray
			? PropertiesComponent->SetIntegerArray(Entry.Key, Entry.Value.Values)
			: PropertiesComponent->SetInteger(Entry.Key, Entry.Value.Value);
	}

	for (const TPair<FName, FPropertyConfig_Integer64>& Entry : Configs_Integer64)
	{
		Entry.Value.IsArray
			? PropertiesComponent->SetInteger64Array(Entry.Key, Entry.Value.Values)
			: PropertiesComponent->SetInteger64(Entry.Key, Entry.Value.Value);
	}

	for (const TPair<FName, FPropertyConfig_Float>& Entry : Configs_Float)
	{
		Entry.Value.IsArray
			? PropertiesComponent->SetFloatArray(Entry.Key, Entry.Value.Values)
			: PropertiesComponent->SetFloat(Entry.Key, Entry.Value.Value);
	}

	for (const TPair<FName, FPropertyConfig_String>& Entry : Configs_String)
	{
		Entry.Value.IsArray
			? PropertiesComponent->SetStringArray(Entry.Key, Entry.Value.Values)
			: PropertiesComponent->SetString(Entry.Key, Entry.Value.Value);
	}

	for (const TPair<FName, FPropertyConfig_Vector>& Entry : Configs_Vector)
	{
		Entry.Value.IsArray
			? PropertiesComponent->SetVectorArray(Entry.Key, Entry.Value.Values)
			: PropertiesComponent->SetVector(Entry.Key, Entry.Value.Value);
	}

	for (const TPair<FName, FPropertyConfig_Rotator>& Entry : Configs_Rotator)
	{
		Entry.Value.IsArray
			? PropertiesComponent->SetRotatorArray(Entry.Key, Entry.Value.Values)
			: PropertiesComponent->SetRotator(Entry.Key, Entry.Value.Value);
	}

	for (const TPair<FName, FPropertyConfig_Transform>& Entry : Configs_Transform)
	{
		Entry.Value.IsArray
			? PropertiesComponent->SetTransformArray(Entry.Key, Entry.Value.Values)
			: PropertiesComponent->SetTransform(Entry.Key, Entry.Value.Value);
	}

	for (const TPair<FName, FPropertyConfig_Vector2D>& Entry : Configs_Vector2D)
	{
		Entry.Value.IsArray
			? PropertiesComponent->SetVector2DArray(Entry.Key, Entry.Value.Values)
			: PropertiesComponent->SetVector2D(Entry.Key, Entry.Value.Value);
	}

	for (const TPair<FName, FPropertyConfig_LinearColor>& Entry : Configs_LinearColor)
	{
		Entry.Value.IsArray
			? PropertiesComponent->SetLinearColorArray(Entry.Key, Entry.Value.Values)
			: PropertiesComponent->SetLinearColor(Entry.Key, Entry.Value.Value);
	}

	for (const TPair<FName, FPropertyConfig_ActorClassReference>& Entry : Configs_ActorClassReference)
	{
		Entry.Value.IsArray
			? PropertiesComponent->SetActorClassReferenceArray(Entry.Key, Entry.Value.Values)
			: PropertiesComponent->SetActorClassReference(Entry.Key, Entry.Value.Value);
	}

	for (const TPair<FName, FPropertyConfig_ActorObjectReference>& Entry : Configs_ActorObjectReference)
	{
		Entry.Value.IsArray
			? PropertiesComponent->SetActorObjectReferenceArray(Entry.Key, Entry.Value.Values)
			: PropertiesComponent->SetActorObjectReference(Entry.Key, Entry.Value.Value);
	}

	for (const TPair<FName, FPropertyConfig_ObjectClassReference>& Entry : Configs_ObjectClassReference)
	{
		Entry.Value.IsArray
			? PropertiesComponent->SetObjectClassReferenceArray(Entry.Key, Entry.Value.Values)
			: PropertiesComponent->SetObjectClassReference(Entry.Key, Entry.Value.Value);
	}

	for (const TPair<FName, FPropertyConfig_ActorComponentClassReference>& Entry : Configs_ActorComponentClassReference)
	{
		Entry.Value.IsArray
			? PropertiesComponent->SetActorComponentClassReferenceArray(Entry.Key, Entry.Value.Values)
			: PropertiesComponent->SetActorComponentClassReference(Entry.Key, Entry.Value.Value);
	}

	for (const TPair<FName, FPropertyConfig_Texture2DReference>& Entry : Configs_Texture2DReference)
	{
		Entry.Value.IsArray
			? PropertiesComponent->SetTexture2DReferenceArray(Entry.Key, Entry.Value.Values)
			: PropertiesComponent->SetTexture2DReference(Entry.Key, Entry.Value.Value);
	}

	for (const TPair<FName, FPropertyConfig_MaterialReference>& Entry : Configs_MaterialReference)
	{
		Entry.Value.IsArray
			? PropertiesComponent->SetMaterialReferenceArray(Entry.Key, Entry.Value.Values)
			: PropertiesComponent->SetMaterialReference(Entry.Key, Entry.Value.Value);
	}

	for (const TPair<FName, FPropertyConfig_StaticMeshReference>& Entry : Configs_StaticMeshReference)
	{
		Entry.Value.IsArray
			? PropertiesComponent->SetStaticMeshReferenceArray(Entry.Key, Entry.Value.Values)
			: PropertiesComponent->SetStaticMeshReference(Entry.Key, Entry.Value.Value);
	}

	for (const TPair<FName, FPropertyConfig_SkeletalMeshReference>& Entry : Configs_SkeletalMeshReference)
	{
		Entry.Value.IsArray
			? PropertiesComponent->SetSkeletalMeshReferenceArray(Entry.Key, Entry.Value.Values)
			: PropertiesComponent->SetSkeletalMeshReference(Entry.Key, Entry.Value.Value);
	}

	for (const TPair<FName, FPropertyConfig_SoundReference>& Entry : Configs_SoundReference)
	{
		Entry.Value.IsArray
			? PropertiesComponent->SetSoundReferenceArray(Entry.Key, Entry.Value.Values)
			: PropertiesComponent->SetSoundReference(Entry.Key, Entry.Value.Value);
	}

	for (const TPair<FName, FPropertyConfig_NiagaraSystemReference>& Entry : Configs_NiagaraSystemReference)
	{
		Entry.Value.IsArray
			? PropertiesComponent->SetNiagaraSystemReferenceArray(Entry.Key, Entry.Value.Values)
			: PropertiesComponent->SetNiagaraSystemReference(Entry.Key, Entry.Value.Value);
	}

	// TODO: Confirm delegate name on UPropertiesComponent (was OnConfigInitialized_Server on legacy component).
	PropertiesComponent->OnConfigInitialized_Server.Broadcast();
}

void UPropertiesConfigComponent::OnRep_ConfigChanged()
{
	OnConfigChanged_Multicast.Broadcast();
}

void UPropertiesConfigComponent::NotifyConfigChanged()
{
	InitializeConfigToPropertiesComponent(true);
	OnConfigChanged_Server.Broadcast();

	bConfigChanged = !bConfigChanged;
	OnRep_ConfigChanged();
}