//	Copyright © 2027 Robin Hasenbach
//	SPDX-License-Identifier: Apache-2.0
//
//=============================================================================
//	PLUGIN:		GameplayInterop
//	MODULE:		GameplayInterop
//	FILE:		GameplayInteropManager.cpp
//
//	DESCRIPTION:
//	Implements the GameplayInterop Manager and its core coordination
//	and management functionality.
//=============================================================================

#include "GameplayInteropManager.h"
#include "PropertiesSystem/PropertiesFunctionLibrary.h"
#include "GameplayInteropPlayerHandle.h"

// Sets default values
AGameplayInteropManager::AGameplayInteropManager()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bTickEvenWhenPaused = true;
	PrimaryActorTick.bStartWithTickEnabled = true;
	PrimaryActorTick.TickInterval = 0.25f;
	bReplicates = true;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("GameplayInteropManagerRoot"));
	RootComponent = SceneRoot;

	MappingTable = TArray<FInteropCommunicationRule>();
	MappingTable.Empty();

	/*
	TArray<FModularityCommunicationMappingEntry> MappingArray = TArray<FModularityCommunicationMappingEntry>();

	/*
	MappingArray.Add(FModularityCommunicationMappingEntry(
		"/Game/SenderTest.SenderTest_C",
		"Money",
		EGameplayInteropCommunicationType::Integer,
		"/Game/TargetTest.TargetTest_C",
		"Currency",
		EGameplayInteropCommunicationType::Float,
		1.00));

	InitializeMappingTable(MappingArray);
	*/
}

void AGameplayInteropManager::BeginPlay()
{
	Super::BeginPlay();
}

void AGameplayInteropManager::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (HasAuthority())
	{
		UpdatePlayerHandles();
	}
}

void AGameplayInteropManager::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (EndPlayReason == EEndPlayReason::LevelTransition || EndPlayReason == EEndPlayReason::EndPlayInEditor || !HasAuthority())
	{
		Super::EndPlay(EndPlayReason);
		return;
	}

	// The World this GameplayInterop Manager lives in
	UWorld* World = GetWorld();

	// Spawn GameplayInteropManager with same Properties as this one!
	FActorSpawnParameters SpawnInfo;
	SpawnInfo.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	SpawnInfo.Name = MakeUniqueObjectName(World, AGameplayInteropManager::StaticClass(), FName("GameplayInteropManager"), EUniqueObjectNameOptions::GloballyUnique);
	TObjectPtr<AActor> SpawnedActor = World->SpawnActor(AGameplayInteropManager::StaticClass(), &FVector::ZeroVector, &FRotator::ZeroRotator, SpawnInfo);
	TObjectPtr<AGameplayInteropManager> GameplayInteropManager = Cast<AGameplayInteropManager>(SpawnedActor);

	if (GameplayInteropManager)
	{
		// Set the Properties!
		GameplayInteropManager->MappingTable = MappingTable;
	}

	Super::EndPlay(EndPlayReason);
}

void AGameplayInteropManager::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AGameplayInteropManager, MappingTable);
}

void AGameplayInteropManager::UpdatePlayerHandles()
{
	// The World this Manager lives in
	UWorld* World = GetWorld();

	// Get GameModeActor from World
	TObjectPtr<AActor> GameModeActor = UGameplayStatics::GetActorOfClass(World, AGameModeBase::StaticClass());
	if (!IsValid(GameModeActor)) { return; }

	// Cast generic Actor to AGameModeBase
	TObjectPtr<AGameModeBase> GameMode = Cast<AGameModeBase>(GameModeActor);
	if (!IsValid(GameMode)) { return; }

	// Find all Players in Session
	TArray<APlayerController*> AllPlayers;
	for (APlayerState* PlayerState : GameMode->GameState->PlayerArray)
	{
		AllPlayers.Add(PlayerState->GetPlayerController());
	}

	// Get all existing GameplayInteropPlayerHandles and find their Owners
	// Remove those from the list, so AllPlayers ends up only with the Players without a Handle yet
	//FString DebugString = "GameplayInteropPlayerHandles found for Players: ";
	//int32 DebugIndexCounter = -1;
	TArray<AActor*> AllPlayerHandles;
	UGameplayStatics::GetAllActorsOfClass(World, AGameplayInteropPlayerHandle::StaticClass(), AllPlayerHandles);
	APlayerController* HandleOwner;
	for (AActor* Actor : AllPlayerHandles)
	{
		//DebugIndexCounter++;
		HandleOwner = Cast<APlayerController>(Actor->GetOwner());
		if (IsValid(HandleOwner))
		{
			/*
			TObjectPtr<APlayerState> PlayerState = HandleOwner->GetPlayerState<APlayerState>();
			if(IsValid(PlayerState))
			{
				DebugString += FString::FromInt(PlayerState->GetPlayerId());
				if (DebugIndexCounter < AllPlayerHandles.Num() - 1)
				{
					DebugString += ", ";
				}
			}
			*/

			if (AllPlayers.Contains(HandleOwner))
			{
				AllPlayers.Remove(HandleOwner);
			}
		}
		else
		{
			Actor->Destroy();
			HandleOwner->Destroy();
		}
	}

	/*
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(1337, 2.0f, FColor::Red, DebugString);
	}
	*/

	// If there are Players without a Handle left, spawn one per Player and set them to be the Owner
	if (AllPlayers.Num() > 0)
	{
		// Spawn an Player Handle for every known Player
		for (APlayerController* Player : AllPlayers)
		{
			if (IsValid(Player))
			{
				FActorSpawnParameters SpawnInfo;
				SpawnInfo.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
				SpawnInfo.Name = MakeUniqueObjectName(World, AGameplayInteropPlayerHandle::StaticClass(), FName("GameplayInteropPlayerHandle"), EUniqueObjectNameOptions::GloballyUnique);
				TObjectPtr<AActor> SpawnedActor = World->SpawnActor(AGameplayInteropPlayerHandle::StaticClass(), &FVector::ZeroVector, &FRotator::ZeroRotator, SpawnInfo);
				TObjectPtr<AGameplayInteropPlayerHandle> GameplayInteropHandle = Cast<AGameplayInteropPlayerHandle>(SpawnedActor);

				TObjectPtr<APlayerState> PlayerState = Player->GetPlayerState<APlayerState>();
				if (IsValid(PlayerState))
				{
					GameplayInteropHandle->PlayerID = PlayerState->GetPlayerId();
				}

				GameplayInteropHandle->SetOwner(Player);
			}
		}
	}
}

void AGameplayInteropManager::InitializeMappingTable(TArray<FInteropCommunicationRule> Mappings)
{
	if (!HasAuthority()) { return; }

	// Clean up
	if (MappingTable.Num() > 0)
	{
		MappingTable.Empty();
	}

	// Set the Mapping Table
	MappingTable = Mappings;
}

bool AGameplayInteropManager::FindMappingEntry(FString OriginClassPath, FString TargetClassPath, FName OriginName, int32& EntryIndex)
{
	// Empty Mapping Table doesn't need to be iterated!
	if (MappingTable.IsEmpty())
	{
		EntryIndex = -1;
		return false;
	}

	int32 Index = 0;

	for (FInteropCommunicationRule Entry : MappingTable)
	{
		if (Entry.SourceClassPath == OriginClassPath && Entry.TargetClassPath == TargetClassPath && Entry.SourceName == OriginName)
		{
			EntryIndex = Index;
			return true;
		}

		Index++;
	}

	EntryIndex = -1;
	return false;
}

bool AGameplayInteropManager::ValidateActionCall(AActor* Target, FName Name, AActor* Origin)
{
	// Target needs to be valid, Sender needs to be valid, Name is not supposed to be empty or "None"
	if (IsValid(Target) && IsValid(Origin) && Name.IsValid() && !Name.IsNone())
	{
		if (!UGameplayInteropFunctionLibrary::HasGameplayInteropComponent(Target) || !UGameplayInteropFunctionLibrary::HasGameplayInteropComponent(Origin))
		{
			// No GameplayInterop Components!
			return false;
		}

		// Everything seems to be ok!
		return true;
	}

	// Target, Sender or Name not valid!
	return false;
}

FInteropCommunicationMapping AGameplayInteropManager::RemapCommunicationCall(AActor* Target, FName Name, AActor* Origin)
{
	TSoftClassPtr<AActor> TargetClass = Target->GetClass();
	FString TargetClassPath = TargetClass.ToSoftObjectPath().ToString();

	TSoftClassPtr<AActor> OriginClass = Origin->GetClass();
	FString OriginClassPath = OriginClass.ToSoftObjectPath().ToString();

	int32 MappingEntryIndex = -1;

	// Check Mapping Table and Translate Name
	if (FindMappingEntry(OriginClassPath, TargetClassPath, Name, MappingEntryIndex))
	{
		return FInteropCommunicationMapping(MappingTable[MappingEntryIndex].TargetName, MappingTable[MappingEntryIndex].TargetType, MappingTable[MappingEntryIndex].ValueMultiplier);
	}

	// Not found, so return an empty one
	return FInteropCommunicationMapping();
}

bool AGameplayInteropManager::ValidateVariableClear(AActor* Target, FName Name, TEnumAsByte<EGameplayInteropDataType> DataType)
{
	TObjectPtr<UPropertiesComponent> VariablesComponent = Target->GetComponentByClass<UPropertiesComponent>();
	if (!VariablesComponent)
	{
		return false;
	}

	int32 VariableIndex = -1;

	switch (DataType)
	{
	case EGameplayInteropDataType::Boolean:
		VariableIndex = VariablesComponent->GetBoolIndex(Name);
		break;
	case EGameplayInteropDataType::Byte:
		VariableIndex = VariablesComponent->GetByteIndex(Name);
		break;
	case EGameplayInteropDataType::Integer:
		VariableIndex = VariablesComponent->GetIntegerIndex(Name);
		break;
	case EGameplayInteropDataType::Integer64:
		VariableIndex = VariablesComponent->GetInteger64Index(Name);
		break;
	case EGameplayInteropDataType::Float:
		VariableIndex = VariablesComponent->GetFloatIndex(Name);
		break;
	case EGameplayInteropDataType::String:
		VariableIndex = VariablesComponent->GetStringIndex(Name);
		break;
	case EGameplayInteropDataType::Vector:
		VariableIndex = VariablesComponent->GetVectorIndex(Name);
		break;
	case EGameplayInteropDataType::Rotator:
		VariableIndex = VariablesComponent->GetRotatorIndex(Name);
		break;
	case EGameplayInteropDataType::Transform:
		VariableIndex = VariablesComponent->GetTransformIndex(Name);
		break;
	case EGameplayInteropDataType::Vector2D:
		VariableIndex = VariablesComponent->GetVector2DIndex(Name);
		break;
	case EGameplayInteropDataType::LinearColor:
		VariableIndex = VariablesComponent->GetLinearColorIndex(Name);
		break;
	case EGameplayInteropDataType::ActorObjectReference:
		VariableIndex = VariablesComponent->GetActorObjectReferenceIndex(Name);
		break;
	case EGameplayInteropDataType::ActorClassReference:
		VariableIndex = VariablesComponent->GetActorClassReferenceIndex(Name);
		break;
	case EGameplayInteropDataType::ObjectReference:
		VariableIndex = VariablesComponent->GetObjectReferenceIndex(Name);
		break;
	case EGameplayInteropDataType::ObjectClassReference:
		VariableIndex = VariablesComponent->GetObjectClassReferenceIndex(Name);
		break;
	case EGameplayInteropDataType::ActorComponentObjectReference:
		VariableIndex = VariablesComponent->GetActorComponentObjectReferenceIndex(Name);
		break;
	case EGameplayInteropDataType::ActorComponentClassReference:
		VariableIndex = VariablesComponent->GetActorComponentClassReferenceIndex(Name);
		break;
	case EGameplayInteropDataType::Texture2DReference:
		VariableIndex = VariablesComponent->GetTexture2DReferenceIndex(Name);
		break;
	case EGameplayInteropDataType::MaterialReference:
		VariableIndex = VariablesComponent->GetMaterialReferenceIndex(Name);
		break;
	case EGameplayInteropDataType::StaticMeshReference:
		VariableIndex = VariablesComponent->GetStaticMeshReferenceIndex(Name);
		break;
	case EGameplayInteropDataType::SkeletalMeshReference:
		VariableIndex = VariablesComponent->GetSkeletalMeshReferenceIndex(Name);
		break;
	case EGameplayInteropDataType::SoundReference:
		VariableIndex = VariablesComponent->GetSoundReferenceIndex(Name);
		break;
	case EGameplayInteropDataType::NiagaraSystemReference:
		VariableIndex = VariablesComponent->GetNiagaraSystemReferenceIndex(Name);
		break;
	}

	if (VariableIndex == -1)
	{
		return false;
	}

	return true;
}

bool AGameplayInteropManager::ValidateArrayVariableClear(AActor* Target, FName Name, TEnumAsByte<EGameplayInteropDataType> DataType)
{
	TObjectPtr<UPropertiesComponent> VariablesComponent = Target->GetComponentByClass<UPropertiesComponent>();
	if (!VariablesComponent)
	{
		return false;
	}

	int32 VariableIndex = -1;

	switch (DataType)
	{
	case EGameplayInteropDataType::Boolean:
		VariableIndex = VariablesComponent->GetBoolArrayIndex(Name);
		break;
	case EGameplayInteropDataType::Byte:
		VariableIndex = VariablesComponent->GetByteArrayIndex(Name);
		break;
	case EGameplayInteropDataType::Integer:
		VariableIndex = VariablesComponent->GetIntegerArrayIndex(Name);
		break;
	case EGameplayInteropDataType::Integer64:
		VariableIndex = VariablesComponent->GetInteger64ArrayIndex(Name);
		break;
	case EGameplayInteropDataType::Float:
		VariableIndex = VariablesComponent->GetFloatArrayIndex(Name);
		break;
	case EGameplayInteropDataType::String:
		VariableIndex = VariablesComponent->GetStringArrayIndex(Name);
		break;
	case EGameplayInteropDataType::Vector:
		VariableIndex = VariablesComponent->GetVectorArrayIndex(Name);
		break;
	case EGameplayInteropDataType::Rotator:
		VariableIndex = VariablesComponent->GetRotatorArrayIndex(Name);
		break;
	case EGameplayInteropDataType::Transform:
		VariableIndex = VariablesComponent->GetTransformArrayIndex(Name);
		break;
	case EGameplayInteropDataType::Vector2D:
		VariableIndex = VariablesComponent->GetVector2DArrayIndex(Name);
		break;
	case EGameplayInteropDataType::LinearColor:
		VariableIndex = VariablesComponent->GetLinearColorArrayIndex(Name);
		break;
	case EGameplayInteropDataType::ActorObjectReference:
		VariableIndex = VariablesComponent->GetActorObjectReferenceArrayIndex(Name);
		break;
	case EGameplayInteropDataType::ActorClassReference:
		VariableIndex = VariablesComponent->GetActorClassReferenceArrayIndex(Name);
		break;
	case EGameplayInteropDataType::ObjectReference:
		VariableIndex = VariablesComponent->GetObjectReferenceArrayIndex(Name);
		break;
	case EGameplayInteropDataType::ObjectClassReference:
		VariableIndex = VariablesComponent->GetObjectClassReferenceArrayIndex(Name);
		break;
	case EGameplayInteropDataType::ActorComponentObjectReference:
		VariableIndex = VariablesComponent->GetActorComponentObjectReferenceArrayIndex(Name);
		break;
	case EGameplayInteropDataType::ActorComponentClassReference:
		VariableIndex = VariablesComponent->GetActorComponentClassReferenceArrayIndex(Name);
		break;
	case EGameplayInteropDataType::Texture2DReference:
		VariableIndex = VariablesComponent->GetTexture2DReferenceArrayIndex(Name);
		break;
	case EGameplayInteropDataType::MaterialReference:
		VariableIndex = VariablesComponent->GetMaterialReferenceArrayIndex(Name);
		break;
	case EGameplayInteropDataType::StaticMeshReference:
		VariableIndex = VariablesComponent->GetStaticMeshReferenceArrayIndex(Name);
		break;
	case EGameplayInteropDataType::SkeletalMeshReference:
		VariableIndex = VariablesComponent->GetSkeletalMeshReferenceArrayIndex(Name);
		break;
	case EGameplayInteropDataType::SoundReference:
		VariableIndex = VariablesComponent->GetSoundReferenceArrayIndex(Name);
		break;
	case EGameplayInteropDataType::NiagaraSystemReference:
		VariableIndex = VariablesComponent->GetNiagaraSystemReferenceArrayIndex(Name);
		break;
	}

	if (VariableIndex == -1)
	{
		return false;
	}

	return true;
}

#pragma region Variables - Set
#pragma region Single Variables

void AGameplayInteropManager::ProcessSetBool(AActor* Target, FName Name, bool Value)
{
	EnsurePropertiesComponent(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetBool(Name, Value);
	}
}

void AGameplayInteropManager::ProcessSetByte(AActor* Target, FName Name, uint8 Value)
{
	EnsurePropertiesComponent(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetByte(Name, Value);
	}
}

void AGameplayInteropManager::ProcessSetInteger(AActor* Target, FName Name, int32 Value)
{
	EnsurePropertiesComponent(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetInteger(Name, Value);
	}
}

void AGameplayInteropManager::ProcessSetInteger64(AActor* Target, FName Name, int64 Value)
{
	EnsurePropertiesComponent(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetInteger64(Name, Value);
	}
}

void AGameplayInteropManager::ProcessSetFloat(AActor* Target, FName Name, double Value)
{
	EnsurePropertiesComponent(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetFloat(Name, Value);
	}
}

void AGameplayInteropManager::ProcessSetString(AActor* Target, FName Name, const FString& Value)
{
	EnsurePropertiesComponent(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetString(Name, Value);
	}
}

void AGameplayInteropManager::ProcessSetVector(AActor* Target, FName Name, FVector Value)
{
	EnsurePropertiesComponent(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetVector(Name, Value);
	}
}

void AGameplayInteropManager::ProcessSetRotator(AActor* Target, FName Name, FRotator Value)
{
	EnsurePropertiesComponent(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetRotator(Name, Value);
	}
}

void AGameplayInteropManager::ProcessSetTransform(AActor* Target, FName Name, FTransform Value)
{
	EnsurePropertiesComponent(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetTransform(Name, Value);
	}
}

void AGameplayInteropManager::ProcessSetVector2D(AActor* Target, FName Name, FVector2D Value)
{
	EnsurePropertiesComponent(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetVector2D(Name, Value);
	}
}

void AGameplayInteropManager::ProcessSetLinearColor(AActor* Target, FName Name, FLinearColor Value)
{
	EnsurePropertiesComponent(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetLinearColor(Name, Value);
	}
}

void AGameplayInteropManager::ProcessSetActorObjectReference(AActor* Target, FName Name, AActor* Value)
{
	EnsurePropertiesComponent(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetActorObjectReference(Name, Value);
	}
}

void AGameplayInteropManager::ProcessSetActorClassReference(AActor* Target, FName Name, TSubclassOf<AActor> Value)
{
	EnsurePropertiesComponent(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetActorClassReference(Name, Value);
	}
}

void AGameplayInteropManager::ProcessSetObjectReference(AActor* Target, FName Name, UObject* Value)
{
	EnsurePropertiesComponent(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetObjectReference(Name, Value);
	}
}

void AGameplayInteropManager::ProcessSetObjectClassReference(AActor* Target, FName Name, TSubclassOf<UObject> Value)
{
	EnsurePropertiesComponent(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetObjectClassReference(Name, Value);
	}
}

void AGameplayInteropManager::ProcessSetActorComponentObjectReference(AActor* Target, FName Name, UActorComponent* Value)
{
	EnsurePropertiesComponent(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetActorComponentObjectReference(Name, Value);
	}
}

void AGameplayInteropManager::ProcessSetActorComponentClassReference(AActor* Target, FName Name, TSubclassOf<UActorComponent> Value)
{
	EnsurePropertiesComponent(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetActorComponentClassReference(Name, Value);
	}
}

void AGameplayInteropManager::ProcessSetTexture2DReference(AActor* Target, FName Name, UTexture2D* Value)
{
	EnsurePropertiesComponent(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetTexture2DReference(Name, Value);
	}
}

void AGameplayInteropManager::ProcessSetMaterialReference(AActor* Target, FName Name, UMaterialInterface* Value)
{
	EnsurePropertiesComponent(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetMaterialReference(Name, Value);
	}
}

void AGameplayInteropManager::ProcessSetStaticMeshReference(AActor* Target, FName Name, UStaticMesh* Value)
{
	EnsurePropertiesComponent(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetStaticMeshReference(Name, Value);
	}
}

void AGameplayInteropManager::ProcessSetSkeletalMeshReference(AActor* Target, FName Name, USkeletalMesh* Value)
{
	EnsurePropertiesComponent(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetSkeletalMeshReference(Name, Value);
	}
}

void AGameplayInteropManager::ProcessSetSoundReference(AActor* Target, FName Name, USoundBase* Value)
{
	EnsurePropertiesComponent(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetSoundReference(Name, Value);
	}
}

void AGameplayInteropManager::ProcessSetNiagaraSystemReference(AActor* Target, FName Name, UNiagaraSystem* Value)
{
	EnsurePropertiesComponent(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetNiagaraSystemReference(Name, Value);
	}
}

#pragma endregion

#pragma region Array Variables

void AGameplayInteropManager::ProcessSetBoolArray(AActor* Target, FName Name, const TArray<bool>& Values)
{
	EnsurePropertiesComponent(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetBoolArray(Name, Values);
	}
}

void AGameplayInteropManager::ProcessSetByteArray(AActor* Target, FName Name, const TArray<uint8>& Values)
{
	EnsurePropertiesComponent(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetByteArray(Name, Values);
	}
}

void AGameplayInteropManager::ProcessSetIntegerArray(AActor* Target, FName Name, const TArray<int32>& Values)
{
	EnsurePropertiesComponent(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetIntegerArray(Name, Values);
	}
}

void AGameplayInteropManager::ProcessSetInteger64Array(AActor* Target, FName Name, const TArray<int64>& Values)
{
	EnsurePropertiesComponent(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetInteger64Array(Name, Values);
	}
}

void AGameplayInteropManager::ProcessSetFloatArray(AActor* Target, FName Name, const TArray<double>& Values)
{
	EnsurePropertiesComponent(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetFloatArray(Name, Values);
	}
}

void AGameplayInteropManager::ProcessSetStringArray(AActor* Target, FName Name, const TArray<FString>& Values)
{
	EnsurePropertiesComponent(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetStringArray(Name, Values);
	}
}

void AGameplayInteropManager::ProcessSetVectorArray(AActor* Target, FName Name, const TArray<FVector>& Values)
{
	EnsurePropertiesComponent(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetVectorArray(Name, Values);
	}
}

void AGameplayInteropManager::ProcessSetRotatorArray(AActor* Target, FName Name, const TArray<FRotator>& Values)
{
	EnsurePropertiesComponent(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetRotatorArray(Name, Values);
	}
}

void AGameplayInteropManager::ProcessSetTransformArray(AActor* Target, FName Name, const TArray<FTransform>& Values)
{
	EnsurePropertiesComponent(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetTransformArray(Name, Values);
	}
}

void AGameplayInteropManager::ProcessSetVector2DArray(AActor* Target, FName Name, const TArray<FVector2D>& Values)
{
	EnsurePropertiesComponent(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetVector2DArray(Name, Values);
	}
}

void AGameplayInteropManager::ProcessSetLinearColorArray(AActor* Target, FName Name, const TArray<FLinearColor>& Values)
{
	EnsurePropertiesComponent(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetLinearColorArray(Name, Values);
	}
}

void AGameplayInteropManager::ProcessSetActorObjectReferenceArray(AActor* Target, FName Name, const TArray<AActor*>& Values)
{
	EnsurePropertiesComponent(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetActorObjectReferenceArray(Name, Values);
	}
}

void AGameplayInteropManager::ProcessSetActorClassReferenceArray(AActor* Target, FName Name, const TArray<TSubclassOf<AActor>>& Values)
{
	EnsurePropertiesComponent(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetActorClassReferenceArray(Name, Values);
	}
}

void AGameplayInteropManager::ProcessSetObjectReferenceArray(AActor* Target, FName Name, const TArray<UObject*>& Values)
{
	EnsurePropertiesComponent(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetObjectReferenceArray(Name, Values);
	}
}

void AGameplayInteropManager::ProcessSetObjectClassReferenceArray(AActor* Target, FName Name, const TArray<TSubclassOf<UObject>>& Values)
{
	EnsurePropertiesComponent(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetObjectClassReferenceArray(Name, Values);
	}
}

void AGameplayInteropManager::ProcessSetActorComponentObjectReferenceArray(AActor* Target, FName Name, const TArray<UActorComponent*>& Values)
{
	EnsurePropertiesComponent(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetActorComponentObjectReferenceArray(Name, Values);
	}
}

void AGameplayInteropManager::ProcessSetActorComponentClassReferenceArray(AActor* Target, FName Name, const TArray<TSubclassOf<UActorComponent>>& Values)
{
	EnsurePropertiesComponent(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetActorComponentClassReferenceArray(Name, Values);
	}
}

void AGameplayInteropManager::ProcessSetTexture2DReferenceArray(AActor* Target, FName Name, const TArray<UTexture2D*>& Values)
{
	EnsurePropertiesComponent(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetTexture2DReferenceArray(Name, Values);
	}
}

void AGameplayInteropManager::ProcessSetMaterialReferenceArray(AActor* Target, FName Name, const TArray<UMaterialInterface*>& Values)
{
	EnsurePropertiesComponent(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetMaterialReferenceArray(Name, Values);
	}
}

void AGameplayInteropManager::ProcessSetStaticMeshReferenceArray(AActor* Target, FName Name, const TArray<UStaticMesh*>& Values)
{
	EnsurePropertiesComponent(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetStaticMeshReferenceArray(Name, Values);
	}
}

void AGameplayInteropManager::ProcessSetSkeletalMeshReferenceArray(AActor* Target, FName Name, const TArray<USkeletalMesh*>& Values)
{
	EnsurePropertiesComponent(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetSkeletalMeshReferenceArray(Name, Values);
	}
}

void AGameplayInteropManager::ProcessSetSoundReferenceArray(AActor* Target, FName Name, const TArray<USoundBase*>& Values)
{
	EnsurePropertiesComponent(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetSoundReferenceArray(Name, Values);
	}
}

void AGameplayInteropManager::ProcessSetNiagaraSystemReferenceArray(AActor* Target, FName Name, const TArray<UNiagaraSystem*>& Values)
{
	EnsurePropertiesComponent(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetNiagaraSystemReferenceArray(Name, Values);
	}
}

#pragma endregion

#pragma endregion

#pragma region Variables - Clear

#pragma region Single Variables

void AGameplayInteropManager::ProcessClearBool(AActor* Target, FName Name)
{
	if (!ValidateVariableClear(Target, Name, EGameplayInteropDataType::Boolean))
	{
		return;
	}

	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->ClearBool(Name);
	}
}

void AGameplayInteropManager::ProcessClearByte(AActor* Target, FName Name)
{
	if (!ValidateVariableClear(Target, Name, EGameplayInteropDataType::Byte))
	{
		return;
	}
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->ClearByte(Name);
	}
}

void AGameplayInteropManager::ProcessClearInteger(AActor* Target, FName Name)
{
	if (!ValidateVariableClear(Target, Name, EGameplayInteropDataType::Integer))
	{
		return;
	}
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->ClearInteger(Name);
	}
}

void AGameplayInteropManager::ProcessClearInteger64(AActor* Target, FName Name)
{
	if (!ValidateVariableClear(Target, Name, EGameplayInteropDataType::Integer64))
	{
		return;
	}
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->ClearInteger64(Name);
	}
}

void AGameplayInteropManager::ProcessClearFloat(AActor* Target, FName Name)
{
	if (!ValidateVariableClear(Target, Name, EGameplayInteropDataType::Float))
	{
		return;
	}
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->ClearFloat(Name);
	}
}

void AGameplayInteropManager::ProcessClearString(AActor* Target, FName Name)
{
	if (!ValidateVariableClear(Target, Name, EGameplayInteropDataType::String))
	{
		return;
	}
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->ClearString(Name);
	}
}

void AGameplayInteropManager::ProcessClearVector(AActor* Target, FName Name)
{
	if (!ValidateVariableClear(Target, Name, EGameplayInteropDataType::Vector))
	{
		return;
	}
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->ClearVector(Name);
	}
}

void AGameplayInteropManager::ProcessClearRotator(AActor* Target, FName Name)
{
	if (!ValidateVariableClear(Target, Name, EGameplayInteropDataType::Rotator))
	{
		return;
	}
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->ClearRotator(Name);
	}
}

void AGameplayInteropManager::ProcessClearTransform(AActor* Target, FName Name)
{
	if (!ValidateVariableClear(Target, Name, EGameplayInteropDataType::Transform))
	{
		return;
	}
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->ClearTransform(Name);
	}
}

void AGameplayInteropManager::ProcessClearVector2D(AActor* Target, FName Name)
{
	if (!ValidateVariableClear(Target, Name, EGameplayInteropDataType::Vector2D))
	{
		return;
	}
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->ClearVector2D(Name);
	}
}

void AGameplayInteropManager::ProcessClearLinearColor(AActor* Target, FName Name)
{
	if (!ValidateVariableClear(Target, Name, EGameplayInteropDataType::LinearColor))
	{
		return;
	}
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->ClearLinearColor(Name);
	}
}

void AGameplayInteropManager::ProcessClearActorObjectReference(AActor* Target, FName Name)
{
	if (!ValidateVariableClear(Target, Name, EGameplayInteropDataType::ActorObjectReference))
	{
		return;
	}
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->ClearActorObjectReference(Name);
	}
}

void AGameplayInteropManager::ProcessClearActorClassReference(AActor* Target, FName Name)
{
	if (!ValidateVariableClear(Target, Name, EGameplayInteropDataType::ActorClassReference))
	{
		return;
	}
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->ClearActorClassReference(Name);
	}
}

void AGameplayInteropManager::ProcessClearObjectReference(AActor* Target, FName Name)
{
	if (!ValidateVariableClear(Target, Name, EGameplayInteropDataType::ObjectReference))
	{
		return;
	}
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->ClearObjectReference(Name);
	}
}

void AGameplayInteropManager::ProcessClearObjectClassReference(AActor* Target, FName Name)
{
	if (!ValidateVariableClear(Target, Name, EGameplayInteropDataType::ObjectClassReference))
	{
		return;
	}
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->ClearObjectClassReference(Name);
	}
}

void AGameplayInteropManager::ProcessClearActorComponentObjectReference(AActor* Target, FName Name)
{
	if (!ValidateVariableClear(Target, Name, EGameplayInteropDataType::ActorComponentObjectReference))
	{
		return;
	}
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->ClearActorComponentObjectReference(Name);
	}
}

void AGameplayInteropManager::ProcessClearActorComponentClassReference(AActor* Target, FName Name)
{
	if (!ValidateVariableClear(Target, Name, EGameplayInteropDataType::ActorComponentClassReference))
	{
		return;
	}
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->ClearActorComponentClassReference(Name);
	}
}

void AGameplayInteropManager::ProcessClearTexture2DReference(AActor* Target, FName Name)
{
	if (!ValidateVariableClear(Target, Name, EGameplayInteropDataType::Texture2DReference))
	{
		return;
	}
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->ClearTexture2DReference(Name);
	}
}

void AGameplayInteropManager::ProcessClearMaterialReference(AActor* Target, FName Name)
{
	if (!ValidateVariableClear(Target, Name, EGameplayInteropDataType::MaterialReference))
	{
		return;
	}
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->ClearMaterialReference(Name);
	}
}

void AGameplayInteropManager::ProcessClearStaticMeshReference(AActor* Target, FName Name)
{
	if (!ValidateVariableClear(Target, Name, EGameplayInteropDataType::StaticMeshReference))
	{
		return;
	}
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->ClearStaticMeshReference(Name);
	}
}

void AGameplayInteropManager::ProcessClearSkeletalMeshReference(AActor* Target, FName Name)
{
	if (!ValidateVariableClear(Target, Name, EGameplayInteropDataType::SkeletalMeshReference))
	{
		return;
	}
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->ClearSkeletalMeshReference(Name);
	}
}

void AGameplayInteropManager::ProcessClearSoundReference(AActor* Target, FName Name)
{
	if (!ValidateVariableClear(Target, Name, EGameplayInteropDataType::SoundReference))
	{
		return;
	}
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->ClearSoundReference(Name);
	}
}

void AGameplayInteropManager::ProcessClearNiagaraSystemReference(AActor* Target, FName Name)
{
	if (!ValidateVariableClear(Target, Name, EGameplayInteropDataType::NiagaraSystemReference))
	{
		return;
	}
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->ClearNiagaraSystemReference(Name);
	}
}

#pragma endregion

#pragma region Array Variables

void AGameplayInteropManager::ProcessClearBoolArray(AActor* Target, FName Name)
{
	if (!ValidateArrayVariableClear(Target, Name, EGameplayInteropDataType::Boolean))
	{
		return;
	}

	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target ? Target->FindComponentByClass<UPropertiesComponent>() : nullptr)
	{
		PropertiesComponent->ClearBoolArray(Name);
	}
}

void AGameplayInteropManager::ProcessClearByteArray(AActor* Target, FName Name)
{
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target ? Target->FindComponentByClass<UPropertiesComponent>() : nullptr)
	{
		PropertiesComponent->ClearByteArray(Name);
	}
}

void AGameplayInteropManager::ProcessClearIntegerArray(AActor* Target, FName Name)
{
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target ? Target->FindComponentByClass<UPropertiesComponent>() : nullptr)
	{
		PropertiesComponent->ClearIntegerArray(Name);
	}
}

void AGameplayInteropManager::ProcessClearInteger64Array(AActor* Target, FName Name)
{
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target ? Target->FindComponentByClass<UPropertiesComponent>() : nullptr)
	{
		PropertiesComponent->ClearInteger64Array(Name);
	}
}

void AGameplayInteropManager::ProcessClearFloatArray(AActor* Target, FName Name)
{
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target ? Target->FindComponentByClass<UPropertiesComponent>() : nullptr)
	{
		PropertiesComponent->ClearFloatArray(Name);
	}
}

void AGameplayInteropManager::ProcessClearStringArray(AActor* Target, FName Name)
{
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target ? Target->FindComponentByClass<UPropertiesComponent>() : nullptr)
	{
		PropertiesComponent->ClearStringArray(Name);
	}
}

void AGameplayInteropManager::ProcessClearVectorArray(AActor* Target, FName Name)
{
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target ? Target->FindComponentByClass<UPropertiesComponent>() : nullptr)
	{
		PropertiesComponent->ClearVectorArray(Name);
	}
}

void AGameplayInteropManager::ProcessClearRotatorArray(AActor* Target, FName Name)
{
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target ? Target->FindComponentByClass<UPropertiesComponent>() : nullptr)
	{
		PropertiesComponent->ClearRotatorArray(Name);
	}
}

void AGameplayInteropManager::ProcessClearTransformArray(AActor* Target, FName Name)
{
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target ? Target->FindComponentByClass<UPropertiesComponent>() : nullptr)
	{
		PropertiesComponent->ClearTransformArray(Name);
	}
}

void AGameplayInteropManager::ProcessClearVector2DArray(AActor* Target, FName Name)
{
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target ? Target->FindComponentByClass<UPropertiesComponent>() : nullptr)
	{
		PropertiesComponent->ClearVector2DArray(Name);
	}
}

void AGameplayInteropManager::ProcessClearLinearColorArray(AActor* Target, FName Name)
{
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target ? Target->FindComponentByClass<UPropertiesComponent>() : nullptr)
	{
		PropertiesComponent->ClearLinearColorArray(Name);
	}
}

void AGameplayInteropManager::ProcessClearActorObjectReferenceArray(AActor* Target, FName Name)
{
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target ? Target->FindComponentByClass<UPropertiesComponent>() : nullptr)
	{
		PropertiesComponent->ClearActorObjectReferenceArray(Name);
	}
}

void AGameplayInteropManager::ProcessClearActorClassReferenceArray(AActor* Target, FName Name)
{
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target ? Target->FindComponentByClass<UPropertiesComponent>() : nullptr)
	{
		PropertiesComponent->ClearActorClassReferenceArray(Name);
	}
}

void AGameplayInteropManager::ProcessClearObjectReferenceArray(AActor* Target, FName Name)
{
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target ? Target->FindComponentByClass<UPropertiesComponent>() : nullptr)
	{
		PropertiesComponent->ClearObjectReferenceArray(Name);
	}
}

void AGameplayInteropManager::ProcessClearObjectClassReferenceArray(AActor* Target, FName Name)
{
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target ? Target->FindComponentByClass<UPropertiesComponent>() : nullptr)
	{
		PropertiesComponent->ClearObjectClassReferenceArray(Name);
	}
}

void AGameplayInteropManager::ProcessClearActorComponentObjectReferenceArray(AActor* Target, FName Name)
{
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target ? Target->FindComponentByClass<UPropertiesComponent>() : nullptr)
	{
		PropertiesComponent->ClearActorComponentObjectReferenceArray(Name);
	}
}

void AGameplayInteropManager::ProcessClearActorComponentClassReferenceArray(AActor* Target, FName Name)
{
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target ? Target->FindComponentByClass<UPropertiesComponent>() : nullptr)
	{
		PropertiesComponent->ClearActorComponentClassReferenceArray(Name);
	}
}

void AGameplayInteropManager::ProcessClearTexture2DReferenceArray(AActor* Target, FName Name)
{
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target ? Target->FindComponentByClass<UPropertiesComponent>() : nullptr)
	{
		PropertiesComponent->ClearTexture2DReferenceArray(Name);
	}
}

void AGameplayInteropManager::ProcessClearMaterialReferenceArray(AActor* Target, FName Name)
{
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target ? Target->FindComponentByClass<UPropertiesComponent>() : nullptr)
	{
		PropertiesComponent->ClearMaterialReferenceArray(Name);
	}
}

void AGameplayInteropManager::ProcessClearStaticMeshReferenceArray(AActor* Target, FName Name)
{
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target ? Target->FindComponentByClass<UPropertiesComponent>() : nullptr)
	{
		PropertiesComponent->ClearStaticMeshReferenceArray(Name);
	}
}

void AGameplayInteropManager::ProcessClearSkeletalMeshReferenceArray(AActor* Target, FName Name)
{
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target ? Target->FindComponentByClass<UPropertiesComponent>() : nullptr)
	{
		PropertiesComponent->ClearSkeletalMeshReferenceArray(Name);
	}
}

void AGameplayInteropManager::ProcessClearSoundReferenceArray(AActor* Target, FName Name)
{
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target ? Target->FindComponentByClass<UPropertiesComponent>() : nullptr)
	{
		PropertiesComponent->ClearSoundReferenceArray(Name);
	}
}

void AGameplayInteropManager::ProcessClearNiagaraSystemReferenceArray(AActor* Target, FName Name)
{
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target ? Target->FindComponentByClass<UPropertiesComponent>() : nullptr)
	{
		PropertiesComponent->ClearNiagaraSystemReferenceArray(Name);
	}
}

#pragma endregion

#pragma endregion

#pragma region Communication - Send

void AGameplayInteropManager::ProcessActionDelivery(AActor* Target, FName Name, AActor* Origin, const FPropertiesCollection& Payload)
{
	if (!ValidateActionCall(Target, Name, Origin))
	{
		return;
	}

	const TObjectPtr<UGameplayInteropComponent> TargetComponent = UGameplayInteropFunctionLibrary::GetGameplayInteropComponent(Target);

	EGameplayInteropCommonActions CommonAction;
	if (UGameplayInteropFunctionLibrary::GetCommonActionFromName(Name, CommonAction))
	{
		TargetComponent->SendCommonAction(Origin, CommonAction, Payload);
	}
	else
	{
		TargetComponent->SendAction(Origin, Name, Payload);
	}
}

/*
void AGameplayInteropManager::ProcessSendFloat(AActor* Target, FName Name, AActor* Origin, double Value)
{
	if (!ValidateCommunicationCall(Target, Name, Origin))
	{
		return;
	}

	const TObjectPtr<UGameplayInteropComponent> TargetComponent = Target->GetComponentByClass<UGameplayInteropComponent>();
	const TObjectPtr<UGameplayInteropComponent> OriginComponent = Origin->GetComponentByClass<UGameplayInteropComponent>();
	const FInteropCommunicationMapping Mapping = RemapCommunicationCall(Target, Name, Origin);

	if (Mapping.Name.IsNone())
	{
		//EGameplayInteropCommonActionsFloat Data;
		//if (UGameplayInteropFunctionLibrary::IsDataNameKnownAsCommonDataFloat(Name, Data))
		//{
		//	TargetComponent->SendCommonActionFloat(OriginComponent, Data, Value);
		//}
		//else
		//{
		//	TargetComponent->SendFloat(OriginComponent, Name, Value);
		//}

		TargetComponent->SendFloat(OriginComponent, Name, Value);
		return;
	}

	switch (Mapping.Type)
	{
	case EGameplayInteropCommunicationType::BooleanSingle:
		TargetComponent->SendBool(OriginComponent, Mapping.Name, UKismetMathLibrary::Conv_IntToBool(UKismetMathLibrary::Conv_Int64ToInt(UKismetMathLibrary::Conv_DoubleToInt64(Value * Mapping.ValueMultiplier))));
		break;
	case EGameplayInteropCommunicationType::ByteSingle:
		TargetComponent->SendByte(OriginComponent, Mapping.Name, UKismetMathLibrary::Conv_Int64ToByte(UKismetMathLibrary::Conv_DoubleToInt64(Value * Mapping.ValueMultiplier)));
		break;
	case EGameplayInteropCommunicationType::IntegerSingle:
		TargetComponent->SendInteger(OriginComponent, Mapping.Name, UKismetMathLibrary::Conv_Int64ToInt(UKismetMathLibrary::Conv_DoubleToInt64(Value * Mapping.ValueMultiplier)));
		break;
	case EGameplayInteropCommunicationType::Integer64Single:
		TargetComponent->SendInteger64(OriginComponent, Mapping.Name, UKismetMathLibrary::Conv_DoubleToInt64(Value * Mapping.ValueMultiplier));
		break;
	case EGameplayInteropCommunicationType::FloatSingle:
		TargetComponent->SendFloat(OriginComponent, Mapping.Name, Value * Mapping.ValueMultiplier);
		break;
	case EGameplayInteropCommunicationType::StringSingle:
		TargetComponent->SendString(OriginComponent, Mapping.Name, UKismetStringLibrary::Conv_DoubleToString(Value * Mapping.ValueMultiplier));
		break;
	case EGameplayInteropCommunicationType::VectorSingle:
		TargetComponent->SendVector(OriginComponent, Mapping.Name, UKismetMathLibrary::Conv_DoubleToVector(Value * Mapping.ValueMultiplier));
		break;
	case EGameplayInteropCommunicationType::BooleanArray:
		TargetComponent->SendBoolArray(OriginComponent, Mapping.Name, TArray<bool>{UKismetMathLibrary::Conv_IntToBool(UKismetMathLibrary::Conv_Int64ToInt(UKismetMathLibrary::Conv_DoubleToInt64(Value* Mapping.ValueMultiplier)))});
		break;
	case EGameplayInteropCommunicationType::ByteArray:
		TargetComponent->SendByteArray(OriginComponent, Mapping.Name, TArray<uint8>{UKismetMathLibrary::Conv_Int64ToByte(UKismetMathLibrary::Conv_DoubleToInt64(Value* Mapping.ValueMultiplier))});
		break;
	case EGameplayInteropCommunicationType::IntegerArray:
		TargetComponent->SendIntegerArray(OriginComponent, Mapping.Name, TArray<int32>{UKismetMathLibrary::Conv_Int64ToInt(UKismetMathLibrary::Conv_DoubleToInt64(Value* Mapping.ValueMultiplier))});
		break;
	case EGameplayInteropCommunicationType::Integer64Array:
		TargetComponent->SendInteger64Array(OriginComponent, Mapping.Name, TArray<int64>{UKismetMathLibrary::Conv_DoubleToInt64(Value* Mapping.ValueMultiplier)});
		break;
	case EGameplayInteropCommunicationType::FloatArray:
		TargetComponent->SendFloatArray(OriginComponent, Mapping.Name, TArray<double>{Value* Mapping.ValueMultiplier});
		break;
	case EGameplayInteropCommunicationType::StringArray:
		TargetComponent->SendStringArray(OriginComponent, Mapping.Name, TArray<FString>{UKismetStringLibrary::Conv_DoubleToString(Value* Mapping.ValueMultiplier)});
		break;
	case EGameplayInteropCommunicationType::VectorArray:
		TargetComponent->SendVectorArray(OriginComponent, Mapping.Name, TArray<FVector>{UKismetMathLibrary::Conv_DoubleToVector(Value* Mapping.ValueMultiplier)});
		break;
	default:
		ProcessSendCommunication(TargetComponent, Mapping.Name, OriginComponent, Mapping.Type);
		break;
	}
}
*/

#pragma endregion

void AGameplayInteropManager::EnsurePropertiesComponent(AActor* Target)
{
	if (!HasAuthority())
	{
		return;
	}

	if (!IsValid(Target))
	{
		return;
	}

	if (!Target->GetIsReplicated())
	{
		Target->SetReplicates(true);
	}

	TObjectPtr<UPropertiesComponent> PropertiesComponent = UPropertiesFunctionLibrary::GetPropertiesComponent(Target);
	if (IsValid(PropertiesComponent))
	{
		return;
	}

	PropertiesComponent = NewObject<UPropertiesComponent>(Target, FName("Properties"));
	PropertiesComponent->CreationMethod = EComponentCreationMethod::Instance;
	PropertiesComponent->SetIsReplicated(true);
	PropertiesComponent->RegisterComponent();
}