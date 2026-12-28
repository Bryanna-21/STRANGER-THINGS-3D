// Character movement that carries the player's reality with each move, so that a
// switch takes effect on the player's device at once and the host applies it at the
// same point in the movement. Moves are sent continually, so a lost packet is
// covered by the next one.
#pragma once
#include "CoreMinimal.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "SpikeMovement.generated.h"

UCLASS()
class USpikeMovementComponent : public UCharacterMovementComponent
{
    GENERATED_BODY()

public:
    virtual class FNetworkPredictionData_Client* GetPredictionData_Client() const override;
    // Times the host has corrected this player's position.
    int32 Corrections = 0;

protected:
    virtual void UpdateFromCompressedFlags(uint8 Flags) override;
    virtual bool ClientUpdatePositionAfterServerUpdate() override;
};
