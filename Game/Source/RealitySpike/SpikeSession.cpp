#include "SpikeSession.h"
#include "Engine/Engine.h"
#include "Engine/NetDriver.h"
#include "Misc/CommandLine.h"
#include "Misc/FileHelper.h"
#include "Misc/Guid.h"
#include "Misc/Parse.h"
#include "Misc/Paths.h"
#include "SaveFormat.h"

FString SpikeSave::Dir()
{
    FString Out;
    if (!FParse::Value(FCommandLine::Get(), TEXT("SpikeSaveDir="), Out)) Out = FPaths::ProjectSavedDir();
    return Out;
}

FString SpikeSave::OwnPath() { return Dir() / TEXT("spike.sav"); }
FString SpikeSave::SessionPath() { return Dir() / TEXT("spike.session.sav"); }

bool SpikeSave::Load(const FString& Path, uint32& Flags)
{
    FString Text;
    if (!FFileHelper::LoadFileToString(Text, *Path)) return false;
    uint32_t Read = 0;
    const bool bOk = outpost::readSave(std::string(TCHAR_TO_UTF8(*Text)), Read);
    UE_LOG(LogTemp, Display, TEXT("SPIKE: save load %s, flags=%u"), bOk ? TEXT("ok") : TEXT("rejected"), Read);
    if (bOk) Flags = Read;
    return bOk;
}

void SpikeSave::Write(const FString& Path, uint32 Flags)
{
    const std::string Text = outpost::writeSave(Flags);
    FFileHelper::SaveStringToFile(FString(UTF8_TO_TCHAR(Text.c_str())), *Path, FFileHelper::EEncodingOptions::ForceUTF8WithoutBOM);
}

void USpikeGameInstance::Init()
{
    Super::Init();
    if (GEngine) GEngine->OnNetworkFailure().AddUObject(this, &USpikeGameInstance::OnNetworkFailure);
}

void USpikeGameInstance::OnNetworkFailure(UWorld* World, UNetDriver* Driver, ENetworkFailure::Type Type, const FString& Error)
{
    // Only the client's side matters here: a host also gets failures when a player drops.
    if (!Driver || !Driver->ServerConnection || !Notice.IsEmpty()) return;
    if (Type == ENetworkFailure::PendingConnectionFailure)
    {
        Notice = Error.IsEmpty() ? TEXT("Could not join the session.") : Error;
    }
    else
    {
        Notice = TEXT("Lost connection to the host.");
        bRecoverSession = true;
    }
    UE_LOG(LogTemp, Display, TEXT("SPIKE: notice '%s'"), *Notice);
}

FString USpikeLocalPlayer::GetGameLoginOptions() const
{
    const FString Path = SpikeSave::Dir() / TEXT("player.id");
    FString Key;
    if (!FFileHelper::LoadFileToString(Key, *Path) || Key.IsEmpty())
    {
        Key = FGuid::NewGuid().ToString();
        FFileHelper::SaveStringToFile(Key, *Path);
    }
    return TEXT("PlayerKey=") + Key;
}
