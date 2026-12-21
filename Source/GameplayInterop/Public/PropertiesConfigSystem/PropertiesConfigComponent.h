//	Copyright © 2027 Robin Hasenbach
//	SPDX-License-Identifier: Apache-2.0
//
//=============================================================================
//	PLUGIN:		GameplayInterop
//	MODULE:		GameplayInterop
//	FILE:		PropertiesConfigComponent.h
//
//	DESCRIPTION:
//	Component providing Actors with configurable initial Properties,
//	allowing them to define and initialize Property values at runtime.
//=============================================================================

#pragma once

#include "CoreMinimal.h"
#include "Net/UnrealNetwork.h"
#include "Templates/SharedPointer.h"
#include "Components/ActorComponent.h"
#include "PropertiesConfigStructs.h"
#include "PropertiesSystem/PropertiesComponent.h"
#include "PropertiesConfigComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FPropertyConfigDelegateNoParams);

UCLASS(BlueprintType, DisplayName = "Properties Config Component", ClassGroup = ("GameplayInterop"), meta = (BlueprintSpawnableComponent, Tooltip = "Component for configuring initial Properties!"))
class GAMEPLAYINTEROP_API UPropertiesConfigComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UPropertiesConfigComponent();

	virtual void InitializeComponent() override;

	virtual void BeginPlay() override;

	UFUNCTION()
	void ApplyConfigEntry(const FPropertyConfigEntry& ConfigEntry);

	UFUNCTION()
	void InitializeConfigToPropertiesComponent(bool bOverrideProperties);

public:
	UPROPERTY()
	bool bActiveConfigComponent = false;

	UPROPERTY(ReplicatedUsing = OnRep_ConfigChanged)
	bool bConfigChanged = false;

	UFUNCTION()
	void OnRep_ConfigChanged();

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Properties Config|Events", meta = (DisplayName = "On Config Changed (Server)", Tooltip = "Is called when anything changed about the Values of the Config Component and after they have been applied over to the Modular Variables Component. Use this to react to changes made to the Config at runtime. Called on Server only!"))
	FPropertyConfigDelegateNoParams OnConfigChanged_Server;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Properties Config|Events", meta = (DisplayName = "On Config Changed (Multicast)", Tooltip = "Is called when anything changed about the Values of the Config Component and after they have been applied over to the Modular Variables Component. Use this to react to changes made to the Config at runtime. Called for Everyone (including Server) after Server called their OnConfigChanged Event!"))
	FPropertyConfigDelegateNoParams OnConfigChanged_Multicast;

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Properties Config", meta = (ToolTip = "Notify this Config Component that any Values in the Config have changed. Will Call OnConfigChanged after applying the changes to the Modular Variables Component."))
	void NotifyConfigChanged();
	
	#pragma region Properties Configs

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "GameplayInterop|Properties Config", meta = (DisplayName = "Configs Bool"))
	TMap<FName, FPropertyConfig_Bool> Configs_Bool;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "GameplayInterop|Properties Config", meta = (DisplayName = "Configs Byte"))
	TMap<FName, FPropertyConfig_Byte> Configs_Byte;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "GameplayInterop|Properties Config", meta = (DisplayName = "Configs Integer"))
	TMap<FName, FPropertyConfig_Integer> Configs_Integer;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "GameplayInterop|Properties Config", meta = (DisplayName = "Configs Integer64"))
	TMap<FName, FPropertyConfig_Integer64> Configs_Integer64;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "GameplayInterop|Properties Config", meta = (DisplayName = "Configs Float"))
	TMap<FName, FPropertyConfig_Float> Configs_Float;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "GameplayInterop|Properties Config", meta = (DisplayName = "Configs String"))
	TMap<FName, FPropertyConfig_String> Configs_String;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "GameplayInterop|Properties Config", meta = (DisplayName = "Configs Vector"))
	TMap<FName, FPropertyConfig_Vector> Configs_Vector;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "GameplayInterop|Properties Config", meta = (DisplayName = "Configs Rotator"))
	TMap<FName, FPropertyConfig_Rotator> Configs_Rotator;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "GameplayInterop|Properties Config", meta = (DisplayName = "Configs Transform"))
	TMap<FName, FPropertyConfig_Transform> Configs_Transform;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "GameplayInterop|Properties Config", meta = (DisplayName = "Configs Vector2D"))
	TMap<FName, FPropertyConfig_Vector2D> Configs_Vector2D;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "GameplayInterop|Properties Config", meta = (DisplayName = "Configs LinearColor"))
	TMap<FName, FPropertyConfig_LinearColor> Configs_LinearColor;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "GameplayInterop|Properties Config", meta = (DisplayName = "Configs Actor Class"))
	TMap<FName, FPropertyConfig_ActorClassReference> Configs_ActorClassReference;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "GameplayInterop|Properties Config", meta = (DisplayName = "Configs Actor"))
	TMap<FName, FPropertyConfig_ActorObjectReference> Configs_ActorObjectReference;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "GameplayInterop|Properties Config", meta = (DisplayName = "Configs Object"))
	TMap<FName, FPropertyConfig_ObjectClassReference> Configs_ObjectClassReference;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "GameplayInterop|Properties Config", meta = (DisplayName = "Configs Actor Component Class"))
	TMap<FName, FPropertyConfig_ActorComponentClassReference> Configs_ActorComponentClassReference;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "GameplayInterop|Properties Config", meta = (DisplayName = "Configs Texture2D"))
	TMap<FName, FPropertyConfig_Texture2DReference> Configs_Texture2DReference;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "GameplayInterop|Properties Config", meta = (DisplayName = "Configs Material"))
	TMap<FName, FPropertyConfig_MaterialReference> Configs_MaterialReference;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "GameplayInterop|Properties Config", meta = (DisplayName = "Configs Static Mesh"))
	TMap<FName, FPropertyConfig_StaticMeshReference> Configs_StaticMeshReference;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "GameplayInterop|Properties Config", meta = (DisplayName = "Configs Skeletal Mesh"))
	TMap<FName, FPropertyConfig_SkeletalMeshReference> Configs_SkeletalMeshReference;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "GameplayInterop|Properties Config", meta = (DisplayName = "Configs Sound"))
	TMap<FName, FPropertyConfig_SoundReference> Configs_SoundReference;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "GameplayInterop|Properties Config", meta = (DisplayName = "Configs Niagara System"))
	TMap<FName, FPropertyConfig_NiagaraSystemReference> Configs_NiagaraSystemReference;

	#pragma endregion
};
