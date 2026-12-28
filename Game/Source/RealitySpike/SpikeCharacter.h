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
    ASpikeCharacter();

    bool IsInEcho() const { return bEcho; }
    void RequestShift() { ServerShift(); }
    void RequestInteract() { ServerInteract(); }
    void RequestJump() { Jump(); }
    // Server only: puts a returning player back in the reality they left.
    void RestoreReality(bool bInEcho) { bEcho = bInEcho; OnRep_Echo(); }

    virtual void SetupPlayerInputComponent(UInputComponent* Input) override;
    virtual void PawnClientRestart() override;
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

private:
    UFUNCTION(Server, Reliable) void ServerShift();
    UFUNCTION(Server, Reliable) void ServerInteract();
    UFUNCTION() void OnRep_Echo();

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

    UPROPERTY(ReplicatedUsing = OnRep_Echo) bool bEcho = false;
};
