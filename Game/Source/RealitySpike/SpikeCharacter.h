#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "SpikeCharacter.generated.h"

class UCameraComponent;
class USpringArmComponent;
class UInputAction;
class UInputMappingContext;
struct FInputActionValue;

// Per-reality collision channels, declared in DefaultEngine.ini.
#define ECC_WakingWorld ECC_GameTraceChannel1
#define ECC_EchoWorld ECC_GameTraceChannel2

UCLASS()
class ASpikeCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    ASpikeCharacter(const FObjectInitializer& ObjectInitializer);

    bool IsInEcho() const { return bEcho; }
    // Takes effect at once on this machine; on a client the host confirms or refuses it.
    void RequestShift();
    void RequestInteract() { ServerInteract(bEcho); }
    // Host only: brings a remote player in line with the reality their device is showing.
    void ReconcileReality(bool bWanted);
    void ApplyCollision(bool bInEcho);
    // Test hook: switch without checking the rules first, to exercise a refusal.
    void ForceShiftForTest();
    void RequestJump() { Jump(); }
    // Server only: puts a returning player back in the reality they left.
    void RestoreReality(bool bInEcho) { bStartEcho = bInEcho; OnRep_StartEcho(); }

    virtual void SetupPlayerInputComponent(UInputComponent* Input) override;
    virtual void PawnClientRestart() override;
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

private:
    UFUNCTION(Server, Reliable) void ServerInteract(bool bInEcho);
    UFUNCTION(Client, Reliable) void ClientShiftRefused(bool bServerEcho);
    UFUNCTION() void OnRep_Echo();
    UFUNCTION() void OnRep_StartEcho();
    bool CanShiftHere() const;
    // Host only. False if the rules refuse.
    bool ShiftNow();

    void CreateInputAssets();
    void Move(const FInputActionValue& Value);
    void LookMouse(const FInputActionValue& Value);
    void LookStick(const FInputActionValue& Value);

    UPROPERTY() TObjectPtr<USpringArmComponent> Boom;
    UPROPERTY() TObjectPtr<UCameraComponent> Camera;
    UPROPERTY() TObjectPtr<UStaticMeshComponent> Body;
    UPROPERTY() TObjectPtr<UInputMappingContext> Mapping;
    UPROPERTY() TObjectPtr<UInputAction> MoveAction;
    UPROPERTY() TObjectPtr<UInputAction> LookMouseAction;
    UPROPERTY() TObjectPtr<UInputAction> LookStickAction;
    UPROPERTY() TObjectPtr<UInputAction> JumpAction;
    UPROPERTY() TObjectPtr<UInputAction> ShiftAction;
    UPROPERTY() TObjectPtr<UInputAction> InteractAction;

    // The owner predicts this, so ongoing changes are sent to everyone else only.
    UPROPERTY(ReplicatedUsing = OnRep_Echo) bool bEcho = false;
    // Sent once, including to the owner: the reality a returning player starts in.
    UPROPERTY(ReplicatedUsing = OnRep_StartEcho) bool bStartEcho = false;
    bool bShiftRefused = false;
};
