//	Copyright © 2027 Robin Hasenbach
//	SPDX-License-Identifier: Apache-2.0
//
//=============================================================================
//	PLUGIN:		GameplayInterop
//	MODULE:		GameplayInterop
//	FILE:		GameplayInteropGeneralFunctionLibrary.cpp
//
//	DESCRIPTION:
//	Implements general-purpose utility functions shared throughout the
//	GameplayInterop Plugin.
//=============================================================================

#pragma once

#include "GameplayInteropGeneralFunctionLibrary.h"
#include "GameFramework/PlayerState.h"
#include "GameplayInteropPlayerHandle.h"
#include "Kismet/GameplayStatics.h"

FUnitOfMeasurementInfo UGameplayInteropGeneralFunctionLibrary::GetInfoForUnitOfMeasurement(TEnumAsByte<EGameplayInteropUnitsOfMeasurement> Unit)
{
	switch (Unit)
	{
	case EGameplayInteropUnitsOfMeasurement::Unspecified:
		return FUnitOfMeasurementInfo(EGameplayInteropUnitsOfMeasurementType::Other, TEXT("Unspecified"), TEXT(""), TEXT(""));
	case EGameplayInteropUnitsOfMeasurement::Percentage:
		return FUnitOfMeasurementInfo(EGameplayInteropUnitsOfMeasurementType::Other, TEXT("Percentage"), TEXT("%"), TEXT("%"));
	case EGameplayInteropUnitsOfMeasurement::Nanoseconds:
		return FUnitOfMeasurementInfo(EGameplayInteropUnitsOfMeasurementType::Time, TEXT("Nanoseconds"), TEXT("ns"), TEXT("ns"));
	case EGameplayInteropUnitsOfMeasurement::Microseconds:
		return FUnitOfMeasurementInfo(EGameplayInteropUnitsOfMeasurementType::Time, TEXT("Microseconds"), TEXT("µs"), TEXT("µs"));
	case EGameplayInteropUnitsOfMeasurement::Milliseconds:
		return FUnitOfMeasurementInfo(EGameplayInteropUnitsOfMeasurementType::Time, TEXT("Milliseconds"), TEXT("ms"), TEXT("ms"));
	case EGameplayInteropUnitsOfMeasurement::Seconds:
		return FUnitOfMeasurementInfo(EGameplayInteropUnitsOfMeasurementType::Time, TEXT("Seconds"), TEXT("s"), TEXT("s"));
	case EGameplayInteropUnitsOfMeasurement::Minutes:
		return FUnitOfMeasurementInfo(EGameplayInteropUnitsOfMeasurementType::Time, TEXT("Minutes"), TEXT("min"), TEXT("min"));
	case EGameplayInteropUnitsOfMeasurement::Hours:
		return FUnitOfMeasurementInfo(EGameplayInteropUnitsOfMeasurementType::Time, TEXT("Hours"), TEXT("h"), TEXT("h"));
	case EGameplayInteropUnitsOfMeasurement::Days:
		return FUnitOfMeasurementInfo(EGameplayInteropUnitsOfMeasurementType::Time, TEXT("Days"), TEXT("d"), TEXT("d"));
	case EGameplayInteropUnitsOfMeasurement::Months:
		return FUnitOfMeasurementInfo(EGameplayInteropUnitsOfMeasurementType::Time, TEXT("Months"), TEXT("mo"), TEXT("mo"));
	case EGameplayInteropUnitsOfMeasurement::Years:
		return FUnitOfMeasurementInfo(EGameplayInteropUnitsOfMeasurementType::Time, TEXT("Years"), TEXT("yr"), TEXT("yr"));
	default:
		return FUnitOfMeasurementInfo();
	}
}

TArray<TEnumAsByte<EGameplayInteropUnitsOfMeasurement>> UGameplayInteropGeneralFunctionLibrary::GetUnitsOfMeasurementForType(TEnumAsByte<EGameplayInteropUnitsOfMeasurementType> Type)
{
	TArray<TEnumAsByte<EGameplayInteropUnitsOfMeasurement>> ResultUnits;

	switch (Type)
	{
	default:
	case EGameplayInteropUnitsOfMeasurementType::Other:
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::Unspecified);
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::Percentage);
		break;
	case EGameplayInteropUnitsOfMeasurementType::Time:
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::Nanoseconds);
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::Microseconds);
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::Milliseconds);
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::Seconds);
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::Minutes);
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::Hours);
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::Days);
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::Months);
		ResultUnits.Add(EGameplayInteropUnitsOfMeasurement::Years);
		break;
	}

	return ResultUnits;
}

FBooleanTypeInfo UGameplayInteropGeneralFunctionLibrary::GetInfoForBooleanType(TEnumAsByte<EGameplayInteropBooleanType> Type)
{
	switch (Type)
	{
	case EGameplayInteropBooleanType::TrueFalse:
		return FBooleanTypeInfo(TEXT("True"), TEXT("False"));
	case EGameplayInteropBooleanType::OnOff:
		return FBooleanTypeInfo(TEXT("On"), TEXT("Off"));
	case EGameplayInteropBooleanType::YesNo:
		return FBooleanTypeInfo(TEXT("Yes"), TEXT("No"));
	case EGameplayInteropBooleanType::OneZero:
		return FBooleanTypeInfo(TEXT("1"), TEXT("0"));
	case EGameplayInteropBooleanType::PositiveNegative:
		return FBooleanTypeInfo(TEXT("Positive"), TEXT("Negative"));
	default:
		return FBooleanTypeInfo();
	}
}

AGameplayInteropManager* UGameplayInteropGeneralFunctionLibrary::GetGameplayInteropManager(UObject* WorldContextObject)
{
	return Cast<AGameplayInteropManager>(UGameplayStatics::GetActorOfClass(WorldContextObject, AGameplayInteropManager::StaticClass()));
}

AGameplayInteropPlayerHandle* UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(AActor* Target, FString& OutMessage)
{
	UWorld* World = Target ? Target->GetWorld() : nullptr;
	if (!IsValid(World))
	{
		OutMessage = TEXT("World not initialized yet!");
		return nullptr;
	}

	const APlayerController* PlayerController = World->GetFirstPlayerController();
	if (!IsValid(PlayerController))
	{
		OutMessage = TEXT("No Player Controller found!");
		return nullptr;
	}

	const APlayerState* PlayerState = PlayerController->GetPlayerState<APlayerState>();
	if (!IsValid(PlayerState))
	{
		OutMessage = TEXT("No Player State found!");
		return nullptr;
	}

	TArray<AActor*> PlayerHandleActors;
	UGameplayStatics::GetAllActorsOfClass(World, AGameplayInteropPlayerHandle::StaticClass(), PlayerHandleActors);

	for (AActor* HandleActor : PlayerHandleActors)
	{
		AGameplayInteropPlayerHandle* Handle = Cast<AGameplayInteropPlayerHandle>(HandleActor);
		if (IsValid(Handle) && Handle->PlayerID == PlayerState->GetPlayerId())
		{
			return Handle;
		}
	}

	OutMessage = TEXT("No Player Handle found!");
	return nullptr;
}