#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SpikeWorld.generated.h"

class UDirectionalLightComponent;
class UMaterialInstanceDynamic;
class UStaticMesh;
class UStaticMeshComponent;

// Greybox region built from engine shapes. Spawned by the server and replicated;
// its components are constructor subobjects, so they resolve by name on clients.
UCLASS()
class ASpikeWorld : public AActor
{
    GENERATED_BODY()

public:
    ASpikeWorld();
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;

private:
    UStaticMeshComponent* AddBlock(const FName Name, const FVector& Centre, const FVector& Size, const FRotator& Rotation = FRotator::ZeroRotator);

    UPROPERTY() TObjectPtr<UStaticMesh> Cube;
    UPROPERTY() TArray<TObjectPtr<UStaticMeshComponent>> Obstacles; // same order as outpost::boxes()
    UPROPERTY() TArray<TObjectPtr<UStaticMeshComponent>> WakingOnly; // ramp and platform
    UPROPERTY() TObjectPtr<UDirectionalLightComponent> Light;
};
