#include "SpikeFramework.h"
#include "SpikeCharacter.h"
#include "SpikeSession.h"
#include "GameFramework/GameSession.h"
#include "SpikeWorld.h"
#include "Engine/Canvas.h"
#include "EngineUtils.h"
#include "HAL/PlatformMemory.h"
#include "HAL/PlatformMisc.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/App.h"
#include "Net/UnrealNetwork.h"
#include "OutpostLayout.h"

static constexpr int32 MaxPlayers = 4;

void ASpikeGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(ASpikeGameState, Flags);
    DOREPLIFETIME(ASpikeGameState, bComplete);
}

void ASpikeGameState::OnRep_Flags() { SpikeSave::Write(SpikeSave::SessionPath(), Flags); }

ASpikeGameMode::ASpikeGameMode()
{
    PrimaryActorTick.bCanEverTick = true;
    DefaultPawnClass = ASpikeCharacter::StaticClass();
    GameStateClass = ASpikeGameState::StaticClass();
    PlayerControllerClass = ASpikePlayerController::StaticClass();
    HUDClass = ASpikeHUD::StaticClass();
}

// Loads any existing save, so any device holding the file can re-host the session.
// Add ?fresh to the map URL to ignore it. After losing a host, the copy of that
// session is loaded instead, and saving continues there.
void ASpikeGameMode::StartPlay()
{
    const USpikeGameInstance* Instance = GetGameInstance<USpikeGameInstance>();
    bHostingRecovered = Instance && Instance->bRecoverSession;
    uint32 Flags = 0;
    if (!UGameplayStatics::HasOption(OptionsString, TEXT("fresh")) &&
        SpikeSave::Load(bHostingRecovered ? SpikeSave::SessionPath() : SpikeSave::OwnPath(), Flags))
    {
        GetGameState<ASpikeGameState>()->Flags = Flags;
        if (bHostingRecovered) UE_LOG(LogTemp, Display, TEXT("SPIKE: recovered session, flags=%u"), Flags);
    }
    GetWorld()->SpawnActor<ASpikeWorld>();
    Super::StartPlay();
}

void ASpikeGameMode::Save() const
{
    SpikeSave::Write(bHostingRecovered ? SpikeSave::SessionPath() : SpikeSave::OwnPath(), GetGameState<ASpikeGameState>()->Flags);
}

ASpikePlayerController* ASpikeGameMode::FindByKey(const FString& Key, const APlayerController* Ignore) const
{
    if (Key.IsEmpty()) return nullptr;
    for (TActorIterator<ASpikePlayerController> It(GetWorld()); It; ++It)
        if (*It != Ignore && It->PlayerKey == Key) return *It;
    return nullptr;
}

void ASpikeGameMode::PreLogin(const FString& Options, const FString& Address, const FUniqueNetIdRepl& UniqueId, FString& ErrorMessage)
{
    Super::PreLogin(Options, Address, UniqueId, ErrorMessage);
    // A returning player whose old connection has not timed out yet still holds a place.
    const int32 Stale = FindByKey(UGameplayStatics::ParseOption(Options, TEXT("PlayerKey")), nullptr) ? 1 : 0;
    if (ErrorMessage.IsEmpty() && GetNumPlayers() - Stale >= MaxPlayers)
    {
        ErrorMessage = TEXT("Session is full (4 players).");
        UE_LOG(LogTemp, Display, TEXT("SPIKE: rejected a join, session full"));
    }
}

FString ASpikeGameMode::InitNewPlayer(APlayerController* NewPlayerController, const FUniqueNetIdRepl& UniqueId, const FString& Options, const FString& Portal)
{
    const FString Key = UGameplayStatics::ParseOption(Options, TEXT("PlayerKey"));
    if (ASpikePlayerController* Old = FindByKey(Key, NewPlayerController))
    {
        RememberPlayers();
        Old->PlayerKey.Empty();
        UE_LOG(LogTemp, Display, TEXT("SPIKE: replaced a stale connection"));
        if (GameSession) GameSession->KickPlayer(Old, FText::FromString(TEXT("You joined again from the same device.")));
    }
    if (ASpikePlayerController* Controller = Cast<ASpikePlayerController>(NewPlayerController)) Controller->PlayerKey = Key;
    return Super::InitNewPlayer(NewPlayerController, UniqueId, Options, Portal);
}

void ASpikeGameMode::RestartPlayer(AController* Player)
{
    const ASpikePlayerController* Controller = Cast<ASpikePlayerController>(Player);
    const FRemembered* Before = Controller ? Remembered.Find(Controller->PlayerKey) : nullptr;
    // The world may have changed since they left, so check the old spot is still clear.
    if (Before && !outpost::blocked(Before->Location.X, Before->Location.Y,
            Before->bEcho ? reality::Echo : reality::Waking, GetGameState<ASpikeGameState>()->Flags))
    {
        const FRemembered Restore = *Before;
        RestartPlayerAtTransform(Player, FTransform(Restore.Location));
        if (ASpikeCharacter* Character = Cast<ASpikeCharacter>(Player->GetPawn())) Character->RestoreReality(Restore.bEcho);
        UE_LOG(LogTemp, Display, TEXT("SPIKE: restored a returning player"));
        return;
    }
    const float Offset = 120.f * (GetNumPlayers() % MaxPlayers) - 180.f;
    RestartPlayerAtTransform(Player, FTransform(FVector(0.f, Offset, 120.f)));
}

void ASpikeGameMode::RememberPlayers()
{
    for (TActorIterator<ASpikePlayerController> It(GetWorld()); It; ++It)
        if (const ASpikeCharacter* C = Cast<ASpikeCharacter>(It->GetPawn()))
            if (!It->PlayerKey.IsEmpty()) Remembered.Add(It->PlayerKey, {C->GetActorLocation(), C->IsInEcho()});
}

TArray<ASpikeCharacter*> ASpikeGameMode::Characters() const
{
    TArray<ASpikeCharacter*> Out;
    for (TActorIterator<ASpikeCharacter> It(GetWorld()); It; ++It) Out.Add(*It);
    return Out;
}

// Snapshot of the world in the terms of the engine-independent rules.
static reality::State Snapshot(const TArray<ASpikeCharacter*>& All, uint32 Flags)
{
    reality::State S;
    S.flags = Flags;
    for (const ASpikeCharacter* C : All)
    {
        const FVector L = C->GetActorLocation();
        S.players.push_back({outpost::placeAt(L.X, L.Y), C->IsInEcho() ? reality::Echo : reality::Waking});
    }
    return S;
}

bool ASpikeGameMode::TryShift(ASpikeCharacter* Who)
{
    const TArray<ASpikeCharacter*> All = Characters();
    const int32 Index = All.IndexOfByKey(Who);
    if (Index == INDEX_NONE) return false;
    reality::State S = Snapshot(All, GetGameState<ASpikeGameState>()->Flags);
    if (!reality::shift(outpost::make(), S, Index)) return false;
    const FVector L = Who->GetActorLocation();
    return !outpost::blocked(L.X, L.Y, S.players[Index].reality, S.flags);
}

void ASpikeGameMode::TryInteract(ASpikeCharacter* Who)
{
    const TArray<ASpikeCharacter*> All = Characters();
    const int32 Index = All.IndexOfByKey(Who);
    const FVector L = Who->GetActorLocation();
    if (Index == INDEX_NONE || FVector2D::Distance(FVector2D(L.X, L.Y), FVector2D(outpost::WheelX, outpost::WheelY)) > outpost::WheelReach)
        return;
    ASpikeGameState* State = GetGameState<ASpikeGameState>();
    reality::State S = Snapshot(All, State->Flags);
    const reality::Level Level = outpost::make();
    for (int Action = 0; Action < int(Level.actions.size()); ++Action)
        if (reality::act(Level, S, Index, Action))
        {
            State->Flags = S.flags;
            Save();
            UE_LOG(LogTemp, Display, TEXT("SPIKE: action %d done, flags=%u"), Action, S.flags);
            return;
        }
}

void ASpikeGameMode::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    RememberPlayers();
    const TArray<ASpikeCharacter*> All = Characters();
    ASpikeGameState* State = GetGameState<ASpikeGameState>();
    if (State->bComplete || All.IsEmpty()) return;
    for (const ASpikeCharacter* C : All)
        if (outpost::placeAt(C->GetActorLocation().X, C->GetActorLocation().Y) != outpost::TowerTop) return;
    State->bComplete = true;
    UE_LOG(LogTemp, Display, TEXT("SPIKE: complete with %d player(s)"), All.Num());
}

ASpikePlayerController::ASpikePlayerController()
{
    bEnableClickEvents = true;
    bEnableTouchEvents = true;
}

void ASpikePlayerController::PlayerTick(float DeltaSeconds)
{
    Super::PlayerTick(DeltaSeconds);
    Bot.Tick(*this, DeltaSeconds);
    const double Now = FApp::GetCurrentTime();
    if (WindowStart == 0.0) WindowStart = Now;
    FrameMs.Add(float(FApp::GetDeltaTime() * 1000.0));
    if (Now - WindowStart < 30.0) return;
    FrameMs.Sort();
    UE_LOG(LogTemp, Display, TEXT("SPIKE: perf device=%s frames=%d p50=%.1fms p95=%.1fms max=%.1fms mem=%lluMB"),
        *FPlatformMisc::GetDeviceMakeAndModel(), FrameMs.Num(), FrameMs[FrameMs.Num() / 2],
        FrameMs[FrameMs.Num() * 95 / 100], FrameMs.Last(),
        static_cast<unsigned long long>(FPlatformMemory::GetStats().UsedPhysical / (1024 * 1024)));
    FrameMs.Reset();
    WindowStart = Now;
}

void ASpikeHUD::Button(const FName Name, const FString& Label, float X, float Y)
{
    const FVector2D Size(170.f, 80.f);
    DrawRect(FLinearColor(0.f, 0.f, 0.f, 0.5f), X, Y, Size.X, Size.Y);
    DrawText(Label, FLinearColor::White, X + 20.f, Y + 30.f);
    AddHitBox(FVector2D(X, Y), Size, Name, true);
}

void ASpikeHUD::DrawHUD()
{
    Super::DrawHUD();
    const USpikeGameInstance* Instance = GetGameInstance<USpikeGameInstance>();
    if (Canvas && Instance && !Instance->Notice.IsEmpty() && GetNetMode() == NM_Standalone)
        DrawText(Instance->Notice, FLinearColor(1.f, 0.8f, 0.2f), 30.f, 170.f, nullptr, 1.5f);
    const ASpikeCharacter* C = Cast<ASpikeCharacter>(GetOwningPawn());
    const ASpikeGameState* State = GetWorld()->GetGameState<ASpikeGameState>();
    if (!C || !State || !Canvas) return;
    DrawText(FString::Printf(TEXT("%s | roots %s | sluice %s%s"), C->IsInEcho() ? TEXT("ECHO REALM") : TEXT("WAKING"),
        (State->Flags & outpost::RootsCut) ? TEXT("cut") : TEXT("intact"),
        (State->Flags & outpost::SluiceOpen) ? TEXT("open") : TEXT("closed"),
        State->bComplete ? TEXT(" | COMPLETE") : TEXT("")), FLinearColor::White, 30.f, 30.f);
    if (FPlatformMisc::SupportsTouchInput())
    {
        const float Right = Canvas->ClipX - 200.f;
        Button(TEXT("Shift"), TEXT("SHIFT"), Right, 120.f);
        Button(TEXT("Interact"), TEXT("USE"), Right, 220.f);
        Button(TEXT("Jump"), TEXT("JUMP"), Right, 320.f);
        if (GetNetMode() == NM_Standalone) Button(TEXT("Host"), TEXT("HOST LAN"), 30.f, 70.f);
    }
}

void ASpikeHUD::NotifyHitBoxClick(FName Box)
{
    if (Box == TEXT("Host"))
    {
        UGameplayStatics::OpenLevel(this, TEXT("/Engine/Maps/Entry"), true, TEXT("listen"));
        return;
    }
    ASpikeCharacter* C = Cast<ASpikeCharacter>(GetOwningPawn());
    if (!C) return;
    if (Box == TEXT("Shift")) C->RequestShift();
    else if (Box == TEXT("Interact")) C->RequestInteract();
    else if (Box == TEXT("Jump")) C->RequestJump();
}
