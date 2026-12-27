#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/GameStateBase.h"
#include "GameFramework/HUD.h"
#include "GameFramework/PlayerController.h"
#include "SpikeBot.h"
#include "SpikeFramework.generated.h"

class ASpikeCharacter;
class ASpikePlayerController;

UCLASS()
class ASpikeGameState : public AGameStateBase
{
    GENERATED_BODY()
public:
    UPROPERTY(ReplicatedUsing = OnRep_Flags) uint32 Flags = 0;
    UPROPERTY(Replicated) bool bComplete = false;
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
private:
    // Clients keep the session's progress in case the host goes away.
    UFUNCTION() void OnRep_Flags();
};

// Authoritative rules. Nothing here assumes that the server is also a player,
// so a dedicated server can run it later.
UCLASS()
class ASpikeGameMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    ASpikeGameMode();
    virtual void StartPlay() override;
    virtual void Tick(float DeltaSeconds) override;
    virtual void PreLogin(const FString& Options, const FString& Address, const FUniqueNetIdRepl& UniqueId, FString& ErrorMessage) override;
    virtual void RestartPlayer(AController* Player) override;
    virtual FString InitNewPlayer(APlayerController* NewPlayerController, const FUniqueNetIdRepl& UniqueId, const FString& Options, const FString& Portal = TEXT("")) override;

    bool TryShift(ASpikeCharacter* Who);
    void TryInteract(ASpikeCharacter* Who);

private:
    TArray<ASpikeCharacter*> Characters() const;
    void Save() const;
    ASpikePlayerController* FindByKey(const FString& Key, const APlayerController* Ignore) const;
    void RememberPlayers();

    // Where each player was, so that a reconnect puts them back. Lost when the host restarts.
    struct FRemembered { FVector Location; bool bEcho; };
    TMap<FString, FRemembered> Remembered;
    bool bHostingRecovered = false;
};

// Records frame time and memory to the log every 30 seconds.
UCLASS()
class ASpikePlayerController : public APlayerController
{
    GENERATED_BODY()
public:
    ASpikePlayerController();
    // Set by the host for joined players; empty for the host's own player.
    FString PlayerKey;
    virtual void PlayerTick(float DeltaSeconds) override;
private:
    TArray<float> FrameMs;
    double WindowStart = 0.0;
    FSpikeBot Bot;
};

// Status text plus touch buttons.
UCLASS()
class ASpikeHUD : public AHUD
{
    GENERATED_BODY()
public:
    virtual void DrawHUD() override;
    virtual void NotifyHitBoxClick(FName Box) override;
private:
    void Button(const FName Name, const FString& Label, float X, float Y);
};
