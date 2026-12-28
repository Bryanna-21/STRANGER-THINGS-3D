#include "SpikeMovement.h"
#include "SpikeCharacter.h"
#include "GameFramework/Character.h"

namespace
{
    class FSpikeSavedMove : public FSavedMove_Character
    {
    public:
        using Super = FSavedMove_Character;
        bool bSavedEcho = false;

        virtual void Clear() override
        {
            Super::Clear();
            bSavedEcho = false;
        }
        virtual uint8 GetCompressedFlags() const override
        {
            return Super::GetCompressedFlags() | (bSavedEcho ? FLAG_Custom_0 : 0);
        }
        virtual bool CanCombineWith(const FSavedMovePtr& NewMove, ACharacter* InCharacter, float MaxDelta) const override
        {
            return bSavedEcho == static_cast<const FSpikeSavedMove*>(NewMove.Get())->bSavedEcho
                && Super::CanCombineWith(NewMove, InCharacter, MaxDelta);
        }
        virtual void SetMoveFor(ACharacter* C, float InDeltaTime, FVector const& NewAccel, FNetworkPredictionData_Client_Character& ClientData) override
        {
            Super::SetMoveFor(C, InDeltaTime, NewAccel, ClientData);
            if (const ASpikeCharacter* Spike = Cast<ASpikeCharacter>(C)) bSavedEcho = Spike->IsInEcho();
        }
        // Replaying an old move after a correction uses the reality it was made in.
        virtual void PrepMoveFor(ACharacter* C) override
        {
            Super::PrepMoveFor(C);
            if (ASpikeCharacter* Spike = Cast<ASpikeCharacter>(C)) Spike->ApplyCollision(bSavedEcho);
        }
    };

    class FSpikePredictionData : public FNetworkPredictionData_Client_Character
    {
    public:
        explicit FSpikePredictionData(const UCharacterMovementComponent& Movement)
            : FNetworkPredictionData_Client_Character(Movement) {}
        virtual FSavedMovePtr AllocateNewMove() override { return FSavedMovePtr(new FSpikeSavedMove()); }
    };
}

FNetworkPredictionData_Client* USpikeMovementComponent::GetPredictionData_Client() const
{
    if (!ClientPredictionData)
    {
        USpikeMovementComponent* Mutable = const_cast<USpikeMovementComponent*>(this);
        Mutable->ClientPredictionData = new FSpikePredictionData(*this);
    }
    return ClientPredictionData;
}

void USpikeMovementComponent::UpdateFromCompressedFlags(uint8 Flags)
{
    Super::UpdateFromCompressedFlags(Flags);
    // Only the host acts on this; a client also passes here while replaying its own moves.
    if (CharacterOwner && CharacterOwner->HasAuthority())
        if (ASpikeCharacter* Spike = Cast<ASpikeCharacter>(CharacterOwner))
            Spike->ReconcileReality((Flags & FSavedMove_Character::FLAG_Custom_0) != 0);
}

bool USpikeMovementComponent::ClientUpdatePositionAfterServerUpdate()
{
    const bool bCorrected = Super::ClientUpdatePositionAfterServerUpdate();
    if (bCorrected) ++Corrections;
    if (ASpikeCharacter* Spike = Cast<ASpikeCharacter>(CharacterOwner)) Spike->ApplyCollision(Spike->IsInEcho());
    return bCorrected;
}
