/*
Copyright © 2027 Arvur GmbH / Robin Hasenbach.
*/

#pragma once

#include "CoreMinimal.h"
#include "GameplayInteropEnums.h"
#include "NiagaraSystem.h"
#include "GameplayInteropStructs.generated.h"

USTRUCT(BlueprintType, Category = "GameplayInterop|Units", meta = (DisplayName = "Unit of Measurement Info"))
struct FUnitOfMeasurementInfo
{
    GENERATED_BODY()

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Units")
    TEnumAsByte<EGameplayInteropUnitsOfMeasurementType> Category = EGameplayInteropUnitsOfMeasurementType::Other;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Units")
    FString DisplayName = "";

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Units")
    FString Abbreviation = "";

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Units")
    FString Symbol = "";

    FUnitOfMeasurementInfo()
    {
        Category = EGameplayInteropUnitsOfMeasurementType::Other;
        DisplayName = "";
        Abbreviation = "";
        Symbol = "";
    }

    FUnitOfMeasurementInfo(TEnumAsByte<EGameplayInteropUnitsOfMeasurementType> category, const FString& displayName, const FString& abbreviation, const FString& symbol)
    {
        Category = category;
        DisplayName = displayName;
        Abbreviation = abbreviation;
        Symbol = symbol;
    }
};

USTRUCT(BlueprintType, Category = "GameplayInterop|Units", meta = (DisplayName = "Info for Boolean Type"))
struct FBooleanTypeInfo
{
    GENERATED_BODY()

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Units")
    FString TextPositive = "";

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameplayInterop|Units")
    FString TextNegative = "";

    FBooleanTypeInfo()
    {
        TextPositive = "";
        TextNegative = "";
    }

    FBooleanTypeInfo(const FString& textPositive, const FString& textNegative)
    {
        TextPositive = textPositive;
        TextNegative = textNegative;
    }
};