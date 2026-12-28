// Drives a player from the command line so that a packaged build can be tested
// without a screen or input device: -SpikeBot=operator|follower|wanderer|cheater|observer -SpikeLane=<y>.
// Uses the same requests and movement input as a person. Inactive in Shipping builds.
#pragma once
#include "CoreMinimal.h"

class ASpikePlayerController;

class FSpikeBot
{
public:
    void Tick(ASpikePlayerController& Controller, float DeltaSeconds);

private:
    bool bParsed = false;
    FString Role;
    float Lane = 0.f;
    int32 Step = 0;
    float SinceRequest = 10.f;
    float SinceReport = 10.f;
    int32 LastReported = -1;
    double ShiftAsked = 0.0;
    bool bShiftFrom = false;
};
