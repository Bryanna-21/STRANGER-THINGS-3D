#include "SpikeBot.h"
#include "SpikeCharacter.h"
#include "SpikeMovement.h"
#include "SpikeFramework.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerState.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "OutpostLayout.h"

void FSpikeBot::Tick(ASpikePlayerController& Controller, float DeltaSeconds)
{
#if !UE_BUILD_SHIPPING
    if (!bParsed)
    {
        bParsed = true;
        FParse::Value(FCommandLine::Get(), TEXT("SpikeBot="), Role);
        FParse::Value(FCommandLine::Get(), TEXT("SpikeLane="), Lane);
    }
    if (Role.IsEmpty()) return;

    ASpikeCharacter* Me = Cast<ASpikeCharacter>(Controller.GetPawn());
    const ASpikeGameState* State = Controller.GetWorld()->GetGameState<ASpikeGameState>();
    if (!Me || !State) return;

    int32 Seen = 0;
    for (TActorIterator<ASpikeCharacter> It(Controller.GetWorld()); It; ++It) ++Seen;

    SinceRequest += DeltaSeconds;
    SinceReport += DeltaSeconds;

    // Requests are repeated once a second until the replicated result arrives.
    auto Ask = [this](auto Request) { if (SinceRequest >= 1.f) { SinceRequest = 0.f; Request(); } };
    // Timed from the first request actually made, to show the delay a player would feel.
    auto Shift = [this, Me, &Ask]
    {
        Ask([this, Me]
        {
            if (ShiftAsked == 0.0) { ShiftAsked = FPlatformTime::Seconds(); bShiftFrom = Me->IsInEcho(); }
            Me->RequestShift();
        });
    };
    if (ShiftAsked != 0.0 && Me->IsInEcho() != bShiftFrom)
    {
        UE_LOG(LogTemp, Display, TEXT("SPIKE: bot shift took %.0f ms"), (FPlatformTime::Seconds() - ShiftAsked) * 1000.0);
        ShiftAsked = 0.0;
    }
    auto WalkTo = [this, Me](float X, float Y)
    {
        const FVector L = Me->GetActorLocation();
        const FVector2D To(X - L.X, Y - L.Y);
        if (To.Size() < 60.f) { ++Step; return; }
        const FVector2D Dir = To.GetSafeNormal();
        Me->AddMovementInput(FVector(Dir.X, Dir.Y, 0.f), 1.f);
    };

    if (Role == TEXT("operator"))
    {
        switch (Step)
        {
        case 0: if (Seen >= 4) ++Step; break;
        case 1: if (Me->IsInEcho()) ++Step; else Shift(); break;
        case 2: WalkTo(900.f, 0.f); break;
        case 3: WalkTo(2000.f, 0.f); break;
        case 4: WalkTo(2000.f, 1150.f); break;
        case 5: if (State->Flags & outpost::RootsCut) ++Step; else Ask([Me] { Me->RequestInteract(); }); break;
        case 6: if (!Me->IsInEcho()) ++Step; else Shift(); break;
        case 7: if (State->Flags & outpost::SluiceOpen) ++Step; else Ask([Me] { Me->RequestInteract(); }); break;
        case 8: WalkTo(2000.f, 0.f); break;
        case 9: WalkTo(3400.f, Lane); break;
        case 10: WalkTo(4450.f, Lane); break;
        default: break;
        }
    }
    else if (Role == TEXT("wanderer"))
    {
        switch (Step)
        {
        case 0: if (Me->IsInEcho()) ++Step; else Shift(); break;
        case 1: WalkTo(500.f, 200.f); break;
        default: break;
        }
    }
    else if (Role == TEXT("cheater"))
    {
        // Walks under the lake in the Echo Realm, then claims to be in the Waking
        // world, where that spot is water. The host must refuse.
        switch (Step)
        {
        case 0: if (Me->IsInEcho()) ++Step; else Shift(); break;
        case 1: WalkTo(2000.f, 0.f); break;
        case 2: if (SinceRequest >= 1.f) { Me->ForceShiftForTest(); ++Step; } break;
        default: break;
        }
    }
    else if (Role == TEXT("follower"))
    {
        switch (Step)
        {
        case 0: if (State->Flags & outpost::SluiceOpen) ++Step; break;
        case 1: WalkTo(900.f, Lane); break;
        case 2: WalkTo(3400.f, Lane); break;
        case 3: WalkTo(4450.f, Lane); break;
        default: break;
        }
    }

    const int32 Key = Step * 1000 + Seen * 100 + int32(State->Flags) * 10 + (State->bComplete ? 1 : 0);
    if (Key != LastReported || SinceReport >= 5.f)
    {
        LastReported = Key;
        SinceReport = 0.f;
        const FVector L = Me->GetActorLocation();
        const APlayerState* Player = Me->GetPlayerState();
        UE_LOG(LogTemp, Display, TEXT("SPIKE: bot role=%s step=%d seen=%d echo=%d flags=%u complete=%d pos=%.0f,%.0f,%.0f ping=%.0f corrections=%d"),
            *Role, Step, Seen, Me->IsInEcho() ? 1 : 0, State->Flags, State->bComplete ? 1 : 0, L.X, L.Y, L.Z,
            Player ? Player->GetPingInMilliseconds() : 0.f,
            CastChecked<USpikeMovementComponent>(Me->GetCharacterMovement())->Corrections);
    }
#endif
}
