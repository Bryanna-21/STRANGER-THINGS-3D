#include "SpikeCharacter.h"
#include "SpikeFramework.h"
#include "SpikeMovement.h"
#include "OutpostLayout.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/LocalPlayer.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "InputModifiers.h"
#include "Net/UnrealNetwork.h"
#include "UObject/ConstructorHelpers.h"

ASpikeCharacter::ASpikeCharacter(const FObjectInitializer& ObjectInitializer)
    : Super(ObjectInitializer.SetDefaultSubobjectClass<USpikeMovementComponent>(ACharacter::CharacterMovementComponentName))
{
    GetCapsuleComponent()->InitCapsuleSize(35.f, 90.f);
    GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_WakingWorld, ECR_Block);
    GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_EchoWorld, ECR_Ignore);

    Boom = CreateDefaultSubobject<USpringArmComponent>(TEXT("Boom"));
    Boom->SetupAttachment(RootComponent);
    Boom->TargetArmLength = 450.f;
    Boom->bUsePawnControlRotation = true;
    Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
    Camera->SetupAttachment(Boom);

    // Placeholder body: an engine cylinder.
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cylinder(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    Body = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Body"));
    Body->SetupAttachment(RootComponent);
    Body->SetStaticMesh(Cylinder.Object);
    Body->SetRelativeScale3D(FVector(0.7f, 0.7f, 1.8f));
    Body->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    bUseControllerRotationYaw = false;
    GetCharacterMovement()->bOrientRotationToMovement = true;
}

void ASpikeCharacter::CreateInputAssets()
{
    if (Mapping) return;
    auto Action = [this](const TCHAR* Name, EInputActionValueType Type)
    {
        UInputAction* A = NewObject<UInputAction>(this, Name);
        A->ValueType = Type;
        return A;
    };
    MoveAction = Action(TEXT("Move"), EInputActionValueType::Axis2D);
    LookMouseAction = Action(TEXT("LookMouse"), EInputActionValueType::Axis2D);
    LookStickAction = Action(TEXT("LookStick"), EInputActionValueType::Axis2D);
    JumpAction = Action(TEXT("Jump"), EInputActionValueType::Boolean);
    ShiftAction = Action(TEXT("Shift"), EInputActionValueType::Boolean);
    InteractAction = Action(TEXT("Interact"), EInputActionValueType::Boolean);
    Mapping = NewObject<UInputMappingContext>(this, TEXT("SpikeMapping"));

    // Keys feed X by default; Swizzle moves them to Y.
    auto Key = [this](FKey K, bool bToY, bool bNegate)
    {
        FEnhancedActionKeyMapping& M = Mapping->MapKey(MoveAction, K);
        if (bToY) M.Modifiers.Add(NewObject<UInputModifierSwizzleAxis>(Mapping));
        if (bNegate) M.Modifiers.Add(NewObject<UInputModifierNegate>(Mapping));
    };
    Key(EKeys::W, true, false);
    Key(EKeys::S, true, true);
    Key(EKeys::D, false, false);
    Key(EKeys::A, false, true);
    Mapping->MapKey(MoveAction, EKeys::Gamepad_Left2D); // also fed by the touch stick

    UInputModifierNegate* InvertY = NewObject<UInputModifierNegate>(Mapping);
    InvertY->bX = false;
    InvertY->bZ = false;
    Mapping->MapKey(LookMouseAction, EKeys::Mouse2D).Modifiers.Add(InvertY);
    Mapping->MapKey(LookStickAction, EKeys::Gamepad_Right2D);

    Mapping->MapKey(JumpAction, EKeys::SpaceBar);
    Mapping->MapKey(JumpAction, EKeys::Gamepad_FaceButton_Bottom);
    Mapping->MapKey(ShiftAction, EKeys::R);
    Mapping->MapKey(ShiftAction, EKeys::Gamepad_FaceButton_Top);
    Mapping->MapKey(InteractAction, EKeys::E);
    Mapping->MapKey(InteractAction, EKeys::Gamepad_FaceButton_Left);
}

void ASpikeCharacter::PawnClientRestart()
{
    Super::PawnClientRestart();
    CreateInputAssets();
    if (const APlayerController* PC = Cast<APlayerController>(GetController()))
        if (auto* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
        {
            Subsystem->ClearAllMappings();
            Subsystem->AddMappingContext(Mapping, 0);
        }
}

void ASpikeCharacter::SetupPlayerInputComponent(UInputComponent* Input)
{
    Super::SetupPlayerInputComponent(Input);
    CreateInputAssets();
    UEnhancedInputComponent* E = CastChecked<UEnhancedInputComponent>(Input);
    E->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ASpikeCharacter::Move);
    E->BindAction(LookMouseAction, ETriggerEvent::Triggered, this, &ASpikeCharacter::LookMouse);
    E->BindAction(LookStickAction, ETriggerEvent::Triggered, this, &ASpikeCharacter::LookStick);
    E->BindAction(JumpAction, ETriggerEvent::Started, this, &ASpikeCharacter::RequestJump);
    E->BindAction(ShiftAction, ETriggerEvent::Started, this, &ASpikeCharacter::RequestShift);
    E->BindAction(InteractAction, ETriggerEvent::Started, this, &ASpikeCharacter::RequestInteract);
}

void ASpikeCharacter::Move(const FInputActionValue& Value)
{
    const FVector2D V = Value.Get<FVector2D>();
    const FRotationMatrix Yaw(FRotator(0.f, GetControlRotation().Yaw, 0.f));
    AddMovementInput(Yaw.GetUnitAxis(EAxis::X), V.Y);
    AddMovementInput(Yaw.GetUnitAxis(EAxis::Y), V.X);
}

void ASpikeCharacter::LookMouse(const FInputActionValue& Value)
{
    const FVector2D V = Value.Get<FVector2D>();
    AddControllerYawInput(V.X);
    AddControllerPitchInput(V.Y);
}

void ASpikeCharacter::LookStick(const FInputActionValue& Value)
{
    const FVector2D V = Value.Get<FVector2D>() * 120.f * GetWorld()->GetDeltaSeconds();
    AddControllerYawInput(V.X);
    AddControllerPitchInput(-V.Y);
}

bool ASpikeCharacter::CanShiftHere() const
{
    const ASpikeGameState* State = GetWorld()->GetGameState<ASpikeGameState>();
    const FVector L = GetActorLocation();
    return State && outpost::canShift(L.X, L.Y, bEcho ? reality::Echo : reality::Waking, State->Flags);
}

void ASpikeCharacter::RequestShift()
{
    if (HasAuthority())
    {
        ShiftNow();
    }
    else if (CanShiftHere())
    {
        // Shown now. The next movement update tells the host.
        bEcho = !bEcho;
        ApplyCollision(bEcho);
    }
}

void ASpikeCharacter::ForceShiftForTest()
{
#if !UE_BUILD_SHIPPING
    if (!HasAuthority())
    {
        bEcho = !bEcho;
        ApplyCollision(bEcho);
    }
#endif
}

bool ASpikeCharacter::ShiftNow()
{
    ASpikeGameMode* Mode = GetWorld()->GetAuthGameMode<ASpikeGameMode>();
    if (!Mode || !Mode->TryShift(this)) return false;
    bEcho = !bEcho;
    ApplyCollision(bEcho);
    UE_LOG(LogTemp, Display, TEXT("SPIKE: %s shifted to %s"), *GetName(), bEcho ? TEXT("Echo") : TEXT("Waking"));
    return true;
}

// The flag arrives with every move, so this compares states rather than counting
// requests. A refusal is sent once, until the client agrees again.
void ASpikeCharacter::ReconcileReality(bool bWanted)
{
    if (bWanted == bEcho)
    {
        bShiftRefused = false;
    }
    else if (!bShiftRefused && !ShiftNow())
    {
        bShiftRefused = true;
        UE_LOG(LogTemp, Display, TEXT("SPIKE: refused a shift by %s"), *GetName());
        ClientShiftRefused(bEcho);
    }
}

void ASpikeCharacter::ClientShiftRefused_Implementation(bool bServerEcho)
{
    bEcho = bServerEcho;
    ApplyCollision(bEcho);
    UE_LOG(LogTemp, Display, TEXT("SPIKE: shift refused by host"));
}

void ASpikeCharacter::ServerInteract_Implementation(bool bInEcho)
{
    // The switch may not have arrived yet if a movement packet was lost.
    ReconcileReality(bInEcho);
    if (ASpikeGameMode* Mode = GetWorld()->GetAuthGameMode<ASpikeGameMode>())
        Mode->TryInteract(this);
}

void ASpikeCharacter::ApplyCollision(bool bInEcho)
{
    GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_WakingWorld, bInEcho ? ECR_Ignore : ECR_Block);
    GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_EchoWorld, bInEcho ? ECR_Block : ECR_Ignore);
}

void ASpikeCharacter::OnRep_Echo() { ApplyCollision(bEcho); }

void ASpikeCharacter::OnRep_StartEcho()
{
    bEcho = bStartEcho;
    ApplyCollision(bEcho);
}

void ASpikeCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME_CONDITION(ASpikeCharacter, bEcho, COND_SkipOwner);
    DOREPLIFETIME_CONDITION(ASpikeCharacter, bStartEcho, COND_InitialOnly);
}
