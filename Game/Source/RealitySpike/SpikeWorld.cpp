#include "SpikeWorld.h"
#include "SpikeCharacter.h"
#include "SpikeFramework.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "OutpostLayout.h"
#include "UObject/ConstructorHelpers.h"

ASpikeWorld::ASpikeWorld()
{
    PrimaryActorTick.bCanEverTick = true;
    bReplicates = true;
    bAlwaysRelevant = true;

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeFinder(TEXT("/Engine/BasicShapes/Cube.Cube"));
    Cube = CubeFinder.Object;
    RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

    // Floors (top surface at z = 0).
    AddBlock(TEXT("Floor"), FVector(1800, 0, -50), FVector(5800, 1200, 100));
    AddBlock(TEXT("SluiceFloor"), FVector(2000, 1050, -50), FVector(1200, 1100, 100));

    for (const outpost::Box& B : outpost::boxes())
    {
        const FVector Centre((B.minX + B.maxX) / 2, (B.minY + B.maxY) / 2, B.height / 2);
        const FVector Size(B.maxX - B.minX, B.maxY - B.minY, B.height);
        Obstacles.Add(AddBlock(FName(B.name), Centre, Size));
    }

    // Waking-only ramp (x 3800-4200, rising 200) and tower platform.
    const float Pitch = FMath::RadiansToDegrees(FMath::Atan2(200.f, 400.f));
    WakingOnly.Add(AddBlock(TEXT("Ramp"), FVector(4005, 0, 90), FVector(450, 1000, 20), FRotator(Pitch, 0, 0)));
    WakingOnly.Add(AddBlock(TEXT("Platform"), FVector(4400, 0, 100), FVector(400, 1000, 200)));

    UStaticMeshComponent* Wheel = AddBlock(TEXT("Wheel"), FVector(outpost::WheelX, outpost::WheelY + 120, 80), FVector(120, 40, 120));
    Wheel->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    Light = CreateDefaultSubobject<UDirectionalLightComponent>(TEXT("Light"));
    Light->SetupAttachment(RootComponent);
    Light->SetRelativeRotation(FRotator(-50, -30, 0));
    Light->SetMobility(EComponentMobility::Movable);
}

UStaticMeshComponent* ASpikeWorld::AddBlock(const FName Name, const FVector& Centre, const FVector& Size, const FRotator& Rotation)
{
    UStaticMeshComponent* C = CreateDefaultSubobject<UStaticMeshComponent>(Name);
    C->SetupAttachment(RootComponent);
    C->SetStaticMesh(Cube);
    C->SetRelativeLocation(Centre);
    C->SetRelativeRotation(Rotation);
    C->SetRelativeScale3D(Size / 100.f); // the engine cube is 100 cm
    C->SetCollisionProfileName(TEXT("BlockAll"));
    return C;
}

void ASpikeWorld::BeginPlay()
{
    Super::BeginPlay();
    // Single-reality geometry gets its own object type and never pushes the camera.
    auto Assign = [](UStaticMeshComponent* C, ECollisionChannel Channel)
    {
        C->SetCollisionObjectType(Channel);
        C->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
    };
    for (int32 i = 0; i < Obstacles.Num(); ++i)
    {
        const uint8 Realities = outpost::boxes()[i].realities;
        if (Realities == reality::Waking) Assign(Obstacles[i], ECC_WakingWorld);
        if (Realities == reality::Echo) Assign(Obstacles[i], ECC_EchoWorld);
    }
    for (UStaticMeshComponent* C : WakingOnly) Assign(C, ECC_WakingWorld);
}

// Collision follows the shared flags for both realities; visibility and light
// follow only the local player's reality.
void ASpikeWorld::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    const ASpikeGameState* State = GetWorld()->GetGameState<ASpikeGameState>();
    const uint32 Flags = State ? State->Flags : 0;

    const APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0);
    const ASpikeCharacter* Local = PC && PC->IsLocalController() ? Cast<ASpikeCharacter>(PC->GetPawn()) : nullptr;
    const reality::Reality Seen = Local && Local->IsInEcho() ? reality::Echo : reality::Waking;

    for (int32 i = 0; i < Obstacles.Num(); ++i)
    {
        const outpost::Box& B = outpost::boxes()[i];
        const bool bExists = B.present(reality::Waking, Flags) || B.present(reality::Echo, Flags);
        Obstacles[i]->SetCollisionEnabled(bExists ? ECollisionEnabled::QueryAndPhysics : ECollisionEnabled::NoCollision);
        Obstacles[i]->SetVisibility(B.present(Seen, Flags));
    }
    for (UStaticMeshComponent* C : WakingOnly) C->SetVisibility(Seen == reality::Waking);

    Light->SetLightColor(Seen == reality::Echo ? FLinearColor(0.9f, 0.45f, 0.4f) : FLinearColor(0.75f, 0.82f, 1.f));
}
