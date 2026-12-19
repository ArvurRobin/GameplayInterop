/*
Copyright © 2027 Arvur GmbH / Robin Hasenbach.
*/

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "../GameplayInteropStructs.h"
#include "GameplayInteropFunctionLibrary.generated.h"

class AActor;
class UActorComponent;
class UGameplayInteropComponent;
class AGameplayInteropPlayerHandle;
class UMaterialInterface;
class UNiagaraSystem;
class UObject;
class USkeletalMesh;
class USoundBase;
class UStaticMesh;
class UTexture2D;

UCLASS()
class GAMEPLAYINTEROP_API UGameplayInteropFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	#pragma region Component Helpers

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Component")
	static bool CheckForCommunicationComponent(const AActor* Actor);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Component")
	static UGameplayInteropComponent* GetCommunicationComponent(const AActor* Actor);

	#pragma endregion

	#pragma region Common Commands & Data Names

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Common Commands")
	static bool GetNameFromCommonCommand(const EGameplayInteropCommonActions Command, FName& Name);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Common Commands")
	static bool IsCommandNameKnownAsCommonCommand(const FName CommandName, EGameplayInteropCommonActions& Command);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Common Data")
	static bool GetNameFromCommonDataFloat(const EGameplayInteropCommonActionsFloat Data, FName& Name);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Common Data")
	static bool IsDataNameKnownAsCommonDataFloat(const FName DataName, EGameplayInteropCommonActionsFloat& Data);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Common Data")
	static bool GetNameFromCommonDataString(const EGameplayInteropCommonActionsString Data, FName& Name);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Common Data")
	static bool IsDataNameKnownAsCommonDataString(const FName DataName, EGameplayInteropCommonActionsString& Data);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Common Data")
	static bool GetNameFromCommonDataVector(const EGameplayInteropCommonDataVector Data, FName& Name);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Common Data")
	static bool IsDataNameKnownAsCommonDataVector(const FName DataName, EGameplayInteropCommonDataVector& Data);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Common Data")
	static bool GetNameFromCommonDataTransform(const EGameplayInteropCommonDataTransform Data, FName& Name);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Common Data")
	static bool IsDataNameKnownAsCommonDataTransform(const FName DataName, EGameplayInteropCommonDataTransform& Data);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Common Data")
	static bool GetNameFromCommonDataActorObjectReference(const EGameplayInteropCommonDataActorObjectReference Data, FName& Name);

	UFUNCTION(BlueprintPure, Category = "GameplayInterop|Common Data")
	static bool IsDataNameKnownAsCommonDataActorObjectReference(const FName DataName, EGameplayInteropCommonDataActorObjectReference& Data);

	#pragma endregion

	#pragma region Send (Command & Single)

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Send")
	static bool SendCommand(AActor* Target, UGameplayInteropComponent* Origin, FName Name, bool Reliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Send|Single")
	static bool SendBool(AActor* Target, UGameplayInteropComponent* Origin, FName Name, bool Value, bool Reliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Send|Single")
	static bool SendByte(AActor* Target, UGameplayInteropComponent* Origin, FName Name, uint8 Value, bool Reliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Send|Single")
	static bool SendInteger(AActor* Target, UGameplayInteropComponent* Origin, FName Name, int32 Value, bool Reliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Send|Single")
	static bool SendFloat(AActor* Target, UGameplayInteropComponent* Origin, FName Name, double Value, bool Reliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Send|Single")
	static bool SendString(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const FString& Value, bool Reliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Send|Single")
	static bool SendVector(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const FVector& Value, bool Reliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Send|Single")
	static bool SendRotator(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const FRotator& Value, bool Reliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Send|Single")
	static bool SendTransform(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const FTransform& Value, bool Reliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Send|Single")
	static bool SendLinearColor(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const FLinearColor& Value, bool Reliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Send|Single")
	static bool SendActorObjectReference(AActor* Target, UGameplayInteropComponent* Origin, FName Name, AActor* Value, bool Reliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Send|Single")
	static bool SendActorClassReference(AActor* Target, UGameplayInteropComponent* Origin, FName Name, TSubclassOf<AActor> Value, bool Reliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Send|Single")
	static bool SendObjectReference(AActor* Target, UGameplayInteropComponent* Origin, FName Name, UObject* Value, bool Reliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Send|Single")
	static bool SendObjectClassReference(AActor* Target, UGameplayInteropComponent* Origin, FName Name, TSubclassOf<UObject> Value, bool Reliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Send|Single")
	static bool SendActorComponentObjectReference(AActor* Target, UGameplayInteropComponent* Origin, FName Name, UActorComponent* Value, bool Reliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Send|Single")
	static bool SendActorComponentClassReference(AActor* Target, UGameplayInteropComponent* Origin, FName Name, TSubclassOf<UActorComponent> Value, bool Reliable, FString& Message);

	#pragma endregion

	#pragma region Send (Arrays)

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Send|Arrays")
	static bool SendBoolArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<bool>& Values, bool Reliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Send|Arrays")
	static bool SendByteArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<uint8>& Values, bool Reliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Send|Arrays")
	static bool SendIntegerArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<int32>& Values, bool Reliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Send|Arrays")
	static bool SendInteger64Array(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<int64>& Values, bool Reliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Send|Arrays")
	static bool SendFloatArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<double>& Values, bool Reliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Send|Arrays")
	static bool SendStringArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<FString>& Values, bool Reliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Send|Arrays")
	static bool SendVectorArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<FVector>& Values, bool Reliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Send|Arrays")
	static bool SendRotatorArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<FRotator>& Values, bool Reliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Send|Arrays")
	static bool SendTransformArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<FTransform>& Values, bool Reliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Send|Arrays")
	static bool SendVector2DArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<FVector2D>& Values, bool Reliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Send|Arrays")
	static bool SendLinearColorArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<FLinearColor>& Values, bool Reliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Send|Arrays")
	static bool SendActorObjectReferenceArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<AActor*>& Values, bool Reliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Send|Arrays")
	static bool SendActorClassReferenceArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<TSubclassOf<AActor>>& Values, bool Reliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Send|Arrays")
	static bool SendObjectReferenceArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<UObject*>& Values, bool Reliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Send|Arrays")
	static bool SendObjectClassReferenceArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<TSubclassOf<UObject>>& Values, bool Reliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Send|Arrays")
	static bool SendActorComponentObjectReferenceArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<UActorComponent*>& Values, bool Reliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Send|Arrays")
	static bool SendActorComponentClassReferenceArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<TSubclassOf<UActorComponent>>& Values, bool Reliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Send|Arrays")
	static bool SendTexture2DReferenceArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<UTexture2D*>& Values, bool Reliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Send|Arrays")
	static bool SendMaterialReferenceArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<UMaterialInterface*>& Values, bool Reliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Send|Arrays")
	static bool SendStaticMeshReferenceArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<UStaticMesh*>& Values, bool Reliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Send|Arrays")
	static bool SendSkeletalMeshReferenceArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<USkeletalMesh*>& Values, bool Reliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Send|Arrays")
	static bool SendSoundReferenceArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<USoundBase*>& Values, bool Reliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Send|Arrays")
	static bool SendNiagaraSystemReferenceArray(AActor* Target, UGameplayInteropComponent* Origin, FName Name, const TArray<UNiagaraSystem*>& Values, bool Reliable, FString& Message);

	#pragma endregion

	#pragma region Send (Common)

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Send|Common")
	static bool SendCommonCommand(AActor* Target, UGameplayInteropComponent* Origin, EGameplayInteropCommonActions Command, bool Reliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Send|Common")
	static bool SendCommonFloat(AActor* Target, UGameplayInteropComponent* Origin, EGameplayInteropCommonActionsFloat Data, double Value, bool Reliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Send|Common")
	static bool SendCommonString(AActor* Target, UGameplayInteropComponent* Origin, EGameplayInteropCommonActionsString Data, FString Value, bool Reliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Send|Common")
	static bool SendCommonVector(AActor* Target, UGameplayInteropComponent* Origin, EGameplayInteropCommonDataVector Data, FVector Value, bool Reliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Send|Common")
	static bool SendCommonTransform(AActor* Target, UGameplayInteropComponent* Origin, EGameplayInteropCommonDataTransform Data, FTransform Value, bool Reliable, FString& Message);

	UFUNCTION(BlueprintCallable, Category = "GameplayInterop|Send|Common")
	static bool SendCommonActorObjectReference(AActor* Target, UGameplayInteropComponent* Origin, EGameplayInteropCommonDataActorObjectReference Data, AActor* Value, bool Reliable, FString& Message);

	#pragma endregion
};