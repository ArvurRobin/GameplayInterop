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

/*
bool UGameplayInteropFunctionLibrary::SendCommand(AActor* Target, UGameplayInteropComponent* Origin, FName Name, bool Reliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }
	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle)) { if (Reliable) { Handle->SendCommandReliable(Target, Origin, Name); } else { Handle->SendCommandUnreliable(Target, Origin, Name); } Message = TEXT("Call successful!"); return true; }
	UGameplayInteropComponent* Comp = GetCommunicationComponent(Target);
	if (!IsValid(Comp)) { Message = HandleError; return false; }
	Comp->SendCommand(Origin, Name);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}
*/