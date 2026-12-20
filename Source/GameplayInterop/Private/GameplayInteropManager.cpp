/*
Copyright © 2027 Arvur GmbH / Robin Hasenbach.
*/

#include "GameplayInteropManager.h"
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

bool AGameplayInteropManager::ValidateCommunicationCall(AActor* Target, FName Name, AActor* Origin)
{
	// Target needs to be valid, Sender needs to be valid, Name is not supposed to be empty or "None"
	if (Target && Origin && Name.IsValid() && !Name.IsNone())
	{
		if (!Target->GetComponentByClass<UGameplayInteropComponent>() || !Origin->GetComponentByClass<UGameplayInteropComponent>())
		{
			// No Communication Components!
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
	AddPropertiesComponentToActorIfMissing(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetBool(Name, Value);
	}
}

void AGameplayInteropManager::ProcessSetByte(AActor* Target, FName Name, uint8 Value)
{
	AddPropertiesComponentToActorIfMissing(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetByte(Name, Value);
	}
}

void AGameplayInteropManager::ProcessSetInteger(AActor* Target, FName Name, int32 Value)
{
	AddPropertiesComponentToActorIfMissing(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetInteger(Name, Value);
	}
}

void AGameplayInteropManager::ProcessSetInteger64(AActor* Target, FName Name, int64 Value)
{
	AddPropertiesComponentToActorIfMissing(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetInteger64(Name, Value);
	}
}

void AGameplayInteropManager::ProcessSetFloat(AActor* Target, FName Name, double Value)
{
	AddPropertiesComponentToActorIfMissing(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetFloat(Name, Value);
	}
}

void AGameplayInteropManager::ProcessSetString(AActor* Target, FName Name, const FString& Value)
{
	AddPropertiesComponentToActorIfMissing(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetString(Name, Value);
	}
}

void AGameplayInteropManager::ProcessSetVector(AActor* Target, FName Name, FVector Value)
{
	AddPropertiesComponentToActorIfMissing(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetVector(Name, Value);
	}
}

void AGameplayInteropManager::ProcessSetRotator(AActor* Target, FName Name, FRotator Value)
{
	AddPropertiesComponentToActorIfMissing(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetRotator(Name, Value);
	}
}

void AGameplayInteropManager::ProcessSetTransform(AActor* Target, FName Name, FTransform Value)
{
	AddPropertiesComponentToActorIfMissing(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetTransform(Name, Value);
	}
}

void AGameplayInteropManager::ProcessSetVector2D(AActor* Target, FName Name, FVector2D Value)
{
	AddPropertiesComponentToActorIfMissing(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetVector2D(Name, Value);
	}
}

void AGameplayInteropManager::ProcessSetLinearColor(AActor* Target, FName Name, FLinearColor Value)
{
	AddPropertiesComponentToActorIfMissing(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetLinearColor(Name, Value);
	}
}

void AGameplayInteropManager::ProcessSetActorObjectReference(AActor* Target, FName Name, AActor* Value)
{
	AddPropertiesComponentToActorIfMissing(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetActorObjectReference(Name, Value);
	}
}

void AGameplayInteropManager::ProcessSetActorClassReference(AActor* Target, FName Name, TSubclassOf<AActor> Value)
{
	AddPropertiesComponentToActorIfMissing(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetActorClassReference(Name, Value);
	}
}

void AGameplayInteropManager::ProcessSetObjectReference(AActor* Target, FName Name, UObject* Value)
{
	AddPropertiesComponentToActorIfMissing(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetObjectReference(Name, Value);
	}
}

void AGameplayInteropManager::ProcessSetObjectClassReference(AActor* Target, FName Name, TSubclassOf<UObject> Value)
{
	AddPropertiesComponentToActorIfMissing(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetObjectClassReference(Name, Value);
	}
}

void AGameplayInteropManager::ProcessSetActorComponentObjectReference(AActor* Target, FName Name, UActorComponent* Value)
{
	AddPropertiesComponentToActorIfMissing(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetActorComponentObjectReference(Name, Value);
	}
}

void AGameplayInteropManager::ProcessSetActorComponentClassReference(AActor* Target, FName Name, TSubclassOf<UActorComponent> Value)
{
	AddPropertiesComponentToActorIfMissing(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetActorComponentClassReference(Name, Value);
	}
}

void AGameplayInteropManager::ProcessSetTexture2DReference(AActor* Target, FName Name, UTexture2D* Value)
{
	AddPropertiesComponentToActorIfMissing(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetTexture2DReference(Name, Value);
	}
}

void AGameplayInteropManager::ProcessSetMaterialReference(AActor* Target, FName Name, UMaterialInterface* Value)
{
	AddPropertiesComponentToActorIfMissing(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetMaterialReference(Name, Value);
	}
}

void AGameplayInteropManager::ProcessSetStaticMeshReference(AActor* Target, FName Name, UStaticMesh* Value)
{
	AddPropertiesComponentToActorIfMissing(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetStaticMeshReference(Name, Value);
	}
}

void AGameplayInteropManager::ProcessSetSkeletalMeshReference(AActor* Target, FName Name, USkeletalMesh* Value)
{
	AddPropertiesComponentToActorIfMissing(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetSkeletalMeshReference(Name, Value);
	}
}

void AGameplayInteropManager::ProcessSetSoundReference(AActor* Target, FName Name, USoundBase* Value)
{
	AddPropertiesComponentToActorIfMissing(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetSoundReference(Name, Value);
	}
}

void AGameplayInteropManager::ProcessSetNiagaraSystemReference(AActor* Target, FName Name, UNiagaraSystem* Value)
{
	AddPropertiesComponentToActorIfMissing(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetNiagaraSystemReference(Name, Value);
	}
}

#pragma endregion

#pragma region Array Variables

void AGameplayInteropManager::ProcessSetBoolArray(AActor* Target, FName Name, const TArray<bool>& Values)
{
	AddPropertiesComponentToActorIfMissing(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetBoolArray(Name, Values);
	}
}

void AGameplayInteropManager::ProcessSetByteArray(AActor* Target, FName Name, const TArray<uint8>& Values)
{
	AddPropertiesComponentToActorIfMissing(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetByteArray(Name, Values);
	}
}

void AGameplayInteropManager::ProcessSetIntegerArray(AActor* Target, FName Name, const TArray<int32>& Values)
{
	AddPropertiesComponentToActorIfMissing(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetIntegerArray(Name, Values);
	}
}

void AGameplayInteropManager::ProcessSetInteger64Array(AActor* Target, FName Name, const TArray<int64>& Values)
{
	AddPropertiesComponentToActorIfMissing(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetInteger64Array(Name, Values);
	}
}

void AGameplayInteropManager::ProcessSetFloatArray(AActor* Target, FName Name, const TArray<double>& Values)
{
	AddPropertiesComponentToActorIfMissing(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetFloatArray(Name, Values);
	}
}

void AGameplayInteropManager::ProcessSetStringArray(AActor* Target, FName Name, const TArray<FString>& Values)
{
	AddPropertiesComponentToActorIfMissing(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetStringArray(Name, Values);
	}
}

void AGameplayInteropManager::ProcessSetVectorArray(AActor* Target, FName Name, const TArray<FVector>& Values)
{
	AddPropertiesComponentToActorIfMissing(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetVectorArray(Name, Values);
	}
}

void AGameplayInteropManager::ProcessSetRotatorArray(AActor* Target, FName Name, const TArray<FRotator>& Values)
{
	AddPropertiesComponentToActorIfMissing(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetRotatorArray(Name, Values);
	}
}

void AGameplayInteropManager::ProcessSetTransformArray(AActor* Target, FName Name, const TArray<FTransform>& Values)
{
	AddPropertiesComponentToActorIfMissing(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetTransformArray(Name, Values);
	}
}

void AGameplayInteropManager::ProcessSetVector2DArray(AActor* Target, FName Name, const TArray<FVector2D>& Values)
{
	AddPropertiesComponentToActorIfMissing(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetVector2DArray(Name, Values);
	}
}

void AGameplayInteropManager::ProcessSetLinearColorArray(AActor* Target, FName Name, const TArray<FLinearColor>& Values)
{
	AddPropertiesComponentToActorIfMissing(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetLinearColorArray(Name, Values);
	}
}

void AGameplayInteropManager::ProcessSetActorObjectReferenceArray(AActor* Target, FName Name, const TArray<AActor*>& Values)
{
	AddPropertiesComponentToActorIfMissing(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetActorObjectReferenceArray(Name, Values);
	}
}

void AGameplayInteropManager::ProcessSetActorClassReferenceArray(AActor* Target, FName Name, const TArray<TSubclassOf<AActor>>& Values)
{
	AddPropertiesComponentToActorIfMissing(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetActorClassReferenceArray(Name, Values);
	}
}

void AGameplayInteropManager::ProcessSetObjectReferenceArray(AActor* Target, FName Name, const TArray<UObject*>& Values)
{
	AddPropertiesComponentToActorIfMissing(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetObjectReferenceArray(Name, Values);
	}
}

void AGameplayInteropManager::ProcessSetObjectClassReferenceArray(AActor* Target, FName Name, const TArray<TSubclassOf<UObject>>& Values)
{
	AddPropertiesComponentToActorIfMissing(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetObjectClassReferenceArray(Name, Values);
	}
}

void AGameplayInteropManager::ProcessSetActorComponentObjectReferenceArray(AActor* Target, FName Name, const TArray<UActorComponent*>& Values)
{
	AddPropertiesComponentToActorIfMissing(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetActorComponentObjectReferenceArray(Name, Values);
	}
}

void AGameplayInteropManager::ProcessSetActorComponentClassReferenceArray(AActor* Target, FName Name, const TArray<TSubclassOf<UActorComponent>>& Values)
{
	AddPropertiesComponentToActorIfMissing(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetActorComponentClassReferenceArray(Name, Values);
	}
}

void AGameplayInteropManager::ProcessSetTexture2DReferenceArray(AActor* Target, FName Name, const TArray<UTexture2D*>& Values)
{
	AddPropertiesComponentToActorIfMissing(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetTexture2DReferenceArray(Name, Values);
	}
}

void AGameplayInteropManager::ProcessSetMaterialReferenceArray(AActor* Target, FName Name, const TArray<UMaterialInterface*>& Values)
{
	AddPropertiesComponentToActorIfMissing(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetMaterialReferenceArray(Name, Values);
	}
}

void AGameplayInteropManager::ProcessSetStaticMeshReferenceArray(AActor* Target, FName Name, const TArray<UStaticMesh*>& Values)
{
	AddPropertiesComponentToActorIfMissing(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetStaticMeshReferenceArray(Name, Values);
	}
}

void AGameplayInteropManager::ProcessSetSkeletalMeshReferenceArray(AActor* Target, FName Name, const TArray<USkeletalMesh*>& Values)
{
	AddPropertiesComponentToActorIfMissing(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetSkeletalMeshReferenceArray(Name, Values);
	}
}

void AGameplayInteropManager::ProcessSetSoundReferenceArray(AActor* Target, FName Name, const TArray<USoundBase*>& Values)
{
	AddPropertiesComponentToActorIfMissing(Target);
	if (TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>())
	{
		PropertiesComponent->SetSoundReferenceArray(Name, Values);
	}
}

void AGameplayInteropManager::ProcessSetNiagaraSystemReferenceArray(AActor* Target, FName Name, const TArray<UNiagaraSystem*>& Values)
{
	AddPropertiesComponentToActorIfMissing(Target);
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

void AGameplayInteropManager::ProcessSendCommand(AActor* Target, FName Name, AActor* Origin)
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
		EGameplayInteropCommonActions CommonCommand;
		if (UGameplayInteropFunctionLibrary::IsCommandNameKnownAsCommonCommand(Name, CommonCommand))
		{
			TargetComponent->SendCommonAction(OriginComponent, CommonCommand);
		}
		else
		{
			TargetComponent->SendCommand(OriginComponent, Name);
		}

		return;
	}

	ProcessSendCommunication(TargetComponent, Mapping.Name, OriginComponent, Mapping.Type);
}

#pragma region Single Variable Parameters

void AGameplayInteropManager::ProcessSendBool(AActor* Target, FName Name, AActor* Origin, bool Value)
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
		TargetComponent->SendBool(OriginComponent, Name, Value);
		return;
	}

	switch (Mapping.Type)
	{
	case EGameplayInteropCommunicationType::BooleanSingle:
		TargetComponent->SendBool(OriginComponent, Mapping.Name, Value);
		break;
	case EGameplayInteropCommunicationType::ByteSingle:
		TargetComponent->SendByte(OriginComponent, Mapping.Name, UKismetMathLibrary::Conv_BoolToByte(Value) * Mapping.ValueMultiplier);
		break;
	case EGameplayInteropCommunicationType::IntegerSingle:
		TargetComponent->SendInteger(OriginComponent, Mapping.Name, UKismetMathLibrary::Conv_BoolToInt(Value) * Mapping.ValueMultiplier);
		break;
	case EGameplayInteropCommunicationType::Integer64Single:
		TargetComponent->SendInteger64(OriginComponent, Mapping.Name, UKismetMathLibrary::Conv_BoolToInt(Value) * Mapping.ValueMultiplier);
		break;
	case EGameplayInteropCommunicationType::FloatSingle:
		TargetComponent->SendFloat(OriginComponent, Mapping.Name, UKismetMathLibrary::Conv_BoolToDouble(Value) * Mapping.ValueMultiplier);
		break;
	case EGameplayInteropCommunicationType::StringSingle:
		TargetComponent->SendString(OriginComponent, Mapping.Name, UKismetStringLibrary::Conv_BoolToString(Value));
		break;
	case EGameplayInteropCommunicationType::BooleanArray:
		TargetComponent->SendBoolArray(OriginComponent, Mapping.Name, TArray<bool>{Value});
		break;
	case EGameplayInteropCommunicationType::ByteArray:
		TargetComponent->SendByteArray(OriginComponent, Mapping.Name, TArray<uint8>{UKismetMathLibrary::Conv_IntToByte(UKismetMathLibrary::Conv_BoolToByte(Value)* Mapping.ValueMultiplier)});
		break;
	case EGameplayInteropCommunicationType::IntegerArray:
		TargetComponent->SendIntegerArray(OriginComponent, Mapping.Name, TArray<int32>{static_cast<int32>(UKismetMathLibrary::Conv_BoolToInt(Value)* Mapping.ValueMultiplier)});
		break;
	case EGameplayInteropCommunicationType::Integer64Array:
		TargetComponent->SendInteger64Array(OriginComponent, Mapping.Name, TArray<int64>{static_cast<int64>(UKismetMathLibrary::Conv_BoolToInt(Value)* Mapping.ValueMultiplier)});
		break;
	case EGameplayInteropCommunicationType::FloatArray:
		TargetComponent->SendFloatArray(OriginComponent, Mapping.Name, TArray<double>{UKismetMathLibrary::Conv_BoolToDouble(Value)* Mapping.ValueMultiplier});
		break;
	case EGameplayInteropCommunicationType::StringArray:
		TargetComponent->SendStringArray(OriginComponent, Mapping.Name, TArray<FString>{UKismetStringLibrary::Conv_BoolToString(Value)});
		break;
	default:
		ProcessSendCommunication(TargetComponent, Mapping.Name, OriginComponent, Mapping.Type);
		break;
	}
}

void AGameplayInteropManager::ProcessSendByte(AActor* Target, FName Name, AActor* Origin, uint8 Value)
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
		TargetComponent->SendByte(OriginComponent, Name, Value);
		return;
	}

	switch (Mapping.Type)
	{
	case EGameplayInteropCommunicationType::BooleanSingle:
		TargetComponent->SendBool(OriginComponent, Mapping.Name, UKismetMathLibrary::Conv_IntToBool(Value));
		break;
	case EGameplayInteropCommunicationType::ByteSingle:
		TargetComponent->SendByte(OriginComponent, Mapping.Name, Value * Mapping.ValueMultiplier);
		break;
	case EGameplayInteropCommunicationType::IntegerSingle:
		TargetComponent->SendInteger(OriginComponent, Mapping.Name, UKismetMathLibrary::Conv_ByteToInt(Value) * Mapping.ValueMultiplier);
		break;
	case EGameplayInteropCommunicationType::Integer64Single:
		TargetComponent->SendInteger64(OriginComponent, Mapping.Name, UKismetMathLibrary::Conv_ByteToInt64(Value) * Mapping.ValueMultiplier);
		break;
	case EGameplayInteropCommunicationType::FloatSingle:
		TargetComponent->SendFloat(OriginComponent, Mapping.Name, UKismetMathLibrary::Conv_ByteToDouble(Value) * Mapping.ValueMultiplier);
		break;
	case EGameplayInteropCommunicationType::StringSingle:
		TargetComponent->SendString(OriginComponent, Mapping.Name, UKismetStringLibrary::Conv_ByteToString(Value));
		break;
	case EGameplayInteropCommunicationType::BooleanArray:
		TargetComponent->SendBoolArray(OriginComponent, Mapping.Name, TArray<bool>{UKismetMathLibrary::Conv_IntToBool(Value)});
		break;
	case EGameplayInteropCommunicationType::ByteArray:
		TargetComponent->SendByteArray(OriginComponent, Mapping.Name, TArray<uint8>{static_cast<uint8>(Value* Mapping.ValueMultiplier)});
		break;
	case EGameplayInteropCommunicationType::IntegerArray:
		TargetComponent->SendIntegerArray(OriginComponent, Mapping.Name, TArray<int32>{static_cast<int32>(UKismetMathLibrary::Conv_ByteToInt(Value)* Mapping.ValueMultiplier)});
		break;
	case EGameplayInteropCommunicationType::Integer64Array:
		TargetComponent->SendInteger64Array(OriginComponent, Mapping.Name, TArray<int64>{static_cast<int64>(UKismetMathLibrary::Conv_ByteToInt64(Value)* Mapping.ValueMultiplier)});
		break;
	case EGameplayInteropCommunicationType::FloatArray:
		TargetComponent->SendFloatArray(OriginComponent, Mapping.Name, TArray<double>{UKismetMathLibrary::Conv_ByteToDouble(Value)* Mapping.ValueMultiplier});
		break;
	case EGameplayInteropCommunicationType::StringArray:
		TargetComponent->SendStringArray(OriginComponent, Mapping.Name, TArray<FString>{UKismetStringLibrary::Conv_ByteToString(Value)});
		break;
	default:
		ProcessSendCommunication(TargetComponent, Mapping.Name, OriginComponent, Mapping.Type);
		break;
	}
}

void AGameplayInteropManager::ProcessSendInteger(AActor* Target, FName Name, AActor* Origin, int32 Value)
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
		TargetComponent->SendInteger(OriginComponent, Name, Value);
		return;
	}

	switch (Mapping.Type)
	{
	case EGameplayInteropCommunicationType::BooleanSingle:
		TargetComponent->SendBool(OriginComponent, Mapping.Name, UKismetMathLibrary::Conv_IntToBool(Value));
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
		TargetComponent->SendFloat(OriginComponent, Mapping.Name, UKismetMathLibrary::Conv_IntToDouble(Value) * Mapping.ValueMultiplier);
		break;
	case EGameplayInteropCommunicationType::StringSingle:
		TargetComponent->SendString(OriginComponent, Mapping.Name, UKismetStringLibrary::Conv_Int64ToString(UKismetMathLibrary::Conv_DoubleToInt64(Value * Mapping.ValueMultiplier)));
		break;
	case EGameplayInteropCommunicationType::BooleanArray:
		TargetComponent->SendBoolArray(OriginComponent, Mapping.Name, TArray<bool>{UKismetMathLibrary::Conv_IntToBool(Value)});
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
		TargetComponent->SendFloatArray(OriginComponent, Mapping.Name, TArray<double>{UKismetMathLibrary::Conv_IntToDouble(Value)* Mapping.ValueMultiplier});
		break;
	case EGameplayInteropCommunicationType::StringArray:
		TargetComponent->SendStringArray(OriginComponent, Mapping.Name, TArray<FString>{UKismetStringLibrary::Conv_Int64ToString(UKismetMathLibrary::Conv_DoubleToInt64(Value* Mapping.ValueMultiplier))});
		break;
	default:
		ProcessSendCommunication(TargetComponent, Mapping.Name, OriginComponent, Mapping.Type);
		break;
	}
}

void AGameplayInteropManager::ProcessSendInteger64(AActor* Target, FName Name, AActor* Origin, int64 Value)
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
		TargetComponent->SendInteger64(OriginComponent, Name, Value);
		return;
	}

	switch (Mapping.Type)
	{
	case EGameplayInteropCommunicationType::BooleanSingle:
		TargetComponent->SendBool(OriginComponent, Mapping.Name, UKismetMathLibrary::Conv_IntToBool(UKismetMathLibrary::Conv_Int64ToInt(Value)));
		break;
	case EGameplayInteropCommunicationType::ByteSingle:
		TargetComponent->SendByte(OriginComponent, Mapping.Name, UKismetMathLibrary::Conv_Int64ToByte(Value * Mapping.ValueMultiplier));
		break;
	case EGameplayInteropCommunicationType::IntegerSingle:
		TargetComponent->SendInteger(OriginComponent, Mapping.Name, UKismetMathLibrary::Conv_Int64ToInt(Value * Mapping.ValueMultiplier));
		break;
	case EGameplayInteropCommunicationType::Integer64Single:
		TargetComponent->SendInteger64(OriginComponent, Mapping.Name, Value * Mapping.ValueMultiplier);
		break;
	case EGameplayInteropCommunicationType::FloatSingle:
		TargetComponent->SendFloat(OriginComponent, Mapping.Name, UKismetMathLibrary::Conv_Int64ToDouble(Value * Mapping.ValueMultiplier));
		break;
	case EGameplayInteropCommunicationType::StringSingle:
		TargetComponent->SendString(OriginComponent, Mapping.Name, UKismetStringLibrary::Conv_Int64ToString(Value * Mapping.ValueMultiplier));
		break;
	case EGameplayInteropCommunicationType::BooleanArray:
		TargetComponent->SendBoolArray(OriginComponent, Mapping.Name, TArray<bool>{UKismetMathLibrary::Conv_IntToBool(UKismetMathLibrary::Conv_Int64ToInt(Value))});
		break;
	case EGameplayInteropCommunicationType::ByteArray:
		TargetComponent->SendByteArray(OriginComponent, Mapping.Name, TArray<uint8>{UKismetMathLibrary::Conv_Int64ToByte(Value* Mapping.ValueMultiplier)});
		break;
	case EGameplayInteropCommunicationType::IntegerArray:
		TargetComponent->SendIntegerArray(OriginComponent, Mapping.Name, TArray<int32>{UKismetMathLibrary::Conv_Int64ToInt(Value* Mapping.ValueMultiplier)});
		break;
	case EGameplayInteropCommunicationType::Integer64Array:
		TargetComponent->SendInteger64Array(OriginComponent, Mapping.Name, TArray<int64>{UKismetMathLibrary::Conv_DoubleToInt64(Value* Mapping.ValueMultiplier)});
		break;
	case EGameplayInteropCommunicationType::FloatArray:
		TargetComponent->SendFloatArray(OriginComponent, Mapping.Name, TArray<double>{Value* Mapping.ValueMultiplier});
		break;
	case EGameplayInteropCommunicationType::StringArray:
		TargetComponent->SendStringArray(OriginComponent, Mapping.Name, TArray<FString>{UKismetStringLibrary::Conv_Int64ToString(Value* Mapping.ValueMultiplier)});
		break;
	default:
		ProcessSendCommunication(TargetComponent, Mapping.Name, OriginComponent, Mapping.Type);
		break;
	}
}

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
		/*
		EGameplayInteropCommonActionsFloat Data;
		if (UGameplayInteropFunctionLibrary::IsDataNameKnownAsCommonDataFloat(Name, Data))
		{
			TargetComponent->SendCommonActionFloat(OriginComponent, Data, Value);
		}
		else
		{
			TargetComponent->SendFloat(OriginComponent, Name, Value);
		}
		*/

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

void AGameplayInteropManager::ProcessSendString(AActor* Target, FName Name, AActor* Origin, const FString& Value)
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
		/*
		EGameplayInteropCommonActionsString Data;
		if (UGameplayInteropFunctionLibrary::IsDataNameKnownAsCommonDataString(Name, Data))
		{
			TargetComponent->SendCommonActionString(OriginComponent, Data, Value);
		}
		else
		{
			TargetComponent->SendString(OriginComponent, Name, Value);
		}
		*/

		TargetComponent->SendString(OriginComponent, Name, Value);
		return;
	}

	switch (Mapping.Type)
	{
	case EGameplayInteropCommunicationType::BooleanSingle:
		TargetComponent->SendBool(OriginComponent, Mapping.Name, UKismetMathLibrary::Conv_IntToBool(UKismetStringLibrary::Conv_StringToInt(Value)));
		break;
	case EGameplayInteropCommunicationType::ByteSingle:
		TargetComponent->SendByte(OriginComponent, Mapping.Name, UKismetMathLibrary::Conv_IntToByte(UKismetStringLibrary::Conv_StringToInt(Value)) * Mapping.ValueMultiplier);
		break;
	case EGameplayInteropCommunicationType::IntegerSingle:
		TargetComponent->SendInteger(OriginComponent, Mapping.Name, UKismetStringLibrary::Conv_StringToInt(Value) * Mapping.ValueMultiplier);
		break;
	case EGameplayInteropCommunicationType::Integer64Single:
		TargetComponent->SendInteger64(OriginComponent, Mapping.Name, UKismetStringLibrary::Conv_StringToInt64(Value) * Mapping.ValueMultiplier);
		break;
	case EGameplayInteropCommunicationType::FloatSingle:
		TargetComponent->SendFloat(OriginComponent, Mapping.Name, UKismetStringLibrary::Conv_StringToDouble(Value) * Mapping.ValueMultiplier);
		break;
	case EGameplayInteropCommunicationType::StringSingle:
		TargetComponent->SendString(OriginComponent, Mapping.Name, Value);
		break;
	case EGameplayInteropCommunicationType::BooleanArray:
		TargetComponent->SendBoolArray(OriginComponent, Mapping.Name, TArray<bool>{UKismetMathLibrary::Conv_IntToBool(UKismetStringLibrary::Conv_StringToInt(Value))});
		break;
	case EGameplayInteropCommunicationType::ByteArray:
		TargetComponent->SendByteArray(OriginComponent, Mapping.Name, TArray<uint8>{UKismetMathLibrary::Conv_IntToByte(UKismetStringLibrary::Conv_StringToInt(Value))});
		break;
	case EGameplayInteropCommunicationType::IntegerArray:
		TargetComponent->SendIntegerArray(OriginComponent, Mapping.Name, TArray<int32>{UKismetStringLibrary::Conv_StringToInt(Value)});
		break;
	case EGameplayInteropCommunicationType::Integer64Array:
		TargetComponent->SendInteger64Array(OriginComponent, Mapping.Name, TArray<int64>{UKismetStringLibrary::Conv_StringToInt64(Value)});
		break;
	case EGameplayInteropCommunicationType::FloatArray:
		TargetComponent->SendFloatArray(OriginComponent, Mapping.Name, TArray<double>{UKismetStringLibrary::Conv_StringToDouble(Value)});
		break;
	case EGameplayInteropCommunicationType::StringArray:
		TargetComponent->SendStringArray(OriginComponent, Mapping.Name, TArray<FString>{Value});
		break;
	default:
		ProcessSendCommunication(TargetComponent, Mapping.Name, OriginComponent, Mapping.Type);
		break;
	}
}

void AGameplayInteropManager::ProcessSendVector(AActor* Target, FName Name, AActor* Origin, FVector Value)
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
		/*
		EGameplayInteropCommonDataVector Data;
		if (UGameplayInteropFunctionLibrary::IsDataNameKnownAsCommonDataVector(Name, Data))
		{
			TargetComponent->SendCommonVector(OriginComponent, Data, Value);
		}
		else
		{
			TargetComponent->SendVector(OriginComponent, Name, Value);
		}
		*/

		TargetComponent->SendVector(OriginComponent, Name, Value);
		return;
	}

	switch (Mapping.Type)
	{
	case EGameplayInteropCommunicationType::VectorSingle:
		TargetComponent->SendVector(OriginComponent, Mapping.Name, Value);
		break;
	case EGameplayInteropCommunicationType::VectorArray:
		TargetComponent->SendVectorArray(OriginComponent, Mapping.Name, TArray<FVector>{Value});
		break;
	default:
		ProcessSendCommunication(TargetComponent, Mapping.Name, OriginComponent, Mapping.Type);
		break;
	}
}

void AGameplayInteropManager::ProcessSendRotator(AActor* Target, FName Name, AActor* Origin, FRotator Value)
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
		TargetComponent->SendRotator(OriginComponent, Name, Value);
		return;
	}

	switch (Mapping.Type)
	{
	case EGameplayInteropCommunicationType::RotatorSingle:
		TargetComponent->SendRotator(OriginComponent, Mapping.Name, Value);
		break;
	case EGameplayInteropCommunicationType::RotatorArray:
		TargetComponent->SendRotatorArray(OriginComponent, Mapping.Name, TArray<FRotator>{Value});
		break;
	default:
		ProcessSendCommunication(TargetComponent, Mapping.Name, OriginComponent, Mapping.Type);
		break;
	}
}

void AGameplayInteropManager::ProcessSendTransform(AActor* Target, FName Name, AActor* Origin, FTransform Value)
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
		/*
		EGameplayInteropCommonDataTransform Data;
		if (UGameplayInteropFunctionLibrary::IsDataNameKnownAsCommonDataTransform(Name, Data))
		{
			TargetComponent->SendCommonTransform(OriginComponent, Data, Value);
		}
		else
		{
			TargetComponent->SendTransform(OriginComponent, Name, Value);
		}
		*/

		TargetComponent->SendTransform(OriginComponent, Name, Value);
		return;
	}

	switch (Mapping.Type)
	{
	case EGameplayInteropCommunicationType::TransformSingle:
		TargetComponent->SendTransform(OriginComponent, Mapping.Name, Value);
		break;
	case EGameplayInteropCommunicationType::TransformArray:
		TargetComponent->SendTransformArray(OriginComponent, Mapping.Name, TArray<FTransform>{Value});
		break;
	default:
		ProcessSendCommunication(TargetComponent, Mapping.Name, OriginComponent, Mapping.Type);
		break;
	}
}

void AGameplayInteropManager::ProcessSendVector2D(AActor* Target, FName Name, AActor* Origin, FVector2D Value)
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
		TargetComponent->SendVector2D(OriginComponent, Name, Value);
		return;
	}

	switch (Mapping.Type)
	{
	case EGameplayInteropCommunicationType::Vector2DSingle:
		TargetComponent->SendVector2D(OriginComponent, Mapping.Name, Value);
		break;
	case EGameplayInteropCommunicationType::Vector2DArray:
		TargetComponent->SendVector2DArray(OriginComponent, Mapping.Name, TArray<FVector2D>{Value});
		break;
	default:
		ProcessSendCommunication(TargetComponent, Mapping.Name, OriginComponent, Mapping.Type);
		break;
	}
}

void AGameplayInteropManager::ProcessSendLinearColor(AActor* Target, FName Name, AActor* Origin, FLinearColor Value)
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
		TargetComponent->SendLinearColor(OriginComponent, Name, Value);
		return;
	}

	switch (Mapping.Type)
	{
	case EGameplayInteropCommunicationType::LinearColorSingle:
		TargetComponent->SendLinearColor(OriginComponent, Mapping.Name, Value);
		break;
	case EGameplayInteropCommunicationType::LinearColorArray:
		TargetComponent->SendLinearColorArray(OriginComponent, Mapping.Name, TArray<FLinearColor>{Value});
		break;
	default:
		ProcessSendCommunication(TargetComponent, Mapping.Name, OriginComponent, Mapping.Type);
		break;
	}
}

void AGameplayInteropManager::ProcessSendActorObjectReference(AActor* Target, FName Name, AActor* Origin, AActor* Value)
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
		/*
		EGameplayInteropCommonDataActorObjectReference Data;
		if (UGameplayInteropFunctionLibrary::IsDataNameKnownAsCommonDataActorObjectReference(Name, Data))
		{
			TargetComponent->SendCommonActorObjectReference(OriginComponent, Data, Value);
		}
		else
		{
			TargetComponent->SendActorObjectReference(OriginComponent, Name, Value);
		}
		*/

		TargetComponent->SendActorObjectReference(OriginComponent, Name, Value);
		return;
	}

	switch (Mapping.Type)
	{
	case EGameplayInteropCommunicationType::ActorObjectReferenceSingle:
		TargetComponent->SendActorObjectReference(OriginComponent, Mapping.Name, Value);
		break;
	case EGameplayInteropCommunicationType::ActorObjectReferenceArray:
		TargetComponent->SendActorObjectReferenceArray(OriginComponent, Mapping.Name, TArray<AActor*>{Value});
		break;
	default:
		ProcessSendCommunication(TargetComponent, Mapping.Name, OriginComponent, Mapping.Type);
		break;
	}
}

void AGameplayInteropManager::ProcessSendActorClassReference(AActor* Target, FName Name, AActor* Origin, TSubclassOf<AActor> Value)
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
		TargetComponent->SendActorClassReference(OriginComponent, Name, Value);
		return;
	}

	switch (Mapping.Type)
	{
	case EGameplayInteropCommunicationType::ActorClassReferenceSingle:
		TargetComponent->SendActorClassReference(OriginComponent, Mapping.Name, Value);
		break;
	case EGameplayInteropCommunicationType::ActorClassReferenceArray:
		TargetComponent->SendActorClassReferenceArray(OriginComponent, Mapping.Name, TArray<TSubclassOf<AActor>>{Value});
		break;
	default:
		ProcessSendCommunication(TargetComponent, Mapping.Name, OriginComponent, Mapping.Type);
		break;
	}
}

void AGameplayInteropManager::ProcessSendObjectReference(AActor* Target, FName Name, AActor* Origin, UObject* Value)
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
		TargetComponent->SendObjectReference(OriginComponent, Name, Value);
		return;
	}

	switch (Mapping.Type)
	{
	case EGameplayInteropCommunicationType::ObjectReferenceSingle:
		TargetComponent->SendObjectReference(OriginComponent, Mapping.Name, Value);
		break;
	case EGameplayInteropCommunicationType::ObjectReferenceArray:
		TargetComponent->SendObjectReferenceArray(OriginComponent, Mapping.Name, TArray<UObject*>{Value});
		break;
	default:
		ProcessSendCommunication(TargetComponent, Mapping.Name, OriginComponent, Mapping.Type);
		break;
	}
}

void AGameplayInteropManager::ProcessSendObjectClassReference(AActor* Target, FName Name, AActor* Origin, TSubclassOf<UObject> Value)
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
		TargetComponent->SendObjectClassReference(OriginComponent, Name, Value);
		return;
	}

	switch (Mapping.Type)
	{
	case EGameplayInteropCommunicationType::ObjectClassReferenceSingle:
		TargetComponent->SendObjectClassReference(OriginComponent, Mapping.Name, Value);
		break;
	case EGameplayInteropCommunicationType::ObjectClassReferenceArray:
		TargetComponent->SendObjectClassReferenceArray(OriginComponent, Mapping.Name, TArray<TSubclassOf<UObject>>{Value});
		break;
	default:
		ProcessSendCommunication(TargetComponent, Mapping.Name, OriginComponent, Mapping.Type);
		break;
	}
}

void AGameplayInteropManager::ProcessSendActorComponentObjectReference(AActor* Target, FName Name, AActor* Origin, UActorComponent* Value)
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
		TargetComponent->SendActorComponentObjectReference(OriginComponent, Name, Value);
		return;
	}

	switch (Mapping.Type)
	{
	case EGameplayInteropCommunicationType::ActorComponentObjectReferenceSingle:
		TargetComponent->SendActorComponentObjectReference(OriginComponent, Mapping.Name, Value);
		break;
	case EGameplayInteropCommunicationType::ActorComponentObjectReferenceArray:
		TargetComponent->SendActorComponentObjectReferenceArray(OriginComponent, Mapping.Name, TArray<UActorComponent*>{Value});
		break;
	default:
		ProcessSendCommunication(TargetComponent, Mapping.Name, OriginComponent, Mapping.Type);
		break;
	}
}

void AGameplayInteropManager::ProcessSendActorComponentClassReference(AActor* Target, FName Name, AActor* Origin, TSubclassOf<UActorComponent> Value)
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
		TargetComponent->SendActorComponentClassReference(OriginComponent, Name, Value);
		return;
	}

	switch (Mapping.Type)
	{
	case EGameplayInteropCommunicationType::ActorComponentClassReferenceSingle:
		TargetComponent->SendActorComponentClassReference(OriginComponent, Mapping.Name, Value);
		break;
	case EGameplayInteropCommunicationType::ActorComponentClassReferenceArray:
		TargetComponent->SendActorComponentClassReferenceArray(OriginComponent, Mapping.Name, TArray<TSubclassOf<UActorComponent>>{Value});
		break;
	default:
		ProcessSendCommunication(TargetComponent, Mapping.Name, OriginComponent, Mapping.Type);
		break;
	}
}

void AGameplayInteropManager::ProcessSendTexture2DReference(AActor* Target, FName Name, AActor* Origin, UTexture2D* Value)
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
		TargetComponent->SendTexture2DReference(OriginComponent, Name, Value);
		return;
	}

	switch (Mapping.Type)
	{
	case EGameplayInteropCommunicationType::Texture2DReferenceSingle:
		TargetComponent->SendTexture2DReference(OriginComponent, Mapping.Name, Value);
		break;
	case EGameplayInteropCommunicationType::Texture2DReferenceArray:
		TargetComponent->SendTexture2DReferenceArray(OriginComponent, Mapping.Name, TArray<UTexture2D*>{Value});
		break;
	default:
		ProcessSendCommunication(TargetComponent, Mapping.Name, OriginComponent, Mapping.Type);
		break;
	}
}

void AGameplayInteropManager::ProcessSendMaterialReference(AActor* Target, FName Name, AActor* Origin, UMaterialInterface* Value)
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
		TargetComponent->SendMaterialReference(OriginComponent, Name, Value);
		return;
	}

	switch (Mapping.Type)
	{
	case EGameplayInteropCommunicationType::MaterialReferenceSingle:
		TargetComponent->SendMaterialReference(OriginComponent, Mapping.Name, Value);
		break;
	case EGameplayInteropCommunicationType::MaterialReferenceArray:
		TargetComponent->SendMaterialReferenceArray(OriginComponent, Mapping.Name, TArray<UMaterialInterface*>{Value});
		break;
	default:
		ProcessSendCommunication(TargetComponent, Mapping.Name, OriginComponent, Mapping.Type);
		break;
	}
}

void AGameplayInteropManager::ProcessSendStaticMeshReference(AActor* Target, FName Name, AActor* Origin, UStaticMesh* Value)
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
		TargetComponent->SendStaticMeshReference(OriginComponent, Name, Value);
		return;
	}

	switch (Mapping.Type)
	{
	case EGameplayInteropCommunicationType::StaticMeshReferenceSingle:
		TargetComponent->SendStaticMeshReference(OriginComponent, Mapping.Name, Value);
		break;
	case EGameplayInteropCommunicationType::StaticMeshReferenceArray:
		TargetComponent->SendStaticMeshReferenceArray(OriginComponent, Mapping.Name, TArray<UStaticMesh*>{Value});
		break;
	default:
		ProcessSendCommunication(TargetComponent, Mapping.Name, OriginComponent, Mapping.Type);
		break;
	}
}

void AGameplayInteropManager::ProcessSendSkeletalMeshReference(AActor* Target, FName Name, AActor* Origin, USkeletalMesh* Value)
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
		TargetComponent->SendSkeletalMeshReference(OriginComponent, Name, Value);
		return;
	}

	switch (Mapping.Type)
	{
	case EGameplayInteropCommunicationType::SkeletalMeshReferenceSingle:
		TargetComponent->SendSkeletalMeshReference(OriginComponent, Mapping.Name, Value);
		break;
	case EGameplayInteropCommunicationType::SkeletalMeshReferenceArray:
		TargetComponent->SendSkeletalMeshReferenceArray(OriginComponent, Mapping.Name, TArray<USkeletalMesh*>{Value});
		break;
	default:
		ProcessSendCommunication(TargetComponent, Mapping.Name, OriginComponent, Mapping.Type);
		break;
	}
}

void AGameplayInteropManager::ProcessSendSoundReference(AActor* Target, FName Name, AActor* Origin, USoundBase* Value)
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
		TargetComponent->SendSoundReference(OriginComponent, Name, Value);
		return;
	}

	switch (Mapping.Type)
	{
	case EGameplayInteropCommunicationType::SoundReferenceSingle:
		TargetComponent->SendSoundReference(OriginComponent, Mapping.Name, Value);
		break;
	case EGameplayInteropCommunicationType::SoundReferenceArray:
		TargetComponent->SendSoundReferenceArray(OriginComponent, Mapping.Name, TArray<USoundBase*>{Value});
		break;
	default:
		ProcessSendCommunication(TargetComponent, Mapping.Name, OriginComponent, Mapping.Type);
		break;
	}
}

void AGameplayInteropManager::ProcessSendNiagaraSystemReference(AActor* Target, FName Name, AActor* Origin, UNiagaraSystem* Value)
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
		TargetComponent->SendNiagaraSystemReference(OriginComponent, Name, Value);
		return;
	}

	switch (Mapping.Type)
	{
	case EGameplayInteropCommunicationType::NiagaraSystemReferenceSingle:
		TargetComponent->SendNiagaraSystemReference(OriginComponent, Mapping.Name, Value);
		break;
	case EGameplayInteropCommunicationType::NiagaraSystemReferenceArray:
		TargetComponent->SendNiagaraSystemReferenceArray(OriginComponent, Mapping.Name, TArray<UNiagaraSystem*>{Value});
		break;
	default:
		ProcessSendCommunication(TargetComponent, Mapping.Name, OriginComponent, Mapping.Type);
		break;
	}
}

#pragma endregion

#pragma region Array Variable Parameters

void AGameplayInteropManager::ProcessSendBoolArray(AActor* Target, FName Name, AActor* Origin, const TArray<bool>& Values)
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
		TargetComponent->SendBoolArray(OriginComponent, Name, Values);
		return;
	}

	switch (Mapping.Type)
	{
	case EGameplayInteropCommunicationType::BooleanArray:
		TargetComponent->SendBoolArray(OriginComponent, Mapping.Name, Values);
		break;
	case EGameplayInteropCommunicationType::BooleanSingle:
		TargetComponent->SendBool(OriginComponent, Mapping.Name, Values.IsEmpty() ? 0 : Values[0]);
		break;
	default:
		ProcessSendCommunication(TargetComponent, Mapping.Name, OriginComponent, Mapping.Type);
		break;
	}
}

void AGameplayInteropManager::ProcessSendByteArray(AActor* Target, FName Name, AActor* Origin, const TArray<uint8>& Values)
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
		TargetComponent->SendByteArray(OriginComponent, Name, Values);
		return;
	}

	switch (Mapping.Type)
	{
	case EGameplayInteropCommunicationType::ByteArray:
		TargetComponent->SendByteArray(OriginComponent, Mapping.Name, Values);
		break;
	case EGameplayInteropCommunicationType::ByteSingle:
		TargetComponent->SendByte(OriginComponent, Mapping.Name, Values.IsEmpty() ? 0 : Values[0]);
		break;
	default:
		ProcessSendCommunication(TargetComponent, Mapping.Name, OriginComponent, Mapping.Type);
		break;
	}
}

void AGameplayInteropManager::ProcessSendIntegerArray(AActor* Target, FName Name, AActor* Origin, const TArray<int32>& Values)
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
		TargetComponent->SendIntegerArray(OriginComponent, Name, Values);
		return;
	}

	switch (Mapping.Type)
	{
	case EGameplayInteropCommunicationType::IntegerArray:
		TargetComponent->SendIntegerArray(OriginComponent, Mapping.Name, Values);
		break;
	case EGameplayInteropCommunicationType::IntegerSingle:
		TargetComponent->SendInteger(OriginComponent, Mapping.Name, Values.IsEmpty() ? 0 : Values[0]);
		break;
	default:
		ProcessSendCommunication(TargetComponent, Mapping.Name, OriginComponent, Mapping.Type);
		break;
	}
}

void AGameplayInteropManager::ProcessSendInteger64Array(AActor* Target, FName Name, AActor* Origin, const TArray<int64>& Values)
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
		TargetComponent->SendInteger64Array(OriginComponent, Name, Values);
		return;
	}

	switch (Mapping.Type)
	{
	case EGameplayInteropCommunicationType::Integer64Array:
		TargetComponent->SendInteger64Array(OriginComponent, Mapping.Name, Values);
		break;
	case EGameplayInteropCommunicationType::Integer64Single:
		TargetComponent->SendInteger64(OriginComponent, Mapping.Name, Values.IsEmpty() ? 0 : Values[0]);
		break;
	default:
		ProcessSendCommunication(TargetComponent, Mapping.Name, OriginComponent, Mapping.Type);
		break;
	}
}

void AGameplayInteropManager::ProcessSendFloatArray(AActor* Target, FName Name, AActor* Origin, const TArray<double>& Values)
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
		TargetComponent->SendFloatArray(OriginComponent, Name, Values);
		return;
	}

	switch (Mapping.Type)
	{
	case EGameplayInteropCommunicationType::FloatArray:
		TargetComponent->SendFloatArray(OriginComponent, Mapping.Name, Values);
		break;
	case EGameplayInteropCommunicationType::FloatSingle:
		TargetComponent->SendFloat(OriginComponent, Mapping.Name, Values.IsEmpty() ? 0 : Values[0]);
		break;
	default:
		ProcessSendCommunication(TargetComponent, Mapping.Name, OriginComponent, Mapping.Type);
		break;
	}
}

void AGameplayInteropManager::ProcessSendStringArray(AActor* Target, FName Name, AActor* Origin, const TArray<FString>& Values)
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
		TargetComponent->SendStringArray(OriginComponent, Name, Values);
		return;
	}

	switch (Mapping.Type)
	{
	case EGameplayInteropCommunicationType::StringArray:
		TargetComponent->SendStringArray(OriginComponent, Mapping.Name, Values);
		break;
	case EGameplayInteropCommunicationType::StringSingle:
		TargetComponent->SendString(OriginComponent, Mapping.Name, Values.IsEmpty() ? TEXT("") : Values[0]);
		break;
	default:
		ProcessSendCommunication(TargetComponent, Mapping.Name, OriginComponent, Mapping.Type);
		break;
	}
}

void AGameplayInteropManager::ProcessSendVectorArray(AActor* Target, FName Name, AActor* Origin, const TArray<FVector>& Values)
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
		TargetComponent->SendVectorArray(OriginComponent, Name, Values);
		return;
	}

	switch (Mapping.Type)
	{
	case EGameplayInteropCommunicationType::VectorArray:
		TargetComponent->SendVectorArray(OriginComponent, Mapping.Name, Values);
		break;
	case EGameplayInteropCommunicationType::VectorSingle:
		TargetComponent->SendVector(OriginComponent, Mapping.Name, Values.IsEmpty() ? FVector::ZeroVector : Values[0]);
		break;
	default:
		ProcessSendCommunication(TargetComponent, Mapping.Name, OriginComponent, Mapping.Type);
		break;
	}
}

void AGameplayInteropManager::ProcessSendRotatorArray(AActor* Target, FName Name, AActor* Origin, const TArray<FRotator>& Values)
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
		TargetComponent->SendRotatorArray(OriginComponent, Name, Values);
		return;
	}

	switch (Mapping.Type)
	{
	case EGameplayInteropCommunicationType::RotatorArray:
		TargetComponent->SendRotatorArray(OriginComponent, Mapping.Name, Values);
		break;
	case EGameplayInteropCommunicationType::RotatorSingle:
		TargetComponent->SendRotator(OriginComponent, Mapping.Name, Values.IsEmpty() ? FRotator::ZeroRotator : Values[0]);
		break;
	default:
		ProcessSendCommunication(TargetComponent, Mapping.Name, OriginComponent, Mapping.Type);
		break;
	}
}

void AGameplayInteropManager::ProcessSendTransformArray(AActor* Target, FName Name, AActor* Origin, const TArray<FTransform>& Values)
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
		TargetComponent->SendTransformArray(OriginComponent, Name, Values);
		return;
	}

	switch (Mapping.Type)
	{
	case EGameplayInteropCommunicationType::TransformArray:
		TargetComponent->SendTransformArray(OriginComponent, Mapping.Name, Values);
		break;
	case EGameplayInteropCommunicationType::TransformSingle:
		TargetComponent->SendTransform(OriginComponent, Mapping.Name, Values.IsEmpty() ? FTransform::Identity : Values[0]);
		break;
	default:
		ProcessSendCommunication(TargetComponent, Mapping.Name, OriginComponent, Mapping.Type);
		break;
	}
}

void AGameplayInteropManager::ProcessSendVector2DArray(AActor* Target, FName Name, AActor* Origin, const TArray<FVector2D>& Values)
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
		TargetComponent->SendVector2DArray(OriginComponent, Name, Values);
		return;
	}

	switch (Mapping.Type)
	{
	case EGameplayInteropCommunicationType::Vector2DArray:
		TargetComponent->SendVector2DArray(OriginComponent, Mapping.Name, Values);
		break;
	case EGameplayInteropCommunicationType::Vector2DSingle:
		TargetComponent->SendVector2D(OriginComponent, Mapping.Name, Values.IsEmpty() ? FVector2D::ZeroVector : Values[0]);
		break;
	default:
		ProcessSendCommunication(TargetComponent, Mapping.Name, OriginComponent, Mapping.Type);
		break;
	}
}

void AGameplayInteropManager::ProcessSendLinearColorArray(AActor* Target, FName Name, AActor* Origin, const TArray<FLinearColor>& Values)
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
		TargetComponent->SendLinearColorArray(OriginComponent, Name, Values);
		return;
	}

	switch (Mapping.Type)
	{
	case EGameplayInteropCommunicationType::LinearColorArray:
		TargetComponent->SendLinearColorArray(OriginComponent, Mapping.Name, Values);
		break;
	case EGameplayInteropCommunicationType::LinearColorSingle:
		TargetComponent->SendLinearColor(OriginComponent, Mapping.Name, Values.IsEmpty() ? FLinearColor::Black : Values[0]);
		break;
	default:
		ProcessSendCommunication(TargetComponent, Mapping.Name, OriginComponent, Mapping.Type);
		break;
	}
}

void AGameplayInteropManager::ProcessSendActorObjectReferenceArray(AActor* Target, FName Name, AActor* Origin, const TArray<AActor*>& Values)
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
		TargetComponent->SendActorObjectReferenceArray(OriginComponent, Name, Values);
		return;
	}

	switch (Mapping.Type)
	{
	case EGameplayInteropCommunicationType::ActorObjectReferenceArray:
		TargetComponent->SendActorObjectReferenceArray(OriginComponent, Mapping.Name, Values);
		break;
	case EGameplayInteropCommunicationType::ActorObjectReferenceSingle:
		TargetComponent->SendActorObjectReference(OriginComponent, Mapping.Name, Values.IsEmpty() ? nullptr : Values[0]);
		break;
	default:
		ProcessSendCommunication(TargetComponent, Mapping.Name, OriginComponent, Mapping.Type);
		break;
	}
}

void AGameplayInteropManager::ProcessSendActorClassReferenceArray(AActor* Target, FName Name, AActor* Origin, const TArray<TSubclassOf<AActor>>& Values)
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
		TargetComponent->SendActorClassReferenceArray(OriginComponent, Name, Values);
		return;
	}

	switch (Mapping.Type)
	{
	case EGameplayInteropCommunicationType::ActorClassReferenceArray:
		TargetComponent->SendActorClassReferenceArray(OriginComponent, Mapping.Name, Values);
		break;
	case EGameplayInteropCommunicationType::ActorClassReferenceSingle:
		TargetComponent->SendActorClassReference(OriginComponent, Mapping.Name, Values.IsEmpty() ? nullptr : Values[0]);
		break;
	default:
		ProcessSendCommunication(TargetComponent, Mapping.Name, OriginComponent, Mapping.Type);
		break;
	}
}

void AGameplayInteropManager::ProcessSendObjectReferenceArray(AActor* Target, FName Name, AActor* Origin, const TArray<UObject*>& Values)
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
		TargetComponent->SendObjectReferenceArray(OriginComponent, Name, Values);
		return;
	}

	switch (Mapping.Type)
	{
	case EGameplayInteropCommunicationType::ObjectReferenceArray:
		TargetComponent->SendObjectReferenceArray(OriginComponent, Mapping.Name, Values);
		break;
	case EGameplayInteropCommunicationType::ObjectReferenceSingle:
		TargetComponent->SendObjectReference(OriginComponent, Mapping.Name, Values.IsEmpty() ? nullptr : Values[0]);
		break;
	default:
		ProcessSendCommunication(TargetComponent, Mapping.Name, OriginComponent, Mapping.Type);
		break;
	}
}

void AGameplayInteropManager::ProcessSendObjectClassReferenceArray(AActor* Target, FName Name, AActor* Origin, const TArray<TSubclassOf<UObject>>& Values)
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
		TargetComponent->SendObjectClassReferenceArray(OriginComponent, Name, Values);
		return;
	}

	switch (Mapping.Type)
	{
	case EGameplayInteropCommunicationType::ObjectClassReferenceArray:
		TargetComponent->SendObjectClassReferenceArray(OriginComponent, Mapping.Name, Values);
		break;
	case EGameplayInteropCommunicationType::ObjectClassReferenceSingle:
		TargetComponent->SendObjectClassReference(OriginComponent, Mapping.Name, Values.IsEmpty() ? nullptr : Values[0]);
		break;
	default:
		ProcessSendCommunication(TargetComponent, Mapping.Name, OriginComponent, Mapping.Type);
		break;
	}
}

void AGameplayInteropManager::ProcessSendActorComponentObjectReferenceArray(AActor* Target, FName Name, AActor* Origin, const TArray<UActorComponent*>& Values)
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
		TargetComponent->SendActorComponentObjectReferenceArray(OriginComponent, Name, Values);
		return;
	}

	switch (Mapping.Type)
	{
	case EGameplayInteropCommunicationType::ActorComponentObjectReferenceArray:
		TargetComponent->SendActorComponentObjectReferenceArray(OriginComponent, Mapping.Name, Values);
		break;
	case EGameplayInteropCommunicationType::ActorComponentObjectReferenceSingle:
		TargetComponent->SendActorComponentObjectReference(OriginComponent, Mapping.Name, Values.IsEmpty() ? nullptr : Values[0]);
		break;
	default:
		ProcessSendCommunication(TargetComponent, Mapping.Name, OriginComponent, Mapping.Type);
		break;
	}
}

void AGameplayInteropManager::ProcessSendActorComponentClassReferenceArray(AActor* Target, FName Name, AActor* Origin, const TArray<TSubclassOf<UActorComponent>>& Values)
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
		TargetComponent->SendActorComponentClassReferenceArray(OriginComponent, Name, Values);
		return;
	}

	switch (Mapping.Type)
	{
	case EGameplayInteropCommunicationType::ActorComponentClassReferenceArray:
		TargetComponent->SendActorComponentClassReferenceArray(OriginComponent, Mapping.Name, Values);
		break;
	case EGameplayInteropCommunicationType::ActorComponentClassReferenceSingle:
		TargetComponent->SendActorComponentClassReference(OriginComponent, Mapping.Name, Values.IsEmpty() ? nullptr : Values[0]);
		break;
	default:
		ProcessSendCommunication(TargetComponent, Mapping.Name, OriginComponent, Mapping.Type);
		break;
	}
}

void AGameplayInteropManager::ProcessSendTexture2DReferenceArray(AActor* Target, FName Name, AActor* Origin, const TArray<UTexture2D*>& Values)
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
		TargetComponent->SendTexture2DReferenceArray(OriginComponent, Name, Values);
		return;
	}

	switch (Mapping.Type)
	{
	case EGameplayInteropCommunicationType::Texture2DReferenceArray:
		TargetComponent->SendTexture2DReferenceArray(OriginComponent, Mapping.Name, Values);
		break;
	case EGameplayInteropCommunicationType::Texture2DReferenceSingle:
		TargetComponent->SendTexture2DReference(OriginComponent, Mapping.Name, Values.IsEmpty() ? nullptr : Values[0]);
		break;
	default:
		ProcessSendCommunication(TargetComponent, Mapping.Name, OriginComponent, Mapping.Type);
		break;
	}
}

void AGameplayInteropManager::ProcessSendMaterialReferenceArray(AActor* Target, FName Name, AActor* Origin, const TArray<UMaterialInterface*>& Values)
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
		TargetComponent->SendMaterialReferenceArray(OriginComponent, Name, Values);
		return;
	}

	switch (Mapping.Type)
	{
	case EGameplayInteropCommunicationType::MaterialReferenceArray:
		TargetComponent->SendMaterialReferenceArray(OriginComponent, Mapping.Name, Values);
		break;
	case EGameplayInteropCommunicationType::MaterialReferenceSingle:
		TargetComponent->SendMaterialReference(OriginComponent, Mapping.Name, Values.IsEmpty() ? nullptr : Values[0]);
		break;
	default:
		ProcessSendCommunication(TargetComponent, Mapping.Name, OriginComponent, Mapping.Type);
		break;
	}
}

void AGameplayInteropManager::ProcessSendStaticMeshReferenceArray(AActor* Target, FName Name, AActor* Origin, const TArray<UStaticMesh*>& Values)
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
		TargetComponent->SendStaticMeshReferenceArray(OriginComponent, Name, Values);
		return;
	}

	switch (Mapping.Type)
	{
	case EGameplayInteropCommunicationType::StaticMeshReferenceArray:
		TargetComponent->SendStaticMeshReferenceArray(OriginComponent, Mapping.Name, Values);
		break;
	case EGameplayInteropCommunicationType::StaticMeshReferenceSingle:
		TargetComponent->SendStaticMeshReference(OriginComponent, Mapping.Name, Values.IsEmpty() ? nullptr : Values[0]);
		break;
	default:
		ProcessSendCommunication(TargetComponent, Mapping.Name, OriginComponent, Mapping.Type);
		break;
	}
}

void AGameplayInteropManager::ProcessSendSkeletalMeshReferenceArray(AActor* Target, FName Name, AActor* Origin, const TArray<USkeletalMesh*>& Values)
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
		TargetComponent->SendSkeletalMeshReferenceArray(OriginComponent, Name, Values);
		return;
	}

	switch (Mapping.Type)
	{
	case EGameplayInteropCommunicationType::SkeletalMeshReferenceArray:
		TargetComponent->SendSkeletalMeshReferenceArray(OriginComponent, Mapping.Name, Values);
		break;
	case EGameplayInteropCommunicationType::SkeletalMeshReferenceSingle:
		TargetComponent->SendSkeletalMeshReference(OriginComponent, Mapping.Name, Values.IsEmpty() ? nullptr : Values[0]);
		break;
	default:
		ProcessSendCommunication(TargetComponent, Mapping.Name, OriginComponent, Mapping.Type);
		break;
	}
}

void AGameplayInteropManager::ProcessSendSoundReferenceArray(AActor* Target, FName Name, AActor* Origin, const TArray<USoundBase*>& Values)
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
		TargetComponent->SendSoundReferenceArray(OriginComponent, Name, Values);
		return;
	}

	switch (Mapping.Type)
	{
	case EGameplayInteropCommunicationType::SoundReferenceArray:
		TargetComponent->SendSoundReferenceArray(OriginComponent, Mapping.Name, Values);
		break;
	case EGameplayInteropCommunicationType::SoundReferenceSingle:
		TargetComponent->SendSoundReference(OriginComponent, Mapping.Name, Values.IsEmpty() ? nullptr : Values[0]);
		break;
	default:
		ProcessSendCommunication(TargetComponent, Mapping.Name, OriginComponent, Mapping.Type);
		break;
	}
}

void AGameplayInteropManager::ProcessSendNiagaraSystemReferenceArray(AActor* Target, FName Name, AActor* Origin, const TArray<UNiagaraSystem*>& Values)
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
		TargetComponent->SendNiagaraSystemReferenceArray(OriginComponent, Name, Values);
		return;
	}

	switch (Mapping.Type)
	{
	case EGameplayInteropCommunicationType::NiagaraSystemReferenceArray:
		TargetComponent->SendNiagaraSystemReferenceArray(OriginComponent, Mapping.Name, Values);
		break;
	case EGameplayInteropCommunicationType::NiagaraSystemReferenceSingle:
		TargetComponent->SendNiagaraSystemReference(OriginComponent, Mapping.Name, Values.IsEmpty() ? nullptr : Values[0]);
		break;
	default:
		ProcessSendCommunication(TargetComponent, Mapping.Name, OriginComponent, Mapping.Type);
		break;
	}
}

#pragma endregion

#pragma endregion

void AGameplayInteropManager::ProcessSendCommunication(UGameplayInteropComponent* TargetComponent, FName Name, UGameplayInteropComponent* OriginComponent, TEnumAsByte<EGameplayInteropCommunicationType> Type)
{
	switch (Type)
	{
	case EGameplayInteropCommunicationType::Command:
		TargetComponent->SendCommand(OriginComponent, Name);
		break;
	case EGameplayInteropCommunicationType::BooleanSingle:
		TargetComponent->SendBool(OriginComponent, Name, false);
		break;
	case EGameplayInteropCommunicationType::ByteSingle:
		TargetComponent->SendByte(OriginComponent, Name, 0);
		break;
	case EGameplayInteropCommunicationType::IntegerSingle:
		TargetComponent->SendInteger(OriginComponent, Name, 0);
		break;
	case EGameplayInteropCommunicationType::Integer64Single:
		TargetComponent->SendInteger64(OriginComponent, Name, 0);
		break;
	case EGameplayInteropCommunicationType::FloatSingle:
		TargetComponent->SendFloat(OriginComponent, Name, 0.f);
		break;
	case EGameplayInteropCommunicationType::StringSingle:
		TargetComponent->SendString(OriginComponent, Name, TEXT(""));
		break;
	case EGameplayInteropCommunicationType::VectorSingle:
		TargetComponent->SendVector(OriginComponent, Name, FVector::ZeroVector);
		break;
	case EGameplayInteropCommunicationType::RotatorSingle:
		TargetComponent->SendRotator(OriginComponent, Name, FRotator::ZeroRotator);
		break;
	case EGameplayInteropCommunicationType::TransformSingle:
		TargetComponent->SendTransform(OriginComponent, Name, FTransform::Identity);
		break;
	case EGameplayInteropCommunicationType::Vector2DSingle:
		TargetComponent->SendVector2D(OriginComponent, Name, FVector2D::ZeroVector);
		break;
	case EGameplayInteropCommunicationType::LinearColorSingle:
		TargetComponent->SendLinearColor(OriginComponent, Name, FLinearColor::Black);
		break;
	case EGameplayInteropCommunicationType::ActorObjectReferenceSingle:
		TargetComponent->SendActorObjectReference(OriginComponent, Name, nullptr);
		break;
	case EGameplayInteropCommunicationType::ActorClassReferenceSingle:
		TargetComponent->SendActorClassReference(OriginComponent, Name, nullptr);
		break;
	case EGameplayInteropCommunicationType::ObjectReferenceSingle:
		TargetComponent->SendObjectReference(OriginComponent, Name, nullptr);
		break;
	case EGameplayInteropCommunicationType::ObjectClassReferenceSingle:
		TargetComponent->SendObjectClassReference(OriginComponent, Name, nullptr);
		break;
	case EGameplayInteropCommunicationType::ActorComponentObjectReferenceSingle:
		TargetComponent->SendActorComponentObjectReference(OriginComponent, Name, nullptr);
		break;
	case EGameplayInteropCommunicationType::ActorComponentClassReferenceSingle:
		TargetComponent->SendActorComponentClassReference(OriginComponent, Name, nullptr);
		break;
	case EGameplayInteropCommunicationType::Texture2DReferenceSingle:
		TargetComponent->SendTexture2DReference(OriginComponent, Name, nullptr);
		break;
	case EGameplayInteropCommunicationType::MaterialReferenceSingle:
		TargetComponent->SendMaterialReference(OriginComponent, Name, nullptr);
		break;
	case EGameplayInteropCommunicationType::StaticMeshReferenceSingle:
		TargetComponent->SendStaticMeshReference(OriginComponent, Name, nullptr);
		break;
	case EGameplayInteropCommunicationType::SkeletalMeshReferenceSingle:
		TargetComponent->SendSkeletalMeshReference(OriginComponent, Name, nullptr);
		break;
	case EGameplayInteropCommunicationType::SoundReferenceSingle:
		TargetComponent->SendSoundReference(OriginComponent, Name, nullptr);
		break;
	case EGameplayInteropCommunicationType::BooleanArray:
		TargetComponent->SendBoolArray(OriginComponent, Name, TArray<bool>());
		break;
	case EGameplayInteropCommunicationType::ByteArray:
		TargetComponent->SendByteArray(OriginComponent, Name, TArray<uint8>());
		break;
	case EGameplayInteropCommunicationType::IntegerArray:
		TargetComponent->SendIntegerArray(OriginComponent, Name, TArray<int32>());
		break;
	case EGameplayInteropCommunicationType::Integer64Array:
		TargetComponent->SendInteger64Array(OriginComponent, Name, TArray<int64>());
		break;
	case EGameplayInteropCommunicationType::FloatArray:
		TargetComponent->SendFloatArray(OriginComponent, Name, TArray<double>());
		break;
	case EGameplayInteropCommunicationType::StringArray:
		TargetComponent->SendStringArray(OriginComponent, Name, TArray<FString>());
		break;
	case EGameplayInteropCommunicationType::VectorArray:
		TargetComponent->SendVectorArray(OriginComponent, Name, TArray<FVector>());
		break;
	case EGameplayInteropCommunicationType::RotatorArray:
		TargetComponent->SendRotatorArray(OriginComponent, Name, TArray<FRotator>());
		break;
	case EGameplayInteropCommunicationType::TransformArray:
		TargetComponent->SendTransformArray(OriginComponent, Name, TArray<FTransform>());
		break;
	case EGameplayInteropCommunicationType::Vector2DArray:
		TargetComponent->SendVector2DArray(OriginComponent, Name, TArray<FVector2D>());
		break;
	case EGameplayInteropCommunicationType::LinearColorArray:
		TargetComponent->SendLinearColorArray(OriginComponent, Name, TArray<FLinearColor>());
		break;
	case EGameplayInteropCommunicationType::ActorObjectReferenceArray:
		TargetComponent->SendActorObjectReferenceArray(OriginComponent, Name, TArray<AActor*>());
		break;
	case EGameplayInteropCommunicationType::ActorClassReferenceArray:
		TargetComponent->SendActorClassReferenceArray(OriginComponent, Name, TArray<TSubclassOf<AActor>>());
		break;
	case EGameplayInteropCommunicationType::ObjectReferenceArray:
		TargetComponent->SendObjectReferenceArray(OriginComponent, Name, TArray<UObject*>());
		break;
	case EGameplayInteropCommunicationType::ObjectClassReferenceArray:
		TargetComponent->SendObjectClassReferenceArray(OriginComponent, Name, TArray<TSubclassOf<UObject>>());
		break;
	case EGameplayInteropCommunicationType::ActorComponentObjectReferenceArray:
		TargetComponent->SendActorComponentObjectReferenceArray(OriginComponent, Name, TArray<UActorComponent*>());
		break;
	case EGameplayInteropCommunicationType::ActorComponentClassReferenceArray:
		TargetComponent->SendActorComponentClassReferenceArray(OriginComponent, Name, TArray<TSubclassOf<UActorComponent>>());
		break;
	case EGameplayInteropCommunicationType::Texture2DReferenceArray:
		TargetComponent->SendTexture2DReferenceArray(OriginComponent, Name, TArray<UTexture2D*>());
		break;
	case EGameplayInteropCommunicationType::MaterialReferenceArray:
		TargetComponent->SendMaterialReferenceArray(OriginComponent, Name, TArray<UMaterialInterface*>());
		break;
	case EGameplayInteropCommunicationType::StaticMeshReferenceArray:
		TargetComponent->SendStaticMeshReferenceArray(OriginComponent, Name, TArray<UStaticMesh*>());
		break;
	case EGameplayInteropCommunicationType::SkeletalMeshReferenceArray:
		TargetComponent->SendSkeletalMeshReferenceArray(OriginComponent, Name, TArray<USkeletalMesh*>());
		break;
	case EGameplayInteropCommunicationType::SoundReferenceArray:
		TargetComponent->SendSoundReferenceArray(OriginComponent, Name, TArray<USoundBase*>());
		break;
	}
}

void AGameplayInteropManager::AddPropertiesComponentToActorIfMissing(AActor* Target)
{
	if (!HasAuthority()) { return; }
	if (!IsValid(Target)) { return; }
	if (!Target->GetIsReplicated()) { Target->SetReplicates(true); }

	TObjectPtr<UPropertiesComponent> PropertiesComponent = Target->GetComponentByClass<UPropertiesComponent>();
	if (IsValid(PropertiesComponent)) { return; }

	PropertiesComponent = NewObject<UPropertiesComponent>(Target, FName("Properties"));
	PropertiesComponent->CreationMethod = EComponentCreationMethod::Instance;
	PropertiesComponent->SetIsReplicated(true);
	PropertiesComponent->RegisterComponent();
}