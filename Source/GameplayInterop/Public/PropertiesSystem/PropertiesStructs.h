//	Copyright © 2027 Robin Hasenbach
//	SPDX-License-Identifier: Apache-2.0
//
//=============================================================================
//	PLUGIN:		GameplayInterop
//	MODULE:		GameplayInterop
//	FILE:		PropertiesStructs.h
//
//	DESCRIPTION:
//	Contains data structures defining Actor Properties,
//	including their values, data types, and associated metadata.
//=============================================================================

#pragma once

#include "CoreMinimal.h"
#include "GameplayInteropEnums.h"
#include "NiagaraSystem.h"
#include "PropertiesStructs.generated.h"

USTRUCT(BlueprintType, Category = "GameplayInterop|Properties", meta = (DisplayName = "Property Info"))
struct FPropertyInfo
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    FName Name = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    TEnumAsByte<EGameplayInteropDataType> DataType = EGameplayInteropDataType::Boolean;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    bool IsArray = false;

    FPropertyInfo() = default;

    FPropertyInfo(const FName& name, TEnumAsByte<EGameplayInteropDataType> dataType, bool isArray)
        : Name(name)
        , DataType(dataType)
        , IsArray(isArray)
    {
    }
};

USTRUCT(BlueprintType, Category = "GameplayInterop|Properties", meta = (DisplayName = "Bool Property"))
struct FProperty_Bool
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    FName Name = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    bool IsArray = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    TArray<bool> Values;

    FProperty_Bool() = default;

    FProperty_Bool(const FName& InName, bool InValue)
        : Name(InName)
        , IsArray(false)
        , Values({ InValue })
    {
    }

    FProperty_Bool(const FName& InName, const TArray<bool>& InValues)
        : Name(InName)
        , IsArray(true)
        , Values(InValues)
    {
    }
};
USTRUCT(BlueprintType, Category = "GameplayInterop|Properties", meta = (DisplayName = "Byte Property"))
struct FProperty_Byte
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    FName Name = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    bool IsArray = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    TArray<uint8> Values = TArray<uint8>();

    FProperty_Byte() = default;

    FProperty_Byte(const FName& name, uint8 value)
        : Name(name)
        , IsArray(false)
        , Values({ value })
    {
    }

    FProperty_Byte(const FName& name, const TArray<uint8>& values)
        : Name(name)
        , IsArray(true)
        , Values(values)
    {
    }
};

USTRUCT(BlueprintType, Category = "GameplayInterop|Properties", meta = (DisplayName = "Integer Property"))
struct FProperty_Integer
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    FName Name = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    bool IsArray = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    TArray<int32> Values = TArray<int32>();

    FProperty_Integer() = default;

    FProperty_Integer(const FName& name, int32 value)
        : Name(name)
        , IsArray(false)
        , Values({ value })
    {
    }

    FProperty_Integer(const FName& name, const TArray<int32>& values)
        : Name(name)
        , IsArray(true)
        , Values(values)
    {
    }
};

USTRUCT(BlueprintType, Category = "GameplayInterop|Properties", meta = (DisplayName = "Integer64 Property"))
struct FProperty_Integer64
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    FName Name = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    bool IsArray = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    TArray<int64> Values = TArray<int64>();

    FProperty_Integer64() = default;

    FProperty_Integer64(const FName& name, int64 value)
        : Name(name)
        , IsArray(false)
        , Values({ value })
    {
    }

    FProperty_Integer64(const FName& name, const TArray<int64>& values)
        : Name(name)
        , IsArray(true)
        , Values(values)
    {
    }
};

USTRUCT(BlueprintType, Category = "GameplayInterop|Properties", meta = (DisplayName = "Float Property"))
struct FProperty_Float
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    FName Name = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    bool IsArray = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    TArray<double> Values = TArray<double>();

    FProperty_Float() = default;

    FProperty_Float(const FName& name, double value)
        : Name(name)
        , IsArray(false)
        , Values({ value })
    {
    }

    FProperty_Float(const FName& name, const TArray<double>& values)
        : Name(name)
        , IsArray(true)
        , Values(values)
    {
    }
};

USTRUCT(BlueprintType, Category = "GameplayInterop|Properties", meta = (DisplayName = "String Property"))
struct FProperty_String
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    FName Name = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    bool IsArray = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    TArray<FString> Values = TArray<FString>();

    FProperty_String() = default;

    FProperty_String(const FName& name, const FString& value)
        : Name(name)
        , IsArray(false)
        , Values({ value })
    {
    }

    FProperty_String(const FName& name, const TArray<FString>& values)
        : Name(name)
        , IsArray(true)
        , Values(values)
    {
    }
};

USTRUCT(BlueprintType, Category = "GameplayInterop|Properties", meta = (DisplayName = "Vector Property"))
struct FProperty_Vector
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    FName Name = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    bool IsArray = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    TArray<FVector> Values = TArray<FVector>();

    FProperty_Vector() = default;

    FProperty_Vector(const FName& name, const FVector& value)
        : Name(name)
        , IsArray(false)
        , Values({ value })
    {
    }

    FProperty_Vector(const FName& name, const TArray<FVector>& values)
        : Name(name)
        , IsArray(true)
        , Values(values)
    {
    }
};

USTRUCT(BlueprintType, Category = "GameplayInterop|Properties", meta = (DisplayName = "Rotator Property"))
struct FProperty_Rotator
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    FName Name = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    bool IsArray = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    TArray<FRotator> Values = TArray<FRotator>();

    FProperty_Rotator() = default;

    FProperty_Rotator(const FName& name, const FRotator& value)
        : Name(name)
        , IsArray(false)
        , Values({ value })
    {
    }

    FProperty_Rotator(const FName& name, const TArray<FRotator>& values)
        : Name(name)
        , IsArray(true)
        , Values(values)
    {
    }
};

USTRUCT(BlueprintType, Category = "GameplayInterop|Properties", meta = (DisplayName = "Transform Property"))
struct FProperty_Transform
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    FName Name = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    bool IsArray = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    TArray<FTransform> Values = TArray<FTransform>();

    FProperty_Transform() = default;

    FProperty_Transform(const FName& name, const FTransform& value)
        : Name(name)
        , IsArray(false)
        , Values({ value })
    {
    }

    FProperty_Transform(const FName& name, const TArray<FTransform>& values)
        : Name(name)
        , IsArray(true)
        , Values(values)
    {
    }
};

USTRUCT(BlueprintType, Category = "GameplayInterop|Properties", meta = (DisplayName = "Vector2D Property"))
struct FProperty_Vector2D
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    FName Name = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    bool IsArray = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    TArray<FVector2D> Values = TArray<FVector2D>();

    FProperty_Vector2D() = default;

    FProperty_Vector2D(const FName& name, const FVector2D& value)
        : Name(name)
        , IsArray(false)
        , Values({ value })
    {
    }

    FProperty_Vector2D(const FName& name, const TArray<FVector2D>& values)
        : Name(name)
        , IsArray(true)
        , Values(values)
    {
    }
};

USTRUCT(BlueprintType, Category = "GameplayInterop|Properties", meta = (DisplayName = "LinearColor Property"))
struct FProperty_LinearColor
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    FName Name = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    bool IsArray = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    TArray<FLinearColor> Values = TArray<FLinearColor>();

    FProperty_LinearColor() = default;

    FProperty_LinearColor(const FName& name, const FLinearColor& value)
        : Name(name)
        , IsArray(false)
        , Values({ value })
    {
    }

    FProperty_LinearColor(const FName& name, const TArray<FLinearColor>& values)
        : Name(name)
        , IsArray(true)
        , Values(values)
    {
    }
};

USTRUCT(BlueprintType, Category = "GameplayInterop|Properties", meta = (DisplayName = "Actor Object Reference Property"))
struct FProperty_ActorObjectReference
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    FName Name = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    bool IsArray = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    TArray<TObjectPtr<AActor>> Values = TArray<TObjectPtr<AActor>>();

    FProperty_ActorObjectReference() = default;

    FProperty_ActorObjectReference(const FName& name, AActor* value)
        : Name(name)
        , IsArray(false)
        , Values({ value })
    {
    }

    FProperty_ActorObjectReference(const FName& name, const TArray<TObjectPtr<AActor>>& values)
        : Name(name)
        , IsArray(true)
        , Values(values)
    {
    }
};

USTRUCT(BlueprintType, Category = "GameplayInterop|Properties", meta = (DisplayName = "Actor Class Reference Property"))
struct FProperty_ActorClassReference
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    FName Name = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    bool IsArray = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    TArray<TSubclassOf<AActor>> Values = TArray<TSubclassOf<AActor>>();

    FProperty_ActorClassReference() = default;

    FProperty_ActorClassReference(const FName& name, const TSubclassOf<AActor>& value)
        : Name(name)
        , IsArray(false)
        , Values({ value })
    {
    }

    FProperty_ActorClassReference(const FName& name, const TArray<TSubclassOf<AActor>>& values)
        : Name(name)
        , IsArray(true)
        , Values(values)
    {
    }
};

USTRUCT(BlueprintType, Category = "GameplayInterop|Properties", meta = (DisplayName = "Object Reference Property"))
struct FProperty_ObjectReference
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    FName Name = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    bool IsArray = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    TArray<TObjectPtr<UObject>> Values = TArray<TObjectPtr<UObject>>();

    FProperty_ObjectReference() = default;

    FProperty_ObjectReference(const FName& name, UObject* value)
        : Name(name)
        , IsArray(false)
        , Values({ value })
    {
    }

    FProperty_ObjectReference(const FName& name, const TArray<TObjectPtr<UObject>>& values)
        : Name(name)
        , IsArray(true)
        , Values(values)
    {
    }
};

USTRUCT(BlueprintType, Category = "GameplayInterop|Properties", meta = (DisplayName = "Object Class Reference Property"))
struct FProperty_ObjectClassReference
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    FName Name = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    bool IsArray = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    TArray<TSubclassOf<UObject>> Values = TArray<TSubclassOf<UObject>>();

    FProperty_ObjectClassReference() = default;

    FProperty_ObjectClassReference(const FName& name, const TSubclassOf<UObject>& value)
        : Name(name)
        , IsArray(false)
        , Values({ value })
    {
    }

    FProperty_ObjectClassReference(const FName& name, const TArray<TSubclassOf<UObject>>& values)
        : Name(name)
        , IsArray(true)
        , Values(values)
    {
    }
};

USTRUCT(BlueprintType, Category = "GameplayInterop|Properties", meta = (DisplayName = "Actor Component Object Reference Property"))
struct FProperty_ActorComponentObjectReference
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    FName Name = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    bool IsArray = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    TArray<TObjectPtr<UActorComponent>> Values = TArray<TObjectPtr<UActorComponent>>();

    FProperty_ActorComponentObjectReference() = default;

    FProperty_ActorComponentObjectReference(const FName& name, UActorComponent* value)
        : Name(name)
        , IsArray(false)
        , Values({ value })
    {
    }

    FProperty_ActorComponentObjectReference(const FName& name, const TArray<TObjectPtr<UActorComponent>>& values)
        : Name(name)
        , IsArray(true)
        , Values(values)
    {
    }
};

USTRUCT(BlueprintType, Category = "GameplayInterop|Properties", meta = (DisplayName = "Actor Component Class Reference Property"))
struct FProperty_ActorComponentClassReference
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    FName Name = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    bool IsArray = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    TArray<TSubclassOf<UActorComponent>> Values = TArray<TSubclassOf<UActorComponent>>();

    FProperty_ActorComponentClassReference() = default;

    FProperty_ActorComponentClassReference(const FName& name, const TSubclassOf<UActorComponent>& value)
        : Name(name)
        , IsArray(false)
        , Values({ value })
    {
    }

    FProperty_ActorComponentClassReference(const FName& name, const TArray<TSubclassOf<UActorComponent>>& values)
        : Name(name)
        , IsArray(true)
        , Values(values)
    {
    }
};

USTRUCT(BlueprintType, Category = "GameplayInterop|Properties", meta = (DisplayName = "Texture2D Reference Property"))
struct FProperty_Texture2DReference
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    FName Name = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    bool IsArray = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    TArray<TObjectPtr<UTexture2D>> Values = TArray<TObjectPtr<UTexture2D>>();

    FProperty_Texture2DReference() = default;

    FProperty_Texture2DReference(const FName& name, UTexture2D* value)
        : Name(name)
        , IsArray(false)
        , Values({ value })
    {
    }

    FProperty_Texture2DReference(const FName& name, const TArray<TObjectPtr<UTexture2D>>& values)
        : Name(name)
        , IsArray(true)
        , Values(values)
    {
    }
};

USTRUCT(BlueprintType, Category = "GameplayInterop|Properties", meta = (DisplayName = "Material Reference Property"))
struct FProperty_MaterialReference
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    FName Name = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    bool IsArray = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    TArray<TObjectPtr<UMaterialInterface>> Values = TArray<TObjectPtr<UMaterialInterface>>();

    FProperty_MaterialReference() = default;

    FProperty_MaterialReference(const FName& name, UMaterialInterface* value)
        : Name(name)
        , IsArray(false)
        , Values({ value })
    {
    }

    FProperty_MaterialReference(const FName& name, const TArray<TObjectPtr<UMaterialInterface>>& values)
        : Name(name)
        , IsArray(true)
        , Values(values)
    {
    }
};

USTRUCT(BlueprintType, Category = "GameplayInterop|Properties", meta = (DisplayName = "Static Mesh Reference Property"))
struct FProperty_StaticMeshReference
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    FName Name = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    bool IsArray = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    TArray<TObjectPtr<UStaticMesh>> Values = TArray<TObjectPtr<UStaticMesh>>();

    FProperty_StaticMeshReference() = default;

    FProperty_StaticMeshReference(const FName& name, UStaticMesh* value)
        : Name(name)
        , IsArray(false)
        , Values({ value })
    {
    }

    FProperty_StaticMeshReference(const FName& name, const TArray<TObjectPtr<UStaticMesh>>& values)
        : Name(name)
        , IsArray(true)
        , Values(values)
    {
    }
};

USTRUCT(BlueprintType, Category = "GameplayInterop|Properties", meta = (DisplayName = "Skeletal Mesh Reference Property"))
struct FProperty_SkeletalMeshReference
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    FName Name = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    bool IsArray = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    TArray<TObjectPtr<USkeletalMesh>> Values = TArray<TObjectPtr<USkeletalMesh>>();

    FProperty_SkeletalMeshReference() = default;

    FProperty_SkeletalMeshReference(const FName& name, USkeletalMesh* value)
        : Name(name)
        , IsArray(false)
        , Values({ value })
    {
    }

    FProperty_SkeletalMeshReference(const FName& name, const TArray<TObjectPtr<USkeletalMesh>>& values)
        : Name(name)
        , IsArray(true)
        , Values(values)
    {
    }
};

USTRUCT(BlueprintType, Category = "GameplayInterop|Properties", meta = (DisplayName = "Sound Reference Property"))
struct FProperty_SoundReference
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    FName Name = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    bool IsArray = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    TArray<TObjectPtr<USoundBase>> Values = TArray<TObjectPtr<USoundBase>>();

    FProperty_SoundReference() = default;

    FProperty_SoundReference(const FName& name, USoundBase* value)
        : Name(name)
        , IsArray(false)
        , Values({ value })
    {
    }

    FProperty_SoundReference(const FName& name, const TArray<TObjectPtr<USoundBase>>& values)
        : Name(name)
        , IsArray(true)
        , Values(values)
    {
    }
};

USTRUCT(BlueprintType, Category = "GameplayInterop|Properties", meta = (DisplayName = "Niagara System Reference Property"))
struct FProperty_NiagaraSystemReference
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    FName Name = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    bool IsArray = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Properties")
    TArray<TObjectPtr<UNiagaraSystem>> Values = TArray<TObjectPtr<UNiagaraSystem>>();

    FProperty_NiagaraSystemReference() = default;

    FProperty_NiagaraSystemReference(const FName& name, UNiagaraSystem* value)
        : Name(name)
        , IsArray(false)
        , Values({ value })
    {
    }

    FProperty_NiagaraSystemReference(const FName& name, const TArray<TObjectPtr<UNiagaraSystem>>& values)
        : Name(name)
        , IsArray(true)
        , Values(values)
    {
    }
};

USTRUCT(BlueprintType, Category = "GameplayInterop|Properties", meta = (DisplayName = "Properties Collection"))
struct FPropertiesCollection
{
    GENERATED_BODY()

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Properties", meta = (DisplayName = "Bools"))
    TArray<FProperty_Bool> Bools = TArray<FProperty_Bool>();

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Properties", meta = (DisplayName = "Bytes"))
    TArray<FProperty_Byte> Bytes = TArray<FProperty_Byte>();

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Properties", meta = (DisplayName = "Integers"))
    TArray<FProperty_Integer> Integers = TArray<FProperty_Integer>();

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Properties", meta = (DisplayName = "Integer64s"))
    TArray<FProperty_Integer64> Integer64s = TArray<FProperty_Integer64>();

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Properties", meta = (DisplayName = "Floats"))
    TArray<FProperty_Float> Floats = TArray<FProperty_Float>();

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Properties", meta = (DisplayName = "Strings"))
    TArray<FProperty_String> Strings = TArray<FProperty_String>();

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Properties", meta = (DisplayName = "Vectors"))
    TArray<FProperty_Vector> Vectors = TArray<FProperty_Vector>();

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Properties", meta = (DisplayName = "Rotators"))
    TArray<FProperty_Rotator> Rotators = TArray<FProperty_Rotator>();

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Properties", meta = (DisplayName = "Transforms"))
    TArray<FProperty_Transform> Transforms = TArray<FProperty_Transform>();

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Properties", meta = (DisplayName = "Vector2Ds"))
    TArray<FProperty_Vector2D> Vector2Ds = TArray<FProperty_Vector2D>();

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Properties", meta = (DisplayName = "Linear Colors"))
    TArray<FProperty_LinearColor> LinearColors = TArray<FProperty_LinearColor>();

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Properties", meta = (DisplayName = "Actor Object References"))
    TArray<FProperty_ActorObjectReference> ActorObjectReferences = TArray<FProperty_ActorObjectReference>();

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Properties", meta = (DisplayName = "Actor Class References"))
    TArray<FProperty_ActorClassReference> ActorClassReferences = TArray<FProperty_ActorClassReference>();

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Properties", meta = (DisplayName = "Object References"))
    TArray<FProperty_ObjectReference> ObjectReferences = TArray<FProperty_ObjectReference>();

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Properties", meta = (DisplayName = "Object Class References"))
    TArray<FProperty_ObjectClassReference> ObjectClassReferences = TArray<FProperty_ObjectClassReference>();

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Properties", meta = (DisplayName = "Actor Component Object References"))
    TArray<FProperty_ActorComponentObjectReference> ActorComponentObjectReferences = TArray<FProperty_ActorComponentObjectReference>();

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Properties", meta = (DisplayName = "Actor Component Class References"))
    TArray<FProperty_ActorComponentClassReference> ActorComponentClassReferences = TArray<FProperty_ActorComponentClassReference>();

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Properties", meta = (DisplayName = "Texture2D References"))
    TArray<FProperty_Texture2DReference> Texture2DReferences = TArray<FProperty_Texture2DReference>();

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Properties", meta = (DisplayName = "Material References"))
    TArray<FProperty_MaterialReference> MaterialReferences = TArray<FProperty_MaterialReference>();

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Properties", meta = (DisplayName = "Static Mesh References"))
    TArray<FProperty_StaticMeshReference> StaticMeshReferences = TArray<FProperty_StaticMeshReference>();

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Properties", meta = (DisplayName = "Skeletal Mesh References"))
    TArray<FProperty_SkeletalMeshReference> SkeletalMeshReferences = TArray<FProperty_SkeletalMeshReference>();

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Properties", meta = (DisplayName = "Sound References"))
    TArray<FProperty_SoundReference> SoundReferences = TArray<FProperty_SoundReference>();

    UPROPERTY(VisibleAnywhere, Category = "GameplayInterop|Properties", meta = (DisplayName = "Niagara System References"))
    TArray<FProperty_NiagaraSystemReference> NiagaraSystemReferences = TArray<FProperty_NiagaraSystemReference>();
};
