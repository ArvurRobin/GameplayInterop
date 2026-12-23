//	Copyright © 2027 Robin Hasenbach
//	SPDX-License-Identifier: Apache-2.0
//
//=============================================================================
//	PLUGIN:		GameplayInterop
//	MODULE:		GameplayInterop
//	FILE:		GameplayInteropFunctionLibrary.cpp
//
//	DESCRIPTION:
//	Implements shared GameplayInterop functionality for Actor
//	communication, interaction, and interoperability.
//=============================================================================

#include "GameplayInteropSystem/GameplayInteropFunctionLibrary.h"
#include "GameplayInteropSystem/GameplayInteropComponent.h"
#include "GameplayInteropGeneralFunctionLibrary.h"
#include "GameplayInteropPlayerHandle.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/PlayerState.h"
#include "Kismet/GameplayStatics.h"

bool UGameplayInteropFunctionLibrary::HasGameplayInteropComponent(const AActor* Actor)
{
	if (!IsValid(Actor))
	{
		return false;
	}

	return IsValid(Actor->GetComponentByClass<UGameplayInteropComponent>());
}

UGameplayInteropComponent* UGameplayInteropFunctionLibrary::GetGameplayInteropComponent(const AActor* Actor)
{
	if (!IsValid(Actor))
	{
		return nullptr;
	}

	return Actor->FindComponentByClass<UGameplayInteropComponent>();
}

bool UGameplayInteropFunctionLibrary::GetCommonActionName(const EGameplayInteropCommonActions Command, FName& Name)
{
	switch (Command)
	{
	case EGameplayInteropCommonActions::PrimaryInteraction: Name = TEXT("PrimaryInteraction"); return true;
	case EGameplayInteropCommonActions::StopPrimaryInteraction: Name = TEXT("StopPrimaryInteraction"); return true;
	case EGameplayInteropCommonActions::SecondaryInteraction: Name = TEXT("SecondaryInteraction"); return true;
	case EGameplayInteropCommonActions::StopSecondaryInteraction: Name = TEXT("StopSecondaryInteraction"); return true;
	case EGameplayInteropCommonActions::SpecialInteraction: Name = TEXT("SpecialInteraction"); return true;
	case EGameplayInteropCommonActions::StopSpecialInteraction: Name = TEXT("StopSpecialInteraction"); return true;
	case EGameplayInteropCommonActions::Reload: Name = TEXT("Reload"); return true;
	case EGameplayInteropCommonActions::CancelReload: Name = TEXT("CancelReload"); return true;
	case EGameplayInteropCommonActions::Charge: Name = TEXT("Charge"); return true;
	case EGameplayInteropCommonActions::StopCharging: Name = TEXT("StopCharging"); return true;
	case EGameplayInteropCommonActions::Pickup: Name = TEXT("Pickup"); return true;
	case EGameplayInteropCommonActions::Grab: Name = TEXT("Grab"); return true;
	case EGameplayInteropCommonActions::LetGo: Name = TEXT("LetGo"); return true;
	case EGameplayInteropCommonActions::Attach: Name = TEXT("Attach"); return true;
	case EGameplayInteropCommonActions::Detach: Name = TEXT("Detach"); return true;
	case EGameplayInteropCommonActions::Consume: Name = TEXT("Consume"); return true;
	case EGameplayInteropCommonActions::Equip: Name = TEXT("Equip"); return true;
	case EGameplayInteropCommonActions::Store: Name = TEXT("Store"); return true;
	case EGameplayInteropCommonActions::Up: Name = TEXT("Up"); return true;
	case EGameplayInteropCommonActions::Down: Name = TEXT("Down"); return true;
	case EGameplayInteropCommonActions::Left: Name = TEXT("Left"); return true;
	case EGameplayInteropCommonActions::Right: Name = TEXT("Right"); return true;
	case EGameplayInteropCommonActions::RotateClockwise: Name = TEXT("RotateClockwise"); return true;
	case EGameplayInteropCommonActions::RotateCounterclockwise: Name = TEXT("RotateCounterclockwise"); return true;
	case EGameplayInteropCommonActions::Mount: Name = TEXT("Mount"); return true;
	case EGameplayInteropCommonActions::Dismount: Name = TEXT("Dismount"); return true;
	case EGameplayInteropCommonActions::Enter: Name = TEXT("Enter"); return true;
	case EGameplayInteropCommonActions::Exit: Name = TEXT("Exit"); return true;
	case EGameplayInteropCommonActions::StopFollow: Name = TEXT("StopFollow"); return true;
	case EGameplayInteropCommonActions::Enable: Name = TEXT("Enable"); return true;
	case EGameplayInteropCommonActions::Disable: Name = TEXT("Disable"); return true;
	case EGameplayInteropCommonActions::Toggle: Name = TEXT("Toggle"); return true;
	case EGameplayInteropCommonActions::Activate: Name = TEXT("Activate"); return true;
	case EGameplayInteropCommonActions::Deactivate: Name = TEXT("Deactivate"); return true;
	case EGameplayInteropCommonActions::ToggleActive: Name = TEXT("ToggleActive"); return true;
	case EGameplayInteropCommonActions::Start: Name = TEXT("Start"); return true;
	case EGameplayInteropCommonActions::Stop: Name = TEXT("Stop"); return true;
	case EGameplayInteropCommonActions::Pause: Name = TEXT("Pause"); return true;
	case EGameplayInteropCommonActions::Resume: Name = TEXT("Resume"); return true;
	case EGameplayInteropCommonActions::Reset: Name = TEXT("Reset"); return true;
	case EGameplayInteropCommonActions::Destroy: Name = TEXT("Destroy"); return true;
	case EGameplayInteropCommonActions::Kill: Name = TEXT("Kill"); return true;
	case EGameplayInteropCommonActions::Revive: Name = TEXT("Revive"); return true;
	case EGameplayInteropCommonActions::Open: Name = TEXT("Open"); return true;
	case EGameplayInteropCommonActions::Close: Name = TEXT("Close"); return true;
	case EGameplayInteropCommonActions::Lock: Name = TEXT("Lock"); return true;
	case EGameplayInteropCommonActions::Unlock: Name = TEXT("Unlock"); return true;
	case EGameplayInteropCommonActions::Damage: Name = TEXT("Damage"); return true;
	case EGameplayInteropCommonActions::Heal: Name = TEXT("Heal"); return true;
	case EGameplayInteropCommonActions::Repair: Name = TEXT("Repair"); return true;
	case EGameplayInteropCommonActions::SetHoldingStyle: Name = TEXT("SetHoldingStyle"); return true;
	case EGameplayInteropCommonActions::SetTargetLocation: Name = TEXT("SetTargetLocation"); return true;
	case EGameplayInteropCommonActions::SetOriginLocation: Name = TEXT("SetOriginLocation"); return true;
	case EGameplayInteropCommonActions::DropAt: Name = TEXT("DropAt"); return true;
	case EGameplayInteropCommonActions::PickedUpBy: Name = TEXT("PickedUpBy"); return true;
	case EGameplayInteropCommonActions::TransferTo: Name = TEXT("TransferTo"); return true;
	case EGameplayInteropCommonActions::StartFollow: Name = TEXT("StartFollow"); return true;
	default:
		Name = NAME_None;
		return false;
	}
}

bool UGameplayInteropFunctionLibrary::GetCommonActionFromName(const FName CommandName, EGameplayInteropCommonActions& Command)
{
	Command = EGameplayInteropCommonActions::MAX;
	if (CommandName.IsNone()) { return false; }
	if (CommandName == TEXT("PrimaryInteraction")) { Command = EGameplayInteropCommonActions::PrimaryInteraction; return true; }
	if (CommandName == TEXT("StopPrimaryInteraction")) { Command = EGameplayInteropCommonActions::StopPrimaryInteraction; return true; }
	if (CommandName == TEXT("SecondaryInteraction")) { Command = EGameplayInteropCommonActions::SecondaryInteraction; return true; }
	if (CommandName == TEXT("StopSecondaryInteraction")) { Command = EGameplayInteropCommonActions::StopSecondaryInteraction; return true; }
	if (CommandName == TEXT("SpecialInteraction")) { Command = EGameplayInteropCommonActions::SpecialInteraction; return true; }
	if (CommandName == TEXT("StopSpecialInteraction")) { Command = EGameplayInteropCommonActions::StopSpecialInteraction; return true; }
	if (CommandName == TEXT("Reload")) { Command = EGameplayInteropCommonActions::Reload; return true; }
	if (CommandName == TEXT("CancelReload")) { Command = EGameplayInteropCommonActions::CancelReload; return true; }
	if (CommandName == TEXT("Charge")) { Command = EGameplayInteropCommonActions::Charge; return true; }
	if (CommandName == TEXT("StopCharging")) { Command = EGameplayInteropCommonActions::StopCharging; return true; }
	if (CommandName == TEXT("Pickup")) { Command = EGameplayInteropCommonActions::Pickup; return true; }
	if (CommandName == TEXT("Grab")) { Command = EGameplayInteropCommonActions::Grab; return true; }
	if (CommandName == TEXT("LetGo")) { Command = EGameplayInteropCommonActions::LetGo; return true; }
	if (CommandName == TEXT("Attach")) { Command = EGameplayInteropCommonActions::Attach; return true; }
	if (CommandName == TEXT("Detach")) { Command = EGameplayInteropCommonActions::Detach; return true; }
	if (CommandName == TEXT("Consume")) { Command = EGameplayInteropCommonActions::Consume; return true; }
	if (CommandName == TEXT("Equip")) { Command = EGameplayInteropCommonActions::Equip; return true; }
	if (CommandName == TEXT("Store")) { Command = EGameplayInteropCommonActions::Store; return true; }
	if (CommandName == TEXT("Enable")) { Command = EGameplayInteropCommonActions::Enable; return true; }
	if (CommandName == TEXT("Disable")) { Command = EGameplayInteropCommonActions::Disable; return true; }
	if (CommandName == TEXT("Toggle")) { Command = EGameplayInteropCommonActions::Toggle; return true; }
	if (CommandName == TEXT("Activate")) { Command = EGameplayInteropCommonActions::Activate; return true; }
	if (CommandName == TEXT("Deactivate")) { Command = EGameplayInteropCommonActions::Deactivate; return true; }
	if (CommandName == TEXT("Open")) { Command = EGameplayInteropCommonActions::Open; return true; }
	if (CommandName == TEXT("Close")) { Command = EGameplayInteropCommonActions::Close; return true; }
	if (CommandName == TEXT("Lock")) { Command = EGameplayInteropCommonActions::Lock; return true; }
	if (CommandName == TEXT("Unlock")) { Command = EGameplayInteropCommonActions::Unlock; return true; }
	if (CommandName == TEXT("Damage")) { Command = EGameplayInteropCommonActions::Damage; return true; }
	if (CommandName == TEXT("Heal")) { Command = EGameplayInteropCommonActions::Heal; return true; }
	if (CommandName == TEXT("Repair")) { Command = EGameplayInteropCommonActions::Repair; return true; }
	if (CommandName == TEXT("SetHoldingStyle")) { Command = EGameplayInteropCommonActions::SetHoldingStyle; return true; }
	if (CommandName == TEXT("SetTargetLocation")) { Command = EGameplayInteropCommonActions::SetTargetLocation; return true; }
	if (CommandName == TEXT("SetOriginLocation")) { Command = EGameplayInteropCommonActions::SetOriginLocation; return true; }
	if (CommandName == TEXT("DropAt")) { Command = EGameplayInteropCommonActions::DropAt; return true; }
	if (CommandName == TEXT("PickedUpBy")) { Command = EGameplayInteropCommonActions::PickedUpBy; return true; }
	if (CommandName == TEXT("TransferTo")) { Command = EGameplayInteropCommonActions::TransferTo; return true; }
	if (CommandName == TEXT("StartFollow")) { Command = EGameplayInteropCommonActions::StartFollow; return true; }
	return false;
}

bool UGameplayInteropFunctionLibrary::SendAction(AActor* Target, AActor* ActionSource, FName ActionName, const FPropertiesCollection& Payload, bool bReliable, FString& Message)
{
	if (!IsValid(Target))
	{
		Message = TEXT("Invalid Target");
		return false;
	}

	if (!IsValid(ActionSource))
	{
		Message = TEXT("Invalid ActionSource");
		return false;
	}

	if (ActionName.IsNone())
	{
		Message = TEXT("Invalid Name");
		return false;
	}

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);

	if (IsValid(Handle))
	{
		if (bReliable)
		{
			Handle->SendActionReliable(Target, ActionSource, ActionName, Payload);
		}
		else
		{
			Handle->SendActionUnreliable(Target, ActionSource, ActionName, Payload);
		}

		Message = TEXT("Call successful!");
		return true;
	}
	else
	{
		UGameplayInteropComponent* GameplayInteropComponent = GetGameplayInteropComponent(Target);

		if (!IsValid(GameplayInteropComponent))
		{
			Message = HandleError;
			return false;
		}

		GameplayInteropComponent->SendAction(ActionSource, ActionName, Payload);
		Message = TEXT("Call successful! (But no Player Handle found...)");
		return true;
	}
}

bool UGameplayInteropFunctionLibrary::SendCommonAction(AActor* Target, AActor* ActionSource, EGameplayInteropCommonActions Action, const FPropertiesCollection& Payload, bool bReliable, FString& Message)
{
	if (!IsValid(Target))
	{
		Message = TEXT("Invalid Target");
		return false;
	}

	if (!IsValid(ActionSource))
	{
		Message = TEXT("Invalid ActionSource");
		return false;
	}

	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);

	if (IsValid(Handle))
	{
		if (bReliable)
		{
			Handle->SendCommonActionReliable(Target, ActionSource, Action, Payload);
		}
		else
		{
			Handle->SendCommonActionUnreliable(Target, ActionSource, Action, Payload);
		}

		Message = TEXT("Call successful!");
		return true;
	}
	else
	{
		UGameplayInteropComponent* GameplayInteropComponent = GetGameplayInteropComponent(Target);

		if (!IsValid(GameplayInteropComponent))
		{
			Message = HandleError;
			return false;
		}

		GameplayInteropComponent->SendCommonAction(ActionSource, Action, Payload);
		Message = TEXT("Call successful! (But no Player Handle found...)");
		return true;
	}
}

FPropertiesCollection UGameplayInteropFunctionLibrary::MakeCommonActionPayload_Damage(double Amount)
{
	FPropertiesCollection OutCollection = FPropertiesCollection();
	OutCollection.Floats.Add(FProperty_Float(FName("Amount"), Amount));

	return OutCollection;
}

void UGameplayInteropFunctionLibrary::BreakCommonActionPayload_Damage(const FPropertiesCollection& Payload, bool& Success, double& Amount)
{
	Success = false;
	Amount = 0.0;

	const FProperty_Float* Property = Payload.Floats.FindByPredicate
	(
		[](const FProperty_Float& Entry)
		{
			return Entry.Name == FName("Amount") && !Entry.IsArray;
		}
	);

	if (!Property || Property->Values.IsEmpty())
	{
		Success = false;
		return;
	}

	Amount = Property->Values[0];
	Success = true;
}

FPropertiesCollection UGameplayInteropFunctionLibrary::MakeCommonActionPayload_Heal(double Amount)
{
	FPropertiesCollection OutCollection = FPropertiesCollection();
	OutCollection.Floats.Add(FProperty_Float(FName("Amount"), Amount));

	return OutCollection;
}

void UGameplayInteropFunctionLibrary::BreakCommonActionPayload_Heal(const FPropertiesCollection& Payload, bool& Success, double& Amount)
{
	Success = false;
	Amount = 0.0;

	const FProperty_Float* Property = Payload.Floats.FindByPredicate
	(
		[](const FProperty_Float& Entry)
		{
			return Entry.Name == FName("Amount") && !Entry.IsArray;
		}
	);

	if (!Property || Property->Values.IsEmpty())
	{
		Success = false;
		return;
	}

	Amount = Property->Values[0];
	Success = true;
}

FPropertiesCollection UGameplayInteropFunctionLibrary::MakeCommonActionPayload_Repair(double Amount)
{
	FPropertiesCollection OutCollection = FPropertiesCollection();
	OutCollection.Floats.Add(FProperty_Float(FName("Amount"), Amount));

	return OutCollection;
}

void UGameplayInteropFunctionLibrary::BreakCommonActionPayload_Repair(const FPropertiesCollection& Payload, bool& Success, double& Amount)
{
	Success = false;
	Amount = 0.0;

	const FProperty_Float* Property = Payload.Floats.FindByPredicate
	(
		[](const FProperty_Float& Entry)
		{
			return Entry.Name == FName("Amount") && !Entry.IsArray;
		}
	);

	if (!Property || Property->Values.IsEmpty())
	{
		Success = false;
		return;
	}

	Amount = Property->Values[0];
	Success = true;
}

FPropertiesCollection UGameplayInteropFunctionLibrary::MakeCommonActionPayload_SetHoldingStyle(const FString& HoldingStyle)
{
	FPropertiesCollection OutCollection = FPropertiesCollection();
	OutCollection.Strings.Add(FProperty_String(FName("HoldingStyle"), HoldingStyle));

	return OutCollection;
}

void UGameplayInteropFunctionLibrary::BreakCommonActionPayload_SetHoldingStyle(const FPropertiesCollection& Payload, bool& Success, FString& HoldingStyle)
{
	Success = false;
	HoldingStyle = FString();

	const FProperty_String* Property = Payload.Strings.FindByPredicate
	(
		[](const FProperty_String& Entry)
		{
			return Entry.Name == FName("HoldingStyle") && !Entry.IsArray;
		}
	);

	if (!Property || Property->Values.IsEmpty())
	{
		Success = false;
		return;
	}

	HoldingStyle = Property->Values[0];
	Success = true;
}

FPropertiesCollection UGameplayInteropFunctionLibrary::MakeCommonActionPayload_SetTargetLocation(const FVector& Location)
{
	FPropertiesCollection OutCollection = FPropertiesCollection();
	OutCollection.Vectors.Add(FProperty_Vector(FName("Location"), Location));

	return OutCollection;
}

void UGameplayInteropFunctionLibrary::BreakCommonActionPayload_SetTargetLocation(const FPropertiesCollection& Payload, bool& Success, FVector& Location)
{
	Success = false;
	Location = FVector::ZeroVector;

	const FProperty_Vector* Property = Payload.Vectors.FindByPredicate
	(
		[](const FProperty_Vector& Entry)
		{
			return Entry.Name == FName("Location") && !Entry.IsArray;
		}
	);

	if (!Property || Property->Values.IsEmpty())
	{
		Success = false;
		return;
	}

	Location = Property->Values[0];
	Success = true;
}

FPropertiesCollection UGameplayInteropFunctionLibrary::MakeCommonActionPayload_SetOriginLocation(const FVector& Location)
{
	FPropertiesCollection OutCollection = FPropertiesCollection();
	OutCollection.Vectors.Add(FProperty_Vector(FName("Location"), Location));

	return OutCollection;
}

void UGameplayInteropFunctionLibrary::BreakCommonActionPayload_SetOriginLocation(const FPropertiesCollection& Payload, bool& Success, FVector& Location)
{
	Success = false;
	Location = FVector::ZeroVector;

	const FProperty_Vector* Property = Payload.Vectors.FindByPredicate
	(
		[](const FProperty_Vector& Entry)
		{
			return Entry.Name == FName("Location") && !Entry.IsArray;
		}
	);

	if (!Property || Property->Values.IsEmpty())
	{
		Success = false;
		return;
	}

	Location = Property->Values[0];
	Success = true;
}

FPropertiesCollection UGameplayInteropFunctionLibrary::MakeCommonActionPayload_DropAt(const FVector& Location, const FRotator& Rotation)
{
	FPropertiesCollection OutCollection = FPropertiesCollection();
	OutCollection.Vectors.Add(FProperty_Vector(FName("Location"), Location));
	OutCollection.Rotators.Add(FProperty_Rotator(FName("Rotation"), Rotation));

	return OutCollection;
}

void UGameplayInteropFunctionLibrary::BreakCommonActionPayload_DropAt(const FPropertiesCollection& Payload, bool& Success, FVector& Location, FRotator& Rotation)
{
	Success = false;
	Location = FVector::ZeroVector;
	Rotation = FRotator::ZeroRotator;

	const FProperty_Vector* LocationProperty = Payload.Vectors.FindByPredicate
	(
		[](const FProperty_Vector& Entry)
		{
			return Entry.Name == FName("Location") && !Entry.IsArray;
		}
	);

	const FProperty_Rotator* RotationProperty = Payload.Rotators.FindByPredicate
	(
		[](const FProperty_Rotator& Entry)
		{
			return Entry.Name == FName("Rotation") && !Entry.IsArray;
		}
	);

	if (!LocationProperty || LocationProperty->Values.IsEmpty() || !RotationProperty || RotationProperty->Values.IsEmpty())
	{
		return;
	}

	Location = LocationProperty->Values[0];
	Rotation = RotationProperty->Values[0];
	Success = true;
}

FPropertiesCollection UGameplayInteropFunctionLibrary::MakeCommonActionPayload_PickedUpBy(AActor* Actor)
{
	FPropertiesCollection OutCollection = FPropertiesCollection();
	OutCollection.ActorObjectReferences.Add(FProperty_ActorObjectReference(FName("Actor"), Actor));

	return OutCollection;
}

void UGameplayInteropFunctionLibrary::BreakCommonActionPayload_PickedUpBy(const FPropertiesCollection& Payload, bool& Success, AActor*& Actor)
{
	Success = false;
	Actor = nullptr;

	const FProperty_ActorObjectReference* Property = Payload.ActorObjectReferences.FindByPredicate
	(
		[](const FProperty_ActorObjectReference& Entry)
		{
			return Entry.Name == FName("Actor") && !Entry.IsArray;
		}
	);

	if (!Property || Property->Values.IsEmpty())
	{
		return;
	}

	Actor = Property->Values[0];
	Success = true;
}

FPropertiesCollection UGameplayInteropFunctionLibrary::MakeCommonActionPayload_TransferTo(AActor* Actor)
{
	FPropertiesCollection OutCollection = FPropertiesCollection();
	OutCollection.ActorObjectReferences.Add(FProperty_ActorObjectReference(FName("Actor"), Actor));

	return OutCollection;
}

void UGameplayInteropFunctionLibrary::BreakCommonActionPayload_TransferTo(const FPropertiesCollection& Payload, bool& Success, AActor*& Actor)
{
	Success = false;
	Actor = nullptr;

	const FProperty_ActorObjectReference* Property = Payload.ActorObjectReferences.FindByPredicate
	(
		[](const FProperty_ActorObjectReference& Entry)
		{
			return Entry.Name == FName("Actor") && !Entry.IsArray;
		}
	);

	if (!Property || Property->Values.IsEmpty())
	{
		return;
	}

	Actor = Property->Values[0];
	Success = true;
}

FPropertiesCollection UGameplayInteropFunctionLibrary::MakeCommonActionPayload_StartFollow(AActor* Actor)
{
	FPropertiesCollection OutCollection = FPropertiesCollection();
	OutCollection.ActorObjectReferences.Add(FProperty_ActorObjectReference(FName("Actor"), Actor));

	return OutCollection;
}

void UGameplayInteropFunctionLibrary::BreakCommonActionPayload_StartFollow(const FPropertiesCollection& Payload, bool& Success, AActor*& Actor)
{
	Success = false;
	Actor = nullptr;

	const FProperty_ActorObjectReference* Property = Payload.ActorObjectReferences.FindByPredicate
	(
		[](const FProperty_ActorObjectReference& Entry)
		{
			return Entry.Name == FName("Actor") && !Entry.IsArray;
		}
	);

	if (!Property || Property->Values.IsEmpty())
	{
		return;
	}

	Actor = Property->Values[0];
	Success = true;
}

#pragma region Payload

// Bool
FPropertiesCollection& UGameplayInteropFunctionLibrary::AddPayloadBool(FPropertiesCollection& Payload, FName Name, bool Value)
{
	const int32 Index = Payload.Bools.IndexOfByPredicate
	(
		[Name](const FProperty_Bool& Entry)
		{
			return Entry.Name == Name;
		}
	);

	if (Index == INDEX_NONE)
	{
		Payload.Bools.Add(FProperty_Bool(Name, Value));
		return Payload;
	}

	if (Payload.Bools[Index].IsArray)
	{
		Payload.Bools.RemoveAt(Index);
		Payload.Bools.Add(FProperty_Bool(Name, Value));
		return Payload;
	}

	if (Payload.Bools[Index].Values.IsEmpty())
	{
		Payload.Bools[Index].Values.Add(Value);
	}
	else
	{
		Payload.Bools[Index].Values[0] = Value;
	}

	return Payload;
}

FPropertiesCollection& UGameplayInteropFunctionLibrary::AddPayloadBoolArray(FPropertiesCollection& Payload, FName Name, TArray<bool> Values)
{
	const int32 Index = Payload.Bools.IndexOfByPredicate
	(
		[Name](const FProperty_Bool& Entry)
		{
			return Entry.Name == Name;
		}
	);

	if (Index == INDEX_NONE)
	{
		Payload.Bools.Add(FProperty_Bool(Name, Values));
		return Payload;
	}

	if (!Payload.Bools[Index].IsArray)
	{
		Payload.Bools.RemoveAt(Index);
		Payload.Bools.Add(FProperty_Bool(Name, Values));
		return Payload;
	}

	Payload.Bools[Index].Values = Values;

	return Payload;
}

void UGameplayInteropFunctionLibrary::GetPayloadBool(const FPropertiesCollection& Payload, FName Name, bool& Found, bool& Value)
{
	Found = false;
	Value = false;

	const FProperty_Bool* Property = Payload.Bools.FindByPredicate
	(
		[Name](const FProperty_Bool& Entry)
		{
			return Entry.Name == Name && !Entry.IsArray;
		}
	);

	if (!Property || Property->Values.IsEmpty())
	{
		return;
	}

	Value = Property->Values[0];
	Found = true;
}

void UGameplayInteropFunctionLibrary::GetPayloadBoolArray(const FPropertiesCollection& Payload, FName Name, bool& Found, TArray<bool>& Values)
{
	Found = false;
	Values.Empty();

	const FProperty_Bool* Property = Payload.Bools.FindByPredicate
	(
		[Name](const FProperty_Bool& Entry)
		{
			return Entry.Name == Name && Entry.IsArray;
		}
	);

	if (!Property)
	{
		return;
	}

	Values = Property->Values;
	Found = true;
}


// Byte
FPropertiesCollection& UGameplayInteropFunctionLibrary::AddPayloadByte(FPropertiesCollection& Payload, FName Name, uint8 Value)
{
	const int32 Index = Payload.Bytes.IndexOfByPredicate
	(
		[Name](const FProperty_Byte& Entry)
		{
			return Entry.Name == Name;
		}
	);

	if (Index == INDEX_NONE)
	{
		Payload.Bytes.Add(FProperty_Byte(Name, Value));
		return Payload;
	}

	if (Payload.Bytes[Index].IsArray)
	{
		Payload.Bytes.RemoveAt(Index);
		Payload.Bytes.Add(FProperty_Byte(Name, Value));
		return Payload;
	}

	if (Payload.Bytes[Index].Values.IsEmpty())
	{
		Payload.Bytes[Index].Values.Add(Value);
	}
	else
	{
		Payload.Bytes[Index].Values[0] = Value;
	}

	return Payload;
}

FPropertiesCollection& UGameplayInteropFunctionLibrary::AddPayloadByteArray(FPropertiesCollection& Payload, FName Name, const TArray<uint8>& Values)
{
	const int32 Index = Payload.Bytes.IndexOfByPredicate
	(
		[Name](const FProperty_Byte& Entry)
		{
			return Entry.Name == Name;
		}
	);

	if (Index == INDEX_NONE)
	{
		Payload.Bytes.Add(FProperty_Byte(Name, Values));
		return Payload;
	}

	if (!Payload.Bytes[Index].IsArray)
	{
		Payload.Bytes.RemoveAt(Index);
		Payload.Bytes.Add(FProperty_Byte(Name, Values));
		return Payload;
	}

	Payload.Bytes[Index].Values = Values;

	return Payload;
}

void UGameplayInteropFunctionLibrary::GetPayloadByte(const FPropertiesCollection& Payload, FName Name, bool& Found, uint8& Value)
{
	Found = false;
	Value = 0;

	const FProperty_Byte* Property = Payload.Bytes.FindByPredicate
	(
		[Name](const FProperty_Byte& Entry)
		{
			return Entry.Name == Name && !Entry.IsArray;
		}
	);

	if (!Property || Property->Values.IsEmpty())
	{
		return;
	}

	Value = Property->Values[0];
	Found = true;
}

void UGameplayInteropFunctionLibrary::GetPayloadByteArray(const FPropertiesCollection& Payload, FName Name, bool& Found, TArray<uint8>& Values)
{
	Found = false;
	Values.Empty();

	const FProperty_Byte* Property = Payload.Bytes.FindByPredicate
	(
		[Name](const FProperty_Byte& Entry)
		{
			return Entry.Name == Name && Entry.IsArray;
		}
	);

	if (!Property)
	{
		return;
	}

	Values = Property->Values;
	Found = true;
}


// Integer
FPropertiesCollection& UGameplayInteropFunctionLibrary::AddPayloadInteger(FPropertiesCollection& Payload, FName Name, int32 Value)
{
	const int32 Index = Payload.Integers.IndexOfByPredicate
	(
		[Name](const FProperty_Integer& Entry)
		{
			return Entry.Name == Name;
		}
	);

	if (Index == INDEX_NONE)
	{
		Payload.Integers.Add(FProperty_Integer(Name, Value));
		return Payload;
	}

	if (Payload.Integers[Index].IsArray)
	{
		Payload.Integers.RemoveAt(Index);
		Payload.Integers.Add(FProperty_Integer(Name, Value));
		return Payload;
	}

	if (Payload.Integers[Index].Values.IsEmpty())
	{
		Payload.Integers[Index].Values.Add(Value);
	}
	else
	{
		Payload.Integers[Index].Values[0] = Value;
	}

	return Payload;
}

FPropertiesCollection& UGameplayInteropFunctionLibrary::AddPayloadIntegerArray(FPropertiesCollection& Payload, FName Name, const TArray<int32>& Values)
{
	const int32 Index = Payload.Integers.IndexOfByPredicate
	(
		[Name](const FProperty_Integer& Entry)
		{
			return Entry.Name == Name;
		}
	);

	if (Index == INDEX_NONE)
	{
		Payload.Integers.Add(FProperty_Integer(Name, Values));
		return Payload;
	}

	if (!Payload.Integers[Index].IsArray)
	{
		Payload.Integers.RemoveAt(Index);
		Payload.Integers.Add(FProperty_Integer(Name, Values));
		return Payload;
	}

	Payload.Integers[Index].Values = Values;

	return Payload;
}

void UGameplayInteropFunctionLibrary::GetPayloadInteger(const FPropertiesCollection& Payload, FName Name, bool& Found, int32& Value)
{
	Found = false;
	Value = 0;

	const FProperty_Integer* Property = Payload.Integers.FindByPredicate
	(
		[Name](const FProperty_Integer& Entry)
		{
			return Entry.Name == Name && !Entry.IsArray;
		}
	);

	if (!Property || Property->Values.IsEmpty())
	{
		return;
	}

	Value = Property->Values[0];
	Found = true;
}

void UGameplayInteropFunctionLibrary::GetPayloadIntegerArray(const FPropertiesCollection& Payload, FName Name, bool& Found, TArray<int32>& Values)
{
	Found = false;
	Values.Empty();

	const FProperty_Integer* Property = Payload.Integers.FindByPredicate
	(
		[Name](const FProperty_Integer& Entry)
		{
			return Entry.Name == Name && Entry.IsArray;
		}
	);

	if (!Property)
	{
		return;
	}

	Values = Property->Values;
	Found = true;
}


// Integer64
FPropertiesCollection& UGameplayInteropFunctionLibrary::AddPayloadInteger64(FPropertiesCollection& Payload, FName Name, int64 Value)
{
	const int32 Index = Payload.Integer64s.IndexOfByPredicate
	(
		[Name](const FProperty_Integer64& Entry)
		{
			return Entry.Name == Name;
		}
	);

	if (Index == INDEX_NONE)
	{
		Payload.Integer64s.Add(FProperty_Integer64(Name, Value));
		return Payload;
	}

	if (Payload.Integer64s[Index].IsArray)
	{
		Payload.Integer64s.RemoveAt(Index);
		Payload.Integer64s.Add(FProperty_Integer64(Name, Value));
		return Payload;
	}

	if (Payload.Integer64s[Index].Values.IsEmpty())
	{
		Payload.Integer64s[Index].Values.Add(Value);
	}
	else
	{
		Payload.Integer64s[Index].Values[0] = Value;
	}

	return Payload;
}

FPropertiesCollection& UGameplayInteropFunctionLibrary::AddPayloadInteger64Array(FPropertiesCollection& Payload, FName Name, const TArray<int64>& Values)
{
	const int32 Index = Payload.Integer64s.IndexOfByPredicate
	(
		[Name](const FProperty_Integer64& Entry)
		{
			return Entry.Name == Name;
		}
	);

	if (Index == INDEX_NONE)
	{
		Payload.Integer64s.Add(FProperty_Integer64(Name, Values));
		return Payload;
	}

	if (!Payload.Integer64s[Index].IsArray)
	{
		Payload.Integer64s.RemoveAt(Index);
		Payload.Integer64s.Add(FProperty_Integer64(Name, Values));
		return Payload;
	}

	Payload.Integer64s[Index].Values = Values;

	return Payload;
}

void UGameplayInteropFunctionLibrary::GetPayloadInteger64(const FPropertiesCollection& Payload, FName Name, bool& Found, int64& Value)
{
	Found = false;
	Value = 0;

	const FProperty_Integer64* Property = Payload.Integer64s.FindByPredicate
	(
		[Name](const FProperty_Integer64& Entry)
		{
			return Entry.Name == Name && !Entry.IsArray;
		}
	);

	if (!Property || Property->Values.IsEmpty())
	{
		return;
	}

	Value = Property->Values[0];
	Found = true;
}

void UGameplayInteropFunctionLibrary::GetPayloadInteger64Array(const FPropertiesCollection& Payload, FName Name, bool& Found, TArray<int64>& Values)
{
	Found = false;
	Values.Empty();

	const FProperty_Integer64* Property = Payload.Integer64s.FindByPredicate
	(
		[Name](const FProperty_Integer64& Entry)
		{
			return Entry.Name == Name && Entry.IsArray;
		}
	);

	if (!Property)
	{
		return;
	}

	Values = Property->Values;
	Found = true;
}


// Float
FPropertiesCollection& UGameplayInteropFunctionLibrary::AddPayloadFloat(FPropertiesCollection& Payload, FName Name, double Value)
{
	const int32 Index = Payload.Floats.IndexOfByPredicate
	(
		[Name](const FProperty_Float& Entry)
		{
			return Entry.Name == Name;
		}
	);

	if (Index == INDEX_NONE)
	{
		Payload.Floats.Add(FProperty_Float(Name, Value));
		return Payload;
	}

	if (Payload.Floats[Index].IsArray)
	{
		Payload.Floats.RemoveAt(Index);
		Payload.Floats.Add(FProperty_Float(Name, Value));
		return Payload;
	}

	if (Payload.Floats[Index].Values.IsEmpty())
	{
		Payload.Floats[Index].Values.Add(Value);
	}
	else
	{
		Payload.Floats[Index].Values[0] = Value;
	}

	return Payload;
}

FPropertiesCollection& UGameplayInteropFunctionLibrary::AddPayloadFloatArray(FPropertiesCollection& Payload, FName Name, const TArray<double>& Values)
{
	const int32 Index = Payload.Floats.IndexOfByPredicate
	(
		[Name](const FProperty_Float& Entry)
		{
			return Entry.Name == Name;
		}
	);

	if (Index == INDEX_NONE)
	{
		Payload.Floats.Add(FProperty_Float(Name, Values));
		return Payload;
	}

	if (!Payload.Floats[Index].IsArray)
	{
		Payload.Floats.RemoveAt(Index);
		Payload.Floats.Add(FProperty_Float(Name, Values));
		return Payload;
	}

	Payload.Floats[Index].Values = Values;

	return Payload;
}

void UGameplayInteropFunctionLibrary::GetPayloadFloat(const FPropertiesCollection& Payload, FName Name, bool& Found, double& Value)
{
	Found = false;
	Value = 0.0;

	const FProperty_Float* Property = Payload.Floats.FindByPredicate
	(
		[Name](const FProperty_Float& Entry)
		{
			return Entry.Name == Name && !Entry.IsArray;
		}
	);

	if (!Property || Property->Values.IsEmpty())
	{
		return;
	}

	Value = Property->Values[0];
	Found = true;
}

void UGameplayInteropFunctionLibrary::GetPayloadFloatArray(const FPropertiesCollection& Payload, FName Name, bool& Found, TArray<double>& Values)
{
	Found = false;
	Values.Empty();

	const FProperty_Float* Property = Payload.Floats.FindByPredicate
	(
		[Name](const FProperty_Float& Entry)
		{
			return Entry.Name == Name && Entry.IsArray;
		}
	);

	if (!Property)
	{
		return;
	}

	Values = Property->Values;
	Found = true;
}


// String
FPropertiesCollection& UGameplayInteropFunctionLibrary::AddPayloadString(FPropertiesCollection& Payload, FName Name, const FString& Value)
{
	const int32 Index = Payload.Strings.IndexOfByPredicate
	(
		[Name](const FProperty_String& Entry)
		{
			return Entry.Name == Name;
		}
	);

	if (Index == INDEX_NONE)
	{
		Payload.Strings.Add(FProperty_String(Name, Value));
		return Payload;
	}

	if (Payload.Strings[Index].IsArray)
	{
		Payload.Strings.RemoveAt(Index);
		Payload.Strings.Add(FProperty_String(Name, Value));
		return Payload;
	}

	if (Payload.Strings[Index].Values.IsEmpty())
	{
		Payload.Strings[Index].Values.Add(Value);
	}
	else
	{
		Payload.Strings[Index].Values[0] = Value;
	}

	return Payload;
}

FPropertiesCollection& UGameplayInteropFunctionLibrary::AddPayloadStringArray(FPropertiesCollection& Payload, FName Name, const TArray<FString>& Values)
{
	const int32 Index = Payload.Strings.IndexOfByPredicate
	(
		[Name](const FProperty_String& Entry)
		{
			return Entry.Name == Name;
		}
	);

	if (Index == INDEX_NONE)
	{
		Payload.Strings.Add(FProperty_String(Name, Values));
		return Payload;
	}

	if (!Payload.Strings[Index].IsArray)
	{
		Payload.Strings.RemoveAt(Index);
		Payload.Strings.Add(FProperty_String(Name, Values));
		return Payload;
	}

	Payload.Strings[Index].Values = Values;

	return Payload;
}

void UGameplayInteropFunctionLibrary::GetPayloadString(const FPropertiesCollection& Payload, FName Name, bool& Found, FString& Value)
{
	Found = false;
	Value.Empty();

	const FProperty_String* Property = Payload.Strings.FindByPredicate
	(
		[Name](const FProperty_String& Entry)
		{
			return Entry.Name == Name && !Entry.IsArray;
		}
	);

	if (!Property || Property->Values.IsEmpty())
	{
		return;
	}

	Value = Property->Values[0];
	Found = true;
}

void UGameplayInteropFunctionLibrary::GetPayloadStringArray(const FPropertiesCollection& Payload, FName Name, bool& Found, TArray<FString>& Values)
{
	Found = false;
	Values.Empty();

	const FProperty_String* Property = Payload.Strings.FindByPredicate
	(
		[Name](const FProperty_String& Entry)
		{
			return Entry.Name == Name && Entry.IsArray;
		}
	);

	if (!Property)
	{
		return;
	}

	Values = Property->Values;
	Found = true;
}


// Vector
FPropertiesCollection& UGameplayInteropFunctionLibrary::AddPayloadVector(FPropertiesCollection& Payload, FName Name, const FVector& Value)
{
	const int32 Index = Payload.Vectors.IndexOfByPredicate
	(
		[Name](const FProperty_Vector& Entry)
		{
			return Entry.Name == Name;
		}
	);

	if (Index == INDEX_NONE)
	{
		Payload.Vectors.Add(FProperty_Vector(Name, Value));
		return Payload;
	}

	if (Payload.Vectors[Index].IsArray)
	{
		Payload.Vectors.RemoveAt(Index);
		Payload.Vectors.Add(FProperty_Vector(Name, Value));
		return Payload;
	}

	if (Payload.Vectors[Index].Values.IsEmpty())
	{
		Payload.Vectors[Index].Values.Add(Value);
	}
	else
	{
		Payload.Vectors[Index].Values[0] = Value;
	}

	return Payload;
}

FPropertiesCollection& UGameplayInteropFunctionLibrary::AddPayloadVectorArray(FPropertiesCollection& Payload, FName Name, const TArray<FVector>& Values)
{
	const int32 Index = Payload.Vectors.IndexOfByPredicate
	(
		[Name](const FProperty_Vector& Entry)
		{
			return Entry.Name == Name;
		}
	);

	if (Index == INDEX_NONE)
	{
		Payload.Vectors.Add(FProperty_Vector(Name, Values));
		return Payload;
	}

	if (!Payload.Vectors[Index].IsArray)
	{
		Payload.Vectors.RemoveAt(Index);
		Payload.Vectors.Add(FProperty_Vector(Name, Values));
		return Payload;
	}

	Payload.Vectors[Index].Values = Values;

	return Payload;
}

void UGameplayInteropFunctionLibrary::GetPayloadVector(const FPropertiesCollection& Payload, FName Name, bool& Found, FVector& Value)
{
	Found = false;
	Value = FVector::ZeroVector;

	const FProperty_Vector* Property = Payload.Vectors.FindByPredicate
	(
		[Name](const FProperty_Vector& Entry)
		{
			return Entry.Name == Name && !Entry.IsArray;
		}
	);

	if (!Property || Property->Values.IsEmpty())
	{
		return;
	}

	Value = Property->Values[0];
	Found = true;
}

void UGameplayInteropFunctionLibrary::GetPayloadVectorArray(const FPropertiesCollection& Payload, FName Name, bool& Found, TArray<FVector>& Values)
{
	Found = false;
	Values.Empty();

	const FProperty_Vector* Property = Payload.Vectors.FindByPredicate
	(
		[Name](const FProperty_Vector& Entry)
		{
			return Entry.Name == Name && Entry.IsArray;
		}
	);

	if (!Property)
	{
		return;
	}

	Values = Property->Values;
	Found = true;
}


// Rotator
FPropertiesCollection& UGameplayInteropFunctionLibrary::AddPayloadRotator(FPropertiesCollection& Payload, FName Name, const FRotator& Value)
{
	const int32 Index = Payload.Rotators.IndexOfByPredicate
	(
		[Name](const FProperty_Rotator& Entry)
		{
			return Entry.Name == Name;
		}
	);

	if (Index == INDEX_NONE)
	{
		Payload.Rotators.Add(FProperty_Rotator(Name, Value));
		return Payload;
	}

	if (Payload.Rotators[Index].IsArray)
	{
		Payload.Rotators.RemoveAt(Index);
		Payload.Rotators.Add(FProperty_Rotator(Name, Value));
		return Payload;
	}

	if (Payload.Rotators[Index].Values.IsEmpty())
	{
		Payload.Rotators[Index].Values.Add(Value);
	}
	else
	{
		Payload.Rotators[Index].Values[0] = Value;
	}

	return Payload;
}

FPropertiesCollection& UGameplayInteropFunctionLibrary::AddPayloadRotatorArray(FPropertiesCollection& Payload, FName Name, const TArray<FRotator>& Values)
{
	const int32 Index = Payload.Rotators.IndexOfByPredicate
	(
		[Name](const FProperty_Rotator& Entry)
		{
			return Entry.Name == Name;
		}
	);

	if (Index == INDEX_NONE)
	{
		Payload.Rotators.Add(FProperty_Rotator(Name, Values));
		return Payload;
	}

	if (!Payload.Rotators[Index].IsArray)
	{
		Payload.Rotators.RemoveAt(Index);
		Payload.Rotators.Add(FProperty_Rotator(Name, Values));
		return Payload;
	}

	Payload.Rotators[Index].Values = Values;

	return Payload;
}

void UGameplayInteropFunctionLibrary::GetPayloadRotator(const FPropertiesCollection& Payload, FName Name, bool& Found, FRotator& Value)
{
	Found = false;
	Value = FRotator::ZeroRotator;

	const FProperty_Rotator* Property = Payload.Rotators.FindByPredicate
	(
		[Name](const FProperty_Rotator& Entry)
		{
			return Entry.Name == Name && !Entry.IsArray;
		}
	);

	if (!Property || Property->Values.IsEmpty())
	{
		return;
	}

	Value = Property->Values[0];
	Found = true;
}

void UGameplayInteropFunctionLibrary::GetPayloadRotatorArray(const FPropertiesCollection& Payload, FName Name, bool& Found, TArray<FRotator>& Values)
{
	Found = false;
	Values.Empty();

	const FProperty_Rotator* Property = Payload.Rotators.FindByPredicate
	(
		[Name](const FProperty_Rotator& Entry)
		{
			return Entry.Name == Name && Entry.IsArray;
		}
	);

	if (!Property)
	{
		return;
	}

	Values = Property->Values;
	Found = true;
}


// Transform
FPropertiesCollection& UGameplayInteropFunctionLibrary::AddPayloadTransform(FPropertiesCollection& Payload, FName Name, const FTransform& Value)
{
	const int32 Index = Payload.Transforms.IndexOfByPredicate
	(
		[Name](const FProperty_Transform& Entry)
		{
			return Entry.Name == Name;
		}
	);

	if (Index == INDEX_NONE)
	{
		Payload.Transforms.Add(FProperty_Transform(Name, Value));
		return Payload;
	}

	if (Payload.Transforms[Index].IsArray)
	{
		Payload.Transforms.RemoveAt(Index);
		Payload.Transforms.Add(FProperty_Transform(Name, Value));
		return Payload;
	}

	if (Payload.Transforms[Index].Values.IsEmpty())
	{
		Payload.Transforms[Index].Values.Add(Value);
	}
	else
	{
		Payload.Transforms[Index].Values[0] = Value;
	}

	return Payload;
}

FPropertiesCollection& UGameplayInteropFunctionLibrary::AddPayloadTransformArray(FPropertiesCollection& Payload, FName Name, const TArray<FTransform>& Values)
{
	const int32 Index = Payload.Transforms.IndexOfByPredicate
	(
		[Name](const FProperty_Transform& Entry)
		{
			return Entry.Name == Name;
		}
	);

	if (Index == INDEX_NONE)
	{
		Payload.Transforms.Add(FProperty_Transform(Name, Values));
		return Payload;
	}

	if (!Payload.Transforms[Index].IsArray)
	{
		Payload.Transforms.RemoveAt(Index);
		Payload.Transforms.Add(FProperty_Transform(Name, Values));
		return Payload;
	}

	Payload.Transforms[Index].Values = Values;

	return Payload;
}

void UGameplayInteropFunctionLibrary::GetPayloadTransform(const FPropertiesCollection& Payload, FName Name, bool& Found, FTransform& Value)
{
	Found = false;
	Value = FTransform::Identity;

	const FProperty_Transform* Property = Payload.Transforms.FindByPredicate
	(
		[Name](const FProperty_Transform& Entry)
		{
			return Entry.Name == Name && !Entry.IsArray;
		}
	);

	if (!Property || Property->Values.IsEmpty())
	{
		return;
	}

	Value = Property->Values[0];
	Found = true;
}

void UGameplayInteropFunctionLibrary::GetPayloadTransformArray(const FPropertiesCollection& Payload, FName Name, bool& Found, TArray<FTransform>& Values)
{
	Found = false;
	Values.Empty();

	const FProperty_Transform* Property = Payload.Transforms.FindByPredicate
	(
		[Name](const FProperty_Transform& Entry)
		{
			return Entry.Name == Name && Entry.IsArray;
		}
	);

	if (!Property)
	{
		return;
	}

	Values = Property->Values;
	Found = true;
}


// Vector2D
FPropertiesCollection& UGameplayInteropFunctionLibrary::AddPayloadVector2D(FPropertiesCollection& Payload, FName Name, const FVector2D& Value)
{
	const int32 Index = Payload.Vector2Ds.IndexOfByPredicate
	(
		[Name](const FProperty_Vector2D& Entry)
		{
			return Entry.Name == Name;
		}
	);

	if (Index == INDEX_NONE)
	{
		Payload.Vector2Ds.Add(FProperty_Vector2D(Name, Value));
		return Payload;
	}

	if (Payload.Vector2Ds[Index].IsArray)
	{
		Payload.Vector2Ds.RemoveAt(Index);
		Payload.Vector2Ds.Add(FProperty_Vector2D(Name, Value));
		return Payload;
	}

	if (Payload.Vector2Ds[Index].Values.IsEmpty())
	{
		Payload.Vector2Ds[Index].Values.Add(Value);
	}
	else
	{
		Payload.Vector2Ds[Index].Values[0] = Value;
	}

	return Payload;
}

FPropertiesCollection& UGameplayInteropFunctionLibrary::AddPayloadVector2DArray(FPropertiesCollection& Payload, FName Name, const TArray<FVector2D>& Values)
{
	const int32 Index = Payload.Vector2Ds.IndexOfByPredicate
	(
		[Name](const FProperty_Vector2D& Entry)
		{
			return Entry.Name == Name;
		}
	);

	if (Index == INDEX_NONE)
	{
		Payload.Vector2Ds.Add(FProperty_Vector2D(Name, Values));
		return Payload;
	}

	if (!Payload.Vector2Ds[Index].IsArray)
	{
		Payload.Vector2Ds.RemoveAt(Index);
		Payload.Vector2Ds.Add(FProperty_Vector2D(Name, Values));
		return Payload;
	}

	Payload.Vector2Ds[Index].Values = Values;

	return Payload;
}

void UGameplayInteropFunctionLibrary::GetPayloadVector2D(const FPropertiesCollection& Payload, FName Name, bool& Found, FVector2D& Value)
{
	Found = false;
	Value = FVector2D::ZeroVector;

	const FProperty_Vector2D* Property = Payload.Vector2Ds.FindByPredicate
	(
		[Name](const FProperty_Vector2D& Entry)
		{
			return Entry.Name == Name && !Entry.IsArray;
		}
	);

	if (!Property || Property->Values.IsEmpty())
	{
		return;
	}

	Value = Property->Values[0];
	Found = true;
}

void UGameplayInteropFunctionLibrary::GetPayloadVector2DArray(const FPropertiesCollection& Payload, FName Name, bool& Found, TArray<FVector2D>& Values)
{
	Found = false;
	Values.Empty();

	const FProperty_Vector2D* Property = Payload.Vector2Ds.FindByPredicate
	(
		[Name](const FProperty_Vector2D& Entry)
		{
			return Entry.Name == Name && Entry.IsArray;
		}
	);

	if (!Property)
	{
		return;
	}

	Values = Property->Values;
	Found = true;
}


// Linear Color
FPropertiesCollection& UGameplayInteropFunctionLibrary::AddPayloadLinearColor(FPropertiesCollection& Payload, FName Name, const FLinearColor& Value)
{
	const int32 Index = Payload.LinearColors.IndexOfByPredicate
	(
		[Name](const FProperty_LinearColor& Entry)
		{
			return Entry.Name == Name;
		}
	);

	if (Index == INDEX_NONE)
	{
		Payload.LinearColors.Add(FProperty_LinearColor(Name, Value));
		return Payload;
	}

	if (Payload.LinearColors[Index].IsArray)
	{
		Payload.LinearColors.RemoveAt(Index);
		Payload.LinearColors.Add(FProperty_LinearColor(Name, Value));
		return Payload;
	}

	if (Payload.LinearColors[Index].Values.IsEmpty())
	{
		Payload.LinearColors[Index].Values.Add(Value);
	}
	else
	{
		Payload.LinearColors[Index].Values[0] = Value;
	}

	return Payload;
}

FPropertiesCollection& UGameplayInteropFunctionLibrary::AddPayloadLinearColorArray(FPropertiesCollection& Payload, FName Name, const TArray<FLinearColor>& Values)
{
	const int32 Index = Payload.LinearColors.IndexOfByPredicate
	(
		[Name](const FProperty_LinearColor& Entry)
		{
			return Entry.Name == Name;
		}
	);

	if (Index == INDEX_NONE)
	{
		Payload.LinearColors.Add(FProperty_LinearColor(Name, Values));
		return Payload;
	}

	if (!Payload.LinearColors[Index].IsArray)
	{
		Payload.LinearColors.RemoveAt(Index);
		Payload.LinearColors.Add(FProperty_LinearColor(Name, Values));
		return Payload;
	}

	Payload.LinearColors[Index].Values = Values;

	return Payload;
}

void UGameplayInteropFunctionLibrary::GetPayloadLinearColor(const FPropertiesCollection& Payload, FName Name, bool& Found, FLinearColor& Value)
{
	Found = false;
	Value = FLinearColor::Black;

	const FProperty_LinearColor* Property = Payload.LinearColors.FindByPredicate
	(
		[Name](const FProperty_LinearColor& Entry)
		{
			return Entry.Name == Name && !Entry.IsArray;
		}
	);

	if (!Property || Property->Values.IsEmpty())
	{
		return;
	}

	Value = Property->Values[0];
	Found = true;
}

void UGameplayInteropFunctionLibrary::GetPayloadLinearColorArray(const FPropertiesCollection& Payload, FName Name, bool& Found, TArray<FLinearColor>& Values)
{
	Found = false;
	Values.Empty();

	const FProperty_LinearColor* Property = Payload.LinearColors.FindByPredicate
	(
		[Name](const FProperty_LinearColor& Entry)
		{
			return Entry.Name == Name && Entry.IsArray;
		}
	);

	if (!Property)
	{
		return;
	}

	Values = Property->Values;
	Found = true;
}


// Actor Object Reference
FPropertiesCollection& UGameplayInteropFunctionLibrary::AddPayloadActorObjectReference(FPropertiesCollection& Payload, FName Name, AActor* Value)
{
	const int32 Index = Payload.ActorObjectReferences.IndexOfByPredicate
	(
		[Name](const FProperty_ActorObjectReference& Entry)
		{
			return Entry.Name == Name;
		}
	);

	if (Index == INDEX_NONE)
	{
		Payload.ActorObjectReferences.Add(FProperty_ActorObjectReference(Name, Value));
		return Payload;
	}

	if (Payload.ActorObjectReferences[Index].IsArray)
	{
		Payload.ActorObjectReferences.RemoveAt(Index);
		Payload.ActorObjectReferences.Add(FProperty_ActorObjectReference(Name, Value));
		return Payload;
	}

	if (Payload.ActorObjectReferences[Index].Values.IsEmpty())
	{
		Payload.ActorObjectReferences[Index].Values.Add(Value);
	}
	else
	{
		Payload.ActorObjectReferences[Index].Values[0] = Value;
	}

	return Payload;
}

FPropertiesCollection& UGameplayInteropFunctionLibrary::AddPayloadActorObjectReferenceArray(FPropertiesCollection& Payload, FName Name, const TArray<AActor*>& Values)
{
	const int32 Index = Payload.ActorObjectReferences.IndexOfByPredicate
	(
		[Name](const FProperty_ActorObjectReference& Entry)
		{
			return Entry.Name == Name;
		}
	);

	TArray<TObjectPtr<AActor>> ConvertedValues;
	for (AActor* Value : Values)
	{
		ConvertedValues.Add(Value);
	}

	if (Index == INDEX_NONE)
	{
		Payload.ActorObjectReferences.Add(FProperty_ActorObjectReference(Name, ConvertedValues));
		return Payload;
	}

	if (!Payload.ActorObjectReferences[Index].IsArray)
	{
		Payload.ActorObjectReferences.RemoveAt(Index);
		Payload.ActorObjectReferences.Add(FProperty_ActorObjectReference(Name, ConvertedValues));
		return Payload;
	}

	Payload.ActorObjectReferences[Index].Values = ConvertedValues;

	return Payload;
}

void UGameplayInteropFunctionLibrary::GetPayloadActorObjectReference(const FPropertiesCollection& Payload, FName Name, bool& Found, AActor*& Value)
{
	Found = false;
	Value = nullptr;

	const FProperty_ActorObjectReference* Property = Payload.ActorObjectReferences.FindByPredicate
	(
		[Name](const FProperty_ActorObjectReference& Entry)
		{
			return Entry.Name == Name && !Entry.IsArray;
		}
	);

	if (!Property || Property->Values.IsEmpty())
	{
		return;
	}

	Value = Property->Values[0];
	Found = true;
}

void UGameplayInteropFunctionLibrary::GetPayloadActorObjectReferenceArray(const FPropertiesCollection& Payload, FName Name, bool& Found, TArray<AActor*>& Values)
{
	Found = false;
	Values.Empty();

	const FProperty_ActorObjectReference* Property = Payload.ActorObjectReferences.FindByPredicate
	(
		[Name](const FProperty_ActorObjectReference& Entry)
		{
			return Entry.Name == Name && Entry.IsArray;
		}
	);

	if (!Property)
	{
		return;
	}

	for (const TObjectPtr<AActor>& Value : Property->Values)
	{
		Values.Add(Value.Get());
	}

	Found = true;
}


// Actor Class Reference
FPropertiesCollection& UGameplayInteropFunctionLibrary::AddPayloadActorClassReference(FPropertiesCollection& Payload, FName Name, TSubclassOf<AActor> Value)
{
	const int32 Index = Payload.ActorClassReferences.IndexOfByPredicate
	(
		[Name](const FProperty_ActorClassReference& Entry)
		{
			return Entry.Name == Name;
		}
	);

	if (Index == INDEX_NONE)
	{
		Payload.ActorClassReferences.Add(FProperty_ActorClassReference(Name, Value));
		return Payload;
	}

	if (Payload.ActorClassReferences[Index].IsArray)
	{
		Payload.ActorClassReferences.RemoveAt(Index);
		Payload.ActorClassReferences.Add(FProperty_ActorClassReference(Name, Value));
		return Payload;
	}

	if (Payload.ActorClassReferences[Index].Values.IsEmpty())
	{
		Payload.ActorClassReferences[Index].Values.Add(Value);
	}
	else
	{
		Payload.ActorClassReferences[Index].Values[0] = Value;
	}

	return Payload;
}

FPropertiesCollection& UGameplayInteropFunctionLibrary::AddPayloadActorClassReferenceArray(FPropertiesCollection& Payload, FName Name, const TArray<TSubclassOf<AActor>>& Values)
{
	const int32 Index = Payload.ActorClassReferences.IndexOfByPredicate
	(
		[Name](const FProperty_ActorClassReference& Entry)
		{
			return Entry.Name == Name;
		}
	);

	if (Index == INDEX_NONE)
	{
		Payload.ActorClassReferences.Add(FProperty_ActorClassReference(Name, Values));
		return Payload;
	}

	if (!Payload.ActorClassReferences[Index].IsArray)
	{
		Payload.ActorClassReferences.RemoveAt(Index);
		Payload.ActorClassReferences.Add(FProperty_ActorClassReference(Name, Values));
		return Payload;
	}

	Payload.ActorClassReferences[Index].Values = Values;

	return Payload;
}

void UGameplayInteropFunctionLibrary::GetPayloadActorClassReference(const FPropertiesCollection& Payload, FName Name, bool& Found, TSubclassOf<AActor>& Value)
{
	Found = false;
	Value = nullptr;

	const FProperty_ActorClassReference* Property = Payload.ActorClassReferences.FindByPredicate
	(
		[Name](const FProperty_ActorClassReference& Entry)
		{
			return Entry.Name == Name && !Entry.IsArray;
		}
	);

	if (!Property || Property->Values.IsEmpty())
	{
		return;
	}

	Value = Property->Values[0];
	Found = true;
}

void UGameplayInteropFunctionLibrary::GetPayloadActorClassReferenceArray(const FPropertiesCollection& Payload, FName Name, bool& Found, TArray<TSubclassOf<AActor>>& Values)
{
	Found = false;
	Values.Empty();

	const FProperty_ActorClassReference* Property = Payload.ActorClassReferences.FindByPredicate
	(
		[Name](const FProperty_ActorClassReference& Entry)
		{
			return Entry.Name == Name && Entry.IsArray;
		}
	);

	if (!Property)
	{
		return;
	}

	Values = Property->Values;
	Found = true;
}


// Object Reference
FPropertiesCollection& UGameplayInteropFunctionLibrary::AddPayloadObjectReference(FPropertiesCollection& Payload, FName Name, UObject* Value)
{
	const int32 Index = Payload.ObjectReferences.IndexOfByPredicate
	(
		[Name](const FProperty_ObjectReference& Entry)
		{
			return Entry.Name == Name;
		}
	);

	if (Index == INDEX_NONE)
	{
		Payload.ObjectReferences.Add(FProperty_ObjectReference(Name, Value));
		return Payload;
	}

	if (Payload.ObjectReferences[Index].IsArray)
	{
		Payload.ObjectReferences.RemoveAt(Index);
		Payload.ObjectReferences.Add(FProperty_ObjectReference(Name, Value));
		return Payload;
	}

	if (Payload.ObjectReferences[Index].Values.IsEmpty())
	{
		Payload.ObjectReferences[Index].Values.Add(Value);
	}
	else
	{
		Payload.ObjectReferences[Index].Values[0] = Value;
	}

	return Payload;
}

FPropertiesCollection& UGameplayInteropFunctionLibrary::AddPayloadObjectReferenceArray(FPropertiesCollection& Payload, FName Name, const TArray<UObject*>& Values)
{
	const int32 Index = Payload.ObjectReferences.IndexOfByPredicate
	(
		[Name](const FProperty_ObjectReference& Entry)
		{
			return Entry.Name == Name;
		}
	);

	TArray<TObjectPtr<UObject>> ConvertedValues;
	for (UObject* Value : Values)
	{
		ConvertedValues.Add(Value);
	}

	if (Index == INDEX_NONE)
	{
		Payload.ObjectReferences.Add(FProperty_ObjectReference(Name, ConvertedValues));
		return Payload;
	}

	if (!Payload.ObjectReferences[Index].IsArray)
	{
		Payload.ObjectReferences.RemoveAt(Index);
		Payload.ObjectReferences.Add(FProperty_ObjectReference(Name, ConvertedValues));
		return Payload;
	}

	Payload.ObjectReferences[Index].Values = ConvertedValues;

	return Payload;
}

void UGameplayInteropFunctionLibrary::GetPayloadObjectReference(const FPropertiesCollection& Payload, FName Name, bool& Found, UObject*& Value)
{
	Found = false;
	Value = nullptr;

	const FProperty_ObjectReference* Property = Payload.ObjectReferences.FindByPredicate
	(
		[Name](const FProperty_ObjectReference& Entry)
		{
			return Entry.Name == Name && !Entry.IsArray;
		}
	);

	if (!Property || Property->Values.IsEmpty())
	{
		return;
	}

	Value = Property->Values[0];
	Found = true;
}

void UGameplayInteropFunctionLibrary::GetPayloadObjectReferenceArray(const FPropertiesCollection& Payload, FName Name, bool& Found, TArray<UObject*>& Values)
{
	Found = false;
	Values.Empty();

	const FProperty_ObjectReference* Property = Payload.ObjectReferences.FindByPredicate
	(
		[Name](const FProperty_ObjectReference& Entry)
		{
			return Entry.Name == Name && Entry.IsArray;
		}
	);

	if (!Property)
	{
		return;
	}

	for (const TObjectPtr<UObject>& Value : Property->Values)
	{
		Values.Add(Value.Get());
	}

	Found = true;
}

FPropertiesCollection& UGameplayInteropFunctionLibrary::AddPayloadObjectClassReference(FPropertiesCollection& Payload, FName Name, TSubclassOf<UObject> Value)
{
	const int32 Index = Payload.ObjectClassReferences.IndexOfByPredicate
	(
		[Name](const FProperty_ObjectClassReference& Entry)
		{
			return Entry.Name == Name;
		}
	);

	if (Index == INDEX_NONE)
	{
		Payload.ObjectClassReferences.Add(FProperty_ObjectClassReference(Name, Value));
		return Payload;
	}

	if (Payload.ObjectClassReferences[Index].IsArray)
	{
		Payload.ObjectClassReferences.RemoveAt(Index);
		Payload.ObjectClassReferences.Add(FProperty_ObjectClassReference(Name, Value));
		return Payload;
	}

	if (Payload.ObjectClassReferences[Index].Values.IsEmpty())
	{
		Payload.ObjectClassReferences[Index].Values.Add(Value);
	}
	else
	{
		Payload.ObjectClassReferences[Index].Values[0] = Value;
	}

	return Payload;
}

FPropertiesCollection& UGameplayInteropFunctionLibrary::AddPayloadObjectClassReferenceArray(FPropertiesCollection& Payload, FName Name, const TArray<TSubclassOf<UObject>>& Values)
{
	const int32 Index = Payload.ObjectClassReferences.IndexOfByPredicate
	(
		[Name](const FProperty_ObjectClassReference& Entry)
		{
			return Entry.Name == Name;
		}
	);

	if (Index == INDEX_NONE)
	{
		Payload.ObjectClassReferences.Add(FProperty_ObjectClassReference(Name, Values));
		return Payload;
	}

	if (!Payload.ObjectClassReferences[Index].IsArray)
	{
		Payload.ObjectClassReferences.RemoveAt(Index);
		Payload.ObjectClassReferences.Add(FProperty_ObjectClassReference(Name, Values));
		return Payload;
	}

	Payload.ObjectClassReferences[Index].Values = Values;

	return Payload;
}

void UGameplayInteropFunctionLibrary::GetPayloadObjectClassReference(const FPropertiesCollection& Payload, FName Name, bool& Found, TSubclassOf<UObject>& Value)
{
	Found = false;
	Value = nullptr;

	const FProperty_ObjectClassReference* Property = Payload.ObjectClassReferences.FindByPredicate
	(
		[Name](const FProperty_ObjectClassReference& Entry)
		{
			return Entry.Name == Name;
		}
	);

	if (!Property || Property->IsArray || Property->Values.IsEmpty())
	{
		return;
	}

	Value = Property->Values[0];
	Found = true;
}

void UGameplayInteropFunctionLibrary::GetPayloadObjectClassReferenceArray(const FPropertiesCollection& Payload, FName Name, bool& Found, TArray<TSubclassOf<UObject>>& Values)
{
	Found = false;
	Values.Reset();

	const FProperty_ObjectClassReference* Property = Payload.ObjectClassReferences.FindByPredicate
	(
		[Name](const FProperty_ObjectClassReference& Entry)
		{
			return Entry.Name == Name;
		}
	);

	if (!Property || !Property->IsArray)
	{
		return;
	}

	Values = Property->Values;
	Found = true;
}

// Actor Component Object Reference
FPropertiesCollection& UGameplayInteropFunctionLibrary::AddPayloadActorComponentObjectReference(FPropertiesCollection& Payload, FName Name, UActorComponent* Value)
{
	const int32 Index = Payload.ActorComponentObjectReferences.IndexOfByPredicate
	(
		[Name](const FProperty_ActorComponentObjectReference& Entry)
		{
			return Entry.Name == Name;
		}
	);

	if (Index == INDEX_NONE)
	{
		Payload.ActorComponentObjectReferences.Add(FProperty_ActorComponentObjectReference(Name, Value));
		return Payload;
	}

	if (Payload.ActorComponentObjectReferences[Index].IsArray)
	{
		Payload.ActorComponentObjectReferences.RemoveAt(Index);
		Payload.ActorComponentObjectReferences.Add(FProperty_ActorComponentObjectReference(Name, Value));
		return Payload;
	}

	if (Payload.ActorComponentObjectReferences[Index].Values.IsEmpty())
	{
		Payload.ActorComponentObjectReferences[Index].Values.Add(Value);
	}
	else
	{
		Payload.ActorComponentObjectReferences[Index].Values[0] = Value;
	}

	return Payload;
}

FPropertiesCollection& UGameplayInteropFunctionLibrary::AddPayloadActorComponentObjectReferenceArray(FPropertiesCollection& Payload, FName Name, const TArray<UActorComponent*>& Values)
{
	const int32 Index = Payload.ActorComponentObjectReferences.IndexOfByPredicate
	(
		[Name](const FProperty_ActorComponentObjectReference& Entry)
		{
			return Entry.Name == Name;
		}
	);

	TArray<TObjectPtr<UActorComponent>> ConvertedValues;
	for (UActorComponent* Value : Values)
	{
		ConvertedValues.Add(Value);
	}

	if (Index == INDEX_NONE)
	{
		Payload.ActorComponentObjectReferences.Add(FProperty_ActorComponentObjectReference(Name, ConvertedValues));
		return Payload;
	}

	if (!Payload.ActorComponentObjectReferences[Index].IsArray)
	{
		Payload.ActorComponentObjectReferences.RemoveAt(Index);
		Payload.ActorComponentObjectReferences.Add(FProperty_ActorComponentObjectReference(Name, ConvertedValues));
		return Payload;
	}

	Payload.ActorComponentObjectReferences[Index].Values = ConvertedValues;

	return Payload;
}

void UGameplayInteropFunctionLibrary::GetPayloadActorComponentObjectReference(const FPropertiesCollection& Payload, FName Name, bool& Found, UActorComponent*& Value)
{
	Found = false;
	Value = nullptr;

	const FProperty_ActorComponentObjectReference* Property = Payload.ActorComponentObjectReferences.FindByPredicate
	(
		[Name](const FProperty_ActorComponentObjectReference& Entry)
		{
			return Entry.Name == Name && !Entry.IsArray;
		}
	);

	if (!Property || Property->Values.IsEmpty())
	{
		return;
	}

	Value = Property->Values[0];
	Found = true;
}

void UGameplayInteropFunctionLibrary::GetPayloadActorComponentObjectReferenceArray(const FPropertiesCollection& Payload, FName Name, bool& Found, TArray<UActorComponent*>& Values)
{
	Found = false;
	Values.Empty();

	const FProperty_ActorComponentObjectReference* Property = Payload.ActorComponentObjectReferences.FindByPredicate
	(
		[Name](const FProperty_ActorComponentObjectReference& Entry)
		{
			return Entry.Name == Name && Entry.IsArray;
		}
	);

	if (!Property)
	{
		return;
	}

	for (const TObjectPtr<UActorComponent>& Value : Property->Values)
	{
		Values.Add(Value.Get());
	}

	Found = true;
}


// Actor Component Class Reference
FPropertiesCollection& UGameplayInteropFunctionLibrary::AddPayloadActorComponentClassReference(FPropertiesCollection& Payload, FName Name, TSubclassOf<UActorComponent> Value)
{
	const int32 Index = Payload.ActorComponentClassReferences.IndexOfByPredicate
	(
		[Name](const FProperty_ActorComponentClassReference& Entry)
		{
			return Entry.Name == Name;
		}
	);

	if (Index == INDEX_NONE)
	{
		Payload.ActorComponentClassReferences.Add(FProperty_ActorComponentClassReference(Name, Value));
		return Payload;
	}

	if (Payload.ActorComponentClassReferences[Index].IsArray)
	{
		Payload.ActorComponentClassReferences.RemoveAt(Index);
		Payload.ActorComponentClassReferences.Add(FProperty_ActorComponentClassReference(Name, Value));
		return Payload;
	}

	if (Payload.ActorComponentClassReferences[Index].Values.IsEmpty())
	{
		Payload.ActorComponentClassReferences[Index].Values.Add(Value);
	}
	else
	{
		Payload.ActorComponentClassReferences[Index].Values[0] = Value;
	}

	return Payload;
}

FPropertiesCollection& UGameplayInteropFunctionLibrary::AddPayloadActorComponentClassReferenceArray(FPropertiesCollection& Payload, FName Name, const TArray<TSubclassOf<UActorComponent>>& Values)
{
	const int32 Index = Payload.ActorComponentClassReferences.IndexOfByPredicate
	(
		[Name](const FProperty_ActorComponentClassReference& Entry)
		{
			return Entry.Name == Name;
		}
	);

	if (Index == INDEX_NONE)
	{
		Payload.ActorComponentClassReferences.Add(FProperty_ActorComponentClassReference(Name, Values));
		return Payload;
	}

	if (!Payload.ActorComponentClassReferences[Index].IsArray)
	{
		Payload.ActorComponentClassReferences.RemoveAt(Index);
		Payload.ActorComponentClassReferences.Add(FProperty_ActorComponentClassReference(Name, Values));
		return Payload;
	}

	Payload.ActorComponentClassReferences[Index].Values = Values;

	return Payload;
}

void UGameplayInteropFunctionLibrary::GetPayloadActorComponentClassReference(const FPropertiesCollection& Payload, FName Name, bool& Found, TSubclassOf<UActorComponent>& Value)
{
	Found = false;
	Value = nullptr;

	const FProperty_ActorComponentClassReference* Property = Payload.ActorComponentClassReferences.FindByPredicate
	(
		[Name](const FProperty_ActorComponentClassReference& Entry)
		{
			return Entry.Name == Name && !Entry.IsArray;
		}
	);

	if (!Property || Property->Values.IsEmpty())
	{
		return;
	}

	Value = Property->Values[0];
	Found = true;
}

void UGameplayInteropFunctionLibrary::GetPayloadActorComponentClassReferenceArray(const FPropertiesCollection& Payload, FName Name, bool& Found, TArray<TSubclassOf<UActorComponent>>& Values)
{
	Found = false;
	Values.Empty();

	const FProperty_ActorComponentClassReference* Property = Payload.ActorComponentClassReferences.FindByPredicate
	(
		[Name](const FProperty_ActorComponentClassReference& Entry)
		{
			return Entry.Name == Name && Entry.IsArray;
		}
	);

	if (!Property)
	{
		return;
	}

	Values = Property->Values;
	Found = true;
}


// Texture2D Reference
FPropertiesCollection& UGameplayInteropFunctionLibrary::AddPayloadTexture2DReference(FPropertiesCollection& Payload, FName Name, UTexture2D* Value)
{
	const int32 Index = Payload.Texture2DReferences.IndexOfByPredicate
	(
		[Name](const FProperty_Texture2DReference& Entry)
		{
			return Entry.Name == Name;
		}
	);

	if (Index == INDEX_NONE)
	{
		Payload.Texture2DReferences.Add(FProperty_Texture2DReference(Name, Value));
		return Payload;
	}

	if (Payload.Texture2DReferences[Index].IsArray)
	{
		Payload.Texture2DReferences.RemoveAt(Index);
		Payload.Texture2DReferences.Add(FProperty_Texture2DReference(Name, Value));
		return Payload;
	}

	if (Payload.Texture2DReferences[Index].Values.IsEmpty())
	{
		Payload.Texture2DReferences[Index].Values.Add(Value);
	}
	else
	{
		Payload.Texture2DReferences[Index].Values[0] = Value;
	}

	return Payload;
}

FPropertiesCollection& UGameplayInteropFunctionLibrary::AddPayloadTexture2DReferenceArray(FPropertiesCollection& Payload, FName Name, const TArray<UTexture2D*>& Values)
{
	const int32 Index = Payload.Texture2DReferences.IndexOfByPredicate
	(
		[Name](const FProperty_Texture2DReference& Entry)
		{
			return Entry.Name == Name;
		}
	);

	TArray<TObjectPtr<UTexture2D>> ConvertedValues;
	for (UTexture2D* Value : Values)
	{
		ConvertedValues.Add(Value);
	}

	if (Index == INDEX_NONE)
	{
		Payload.Texture2DReferences.Add(FProperty_Texture2DReference(Name, ConvertedValues));
		return Payload;
	}

	if (!Payload.Texture2DReferences[Index].IsArray)
	{
		Payload.Texture2DReferences.RemoveAt(Index);
		Payload.Texture2DReferences.Add(FProperty_Texture2DReference(Name, ConvertedValues));
		return Payload;
	}

	Payload.Texture2DReferences[Index].Values = ConvertedValues;

	return Payload;
}

void UGameplayInteropFunctionLibrary::GetPayloadTexture2DReference(const FPropertiesCollection& Payload, FName Name, bool& Found, UTexture2D*& Value)
{
	Found = false;
	Value = nullptr;

	const FProperty_Texture2DReference* Property = Payload.Texture2DReferences.FindByPredicate
	(
		[Name](const FProperty_Texture2DReference& Entry)
		{
			return Entry.Name == Name && !Entry.IsArray;
		}
	);

	if (!Property || Property->Values.IsEmpty())
	{
		return;
	}

	Value = Property->Values[0];
	Found = true;
}

void UGameplayInteropFunctionLibrary::GetPayloadTexture2DReferenceArray(const FPropertiesCollection& Payload, FName Name, bool& Found, TArray<UTexture2D*>& Values)
{
	Found = false;
	Values.Empty();

	const FProperty_Texture2DReference* Property = Payload.Texture2DReferences.FindByPredicate
	(
		[Name](const FProperty_Texture2DReference& Entry)
		{
			return Entry.Name == Name && Entry.IsArray;
		}
	);

	if (!Property)
	{
		return;
	}

	for (const TObjectPtr<UTexture2D>& Value : Property->Values)
	{
		Values.Add(Value.Get());
	}

	Found = true;
}


// Material Reference
FPropertiesCollection& UGameplayInteropFunctionLibrary::AddPayloadMaterialReference(FPropertiesCollection& Payload, FName Name, UMaterialInterface* Value)
{
	const int32 Index = Payload.MaterialReferences.IndexOfByPredicate
	(
		[Name](const FProperty_MaterialReference& Entry)
		{
			return Entry.Name == Name;
		}
	);

	if (Index == INDEX_NONE)
	{
		Payload.MaterialReferences.Add(FProperty_MaterialReference(Name, Value));
		return Payload;
	}

	if (Payload.MaterialReferences[Index].IsArray)
	{
		Payload.MaterialReferences.RemoveAt(Index);
		Payload.MaterialReferences.Add(FProperty_MaterialReference(Name, Value));
		return Payload;
	}

	if (Payload.MaterialReferences[Index].Values.IsEmpty())
	{
		Payload.MaterialReferences[Index].Values.Add(Value);
	}
	else
	{
		Payload.MaterialReferences[Index].Values[0] = Value;
	}

	return Payload;
}

FPropertiesCollection& UGameplayInteropFunctionLibrary::AddPayloadMaterialReferenceArray(FPropertiesCollection& Payload, FName Name, const TArray<UMaterialInterface*>& Values)
{
	const int32 Index = Payload.MaterialReferences.IndexOfByPredicate
	(
		[Name](const FProperty_MaterialReference& Entry)
		{
			return Entry.Name == Name;
		}
	);

	TArray<TObjectPtr<UMaterialInterface>> ConvertedValues;
	for (UMaterialInterface* Value : Values)
	{
		ConvertedValues.Add(Value);
	}

	if (Index == INDEX_NONE)
	{
		Payload.MaterialReferences.Add(FProperty_MaterialReference(Name, ConvertedValues));
		return Payload;
	}

	if (!Payload.MaterialReferences[Index].IsArray)
	{
		Payload.MaterialReferences.RemoveAt(Index);
		Payload.MaterialReferences.Add(FProperty_MaterialReference(Name, ConvertedValues));
		return Payload;
	}

	Payload.MaterialReferences[Index].Values = ConvertedValues;

	return Payload;
}

void UGameplayInteropFunctionLibrary::GetPayloadMaterialReference(const FPropertiesCollection& Payload, FName Name, bool& Found, UMaterialInterface*& Value)
{
	Found = false;
	Value = nullptr;

	const FProperty_MaterialReference* Property = Payload.MaterialReferences.FindByPredicate
	(
		[Name](const FProperty_MaterialReference& Entry)
		{
			return Entry.Name == Name && !Entry.IsArray;
		}
	);

	if (!Property || Property->Values.IsEmpty())
	{
		return;
	}

	Value = Property->Values[0];
	Found = true;
}

void UGameplayInteropFunctionLibrary::GetPayloadMaterialReferenceArray(const FPropertiesCollection& Payload, FName Name, bool& Found, TArray<UMaterialInterface*>& Values)
{
	Found = false;
	Values.Empty();

	const FProperty_MaterialReference* Property = Payload.MaterialReferences.FindByPredicate
	(
		[Name](const FProperty_MaterialReference& Entry)
		{
			return Entry.Name == Name && Entry.IsArray;
		}
	);

	if (!Property)
	{
		return;
	}

	for (const TObjectPtr<UMaterialInterface>& Value : Property->Values)
	{
		Values.Add(Value.Get());
	}

	Found = true;
}


// Static Mesh Reference
FPropertiesCollection& UGameplayInteropFunctionLibrary::AddPayloadStaticMeshReference(FPropertiesCollection& Payload, FName Name, UStaticMesh* Value)
{
	const int32 Index = Payload.StaticMeshReferences.IndexOfByPredicate
	(
		[Name](const FProperty_StaticMeshReference& Entry)
		{
			return Entry.Name == Name;
		}
	);

	if (Index == INDEX_NONE)
	{
		Payload.StaticMeshReferences.Add(FProperty_StaticMeshReference(Name, Value));
		return Payload;
	}

	if (Payload.StaticMeshReferences[Index].IsArray)
	{
		Payload.StaticMeshReferences.RemoveAt(Index);
		Payload.StaticMeshReferences.Add(FProperty_StaticMeshReference(Name, Value));
		return Payload;
	}

	if (Payload.StaticMeshReferences[Index].Values.IsEmpty())
	{
		Payload.StaticMeshReferences[Index].Values.Add(Value);
	}
	else
	{
		Payload.StaticMeshReferences[Index].Values[0] = Value;
	}

	return Payload;
}

FPropertiesCollection& UGameplayInteropFunctionLibrary::AddPayloadStaticMeshReferenceArray(FPropertiesCollection& Payload, FName Name, const TArray<UStaticMesh*>& Values)
{
	const int32 Index = Payload.StaticMeshReferences.IndexOfByPredicate
	(
		[Name](const FProperty_StaticMeshReference& Entry)
		{
			return Entry.Name == Name;
		}
	);

	TArray<TObjectPtr<UStaticMesh>> ConvertedValues;
	for (UStaticMesh* Value : Values)
	{
		ConvertedValues.Add(Value);
	}

	if (Index == INDEX_NONE)
	{
		Payload.StaticMeshReferences.Add(FProperty_StaticMeshReference(Name, ConvertedValues));
		return Payload;
	}

	if (!Payload.StaticMeshReferences[Index].IsArray)
	{
		Payload.StaticMeshReferences.RemoveAt(Index);
		Payload.StaticMeshReferences.Add(FProperty_StaticMeshReference(Name, ConvertedValues));
		return Payload;
	}

	Payload.StaticMeshReferences[Index].Values = ConvertedValues;

	return Payload;
}

void UGameplayInteropFunctionLibrary::GetPayloadStaticMeshReference(const FPropertiesCollection& Payload, FName Name, bool& Found, UStaticMesh*& Value)
{
	Found = false;
	Value = nullptr;

	const FProperty_StaticMeshReference* Property = Payload.StaticMeshReferences.FindByPredicate
	(
		[Name](const FProperty_StaticMeshReference& Entry)
		{
			return Entry.Name == Name && !Entry.IsArray;
		}
	);

	if (!Property || Property->Values.IsEmpty())
	{
		return;
	}

	Value = Property->Values[0];
	Found = true;
}

void UGameplayInteropFunctionLibrary::GetPayloadStaticMeshReferenceArray(const FPropertiesCollection& Payload, FName Name, bool& Found, TArray<UStaticMesh*>& Values)
{
	Found = false;
	Values.Empty();

	const FProperty_StaticMeshReference* Property = Payload.StaticMeshReferences.FindByPredicate
	(
		[Name](const FProperty_StaticMeshReference& Entry)
		{
			return Entry.Name == Name && Entry.IsArray;
		}
	);

	if (!Property)
	{
		return;
	}

	for (const TObjectPtr<UStaticMesh>& Value : Property->Values)
	{
		Values.Add(Value.Get());
	}

	Found = true;
}


// Skeletal Mesh Reference
FPropertiesCollection& UGameplayInteropFunctionLibrary::AddPayloadSkeletalMeshReference(FPropertiesCollection& Payload, FName Name, USkeletalMesh* Value)
{
	const int32 Index = Payload.SkeletalMeshReferences.IndexOfByPredicate
	(
		[Name](const FProperty_SkeletalMeshReference& Entry)
		{
			return Entry.Name == Name;
		}
	);

	if (Index == INDEX_NONE)
	{
		Payload.SkeletalMeshReferences.Add(FProperty_SkeletalMeshReference(Name, Value));
		return Payload;
	}

	if (Payload.SkeletalMeshReferences[Index].IsArray)
	{
		Payload.SkeletalMeshReferences.RemoveAt(Index);
		Payload.SkeletalMeshReferences.Add(FProperty_SkeletalMeshReference(Name, Value));
		return Payload;
	}

	if (Payload.SkeletalMeshReferences[Index].Values.IsEmpty())
	{
		Payload.SkeletalMeshReferences[Index].Values.Add(Value);
	}
	else
	{
		Payload.SkeletalMeshReferences[Index].Values[0] = Value;
	}

	return Payload;
}

FPropertiesCollection& UGameplayInteropFunctionLibrary::AddPayloadSkeletalMeshReferenceArray(FPropertiesCollection& Payload, FName Name, const TArray<USkeletalMesh*>& Values)
{
	const int32 Index = Payload.SkeletalMeshReferences.IndexOfByPredicate
	(
		[Name](const FProperty_SkeletalMeshReference& Entry)
		{
			return Entry.Name == Name;
		}
	);

	TArray<TObjectPtr<USkeletalMesh>> ConvertedValues;
	for (USkeletalMesh* Value : Values)
	{
		ConvertedValues.Add(Value);
	}

	if (Index == INDEX_NONE)
	{
		Payload.SkeletalMeshReferences.Add(FProperty_SkeletalMeshReference(Name, ConvertedValues));
		return Payload;
	}

	if (!Payload.SkeletalMeshReferences[Index].IsArray)
	{
		Payload.SkeletalMeshReferences.RemoveAt(Index);
		Payload.SkeletalMeshReferences.Add(FProperty_SkeletalMeshReference(Name, ConvertedValues));
		return Payload;
	}

	Payload.SkeletalMeshReferences[Index].Values = ConvertedValues;

	return Payload;
}

void UGameplayInteropFunctionLibrary::GetPayloadSkeletalMeshReference(const FPropertiesCollection& Payload, FName Name, bool& Found, USkeletalMesh*& Value)
{
	Found = false;
	Value = nullptr;

	const FProperty_SkeletalMeshReference* Property = Payload.SkeletalMeshReferences.FindByPredicate
	(
		[Name](const FProperty_SkeletalMeshReference& Entry)
		{
			return Entry.Name == Name && !Entry.IsArray;
		}
	);

	if (!Property || Property->Values.IsEmpty())
	{
		return;
	}

	Value = Property->Values[0];
	Found = true;
}

void UGameplayInteropFunctionLibrary::GetPayloadSkeletalMeshReferenceArray(const FPropertiesCollection& Payload, FName Name, bool& Found, TArray<USkeletalMesh*>& Values)
{
	Found = false;
	Values.Empty();

	const FProperty_SkeletalMeshReference* Property = Payload.SkeletalMeshReferences.FindByPredicate
	(
		[Name](const FProperty_SkeletalMeshReference& Entry)
		{
			return Entry.Name == Name && Entry.IsArray;
		}
	);

	if (!Property)
	{
		return;
	}

	for (const TObjectPtr<USkeletalMesh>& Value : Property->Values)
	{
		Values.Add(Value.Get());
	}

	Found = true;
}


// Sound Reference
FPropertiesCollection& UGameplayInteropFunctionLibrary::AddPayloadSoundReference(FPropertiesCollection& Payload, FName Name, USoundBase* Value)
{
	const int32 Index = Payload.SoundReferences.IndexOfByPredicate
	(
		[Name](const FProperty_SoundReference& Entry)
		{
			return Entry.Name == Name;
		}
	);

	if (Index == INDEX_NONE)
	{
		Payload.SoundReferences.Add(FProperty_SoundReference(Name, Value));
		return Payload;
	}

	if (Payload.SoundReferences[Index].IsArray)
	{
		Payload.SoundReferences.RemoveAt(Index);
		Payload.SoundReferences.Add(FProperty_SoundReference(Name, Value));
		return Payload;
	}

	if (Payload.SoundReferences[Index].Values.IsEmpty())
	{
		Payload.SoundReferences[Index].Values.Add(Value);
	}
	else
	{
		Payload.SoundReferences[Index].Values[0] = Value;
	}

	return Payload;
}

FPropertiesCollection& UGameplayInteropFunctionLibrary::AddPayloadSoundReferenceArray(FPropertiesCollection& Payload, FName Name, const TArray<USoundBase*>& Values)
{
	const int32 Index = Payload.SoundReferences.IndexOfByPredicate
	(
		[Name](const FProperty_SoundReference& Entry)
		{
			return Entry.Name == Name;
		}
	);

	TArray<TObjectPtr<USoundBase>> ConvertedValues;
	for (USoundBase* Value : Values)
	{
		ConvertedValues.Add(Value);
	}

	if (Index == INDEX_NONE)
	{
		Payload.SoundReferences.Add(FProperty_SoundReference(Name, ConvertedValues));
		return Payload;
	}

	if (!Payload.SoundReferences[Index].IsArray)
	{
		Payload.SoundReferences.RemoveAt(Index);
		Payload.SoundReferences.Add(FProperty_SoundReference(Name, ConvertedValues));
		return Payload;
	}

	Payload.SoundReferences[Index].Values = ConvertedValues;

	return Payload;
}

void UGameplayInteropFunctionLibrary::GetPayloadSoundReference(const FPropertiesCollection& Payload, FName Name, bool& Found, USoundBase*& Value)
{
	Found = false;
	Value = nullptr;

	const FProperty_SoundReference* Property = Payload.SoundReferences.FindByPredicate
	(
		[Name](const FProperty_SoundReference& Entry)
		{
			return Entry.Name == Name && !Entry.IsArray;
		}
	);

	if (!Property || Property->Values.IsEmpty())
	{
		return;
	}

	Value = Property->Values[0];
	Found = true;
}

void UGameplayInteropFunctionLibrary::GetPayloadSoundReferenceArray(const FPropertiesCollection& Payload, FName Name, bool& Found, TArray<USoundBase*>& Values)
{
	Found = false;
	Values.Empty();

	const FProperty_SoundReference* Property = Payload.SoundReferences.FindByPredicate
	(
		[Name](const FProperty_SoundReference& Entry)
		{
			return Entry.Name == Name && Entry.IsArray;
		}
	);

	if (!Property)
	{
		return;
	}

	for (const TObjectPtr<USoundBase>& Value : Property->Values)
	{
		Values.Add(Value.Get());
	}

	Found = true;
}


// Niagara System Reference
FPropertiesCollection& UGameplayInteropFunctionLibrary::AddPayloadNiagaraSystemReference(FPropertiesCollection& Payload, FName Name, UNiagaraSystem* Value)
{
	const int32 Index = Payload.NiagaraSystemReferences.IndexOfByPredicate
	(
		[Name](const FProperty_NiagaraSystemReference& Entry)
		{
			return Entry.Name == Name;
		}
	);

	if (Index == INDEX_NONE)
	{
		Payload.NiagaraSystemReferences.Add(FProperty_NiagaraSystemReference(Name, Value));
		return Payload;
	}

	if (Payload.NiagaraSystemReferences[Index].IsArray)
	{
		Payload.NiagaraSystemReferences.RemoveAt(Index);
		Payload.NiagaraSystemReferences.Add(FProperty_NiagaraSystemReference(Name, Value));
		return Payload;
	}

	if (Payload.NiagaraSystemReferences[Index].Values.IsEmpty())
	{
		Payload.NiagaraSystemReferences[Index].Values.Add(Value);
	}
	else
	{
		Payload.NiagaraSystemReferences[Index].Values[0] = Value;
	}

	return Payload;
}

FPropertiesCollection& UGameplayInteropFunctionLibrary::AddPayloadNiagaraSystemReferenceArray(FPropertiesCollection& Payload, FName Name, const TArray<UNiagaraSystem*>& Values)
{
	const int32 Index = Payload.NiagaraSystemReferences.IndexOfByPredicate
	(
		[Name](const FProperty_NiagaraSystemReference& Entry)
		{
			return Entry.Name == Name;
		}
	);

	TArray<TObjectPtr<UNiagaraSystem>> ConvertedValues;
	for (UNiagaraSystem* Value : Values)
	{
		ConvertedValues.Add(Value);
	}

	if (Index == INDEX_NONE)
	{
		Payload.NiagaraSystemReferences.Add(FProperty_NiagaraSystemReference(Name, ConvertedValues));
		return Payload;
	}

	if (!Payload.NiagaraSystemReferences[Index].IsArray)
	{
		Payload.NiagaraSystemReferences.RemoveAt(Index);
		Payload.NiagaraSystemReferences.Add(FProperty_NiagaraSystemReference(Name, ConvertedValues));
		return Payload;
	}

	Payload.NiagaraSystemReferences[Index].Values = ConvertedValues;

	return Payload;
}

void UGameplayInteropFunctionLibrary::GetPayloadNiagaraSystemReference(const FPropertiesCollection& Payload, FName Name, bool& Found, UNiagaraSystem*& Value)
{
	Found = false;
	Value = nullptr;

	const FProperty_NiagaraSystemReference* Property = Payload.NiagaraSystemReferences.FindByPredicate
	(
		[Name](const FProperty_NiagaraSystemReference& Entry)
		{
			return Entry.Name == Name && !Entry.IsArray;
		}
	);

	if (!Property || Property->Values.IsEmpty())
	{
		return;
	}

	Value = Property->Values[0];
	Found = true;
}

void UGameplayInteropFunctionLibrary::GetPayloadNiagaraSystemReferenceArray(const FPropertiesCollection& Payload, FName Name, bool& Found, TArray<UNiagaraSystem*>& Values)
{
	Found = false;
	Values.Empty();

	const FProperty_NiagaraSystemReference* Property = Payload.NiagaraSystemReferences.FindByPredicate
	(
		[Name](const FProperty_NiagaraSystemReference& Entry)
		{
			return Entry.Name == Name && Entry.IsArray;
		}
	);

	if (!Property)
	{
		return;
	}

	for (const TObjectPtr<UNiagaraSystem>& Value : Property->Values)
	{
		Values.Add(Value.Get());
	}

	Found = true;
}

#pragma endregion

bool UGameplayInteropFunctionLibrary::SendQuery(AActor* Target, AActor* QuerySource, FName QueryName, const FPropertiesCollection& Payload, FPropertiesCollection& QueryResult, FString& Message)
{
	QueryResult = FPropertiesCollection();

	if (!IsValid(Target))
	{
		Message = TEXT("Invalid Target");
		return false;
	}

	if (!IsValid(QuerySource))
	{
		Message = TEXT("Invalid QuerySource");
		return false;
	}

	if (QueryName.IsNone())
	{
		Message = TEXT("Invalid Name");
		return false;
	}

	UGameplayInteropComponent* GameplayInteropComponent = UGameplayInteropFunctionLibrary::GetGameplayInteropComponent(Target);

	if (!IsValid(GameplayInteropComponent))
	{
		Message = TEXT("No GameplayInteropComponent present on Target Actor!");
		return false;
	}

	bool QuerySuccess = false;
	GameplayInteropComponent->SendQuery(QuerySource, QueryName, Payload, QuerySuccess, QueryResult);
	Message = TEXT("Query sent!");
	return QuerySuccess;
}

bool UGameplayInteropFunctionLibrary::SendCommonQuery(AActor* Target, AActor* QuerySource, EGameplayInteropCommonQueries CommonQuery, const FPropertiesCollection& Payload, FPropertiesCollection& QueryResult, FString& Message)
{
	QueryResult = FPropertiesCollection();

	if (!IsValid(Target))
	{
		Message = TEXT("Invalid Target");
		return false;
	}

	if (!IsValid(QuerySource))
	{
		Message = TEXT("Invalid QuerySource");
		return false;
	}

	if (CommonQuery >= EGameplayInteropCommonQueries::MAX)
	{
		Message = TEXT("Invalid CommonQuery");
		return false;
	}

	UGameplayInteropComponent* GameplayInteropComponent = UGameplayInteropFunctionLibrary::GetGameplayInteropComponent(Target);

	if (!IsValid(GameplayInteropComponent))
	{
		Message = TEXT("No GameplayInteropComponent present on Target Actor!");
		return false;
	}

	bool QuerySuccess = false;
	GameplayInteropComponent->SendCommonQuery(QuerySource, CommonQuery, Payload, QuerySuccess, QueryResult);
	Message = TEXT("Query sent!");
	return QuerySuccess;
}
