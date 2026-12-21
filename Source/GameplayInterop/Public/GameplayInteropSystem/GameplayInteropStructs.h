//	Copyright © 2027 Robin Hasenbach
//	SPDX-License-Identifier: Apache-2.0
//
//=============================================================================
//	PLUGIN:		GameplayInterop
//	MODULE:		GameplayInterop
//	FILE:		GameplayInteropStructs.h
//
//	DESCRIPTION:
//	Contains shared data structures used throughout the GameplayInterop Plugin.
//=============================================================================

#pragma once

#include "CoreMinimal.h"
#include "../PropertiesConfigSystem/PropertiesConfigStructs.h"
#include "GameplayInteropStructs.generated.h"

USTRUCT(BlueprintType, Category = "GameplayInterop|Actions|Payload", meta=(DisplayName="Payload Definition"))
struct FGameplayInteropPayloadDefinition
{
    GENERATED_BODY()

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Actions|Payload")
    TMap<FName, FPropertyConfig_Bool> Bools;

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Actions|Payload")
    TMap<FName, FPropertyConfig_Byte> Bytes;

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Actions|Payload")
    TMap<FName, FPropertyConfig_Integer> Integers;

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Actions|Payload")
    TMap<FName, FPropertyConfig_Integer64> Integer64s;

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Actions|Payload")
    TMap<FName, FPropertyConfig_Float> Floats;

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Actions|Payload")
    TMap<FName, FPropertyConfig_String> Strings;

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Actions|Payload")
    TMap<FName, FPropertyConfig_Vector> Vectors;

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Actions|Payload")
    TMap<FName, FPropertyConfig_Rotator> Rotators;

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Actions|Payload")
    TMap<FName, FPropertyConfig_Transform> Transforms;

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Actions|Payload")
    TMap<FName, FPropertyConfig_Vector2D> Vector2Ds;

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Actions|Payload")
    TMap<FName, FPropertyConfig_LinearColor> LinearColors;

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Actions|Payload")
    TMap<FName, FPropertyConfig_ActorObjectReference> ActorObjectReferences;

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Actions|Payload")
    TMap<FName, FPropertyConfig_ActorClassReference> ActorClassReferences;

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Actions|Payload")
    TMap<FName, FPropertyConfig_ObjectClassReference> ObjectClassReferences;

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Actions|Payload")
    TMap<FName, FPropertyConfig_ActorComponentClassReference> ActorComponentClassReferences;

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Actions|Payload")
    TMap<FName, FPropertyConfig_Texture2DReference> Texture2DReferences;

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Actions|Payload")
    TMap<FName, FPropertyConfig_MaterialReference> MaterialReferences;

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Actions|Payload")
    TMap<FName, FPropertyConfig_StaticMeshReference> StaticMeshReferences;

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Actions|Payload")
    TMap<FName, FPropertyConfig_SkeletalMeshReference> SkeletalMeshReferences;

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Actions|Payload")
    TMap<FName, FPropertyConfig_SoundReference> SoundReferences;

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Actions|Payload")
    TMap<FName, FPropertyConfig_NiagaraSystemReference> NiagaraSystemReferences;
};