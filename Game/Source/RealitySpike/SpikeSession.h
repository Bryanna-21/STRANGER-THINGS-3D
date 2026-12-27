// Save files, player identity and what happens when a connection fails.
#pragma once
#include "CoreMinimal.h"
#include "Engine/EngineBaseTypes.h"
#include "Engine/GameInstance.h"
#include "Engine/LocalPlayer.h"
#include "SpikeSession.generated.h"

namespace SpikeSave
{
    // Saved/ by default; -SpikeSaveDir=<folder> lets tests give each player their own.
    FString Dir();
    // The player's own progress.
    FString OwnPath();
    // Copy of the progress of a session this player joined. Never overwrites OwnPath().
    FString SessionPath();
    bool Load(const FString& Path, uint32& Flags);
    void Write(const FString& Path, uint32 Flags);
}

UCLASS()
class USpikeGameInstance : public UGameInstance
{
    GENERATED_BODY()
public:
    virtual void Init() override;

    // Why the last session could not be joined or was lost. Empty if neither.
    FString Notice;
    // Set when a joined session was lost, so that it can be hosted again from here.
    bool bRecoverSession = false;

private:
    void OnNetworkFailure(UWorld* World, UNetDriver* Driver, ENetworkFailure::Type Type, const FString& Error);
};

// Sends a random key with each join, so that a host recognises a returning player.
// It is not authentication: a release needs platform-verified identities.
UCLASS()
class USpikeLocalPlayer : public ULocalPlayer
{
    GENERATED_BODY()
public:
    virtual FString GetGameLoginOptions() const override;
};
