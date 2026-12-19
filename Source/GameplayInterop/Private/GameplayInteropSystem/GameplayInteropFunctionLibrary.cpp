/*
Copyright © 2027 Arvur GmbH / Robin Hasenbach.
*/

#include "GameplayInteropSystem/GameplayInteropFunctionLibrary.h"
#include "GameplayInteropSystem/GameplayInteropComponent.h"
#include "GameplayInteropGeneralFunctionLibrary.h"
#include "GameplayInteropPlayerHandle.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/PlayerState.h"
#include "Kismet/GameplayStatics.h"

bool UGameplayInteropFunctionLibrary::CheckForCommunicationComponent(const AActor* Actor)
{
	if (!IsValid(Actor))
	{
		return false;
	}

	return IsValid(Actor->GetComponentByClass<UGameplayInteropComponent>());
}

UGameplayInteropComponent* UGameplayInteropFunctionLibrary::GetCommunicationComponent(const AActor* Actor)
{
	if (!IsValid(Actor))
	{
		return nullptr;
	}

	return Actor->FindComponentByClass<UGameplayInteropComponent>();
}

bool UGameplayInteropFunctionLibrary::GetNameFromCommonCommand(const EGameplayInteropCommonActions Command, FName& Name)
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
	default:
		Name = NAME_None;
		return false;
	}
}

bool UGameplayInteropFunctionLibrary::IsCommandNameKnownAsCommonCommand(const FName CommandName, EGameplayInteropCommonActions& Command)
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
	return false;
}

bool UGameplayInteropFunctionLibrary::GetNameFromCommonDataFloat(const EGameplayInteropCommonActionsFloat Data, FName& Name)
{
	switch (Data)
	{
	case EGameplayInteropCommonActionsFloat::Damage: Name = TEXT("Damage"); return true;
	case EGameplayInteropCommonActionsFloat::Heal: Name = TEXT("Heal"); return true;
	case EGameplayInteropCommonActionsFloat::Repair: Name = TEXT("Repair"); return true;
	default: Name = NAME_None; return false;
	}
}

bool UGameplayInteropFunctionLibrary::IsDataNameKnownAsCommonDataFloat(const FName DataName, EGameplayInteropCommonActionsFloat& Data)
{
	Data = EGameplayInteropCommonActionsFloat::MAX;
	if (DataName == TEXT("Damage")) { Data = EGameplayInteropCommonActionsFloat::Damage; return true; }
	if (DataName == TEXT("Heal")) { Data = EGameplayInteropCommonActionsFloat::Heal; return true; }
	if (DataName == TEXT("Repair")) { Data = EGameplayInteropCommonActionsFloat::Repair; return true; }
	return false;
}

bool UGameplayInteropFunctionLibrary::GetNameFromCommonDataString(const EGameplayInteropCommonActionsString Data, FName& Name)
{
	switch (Data)
	{
	case EGameplayInteropCommonActionsString::SetHoldingStyle: Name = TEXT("SetHoldingStyle"); return true;
	default: Name = NAME_None; return false;
	}
}

bool UGameplayInteropFunctionLibrary::IsDataNameKnownAsCommonDataString(const FName DataName, EGameplayInteropCommonActionsString& Data)
{
	Data = EGameplayInteropCommonActionsString::MAX;
	if (DataName == TEXT("SetHoldingStyle")) { Data = EGameplayInteropCommonActionsString::SetHoldingStyle; return true; }
	return false;
}

bool UGameplayInteropFunctionLibrary::GetNameFromCommonDataVector(const EGameplayInteropCommonDataVector Data, FName& Name)
{
	switch (Data)
	{
	case EGameplayInteropCommonDataVector::SetTargetLocation: Name = TEXT("SetTargetLocation"); return true;
	case EGameplayInteropCommonDataVector::SetOriginLocation: Name = TEXT("SetOriginLocation"); return true;
	default: Name = NAME_None; return false;
	}
}

bool UGameplayInteropFunctionLibrary::IsDataNameKnownAsCommonDataVector(const FName DataName, EGameplayInteropCommonDataVector& Data)
{
	Data = EGameplayInteropCommonDataVector::MAX;
	if (DataName == TEXT("SetTargetLocation")) { Data = EGameplayInteropCommonDataVector::SetTargetLocation; return true; }
	if (DataName == TEXT("SetOriginLocation")) { Data = EGameplayInteropCommonDataVector::SetOriginLocation; return true; }
	return false;
}

bool UGameplayInteropFunctionLibrary::GetNameFromCommonDataTransform(const EGameplayInteropCommonDataTransform Data, FName& Name)
{
	switch (Data)
	{
	case EGameplayInteropCommonDataTransform::DropAtTransform: Name = TEXT("DropAtTransform"); return true;
	default: Name = NAME_None; return false;
	}
}

bool UGameplayInteropFunctionLibrary::IsDataNameKnownAsCommonDataTransform(const FName DataName, EGameplayInteropCommonDataTransform& Data)
{
	Data = EGameplayInteropCommonDataTransform::MAX;
	if (DataName == TEXT("DropAtTransform")) { Data = EGameplayInteropCommonDataTransform::DropAtTransform; return true; }
	return false;
}

bool UGameplayInteropFunctionLibrary::GetNameFromCommonDataActorObjectReference(const EGameplayInteropCommonDataActorObjectReference Data, FName& Name)
{
	switch (Data)
	{
	case EGameplayInteropCommonDataActorObjectReference::PickedUp: Name = TEXT("PickedUp"); return true;
	case EGameplayInteropCommonDataActorObjectReference::TransferTo: Name = TEXT("TransferTo"); return true;
	case EGameplayInteropCommonDataActorObjectReference::StartFollow: Name = TEXT("StartFollow"); return true;
	default: Name = NAME_None; return false;
	}
}

bool UGameplayInteropFunctionLibrary::IsDataNameKnownAsCommonDataActorObjectReference(const FName DataName, EGameplayInteropCommonDataActorObjectReference& Data)
{
	Data = EGameplayInteropCommonDataActorObjectReference::MAX;
	if (DataName == TEXT("PickedUp")) { Data = EGameplayInteropCommonDataActorObjectReference::PickedUp; return true; }
	if (DataName == TEXT("TransferTo")) { Data = EGameplayInteropCommonDataActorObjectReference::TransferTo; return true; }
	if (DataName == TEXT("StartFollow")) { Data = EGameplayInteropCommonDataActorObjectReference::StartFollow; return true; }
	return false;
}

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

bool UGameplayInteropFunctionLibrary::SendBool(AActor* Target, UGameplayInteropComponent* Origin, FName Name, bool Value, bool Reliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }
	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle)) { if (Reliable) { Handle->SendBoolReliable(Target, Origin, Name, Value); } else { Handle->SendBoolUnreliable(Target, Origin, Name, Value); } Message = TEXT("Call successful!"); return true; }
	UGameplayInteropComponent* Comp = GetCommunicationComponent(Target);
	if (!IsValid(Comp)) { Message = HandleError; return false; }
	Comp->SendBool(Origin, Name, Value);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UGameplayInteropFunctionLibrary::SendByte(AActor* Target, UGameplayInteropComponent* Origin, FName Name, uint8 Value, bool Reliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }
	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle)) { if (Reliable) { Handle->SendByteReliable(Target, Origin, Name, Value); } else { Handle->SendByteUnreliable(Target, Origin, Name, Value); } Message = TEXT("Call successful!"); return true; }
	UGameplayInteropComponent* Comp = GetCommunicationComponent(Target);
	if (!IsValid(Comp)) { Message = HandleError; return false; }
	Comp->SendByte(Origin, Name, Value);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UGameplayInteropFunctionLibrary::SendInteger(AActor* Target, UGameplayInteropComponent* Origin, FName Name, int32 Value, bool Reliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }
	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle)) { if (Reliable) { Handle->SendIntegerReliable(Target, Origin, Name, Value); } else { Handle->SendIntegerUnreliable(Target, Origin, Name, Value); } Message = TEXT("Call successful!"); return true; }
	UGameplayInteropComponent* Comp = GetCommunicationComponent(Target);
	if (!IsValid(Comp)) { Message = HandleError; return false; }
	Comp->SendInteger(Origin, Name, Value);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UGameplayInteropFunctionLibrary::SendFloat(AActor* Target, UGameplayInteropComponent* Origin, FName Name, double Value, bool Reliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }
	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle)) { if (Reliable) { Handle->SendFloatReliable(Target, Origin, Name, Value); } else { Handle->SendFloatUnreliable(Target, Origin, Name, Value); } Message = TEXT("Call successful!"); return true; }
	UGameplayInteropComponent* Comp = GetCommunicationComponent(Target);
	if (!IsValid(Comp)) { Message = HandleError; return false; }
	Comp->SendFloat(Origin, Name, Value);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UGameplayInteropFunctionLibrary::SendString(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const FString& Value, bool Reliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }
	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle)) { if (Reliable) { Handle->SendStringReliable(Target, Origin, Name, Value); } else { Handle->SendStringUnreliable(Target, Origin, Name, Value); } Message = TEXT("Call successful!"); return true; }
	UGameplayInteropComponent* Comp = GetCommunicationComponent(Target);
	if (!IsValid(Comp)) { Message = HandleError; return false; }
	Comp->SendString(Origin, Name, Value);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UGameplayInteropFunctionLibrary::SendVector(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const FVector& Value, bool Reliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }
	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle)) { if (Reliable) { Handle->SendVectorReliable(Target, Origin, Name, Value); } else { Handle->SendVectorUnreliable(Target, Origin, Name, Value); } Message = TEXT("Call successful!"); return true; }
	UGameplayInteropComponent* Comp = GetCommunicationComponent(Target);
	if (!IsValid(Comp)) { Message = HandleError; return false; }
	Comp->SendVector(Origin, Name, Value);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UGameplayInteropFunctionLibrary::SendRotator(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const FRotator& Value, bool Reliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }
	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle)) { if (Reliable) { Handle->SendRotatorReliable(Target, Origin, Name, Value); } else { Handle->SendRotatorUnreliable(Target, Origin, Name, Value); } Message = TEXT("Call successful!"); return true; }
	UGameplayInteropComponent* Comp = GetCommunicationComponent(Target);
	if (!IsValid(Comp)) { Message = HandleError; return false; }
	Comp->SendRotator(Origin, Name, Value);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UGameplayInteropFunctionLibrary::SendTransform(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const FTransform& Value, bool Reliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }
	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle)) { if (Reliable) { Handle->SendTransformReliable(Target, Origin, Name, Value); } else { Handle->SendTransformUnreliable(Target, Origin, Name, Value); } Message = TEXT("Call successful!"); return true; }
	UGameplayInteropComponent* Comp = GetCommunicationComponent(Target);
	if (!IsValid(Comp)) { Message = HandleError; return false; }
	Comp->SendTransform(Origin, Name, Value);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UGameplayInteropFunctionLibrary::SendLinearColor(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const FLinearColor& Value, bool Reliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }
	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle)) { if (Reliable) { Handle->SendLinearColorReliable(Target, Origin, Name, Value); } else { Handle->SendLinearColorUnreliable(Target, Origin, Name, Value); } Message = TEXT("Call successful!"); return true; }
	UGameplayInteropComponent* Comp = GetCommunicationComponent(Target);
	if (!IsValid(Comp)) { Message = HandleError; return false; }
	Comp->SendLinearColor(Origin, Name, Value);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UGameplayInteropFunctionLibrary::SendActorObjectReference(AActor* Target, UGameplayInteropComponent* Origin, FName Name, AActor* Value, bool Reliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }
	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle)) { if (Reliable) { Handle->SendActorObjectReferenceReliable(Target, Origin, Name, Value); } else { Handle->SendActorObjectReferenceUnreliable(Target, Origin, Name, Value); } Message = TEXT("Call successful!"); return true; }
	UGameplayInteropComponent* Comp = GetCommunicationComponent(Target);
	if (!IsValid(Comp)) { Message = HandleError; return false; }
	Comp->SendActorObjectReference(Origin, Name, Value);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UGameplayInteropFunctionLibrary::SendActorClassReference(AActor* Target, UGameplayInteropComponent* Origin, FName Name, TSubclassOf<AActor> Value, bool Reliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }
	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle)) { if (Reliable) { Handle->SendActorClassReferenceReliable(Target, Origin, Name, Value); } else { Handle->SendActorClassReferenceUnreliable(Target, Origin, Name, Value); } Message = TEXT("Call successful!"); return true; }
	UGameplayInteropComponent* Comp = GetCommunicationComponent(Target);
	if (!IsValid(Comp)) { Message = HandleError; return false; }
	Comp->SendActorClassReference(Origin, Name, Value);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UGameplayInteropFunctionLibrary::SendObjectReference(AActor* Target, UGameplayInteropComponent* Origin, FName Name, UObject* Value, bool Reliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }
	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle)) { if (Reliable) { Handle->SendObjectReferenceReliable(Target, Origin, Name, Value); } else { Handle->SendObjectReferenceUnreliable(Target, Origin, Name, Value); } Message = TEXT("Call successful!"); return true; }
	UGameplayInteropComponent* Comp = GetCommunicationComponent(Target);
	if (!IsValid(Comp)) { Message = HandleError; return false; }
	Comp->SendObjectReference(Origin, Name, Value);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UGameplayInteropFunctionLibrary::SendObjectClassReference(AActor* Target, UGameplayInteropComponent* Origin, FName Name, TSubclassOf<UObject> Value, bool Reliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }
	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle)) { if (Reliable) { Handle->SendObjectClassReferenceReliable(Target, Origin, Name, Value); } else { Handle->SendObjectClassReferenceUnreliable(Target, Origin, Name, Value); } Message = TEXT("Call successful!"); return true; }
	UGameplayInteropComponent* Comp = GetCommunicationComponent(Target);
	if (!IsValid(Comp)) { Message = HandleError; return false; }
	Comp->SendObjectClassReference(Origin, Name, Value);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UGameplayInteropFunctionLibrary::SendActorComponentObjectReference(AActor* Target, UGameplayInteropComponent* Origin, FName Name, UActorComponent* Value, bool Reliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }
	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle)) { if (Reliable) { Handle->SendActorComponentObjectReferenceReliable(Target, Origin, Name, Value); } else { Handle->SendActorComponentObjectReferenceUnreliable(Target, Origin, Name, Value); } Message = TEXT("Call successful!"); return true; }
	UGameplayInteropComponent* Comp = GetCommunicationComponent(Target);
	if (!IsValid(Comp)) { Message = HandleError; return false; }
	Comp->SendActorComponentObjectReference(Origin, Name, Value);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UGameplayInteropFunctionLibrary::SendActorComponentClassReference(AActor* Target, UGameplayInteropComponent* Origin, FName Name, TSubclassOf<UActorComponent> Value, bool Reliable, FString& Message)
{
	if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; }
	if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; }
	FString HandleError;
	AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError);
	if (IsValid(Handle)) { if (Reliable) { Handle->SendActorComponentClassReferenceReliable(Target, Origin, Name, Value); } else { Handle->SendActorComponentClassReferenceUnreliable(Target, Origin, Name, Value); } Message = TEXT("Call successful!"); return true; }
	UGameplayInteropComponent* Comp = GetCommunicationComponent(Target);
	if (!IsValid(Comp)) { Message = HandleError; return false; }
	Comp->SendActorComponentClassReference(Origin, Name, Value);
	Message = TEXT("Call successful! (But no Player Handle found...)");
	return true;
}

bool UGameplayInteropFunctionLibrary::SendBoolArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<bool>& Values, bool Reliable, FString& Message) { if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; } if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; } FString HandleError; AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError); if (IsValid(Handle)) { if (Reliable) { Handle->SendBoolArrayReliable(Target, Origin, Name, Values); } else { Handle->SendBoolArrayUnreliable(Target, Origin, Name, Values); } Message = TEXT("Call successful!"); return true; } UGameplayInteropComponent* Comp = GetCommunicationComponent(Target); if (!IsValid(Comp)) { Message = HandleError; return false; } Comp->SendBoolArray(Origin, Name, Values); Message = TEXT("Call successful! (But no Player Handle found...)"); return true; }
bool UGameplayInteropFunctionLibrary::SendByteArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<uint8>& Values, bool Reliable, FString& Message) { if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; } if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; } FString HandleError; AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError); if (IsValid(Handle)) { if (Reliable) { Handle->SendByteArrayReliable(Target, Origin, Name, Values); } else { Handle->SendByteArrayUnreliable(Target, Origin, Name, Values); } Message = TEXT("Call successful!"); return true; } UGameplayInteropComponent* Comp = GetCommunicationComponent(Target); if (!IsValid(Comp)) { Message = HandleError; return false; } Comp->SendByteArray(Origin, Name, Values); Message = TEXT("Call successful! (But no Player Handle found...)"); return true; }
bool UGameplayInteropFunctionLibrary::SendIntegerArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<int32>& Values, bool Reliable, FString& Message) { if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; } if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; } FString HandleError; AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError); if (IsValid(Handle)) { if (Reliable) { Handle->SendIntegerArrayReliable(Target, Origin, Name, Values); } else { Handle->SendIntegerArrayUnreliable(Target, Origin, Name, Values); } Message = TEXT("Call successful!"); return true; } UGameplayInteropComponent* Comp = GetCommunicationComponent(Target); if (!IsValid(Comp)) { Message = HandleError; return false; } Comp->SendIntegerArray(Origin, Name, Values); Message = TEXT("Call successful! (But no Player Handle found...)"); return true; }
bool UGameplayInteropFunctionLibrary::SendInteger64Array(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<int64>& Values, bool Reliable, FString& Message) { if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; } if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; } FString HandleError; AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError); if (IsValid(Handle)) { if (Reliable) { Handle->SendInteger64ArrayReliable(Target, Origin, Name, Values); } else { Handle->SendInteger64ArrayUnreliable(Target, Origin, Name, Values); } Message = TEXT("Call successful!"); return true; } UGameplayInteropComponent* Comp = GetCommunicationComponent(Target); if (!IsValid(Comp)) { Message = HandleError; return false; } Comp->SendInteger64Array(Origin, Name, Values); Message = TEXT("Call successful! (But no Player Handle found...)"); return true; }
bool UGameplayInteropFunctionLibrary::SendFloatArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<double>& Values, bool Reliable, FString& Message) { if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; } if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; } FString HandleError; AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError); if (IsValid(Handle)) { if (Reliable) { Handle->SendFloatArrayReliable(Target, Origin, Name, Values); } else { Handle->SendFloatArrayUnreliable(Target, Origin, Name, Values); } Message = TEXT("Call successful!"); return true; } UGameplayInteropComponent* Comp = GetCommunicationComponent(Target); if (!IsValid(Comp)) { Message = HandleError; return false; } Comp->SendFloatArray(Origin, Name, Values); Message = TEXT("Call successful! (But no Player Handle found...)"); return true; }
bool UGameplayInteropFunctionLibrary::SendStringArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<FString>& Values, bool Reliable, FString& Message) { if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; } if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; } FString HandleError; AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError); if (IsValid(Handle)) { if (Reliable) { Handle->SendStringArrayReliable(Target, Origin, Name, Values); } else { Handle->SendStringArrayUnreliable(Target, Origin, Name, Values); } Message = TEXT("Call successful!"); return true; } UGameplayInteropComponent* Comp = GetCommunicationComponent(Target); if (!IsValid(Comp)) { Message = HandleError; return false; } Comp->SendStringArray(Origin, Name, Values); Message = TEXT("Call successful! (But no Player Handle found...)"); return true; }
bool UGameplayInteropFunctionLibrary::SendVectorArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<FVector>& Values, bool Reliable, FString& Message) { if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; } if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; } FString HandleError; AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError); if (IsValid(Handle)) { if (Reliable) { Handle->SendVectorArrayReliable(Target, Origin, Name, Values); } else { Handle->SendVectorArrayUnreliable(Target, Origin, Name, Values); } Message = TEXT("Call successful!"); return true; } UGameplayInteropComponent* Comp = GetCommunicationComponent(Target); if (!IsValid(Comp)) { Message = HandleError; return false; } Comp->SendVectorArray(Origin, Name, Values); Message = TEXT("Call successful! (But no Player Handle found...)"); return true; }
bool UGameplayInteropFunctionLibrary::SendRotatorArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<FRotator>& Values, bool Reliable, FString& Message) { if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; } if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; } FString HandleError; AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError); if (IsValid(Handle)) { if (Reliable) { Handle->SendRotatorArrayReliable(Target, Origin, Name, Values); } else { Handle->SendRotatorArrayUnreliable(Target, Origin, Name, Values); } Message = TEXT("Call successful!"); return true; } UGameplayInteropComponent* Comp = GetCommunicationComponent(Target); if (!IsValid(Comp)) { Message = HandleError; return false; } Comp->SendRotatorArray(Origin, Name, Values); Message = TEXT("Call successful! (But no Player Handle found...)"); return true; }
bool UGameplayInteropFunctionLibrary::SendTransformArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<FTransform>& Values, bool Reliable, FString& Message) { if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; } if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; } FString HandleError; AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError); if (IsValid(Handle)) { if (Reliable) { Handle->SendTransformArrayReliable(Target, Origin, Name, Values); } else { Handle->SendTransformArrayUnreliable(Target, Origin, Name, Values); } Message = TEXT("Call successful!"); return true; } UGameplayInteropComponent* Comp = GetCommunicationComponent(Target); if (!IsValid(Comp)) { Message = HandleError; return false; } Comp->SendTransformArray(Origin, Name, Values); Message = TEXT("Call successful! (But no Player Handle found...)"); return true; }
bool UGameplayInteropFunctionLibrary::SendVector2DArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<FVector2D>& Values, bool Reliable, FString& Message) { if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; } if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; } FString HandleError; AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError); if (IsValid(Handle)) { if (Reliable) { Handle->SendVector2DArrayReliable(Target, Origin, Name, Values); } else { Handle->SendVector2DArrayUnreliable(Target, Origin, Name, Values); } Message = TEXT("Call successful!"); return true; } UGameplayInteropComponent* Comp = GetCommunicationComponent(Target); if (!IsValid(Comp)) { Message = HandleError; return false; } Comp->SendVector2DArray(Origin, Name, Values); Message = TEXT("Call successful! (But no Player Handle found...)"); return true; }
bool UGameplayInteropFunctionLibrary::SendLinearColorArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<FLinearColor>& Values, bool Reliable, FString& Message) { if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; } if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; } FString HandleError; AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError); if (IsValid(Handle)) { if (Reliable) { Handle->SendLinearColorArrayReliable(Target, Origin, Name, Values); } else { Handle->SendLinearColorArrayUnreliable(Target, Origin, Name, Values); } Message = TEXT("Call successful!"); return true; } UGameplayInteropComponent* Comp = GetCommunicationComponent(Target); if (!IsValid(Comp)) { Message = HandleError; return false; } Comp->SendLinearColorArray(Origin, Name, Values); Message = TEXT("Call successful! (But no Player Handle found...)"); return true; }
bool UGameplayInteropFunctionLibrary::SendActorObjectReferenceArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<AActor*>& Values, bool Reliable, FString& Message) { if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; } if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; } FString HandleError; AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError); if (IsValid(Handle)) { if (Reliable) { Handle->SendActorObjectReferenceArrayReliable(Target, Origin, Name, Values); } else { Handle->SendActorObjectReferenceArrayUnreliable(Target, Origin, Name, Values); } Message = TEXT("Call successful!"); return true; } UGameplayInteropComponent* Comp = GetCommunicationComponent(Target); if (!IsValid(Comp)) { Message = HandleError; return false; } Comp->SendActorObjectReferenceArray(Origin, Name, Values); Message = TEXT("Call successful! (But no Player Handle found...)"); return true; }
bool UGameplayInteropFunctionLibrary::SendActorClassReferenceArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<TSubclassOf<AActor>>& Values, bool Reliable, FString& Message) { if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; } if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; } FString HandleError; AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError); if (IsValid(Handle)) { if (Reliable) { Handle->SendActorClassReferenceArrayReliable(Target, Origin, Name, Values); } else { Handle->SendActorClassReferenceArrayUnreliable(Target, Origin, Name, Values); } Message = TEXT("Call successful!"); return true; } UGameplayInteropComponent* Comp = GetCommunicationComponent(Target); if (!IsValid(Comp)) { Message = HandleError; return false; } Comp->SendActorClassReferenceArray(Origin, Name, Values); Message = TEXT("Call successful! (But no Player Handle found...)"); return true; }
bool UGameplayInteropFunctionLibrary::SendObjectReferenceArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<UObject*>& Values, bool Reliable, FString& Message) { if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; } if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; } FString HandleError; AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError); if (IsValid(Handle)) { if (Reliable) { Handle->SendObjectReferenceArrayReliable(Target, Origin, Name, Values); } else { Handle->SendObjectReferenceArrayUnreliable(Target, Origin, Name, Values); } Message = TEXT("Call successful!"); return true; } UGameplayInteropComponent* Comp = GetCommunicationComponent(Target); if (!IsValid(Comp)) { Message = HandleError; return false; } Comp->SendObjectReferenceArray(Origin, Name, Values); Message = TEXT("Call successful! (But no Player Handle found...)"); return true; }
bool UGameplayInteropFunctionLibrary::SendObjectClassReferenceArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<TSubclassOf<UObject>>& Values, bool Reliable, FString& Message) { if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; } if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; } FString HandleError; AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError); if (IsValid(Handle)) { if (Reliable) { Handle->SendObjectClassReferenceArrayReliable(Target, Origin, Name, Values); } else { Handle->SendObjectClassReferenceArrayUnreliable(Target, Origin, Name, Values); } Message = TEXT("Call successful!"); return true; } UGameplayInteropComponent* Comp = GetCommunicationComponent(Target); if (!IsValid(Comp)) { Message = HandleError; return false; } Comp->SendObjectClassReferenceArray(Origin, Name, Values); Message = TEXT("Call successful! (But no Player Handle found...)"); return true; }
bool UGameplayInteropFunctionLibrary::SendActorComponentObjectReferenceArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<UActorComponent*>& Values, bool Reliable, FString& Message) { if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; } if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; } FString HandleError; AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError); if (IsValid(Handle)) { if (Reliable) { Handle->SendActorComponentObjectReferenceArrayReliable(Target, Origin, Name, Values); } else { Handle->SendActorComponentObjectReferenceArrayUnreliable(Target, Origin, Name, Values); } Message = TEXT("Call successful!"); return true; } UGameplayInteropComponent* Comp = GetCommunicationComponent(Target); if (!IsValid(Comp)) { Message = HandleError; return false; } Comp->SendActorComponentObjectReferenceArray(Origin, Name, Values); Message = TEXT("Call successful! (But no Player Handle found...)"); return true; }
bool UGameplayInteropFunctionLibrary::SendActorComponentClassReferenceArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<TSubclassOf<UActorComponent>>& Values, bool Reliable, FString& Message) { if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; } if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; } FString HandleError; AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError); if (IsValid(Handle)) { if (Reliable) { Handle->SendActorComponentClassReferenceArrayReliable(Target, Origin, Name, Values); } else { Handle->SendActorComponentClassReferenceArrayUnreliable(Target, Origin, Name, Values); } Message = TEXT("Call successful!"); return true; } UGameplayInteropComponent* Comp = GetCommunicationComponent(Target); if (!IsValid(Comp)) { Message = HandleError; return false; } Comp->SendActorComponentClassReferenceArray(Origin, Name, Values); Message = TEXT("Call successful! (But no Player Handle found...)"); return true; }
bool UGameplayInteropFunctionLibrary::SendTexture2DReferenceArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<UTexture2D*>& Values, bool Reliable, FString& Message) { if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; } if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; } FString HandleError; AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError); if (IsValid(Handle)) { if (Reliable) { Handle->SendTexture2DReferenceArrayReliable(Target, Origin, Name, Values); } else { Handle->SendTexture2DReferenceArrayUnreliable(Target, Origin, Name, Values); } Message = TEXT("Call successful!"); return true; } UGameplayInteropComponent* Comp = GetCommunicationComponent(Target); if (!IsValid(Comp)) { Message = HandleError; return false; } Comp->SendTexture2DReferenceArray(Origin, Name, Values); Message = TEXT("Call successful! (But no Player Handle found...)"); return true; }
bool UGameplayInteropFunctionLibrary::SendMaterialReferenceArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<UMaterialInterface*>& Values, bool Reliable, FString& Message) { if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; } if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; } FString HandleError; AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError); if (IsValid(Handle)) { if (Reliable) { Handle->SendMaterialReferenceArrayReliable(Target, Origin, Name, Values); } else { Handle->SendMaterialReferenceArrayUnreliable(Target, Origin, Name, Values); } Message = TEXT("Call successful!"); return true; } UGameplayInteropComponent* Comp = GetCommunicationComponent(Target); if (!IsValid(Comp)) { Message = HandleError; return false; } Comp->SendMaterialReferenceArray(Origin, Name, Values); Message = TEXT("Call successful! (But no Player Handle found...)"); return true; }
bool UGameplayInteropFunctionLibrary::SendStaticMeshReferenceArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<UStaticMesh*>& Values, bool Reliable, FString& Message) { if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; } if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; } FString HandleError; AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError); if (IsValid(Handle)) { if (Reliable) { Handle->SendStaticMeshReferenceArrayReliable(Target, Origin, Name, Values); } else { Handle->SendStaticMeshReferenceArrayUnreliable(Target, Origin, Name, Values); } Message = TEXT("Call successful!"); return true; } UGameplayInteropComponent* Comp = GetCommunicationComponent(Target); if (!IsValid(Comp)) { Message = HandleError; return false; } Comp->SendStaticMeshReferenceArray(Origin, Name, Values); Message = TEXT("Call successful! (But no Player Handle found...)"); return true; }
bool UGameplayInteropFunctionLibrary::SendSkeletalMeshReferenceArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<USkeletalMesh*>& Values, bool Reliable, FString& Message) { if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; } if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; } FString HandleError; AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError); if (IsValid(Handle)) { if (Reliable) { Handle->SendSkeletalMeshReferenceArrayReliable(Target, Origin, Name, Values); } else { Handle->SendSkeletalMeshReferenceArrayUnreliable(Target, Origin, Name, Values); } Message = TEXT("Call successful!"); return true; } UGameplayInteropComponent* Comp = GetCommunicationComponent(Target); if (!IsValid(Comp)) { Message = HandleError; return false; } Comp->SendSkeletalMeshReferenceArray(Origin, Name, Values); Message = TEXT("Call successful! (But no Player Handle found...)"); return true; }
bool UGameplayInteropFunctionLibrary::SendSoundReferenceArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<USoundBase*>& Values, bool Reliable, FString& Message) { if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; } if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; } FString HandleError; AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError); if (IsValid(Handle)) { if (Reliable) { Handle->SendSoundReferenceArrayReliable(Target, Origin, Name, Values); } else { Handle->SendSoundReferenceArrayUnreliable(Target, Origin, Name, Values); } Message = TEXT("Call successful!"); return true; } UGameplayInteropComponent* Comp = GetCommunicationComponent(Target); if (!IsValid(Comp)) { Message = HandleError; return false; } Comp->SendSoundReferenceArray(Origin, Name, Values); Message = TEXT("Call successful! (But no Player Handle found...)"); return true; }
bool UGameplayInteropFunctionLibrary::SendNiagaraSystemReferenceArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<UNiagaraSystem*>& Values, bool Reliable, FString& Message) { if (!IsValid(Target)) { Message = TEXT("Invalid Target"); return false; } if (Name.IsNone()) { Message = TEXT("Invalid Name"); return false; } FString HandleError; AGameplayInteropPlayerHandle* Handle = UGameplayInteropGeneralFunctionLibrary::FindPlayerHandle(Target, HandleError); if (IsValid(Handle)) { if (Reliable) { Handle->SendNiagaraSystemReferenceArrayReliable(Target, Origin, Name, Values); } else { Handle->SendNiagaraSystemReferenceArrayUnreliable(Target, Origin, Name, Values); } Message = TEXT("Call successful!"); return true; } UGameplayInteropComponent* Comp = GetCommunicationComponent(Target); if (!IsValid(Comp)) { Message = HandleError; return false; } Comp->SendNiagaraSystemReferenceArray(Origin, Name, Values); Message = TEXT("Call successful! (But no Player Handle found...)"); return true; }

bool UGameplayInteropFunctionLibrary::SendCommonCommand(AActor* Target, UGameplayInteropComponent* Origin, EGameplayInteropCommonActions Command, bool Reliable, FString& Message)
{
	FName CommandName;
	if (!GetNameFromCommonCommand(Command, CommandName)) { Message = TEXT("Unknown Common Command"); return false; }
	return SendCommand(Target, Origin, CommandName, Reliable, Message);
}

bool UGameplayInteropFunctionLibrary::SendCommonFloat(AActor* Target, UGameplayInteropComponent* Origin, EGameplayInteropCommonActionsFloat Data, double Value, bool Reliable, FString& Message)
{
	FName DataName;
	if (!GetNameFromCommonDataFloat(Data, DataName)) { Message = TEXT("Unknown Common Float Data"); return false; }
	return SendFloat(Target, Origin, DataName, Value, Reliable, Message);
}

bool UGameplayInteropFunctionLibrary::SendCommonString(AActor* Target, UGameplayInteropComponent* Origin, EGameplayInteropCommonActionsString Data, FString Value, bool Reliable, FString& Message)
{
	FName DataName;
	if (!GetNameFromCommonDataString(Data, DataName)) { Message = TEXT("Unknown Common String Data"); return false; }
	return SendString(Target, Origin, DataName, Value, Reliable, Message);
}

bool UGameplayInteropFunctionLibrary::SendCommonVector(AActor* Target, UGameplayInteropComponent* Origin, EGameplayInteropCommonDataVector Data, FVector Value, bool Reliable, FString& Message)
{
	FName DataName;
	if (!GetNameFromCommonDataVector(Data, DataName)) { Message = TEXT("Unknown Common Vector Data"); return false; }
	return SendVector(Target, Origin, DataName, Value, Reliable, Message);
}

bool UGameplayInteropFunctionLibrary::SendCommonTransform(AActor* Target, UGameplayInteropComponent* Origin, EGameplayInteropCommonDataTransform Data, FTransform Value, bool Reliable, FString& Message)
{
	FName DataName;
	if (!GetNameFromCommonDataTransform(Data, DataName)) { Message = TEXT("Unknown Common Transform Data"); return false; }
	return SendTransform(Target, Origin, DataName, Value, Reliable, Message);
}

bool UGameplayInteropFunctionLibrary::SendCommonActorObjectReference(AActor* Target, UGameplayInteropComponent* Origin, EGameplayInteropCommonDataActorObjectReference Data, AActor* Value, bool Reliable, FString& Message)
{
	FName DataName;
	if (!GetNameFromCommonDataActorObjectReference(Data, DataName)) { Message = TEXT("Unknown Common Actor Object Reference Data"); return false; }
	return SendActorObjectReference(Target, Origin, DataName, Value, Reliable, Message);
}