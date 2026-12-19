/*
Copyright © 2027 Arvur GmbH / Robin Hasenbach.
*/

#pragma once

#include "CoreMinimal.h"
#include "Net/UnrealNetwork.h"
#include "Components/ActorComponent.h"
#include "GameplayInteropStructs.h"
#include "../PropertiesSystem/PropertiesStructs.h"
#include "GameplayInteropFunctionLibrary.h"
#include "GameplayInteropComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FGameplayInteropSendCommandDelegate, FName, Name, UGameplayInteropComponent*, Origin);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FGameplayInteropSendDataDelegate, FName, Name, TEnumAsByte<EGameplayInteropDataType>, DataType, bool, IsArray, UGameplayInteropComponent*, Origin);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FGameplayInteropSendCommonActionDelegate, EGameplayInteropCommonActions, Action, UGameplayInteropComponent*, Origin);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGameplayInteropSendCommonActionFloatDelegate, EGameplayInteropCommonActionsFloat, Action, double, Value, UGameplayInteropComponent*, Origin);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGameplayInteropSendCommonActionStringDelegate, EGameplayInteropCommonActionsString, Action, FString, Value, UGameplayInteropComponent*, Origin);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGameplayInteropSendCommonDataVectorDelegate, EGameplayInteropCommonDataVector, Name, FVector, Value, UGameplayInteropComponent*, Origin);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGameplayInteropSendCommonDataTransformDelegate, EGameplayInteropCommonDataTransform, Name, FTransform, Value, UGameplayInteropComponent*, Origin);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGameplayInteropSendCommonDataActorObjectReferenceDelegate, EGameplayInteropCommonDataActorObjectReference, Name, AActor*, Value, UGameplayInteropComponent*, Origin);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGameplayInteropSendBoolDelegate, FName, Name, bool, Value, UGameplayInteropComponent*, Origin);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGameplayInteropSendByteDelegate, FName, Name, uint8, Value, UGameplayInteropComponent*, Origin);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGameplayInteropSendIntegerDelegate, FName, Name, int32, Value, UGameplayInteropComponent*, Origin);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGameplayInteropSendInteger64Delegate, FName, Name, int64, Value, UGameplayInteropComponent*, Origin);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGameplayInteropSendFloatDelegate, FName, Name, double, Value, UGameplayInteropComponent*, Origin);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGameplayInteropSendStringDelegate, FName, Name, FString, Value, UGameplayInteropComponent*, Origin);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGameplayInteropSendVectorDelegate, FName, Name, FVector, Value, UGameplayInteropComponent*, Origin);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGameplayInteropSendRotatorDelegate, FName, Name, FRotator, Value, UGameplayInteropComponent*, Origin);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGameplayInteropSendTransformDelegate, FName, Name, FTransform, Value, UGameplayInteropComponent*, Origin);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGameplayInteropSendVector2DDelegate, FName, Name, FVector2D, Value, UGameplayInteropComponent*, Origin);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGameplayInteropSendLinearColorDelegate, FName, Name, FLinearColor, Value, UGameplayInteropComponent*, Origin);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGameplayInteropSendActorObjectReferenceDelegate, FName, Name, AActor*, Value, UGameplayInteropComponent*, Origin);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGameplayInteropSendActorClassReferenceDelegate, FName, Name, TSubclassOf<AActor>, Value, UGameplayInteropComponent*, Origin);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGameplayInteropSendObjectReferenceDelegate, FName, Name, UObject*, Value, UGameplayInteropComponent*, Origin);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGameplayInteropSendObjectClassReferenceDelegate, FName, Name, TSubclassOf<UObject>, Value, UGameplayInteropComponent*, Origin);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGameplayInteropSendActorComponentObjectReferenceDelegate, FName, Name, UActorComponent*, Value, UGameplayInteropComponent*, Origin);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGameplayInteropSendActorComponentClassReferenceDelegate, FName, Name, TSubclassOf<UActorComponent>, Value, UGameplayInteropComponent*, Origin);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGameplayInteropSendTexture2DReferenceDelegate, FName, Name, UTexture2D*, Value, UGameplayInteropComponent*, Origin);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGameplayInteropSendMaterialReferenceDelegate, FName, Name, UMaterialInterface*, Value, UGameplayInteropComponent*, Origin);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGameplayInteropSendStaticMeshReferenceDelegate, FName, Name, UStaticMesh*, Value, UGameplayInteropComponent*, Origin);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGameplayInteropSendSkeletalMeshReferenceDelegate, FName, Name, USkeletalMesh*, Value, UGameplayInteropComponent*, Origin);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGameplayInteropSendSoundReferenceDelegate, FName, Name, USoundBase*, Value, UGameplayInteropComponent*, Origin);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGameplayInteropSendNiagaraSystemReferenceDelegate, FName, Name, UNiagaraSystem*, Value, UGameplayInteropComponent*, Origin);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGameplayInteropSendBoolArrayDelegate, FName, Name, TArray<bool>, Value, UGameplayInteropComponent*, Origin);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGameplayInteropSendByteArrayDelegate, FName, Name, TArray<uint8>, Value, UGameplayInteropComponent*, Origin);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGameplayInteropSendIntegerArrayDelegate, FName, Name, TArray<int32>, Value, UGameplayInteropComponent*, Origin);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGameplayInteropSendInteger64ArrayDelegate, FName, Name, TArray<int64>, Value, UGameplayInteropComponent*, Origin);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGameplayInteropSendFloatArrayDelegate, FName, Name, TArray<double>, Value, UGameplayInteropComponent*, Origin);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGameplayInteropSendStringArrayDelegate, FName, Name, TArray<FString>, Value, UGameplayInteropComponent*, Origin);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGameplayInteropSendVectorArrayDelegate, FName, Name, TArray<FVector>, Value, UGameplayInteropComponent*, Origin);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGameplayInteropSendRotatorArrayDelegate, FName, Name, TArray<FRotator>, Value, UGameplayInteropComponent*, Origin);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGameplayInteropSendTransformArrayDelegate, FName, Name, TArray<FTransform>, Value, UGameplayInteropComponent*, Origin);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGameplayInteropSendVector2DArrayDelegate, FName, Name, TArray<FVector2D>, Value, UGameplayInteropComponent*, Origin);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGameplayInteropSendLinearColorArrayDelegate, FName, Name, TArray<FLinearColor>, Value, UGameplayInteropComponent*, Origin);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGameplayInteropSendActorObjectReferenceArrayDelegate, FName, Name, TArray<AActor*>, Value, UGameplayInteropComponent*, Origin);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGameplayInteropSendActorClassReferenceArrayDelegate, FName, Name, TArray<TSubclassOf<AActor>>, Value, UGameplayInteropComponent*, Origin);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGameplayInteropSendObjectReferenceArrayDelegate, FName, Name, TArray<UObject*>, Value, UGameplayInteropComponent*, Origin);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGameplayInteropSendObjectClassReferenceArrayDelegate, FName, Name, TArray<TSubclassOf<UObject>>, Value, UGameplayInteropComponent*, Origin);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGameplayInteropSendActorComponentObjectReferenceArrayDelegate, FName, Name, TArray<UActorComponent*>, Value, UGameplayInteropComponent*, Origin);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGameplayInteropSendActorComponentClassReferenceArrayDelegate, FName, Name, TArray<TSubclassOf<UActorComponent>>, Value, UGameplayInteropComponent*, Origin);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGameplayInteropSendTexture2DReferenceArrayDelegate, FName, Name, TArray<UTexture2D*>, Value, UGameplayInteropComponent*, Origin);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGameplayInteropSendMaterialReferenceArrayDelegate, FName, Name, TArray<UMaterialInterface*>, Value, UGameplayInteropComponent*, Origin);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGameplayInteropSendStaticMeshReferenceArrayDelegate, FName, Name, TArray<UStaticMesh*>, Value, UGameplayInteropComponent*, Origin);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGameplayInteropSendSkeletalMeshReferenceArrayDelegate, FName, Name, TArray<USkeletalMesh*>, Value, UGameplayInteropComponent*, Origin);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGameplayInteropSendSoundReferenceArrayDelegate, FName, Name, TArray<USoundBase*>, Value, UGameplayInteropComponent*, Origin);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGameplayInteropSendNiagaraSystemReferenceArrayDelegate, FName, Name, TArray<UNiagaraSystem*>, Value, UGameplayInteropComponent*, Origin);

UCLASS(BlueprintType, DisplayName = "Gameplay Interop Component", ClassGroup = ("GameplayInterop"), meta = (BlueprintSpawnableComponent, Tooltip = "Component for modular Communication between Actors. Add to Actor and listen for incoming Commands & Data by Name!"))
class GAMEPLAYINTEROP_API UGameplayInteropComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UGameplayInteropComponent();

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events")
	FGameplayInteropSendCommonActionDelegate OnCommonActionReceived;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events")
	FGameplayInteropSendCommonActionFloatDelegate OnCommonActionFloatReceived;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events")
	FGameplayInteropSendCommonActionStringDelegate OnCommonActionStringReceived;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events")
	FGameplayInteropSendCommandDelegate OnAnyCommandReceived;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events")
	FGameplayInteropSendCommandDelegate OnExpectedCommandReceived;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events")
	FGameplayInteropSendCommandDelegate OnUnexpectedCommandReceived;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events")
	FGameplayInteropSendCommonDataVectorDelegate OnCommonDataVectorReceived;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events")
	FGameplayInteropSendCommonDataTransformDelegate OnCommonDataTransformReceived;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events")
	FGameplayInteropSendCommonDataActorObjectReferenceDelegate OnCommonDataActorObjectReferenceReceived;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events")
	FGameplayInteropSendDataDelegate OnAnyDataReceived;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events")
	FGameplayInteropSendDataDelegate OnExpectedDataReceived;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events")
	FGameplayInteropSendDataDelegate OnUnexpectedDataReceived;

#pragma region Single Variable Parameters

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events|Single Variable Parameter")
	FGameplayInteropSendBoolDelegate OnBoolReceived;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events|Single Variable Parameter")
	FGameplayInteropSendByteDelegate OnByteReceived;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events|Single Variable Parameter")
	FGameplayInteropSendIntegerDelegate OnIntegerReceived;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events|Single Variable Parameter", meta = (DisplayName = "On Integer64 Received"))
	FGameplayInteropSendInteger64Delegate OnInteger64Received;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events|Single Variable Parameter")
	FGameplayInteropSendFloatDelegate OnFloatReceived;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events|Single Variable Parameter")
	FGameplayInteropSendStringDelegate OnStringReceived;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events|Single Variable Parameter")
	FGameplayInteropSendVectorDelegate OnVectorReceived;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events|Single Variable Parameter")
	FGameplayInteropSendRotatorDelegate OnRotatorReceived;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events|Single Variable Parameter")
	FGameplayInteropSendTransformDelegate OnTransformReceived;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events|Single Variable Parameter", meta = (DisplayName = "On Vector2D Received"))
	FGameplayInteropSendVector2DDelegate OnVector2DReceived;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events|Single Variable Parameter")
	FGameplayInteropSendLinearColorDelegate OnLinearColorReceived;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events|Single Variable Parameter")
	FGameplayInteropSendActorObjectReferenceDelegate OnActorObjectReferenceReceived;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events|Single Variable Parameter")
	FGameplayInteropSendActorClassReferenceDelegate OnActorClassReferenceReceived;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events|Single Variable Parameter")
	FGameplayInteropSendObjectReferenceDelegate OnObjectReferenceReceived;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events|Single Variable Parameter")
	FGameplayInteropSendObjectClassReferenceDelegate OnObjectClassReferenceReceived;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events|Single Variable Parameter")
	FGameplayInteropSendActorComponentObjectReferenceDelegate OnActorComponentObjectReferenceReceived;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events|Single Variable Parameter")
	FGameplayInteropSendActorComponentClassReferenceDelegate OnActorComponentClassReferenceReceived;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events|Single Variable Parameter")
	FGameplayInteropSendTexture2DReferenceDelegate OnTexture2DReferenceReceived;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events|Single Variable Parameter")
	FGameplayInteropSendMaterialReferenceDelegate OnMaterialReferenceReceived;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events|Single Variable Parameter")
	FGameplayInteropSendStaticMeshReferenceDelegate OnStaticMeshReferenceReceived;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events|Single Variable Parameter")
	FGameplayInteropSendSkeletalMeshReferenceDelegate OnSkeletalMeshReferenceReceived;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events|Single Variable Parameter")
	FGameplayInteropSendSoundReferenceDelegate OnSoundReferenceReceived;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events|Single Variable Parameter")
	FGameplayInteropSendNiagaraSystemReferenceDelegate OnNiagaraSystemReferenceReceived;

#pragma endregion

#pragma region Array Variable Parameters

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events|Array Variable Parameter")
	FGameplayInteropSendBoolArrayDelegate OnBoolArrayReceived;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events|Array Variable Parameter")
	FGameplayInteropSendByteArrayDelegate OnByteArrayReceived;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events|Array Variable Parameter")
	FGameplayInteropSendIntegerArrayDelegate OnIntegerArrayReceived;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events|Array Variable Parameter")
	FGameplayInteropSendInteger64ArrayDelegate OnInteger64ArrayReceived;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events|Array Variable Parameter")
	FGameplayInteropSendFloatArrayDelegate OnFloatArrayReceived;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events|Array Variable Parameter")
	FGameplayInteropSendStringArrayDelegate OnStringArrayReceived;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events|Array Variable Parameter")
	FGameplayInteropSendVectorArrayDelegate OnVectorArrayReceived;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events|Array Variable Parameter")
	FGameplayInteropSendRotatorArrayDelegate OnRotatorArrayReceived;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events|Array Variable Parameter")
	FGameplayInteropSendTransformArrayDelegate OnTransformArrayReceived;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events|Array Variable Parameter")
	FGameplayInteropSendVector2DArrayDelegate OnVector2DArrayReceived;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events|Array Variable Parameter")
	FGameplayInteropSendLinearColorArrayDelegate OnLinearColorArrayReceived;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events|Array Variable Parameter")
	FGameplayInteropSendActorObjectReferenceArrayDelegate OnActorObjectReferenceArrayReceived;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events|Array Variable Parameter")
	FGameplayInteropSendActorClassReferenceArrayDelegate OnActorClassReferenceArrayReceived;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events|Array Variable Parameter")
	FGameplayInteropSendObjectReferenceArrayDelegate OnObjectReferenceArrayReceived;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events|Array Variable Parameter")
	FGameplayInteropSendObjectClassReferenceArrayDelegate OnObjectClassReferenceArrayReceived;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events|Array Variable Parameter")
	FGameplayInteropSendActorComponentObjectReferenceArrayDelegate OnActorComponentObjectReferenceArrayReceived;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events|Array Variable Parameter")
	FGameplayInteropSendActorComponentClassReferenceArrayDelegate OnActorComponentClassReferenceArrayReceived;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events|Array Variable Parameter")
	FGameplayInteropSendTexture2DReferenceArrayDelegate OnTexture2DReferenceArrayReceived;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events|Array Variable Parameter")
	FGameplayInteropSendMaterialReferenceArrayDelegate OnMaterialReferenceArrayReceived;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events|Array Variable Parameter")
	FGameplayInteropSendStaticMeshReferenceArrayDelegate OnStaticMeshReferenceArrayReceived;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events|Array Variable Parameter")
	FGameplayInteropSendSkeletalMeshReferenceArrayDelegate OnSkeletalMeshReferenceArrayReceived;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events|Array Variable Parameter")
	FGameplayInteropSendSoundReferenceArrayDelegate OnSoundReferenceArrayReceived;

	UPROPERTY(BlueprintAssignable, Category = "GameplayInterop|Communication|Events|Array Variable Parameter")
	FGameplayInteropSendNiagaraSystemReferenceArrayDelegate OnNiagaraSystemReferenceArrayReceived;

#pragma endregion

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "GameplayInterop|Incoming|Common", meta = (DisplayName = "Expected Incoming Common Actions"))
	TSet<EGameplayInteropCommonActions> IncomingCommonActions;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "GameplayInterop|Incoming|Common|Data", meta = (DisplayName = "Expected Incoming Common Data - Vector"))
	TSet<EGameplayInteropCommonDataVector> IncomingCommonDataVector;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "GameplayInterop|Incoming|Common|Data", meta = (DisplayName = "Expected Incoming Common Data - Transform"))
	TSet<EGameplayInteropCommonDataTransform> IncomingCommonDataTransform;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "GameplayInterop|Incoming|Common|Data", meta = (DisplayName = "Expected Incoming Common Data - Actor Reference"))
	TSet<EGameplayInteropCommonDataActorObjectReference> IncomingCommonDataActorReference;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "GameplayInterop|Incoming|Custom", meta = (DisplayName = "Expected Incoming Commands"))
	TSet<FName> IncomingCommands;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "GameplayInterop|Incoming|Custom", meta = (DisplayName = "Expected Incoming Data"))
	TArray<FPropertyInfo> IncomingData;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "GameplayInterop|Outgoing|Common", meta = (DisplayName = "Registered Outgoing Common Actions"))
	TSet<EGameplayInteropCommonActions> OutgoingCommonActions;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "GameplayInterop|Outgoing|Common|Data", meta = (DisplayName = "Registered Outgoing Common Data - Vector"))
	TSet<EGameplayInteropCommonDataVector> OutgoingCommonDataVector;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "GameplayInterop|Outgoing|Common|Data", meta = (DisplayName = "Registered Outgoing Common Data - Transform"))
	TSet<EGameplayInteropCommonDataTransform> OutgoingCommonDataTransform;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "GameplayInterop|Outgoing|Common|Data", meta = (DisplayName = "Registered Outgoing Common Data - Actor Reference"))
	TSet<EGameplayInteropCommonDataActorObjectReference> OutgoingCommonDataActorReference;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "GameplayInterop|Outgoing|Custom", meta = (DisplayName = "Registered Outgoing Commands"))
	TSet<FName> OutgoingCommands;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "GameplayInterop|Outgoing|Custom", meta = (DisplayName = "Registered Outgoing Data"))
	TArray<FPropertyInfo> OutgoingData;

public:
	UFUNCTION()
	void HandleIncomingData(FName Name, TEnumAsByte<EGameplayInteropDataType> DataType, bool IsArray, UGameplayInteropComponent* Origin);

public:
	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Communication|Send")
	void SendCommand(UGameplayInteropComponent* Origin, FName Name);

	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Communication|Send|Common")
	void SendCommonAction(UGameplayInteropComponent* Origin, EGameplayInteropCommonActions Action);

#pragma region Single Variable Parameters

	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Communication|Send|Single Variables")
	void SendBool(UGameplayInteropComponent* Origin, FName Name, bool Value);

	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Communication|Send|Single Variables")
	void SendByte(UGameplayInteropComponent* Origin, FName Name, uint8 Value);

	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Communication|Send|Single Variables")
	void SendInteger(UGameplayInteropComponent* Origin, FName Name, int32 Value);

	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Communication|Send|Single Variables", meta = (DisplayName = "Send Integer64"))
	void SendInteger64(UGameplayInteropComponent* Origin, FName Name, int64 Value);

	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Communication|Send|Single Variables")
	void SendFloat(UGameplayInteropComponent* Origin, FName Name, double Value);

	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Communication|Send|Common|Single Variables")
	void SendCommonActionFloat(UGameplayInteropComponent* Origin, EGameplayInteropCommonActionsFloat Action, double Value);

	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Communication|Send|Single Variables")
	void SendString(UGameplayInteropComponent* Origin, FName Name, const FString& Value);

	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Communication|Send|Common|Single Variables")
	void SendCommonActionString(UGameplayInteropComponent* Origin, EGameplayInteropCommonActionsString Action, const FString& Value);

	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Communication|Send|Single Variables")
	void SendVector(UGameplayInteropComponent* Origin, FName Name, FVector Value);

	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Communication|Send|Common|Single Variables")
	void SendCommonVector(UGameplayInteropComponent* Origin, EGameplayInteropCommonDataVector Data, FVector Value);

	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Communication|Send|Single Variables")
	void SendRotator(UGameplayInteropComponent* Origin, FName Name, FRotator Value);

	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Communication|Send|Single Variables")
	void SendTransform(UGameplayInteropComponent* Origin, FName Name, FTransform Value);

	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Communication|Send|Common|Single Variables")
	void SendCommonTransform(UGameplayInteropComponent* Origin, EGameplayInteropCommonDataTransform Data, FTransform Value);

	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Communication|Send|Single Variables")
	void SendVector2D(UGameplayInteropComponent* Origin, FName Name, FVector2D Value);

	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Communication|Send|Single Variables")
	void SendLinearColor(UGameplayInteropComponent* Origin, FName Name, FLinearColor Value);

	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Communication|Send|Single Variables")
	void SendActorObjectReference(UGameplayInteropComponent* Origin, FName Name, AActor* Value);

	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Communication|Send|Common|Single Variables")
	void SendCommonActorObjectReference(UGameplayInteropComponent* Origin, EGameplayInteropCommonDataActorObjectReference Data, AActor* Value);

	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Communication|Send|Single Variables")
	void SendActorClassReference(UGameplayInteropComponent* Origin, FName Name, TSubclassOf<AActor> Value);

	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Communication|Send|Single Variables")
	void SendObjectReference(UGameplayInteropComponent* Origin, FName Name, UObject* Value);

	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Communication|Send|Single Variables")
	void SendObjectClassReference(UGameplayInteropComponent* Origin, FName Name, TSubclassOf<UObject> Value);

	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Communication|Send|Single Variables")
	void SendActorComponentObjectReference(UGameplayInteropComponent* Origin, FName Name, UActorComponent* Value);

	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Communication|Send|Single Variables")
	void SendActorComponentClassReference(UGameplayInteropComponent* Origin, FName Name, TSubclassOf<UActorComponent> Value);

	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Communication|Send|Single Variables")
	void SendTexture2DReference(UGameplayInteropComponent* Origin, FName Name, UTexture2D* Value);

	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Communication|Send|Single Variables")
	void SendMaterialReference(UGameplayInteropComponent* Origin, FName Name, UMaterialInterface* Value);

	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Communication|Send|Single Variables")
	void SendStaticMeshReference(UGameplayInteropComponent* Origin, FName Name, UStaticMesh* Value);

	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Communication|Send|Single Variables")
	void SendSkeletalMeshReference(UGameplayInteropComponent* Origin, FName Name, USkeletalMesh* Value);

	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Communication|Send|Single Variables")
	void SendSoundReference(UGameplayInteropComponent* Origin, FName Name, USoundBase* Value);

	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Communication|Send|Single Variables")
	void SendNiagaraSystemReference(UGameplayInteropComponent* Origin, FName Name, UNiagaraSystem* Value);

#pragma endregion

#pragma region Array Variable Parameters

	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Communication|Send|Array Variables")
	void SendBoolArray(UGameplayInteropComponent* Origin, FName Name, const TArray<bool>& Value);

	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Communication|Send|Array Variables")
	void SendByteArray(UGameplayInteropComponent* Origin, FName Name, const TArray<uint8>& Value);

	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Communication|Send|Array Variables")
	void SendIntegerArray(UGameplayInteropComponent* Origin, FName Name, const TArray<int32>& Value);

	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Communication|Send|Array Variables")
	void SendInteger64Array(UGameplayInteropComponent* Origin, FName Name, const TArray<int64>& Value);

	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Communication|Send|Array Variables")
	void SendFloatArray(UGameplayInteropComponent* Origin, FName Name, const TArray<double>& Value);

	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Communication|Send|Array Variables")
	void SendStringArray(UGameplayInteropComponent* Origin, FName Name, const TArray<FString>& Value);

	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Communication|Send|Array Variables")
	void SendVectorArray(UGameplayInteropComponent* Origin, FName Name, const TArray<FVector>& Value);

	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Communication|Send|Array Variables")
	void SendRotatorArray(UGameplayInteropComponent* Origin, FName Name, const TArray<FRotator>& Value);

	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Communication|Send|Array Variables")
	void SendTransformArray(UGameplayInteropComponent* Origin, FName Name, const TArray<FTransform>& Value);

	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Communication|Send|Array Variables")
	void SendVector2DArray(UGameplayInteropComponent* Origin, FName Name, const TArray<FVector2D>& Value);

	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Communication|Send|Array Variables")
	void SendLinearColorArray(UGameplayInteropComponent* Origin, FName Name, const TArray<FLinearColor>& Value);

	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Communication|Send|Array Variables")
	void SendActorObjectReferenceArray(UGameplayInteropComponent* Origin, FName Name, const TArray<AActor*>& Value);

	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Communication|Send|Array Variables")
	void SendActorClassReferenceArray(UGameplayInteropComponent* Origin, FName Name, const TArray<TSubclassOf<AActor>>& Value);

	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Communication|Send|Array Variables")
	void SendObjectReferenceArray(UGameplayInteropComponent* Origin, FName Name, const TArray<UObject*>& Value);

	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Communication|Send|Array Variables")
	void SendObjectClassReferenceArray(UGameplayInteropComponent* Origin, FName Name, const TArray<TSubclassOf<UObject>>& Value);

	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Communication|Send|Array Variables")
	void SendActorComponentObjectReferenceArray(UGameplayInteropComponent* Origin, FName Name, const TArray<UActorComponent*>& Value);

	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Communication|Send|Array Variables")
	void SendActorComponentClassReferenceArray(UGameplayInteropComponent* Origin, FName Name, const TArray<TSubclassOf<UActorComponent>>& Value);

	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Communication|Send|Array Variables")
	void SendTexture2DReferenceArray(UGameplayInteropComponent* Origin, FName Name, const TArray<UTexture2D*>& Value);

	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Communication|Send|Array Variables")
	void SendMaterialReferenceArray(UGameplayInteropComponent* Origin, FName Name, const TArray<UMaterialInterface*>& Value);

	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Communication|Send|Array Variables")
	void SendStaticMeshReferenceArray(UGameplayInteropComponent* Origin, FName Name, const TArray<UStaticMesh*>& Value);

	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Communication|Send|Array Variables")
	void SendSkeletalMeshReferenceArray(UGameplayInteropComponent* Origin, FName Name, const TArray<USkeletalMesh*>& Value);

	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Communication|Send|Array Variables")
	void SendSoundReferenceArray(UGameplayInteropComponent* Origin, FName Name, const TArray<USoundBase*>& Value);

	UFUNCTION(Server, Unreliable, Category = "GameplayInterop|Communication|Send|Array Variables")
	void SendNiagaraSystemReferenceArray(UGameplayInteropComponent* Origin, FName Name, const TArray<UNiagaraSystem*>& Value);

#pragma endregion
};