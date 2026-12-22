//	Copyright © 2027 Robin Hasenbach
//	SPDX-License-Identifier: Apache-2.0
//
//=============================================================================
//	PLUGIN:		GameplayInterop
//	MODULE:		GameplayInterop
//	FILE:		GameplayInteropQueryInterface.h
//
//	DESCRIPTION:
// 
//=============================================================================

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "PropertiesSystem/PropertiesStructs.h"
#include "GameplayInteropEnums.h"
#include "GameplayInteropQueryInterface.generated.h"

UINTERFACE(MinimalAPI, BlueprintType)
class UGameplayInteropQueryInterface : public UInterface
{
	GENERATED_BODY()
};

class GAMEPLAYINTEROP_API IGameplayInteropQueryInterface
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "GameplayInterop|Queries")
	void HandleQuery(FName QueryName, const FPropertiesCollection& Payload, AActor* QuerySource, bool& QuerySuccess, FPropertiesCollection& QueryResult);

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "GameplayInterop|Queries")
	void HandleCommonQuery(EGameplayInteropCommonQueries CommonQuery, const FPropertiesCollection& Payload, AActor* QuerySource, bool& QuerySuccess, FPropertiesCollection& QueryResult);
};
