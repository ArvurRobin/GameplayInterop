/*
Copyright © 2027 Arvur GmbH / Robin Hasenbach.
*/

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameplayInteropSystem/GameplayInteropComponent.h"
#include "PropertiesSystem/PropertiesComponent.h"
#include "PropertiesConfigSystem/PropertiesConfigComponent.h"
#include "Kismet/KismetStringLibrary.h"
#include "Kismet/KismetMathLibrary.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/GameSession.h"
#include "GameFramework/PlayerState.h"
#include "GameFramework/GameStateBase.h"
#include "Net/UnrealNetwork.h"
#include "Kismet/GameplayStatics.h"
#include "GameplayInteropGeneralStructs.h"
#include "GameplayInteropManager.generated.h"

UCLASS()
class GAMEPLAYINTEROP_API AGameplayInteropManager : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AGameplayInteropManager();

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	USceneComponent* SceneRoot;

public:
	virtual void BeginPlay() override;

	virtual void Tick(float DeltaSeconds) override;

	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Replicated)
	TArray<FInteropCommunicationRule> MappingTable;

public:

	UFUNCTION()
	void UpdatePlayerHandles();

	#pragma region Mapping

	UFUNCTION()
	void InitializeMappingTable(TArray<FInteropCommunicationRule> Mappings);

	UFUNCTION()
	bool FindMappingEntry(FString OriginClassPath, FString TargetClassPath, FName OriginName, int32& EntryIndex);

	#pragma endregion

	UFUNCTION()
	bool ValidateCommunicationCall(AActor* Target, FName Name, AActor* Origin);

	UFUNCTION()
	FInteropCommunicationMapping RemapCommunicationCall(AActor* Target, FName Name, AActor* Origin);

	UFUNCTION()
	bool ValidateVariableClear(AActor* Target, FName Name, TEnumAsByte<EGameplayInteropDataType> DataType);

	UFUNCTION()
	bool ValidateArrayVariableClear(AActor* Target, FName Name, TEnumAsByte<EGameplayInteropDataType> DataType);

	#pragma region Variables - Set

	#pragma region Single Variables

	UFUNCTION()
	void ProcessSetBool(AActor* Target, FName Name, bool Value);

	UFUNCTION()
	void ProcessSetByte(AActor* Target, FName Name, uint8 Value);

	UFUNCTION()
	void ProcessSetInteger(AActor* Target, FName Name, int32 Value);

	UFUNCTION()
	void ProcessSetInteger64(AActor* Target, FName Name, int64 Value);

	UFUNCTION()
	void ProcessSetFloat(AActor* Target, FName Name, double Value);

	UFUNCTION()
	void ProcessSetString(AActor* Target, FName Name, const FString& Value);

	UFUNCTION()
	void ProcessSetVector(AActor* Target, FName Name, FVector Value);

	UFUNCTION()
	void ProcessSetRotator(AActor* Target, FName Name, FRotator Value);

	UFUNCTION()
	void ProcessSetTransform(AActor* Target, FName Name, FTransform Value);

	UFUNCTION()
	void ProcessSetVector2D(AActor* Target, FName Name, FVector2D Value);

	UFUNCTION()
	void ProcessSetLinearColor(AActor* Target, FName Name, FLinearColor Value);

	UFUNCTION()
	void ProcessSetActorObjectReference(AActor* Target, FName Name, AActor* Value);

	UFUNCTION()
	void ProcessSetActorClassReference(AActor* Target, FName Name, TSubclassOf<AActor> Value);

	UFUNCTION()
	void ProcessSetObjectReference(AActor* Target, FName Name, UObject* Value);

	UFUNCTION()
	void ProcessSetObjectClassReference(AActor* Target, FName Name, TSubclassOf<UObject> Value);

	UFUNCTION()
	void ProcessSetActorComponentObjectReference(AActor* Target, FName Name, UActorComponent* Value);

	UFUNCTION()
	void ProcessSetActorComponentClassReference(AActor* Target, FName Name, TSubclassOf<UActorComponent> Value);

	UFUNCTION()
	void ProcessSetTexture2DReference(AActor* Target, FName Name, UTexture2D* Value);

	UFUNCTION()
	void ProcessSetMaterialReference(AActor* Target, FName Name, UMaterialInterface* Value);

	UFUNCTION()
	void ProcessSetStaticMeshReference(AActor* Target, FName Name, UStaticMesh* Value);

	UFUNCTION()
	void ProcessSetSkeletalMeshReference(AActor* Target, FName Name, USkeletalMesh* Value);

	UFUNCTION()
	void ProcessSetSoundReference(AActor* Target, FName Name, USoundBase* Value);

	UFUNCTION()
	void ProcessSetNiagaraSystemReference(AActor* Target, FName Name, UNiagaraSystem* Value);

	#pragma endregion

	#pragma region Array Variables

	UFUNCTION()
	void ProcessSetBoolArray(AActor* Target, FName Name, const TArray<bool>& Values);

	UFUNCTION()
	void ProcessSetByteArray(AActor* Target, FName Name, const TArray<uint8>& Values);

	UFUNCTION()
	void ProcessSetIntegerArray(AActor* Target, FName Name, const TArray<int32>& Values);

	UFUNCTION()
	void ProcessSetInteger64Array(AActor* Target, FName Name, const TArray<int64>& Values);

	UFUNCTION()
	void ProcessSetFloatArray(AActor* Target, FName Name, const TArray<double>& Values);

	UFUNCTION()
	void ProcessSetStringArray(AActor* Target, FName Name, const TArray<FString>& Values);

	UFUNCTION()
	void ProcessSetVectorArray(AActor* Target, FName Name, const TArray<FVector>& Values);

	UFUNCTION()
	void ProcessSetRotatorArray(AActor* Target, FName Name, const TArray<FRotator>& Values);

	UFUNCTION()
	void ProcessSetTransformArray(AActor* Target, FName Name, const TArray<FTransform>& Values);

	UFUNCTION()
	void ProcessSetVector2DArray(AActor* Target, FName Name, const TArray<FVector2D>& Values);

	UFUNCTION()
	void ProcessSetLinearColorArray(AActor* Target, FName Name, const TArray<FLinearColor>& Values);

	UFUNCTION()
	void ProcessSetActorObjectReferenceArray(AActor* Target, FName Name, const TArray<AActor*>& Values);

	UFUNCTION()
	void ProcessSetActorClassReferenceArray(AActor* Target, FName Name, const TArray<TSubclassOf<AActor>>& Values);

	UFUNCTION()
	void ProcessSetObjectReferenceArray(AActor* Target, FName Name, const TArray<UObject*>& Values);

	UFUNCTION()
	void ProcessSetObjectClassReferenceArray(AActor* Target, FName Name, const TArray<TSubclassOf<UObject>>& Values);

	UFUNCTION()
	void ProcessSetActorComponentObjectReferenceArray(AActor* Target, FName Name, const TArray<UActorComponent*>& Values);

	UFUNCTION()
	void ProcessSetActorComponentClassReferenceArray(AActor* Target, FName Name, const TArray<TSubclassOf<UActorComponent>>& Values);

	UFUNCTION()
	void ProcessSetTexture2DReferenceArray(AActor* Target, FName Name, const TArray<UTexture2D*>& Values);

	UFUNCTION()
	void ProcessSetMaterialReferenceArray(AActor* Target, FName Name, const TArray<UMaterialInterface*>& Values);

	UFUNCTION()
	void ProcessSetStaticMeshReferenceArray(AActor* Target, FName Name, const TArray<UStaticMesh*>& Values);

	UFUNCTION()
	void ProcessSetSkeletalMeshReferenceArray(AActor* Target, FName Name, const TArray<USkeletalMesh*>& Values);

	UFUNCTION()
	void ProcessSetSoundReferenceArray(AActor* Target, FName Name, const TArray<USoundBase*>& Values);

	UFUNCTION()
	void ProcessSetNiagaraSystemReferenceArray(AActor* Target, FName Name, const TArray<UNiagaraSystem*>& Values);

	#pragma endregion

	#pragma endregion

	#pragma region Variables - Clear

	#pragma region Single Variables

	UFUNCTION()
	void ProcessClearBool(AActor* Target, FName Name);

	UFUNCTION()
	void ProcessClearByte(AActor* Target, FName Name);

	UFUNCTION()
	void ProcessClearInteger(AActor* Target, FName Name);

	UFUNCTION()
	void ProcessClearInteger64(AActor* Target, FName Name);

	UFUNCTION()
	void ProcessClearFloat(AActor* Target, FName Name);

	UFUNCTION()
	void ProcessClearString(AActor* Target, FName Name);

	UFUNCTION()
	void ProcessClearVector(AActor* Target, FName Name);

	UFUNCTION()
	void ProcessClearRotator(AActor* Target, FName Name);

	UFUNCTION()
	void ProcessClearTransform(AActor* Target, FName Name);

	UFUNCTION()
	void ProcessClearVector2D(AActor* Target, FName Name);

	UFUNCTION()
	void ProcessClearLinearColor(AActor* Target, FName Name);

	UFUNCTION()
	void ProcessClearActorObjectReference(AActor* Target, FName Name);

	UFUNCTION()
	void ProcessClearActorClassReference(AActor* Target, FName Name);

	UFUNCTION()
	void ProcessClearObjectReference(AActor* Target, FName Name);

	UFUNCTION()
	void ProcessClearObjectClassReference(AActor* Target, FName Name);

	UFUNCTION()
	void ProcessClearActorComponentObjectReference(AActor* Target, FName Name);

	UFUNCTION()
	void ProcessClearActorComponentClassReference(AActor* Target, FName Name);

	UFUNCTION()
	void ProcessClearTexture2DReference(AActor* Target, FName Name);

	UFUNCTION()
	void ProcessClearMaterialReference(AActor* Target, FName Name);

	UFUNCTION()
	void ProcessClearStaticMeshReference(AActor* Target, FName Name);

	UFUNCTION()
	void ProcessClearSkeletalMeshReference(AActor* Target, FName Name);

	UFUNCTION()
	void ProcessClearSoundReference(AActor* Target, FName Name);

	UFUNCTION()
	void ProcessClearNiagaraSystemReference(AActor* Target, FName Name);

	#pragma endregion

	#pragma region Array Variables

	UFUNCTION()
	void ProcessClearBoolArray(AActor* Target, FName Name);

	UFUNCTION()
	void ProcessClearByteArray(AActor* Target, FName Name);

	UFUNCTION()
	void ProcessClearIntegerArray(AActor* Target, FName Name);

	UFUNCTION()
	void ProcessClearInteger64Array(AActor* Target, FName Name);

	UFUNCTION()
	void ProcessClearFloatArray(AActor* Target, FName Name);

	UFUNCTION()
	void ProcessClearStringArray(AActor* Target, FName Name);

	UFUNCTION()
	void ProcessClearVectorArray(AActor* Target, FName Name);

	UFUNCTION()
	void ProcessClearRotatorArray(AActor* Target, FName Name);

	UFUNCTION()
	void ProcessClearTransformArray(AActor* Target, FName Name);

	UFUNCTION()
	void ProcessClearVector2DArray(AActor* Target, FName Name);

	UFUNCTION()
	void ProcessClearLinearColorArray(AActor* Target, FName Name);

	UFUNCTION()
	void ProcessClearActorObjectReferenceArray(AActor* Target, FName Name);

	UFUNCTION()
	void ProcessClearActorClassReferenceArray(AActor* Target, FName Name);

	UFUNCTION()
	void ProcessClearObjectReferenceArray(AActor* Target, FName Name);

	UFUNCTION()
	void ProcessClearObjectClassReferenceArray(AActor* Target, FName Name);

	UFUNCTION()
	void ProcessClearActorComponentObjectReferenceArray(AActor* Target, FName Name);

	UFUNCTION()
	void ProcessClearActorComponentClassReferenceArray(AActor* Target, FName Name);

	UFUNCTION()
	void ProcessClearTexture2DReferenceArray(AActor* Target, FName Name);

	UFUNCTION()
	void ProcessClearMaterialReferenceArray(AActor* Target, FName Name);

	UFUNCTION()
	void ProcessClearStaticMeshReferenceArray(AActor* Target, FName Name);

	UFUNCTION()
	void ProcessClearSkeletalMeshReferenceArray(AActor* Target, FName Name);

	UFUNCTION()
	void ProcessClearSoundReferenceArray(AActor* Target, FName Name);

	UFUNCTION()
	void ProcessClearNiagaraSystemReferenceArray(AActor* Target, FName Name);

	#pragma endregion

	#pragma endregion

	#pragma region Communication - Send

	UFUNCTION()
	void ProcessSendCommand(AActor* Target, FName Name, AActor* Origin);

	#pragma region Single Variable Parameters

	UFUNCTION()
	void ProcessSendBool(AActor* Target, FName Name, AActor* Origin, bool Value);

	UFUNCTION()
	void ProcessSendByte(AActor* Target, FName Name, AActor* Origin, uint8 Value);

	UFUNCTION()
	void ProcessSendInteger(AActor* Target, FName Name, AActor* Origin, int32 Value);

	UFUNCTION()
	void ProcessSendInteger64(AActor* Target, FName Name, AActor* Origin, int64 Value);

	UFUNCTION()
	void ProcessSendFloat(AActor* Target, FName Name, AActor* Origin, double Value);

	UFUNCTION()
	void ProcessSendString(AActor* Target, FName Name, AActor* Origin, const FString& Value);

	UFUNCTION()
	void ProcessSendVector(AActor* Target, FName Name, AActor* Origin, FVector Value);

	UFUNCTION()
	void ProcessSendRotator(AActor* Target, FName Name, AActor* Origin, FRotator Value);

	UFUNCTION()
	void ProcessSendTransform(AActor* Target, FName Name, AActor* Origin, FTransform Value);

	UFUNCTION()
	void ProcessSendVector2D(AActor* Target, FName Name, AActor* Origin, FVector2D Value);

	UFUNCTION()
	void ProcessSendLinearColor(AActor* Target, FName Name, AActor* Origin, FLinearColor Value);

	UFUNCTION()
	void ProcessSendActorObjectReference(AActor* Target, FName Name, AActor* Origin, AActor* Value);

	UFUNCTION()
	void ProcessSendActorClassReference(AActor* Target, FName Name, AActor* Origin, TSubclassOf<AActor> Value);

	UFUNCTION()
	void ProcessSendObjectReference(AActor* Target, FName Name, AActor* Origin, UObject* Value);

	UFUNCTION()
	void ProcessSendObjectClassReference(AActor* Target, FName Name, AActor* Origin, TSubclassOf<UObject> Value);

	UFUNCTION()
	void ProcessSendActorComponentObjectReference(AActor* Target, FName Name, AActor* Origin, UActorComponent* Value);

	UFUNCTION()
	void ProcessSendActorComponentClassReference(AActor* Target, FName Name, AActor* Origin, TSubclassOf<UActorComponent> Value);

	UFUNCTION()
	void ProcessSendTexture2DReference(AActor* Target, FName Name, AActor* Origin, UTexture2D* Value);

	UFUNCTION()
	void ProcessSendMaterialReference(AActor* Target, FName Name, AActor* Origin, UMaterialInterface* Value);

	UFUNCTION()
	void ProcessSendStaticMeshReference(AActor* Target, FName Name, AActor* Origin, UStaticMesh* Value);

	UFUNCTION()
	void ProcessSendSkeletalMeshReference(AActor* Target, FName Name, AActor* Origin, USkeletalMesh* Value);

	UFUNCTION()
	void ProcessSendSoundReference(AActor* Target, FName Name, AActor* Origin, USoundBase* Value);

	UFUNCTION()
	void ProcessSendNiagaraSystemReference(AActor* Target, FName Name, AActor* Origin, UNiagaraSystem* Value);

	#pragma endregion

	#pragma region Array Variable Parameters

	UFUNCTION()
	void ProcessSendBoolArray(AActor* Target, FName Name, AActor* Origin, const TArray<bool>& Values);

	UFUNCTION()
	void ProcessSendByteArray(AActor* Target, FName Name, AActor* Origin, const TArray<uint8>& Values);

	UFUNCTION()
	void ProcessSendIntegerArray(AActor* Target, FName Name, AActor* Origin, const TArray<int32>& Values);

	UFUNCTION()
	void ProcessSendInteger64Array(AActor* Target, FName Name, AActor* Origin, const TArray<int64>& Values);

	UFUNCTION()
	void ProcessSendFloatArray(AActor* Target, FName Name, AActor* Origin, const TArray<double>& Values);

	UFUNCTION()
	void ProcessSendStringArray(AActor* Target, FName Name, AActor* Origin, const TArray<FString>& Values);

	UFUNCTION()
	void ProcessSendVectorArray(AActor* Target, FName Name, AActor* Origin, const TArray<FVector>& Values);

	UFUNCTION()
	void ProcessSendRotatorArray(AActor* Target, FName Name, AActor* Origin, const TArray<FRotator>& Values);

	UFUNCTION()
	void ProcessSendTransformArray(AActor* Target, FName Name, AActor* Origin, const TArray<FTransform>& Values);

	UFUNCTION()
	void ProcessSendVector2DArray(AActor* Target, FName Name, AActor* Origin, const TArray<FVector2D>& Values);

	UFUNCTION()
	void ProcessSendLinearColorArray(AActor* Target, FName Name, AActor* Origin, const TArray<FLinearColor>& Values);

	UFUNCTION()
	void ProcessSendActorObjectReferenceArray(AActor* Target, FName Name, AActor* Origin, const TArray<AActor*>& Values);

	UFUNCTION()
	void ProcessSendActorClassReferenceArray(AActor* Target, FName Name, AActor* Origin, const TArray<TSubclassOf<AActor>>& Values);

	UFUNCTION()
	void ProcessSendObjectReferenceArray(AActor* Target, FName Name, AActor* Origin, const TArray<UObject*>& Values);

	UFUNCTION()
	void ProcessSendObjectClassReferenceArray(AActor* Target, FName Name, AActor* Origin, const TArray<TSubclassOf<UObject>>& Values);

	UFUNCTION()
	void ProcessSendActorComponentObjectReferenceArray(AActor* Target, FName Name, AActor* Origin, const TArray<UActorComponent*>& Values);

	UFUNCTION()
	void ProcessSendActorComponentClassReferenceArray(AActor* Target, FName Name, AActor* Origin, const TArray<TSubclassOf<UActorComponent>>& Values);

	UFUNCTION()
	void ProcessSendTexture2DReferenceArray(AActor* Target, FName Name, AActor* Origin, const TArray<UTexture2D*>& Values);

	UFUNCTION()
	void ProcessSendMaterialReferenceArray(AActor* Target, FName Name, AActor* Origin, const TArray<UMaterialInterface*>& Values);

	UFUNCTION()
	void ProcessSendStaticMeshReferenceArray(AActor* Target, FName Name, AActor* Origin, const TArray<UStaticMesh*>& Values);

	UFUNCTION()
	void ProcessSendSkeletalMeshReferenceArray(AActor* Target, FName Name, AActor* Origin, const TArray<USkeletalMesh*>& Values);

	UFUNCTION()
	void ProcessSendSoundReferenceArray(AActor* Target, FName Name, AActor* Origin, const TArray<USoundBase*>& Values);

	UFUNCTION()
	void ProcessSendNiagaraSystemReferenceArray(AActor* Target, FName Name, AActor* Origin, const TArray<UNiagaraSystem*>& Values);

	#pragma endregion

	#pragma endregion


protected:

	UFUNCTION()
	void ProcessSendCommunication(UGameplayInteropComponent* TargetComponent, FName Name, UGameplayInteropComponent* OriginComponent, TEnumAsByte<EGameplayInteropCommunicationType> Type);

	UFUNCTION()
	void AddPropertiesComponentToActorIfMissing(AActor* Target);

};
