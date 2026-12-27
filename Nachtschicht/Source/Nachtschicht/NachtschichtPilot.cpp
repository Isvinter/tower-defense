#include "NachtschichtPilot.h"
#include "RampCheckpoint.h"

#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Engine/LocalPlayer.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
    UEnhancedInputLocalPlayerSubsystem* GetLocalInput(AController* Controller)
    {
        const auto* Player = Cast<APlayerController>(Controller);
        return Player ? ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(Player->GetLocalPlayer()) : nullptr;
    }
}

ANachtschichtPilot::ANachtschichtPilot()
{
    PrimaryActorTick.bCanEverTick = true;
    GetCapsuleComponent()->InitCapsuleSize(92.f, 175.f);
    bUseControllerRotationYaw = false;

    UCharacterMovementComponent* Movement = GetCharacterMovement();
    Movement->bOrientRotationToMovement = true;
    Movement->RotationRate = FRotator(0.f, 570.f, 0.f);
    Movement->MaxWalkSpeed = 560.f;
    Movement->MaxAcceleration = 3400.f;
    Movement->BrakingDecelerationWalking = 3600.f;
    Movement->MaxStepHeight = 65.f;
    Movement->AirControl = 0.18f;

    CameraArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraArm"));
    CameraArm->SetupAttachment(GetRootComponent());
    CameraArm->SetUsingAbsoluteRotation(true);
    CameraArm->SetRelativeRotation(FRotator(-50.f, -135.f, 0.f));
    CameraArm->TargetArmLength = 6100.f;
    CameraArm->bEnableCameraLag = true;
    CameraArm->CameraLagSpeed = 9.f;
    CameraArm->CameraLagMaxDistance = 95.f;
    CameraArm->bUseCameraLagSubstepping = true;
    CameraArm->bDoCollisionTest = true;

    Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("PilotCamera"));
    Camera->SetupAttachment(CameraArm, USpringArmComponent::SocketName);
    Camera->SetFieldOfView(36.f);

    static ConstructorHelpers::FObjectFinder<UInputMappingContext> Controls(TEXT("/Game/Input/IMC_Pilot"));
    static ConstructorHelpers::FObjectFinder<UInputAction> MoveAsset(TEXT("/Game/Input/IA_Move"));
    static ConstructorHelpers::FObjectFinder<UInputAction> ZoomAsset(TEXT("/Game/Input/IA_Zoom"));
    PilotControls = Controls.Object;
    MoveAction = MoveAsset.Object;
    ZoomAction = ZoomAsset.Object;

    BuildExosuit();
}

void ANachtschichtPilot::BeginPlay()
{
    Super::BeginPlay();
    SpawnTransform = GetActorTransform();
    DesiredDistance = CameraArm->TargetArmLength;
}

void ANachtschichtPilot::SetupPlayerInputComponent(UInputComponent* Input)
{
    Super::SetupPlayerInputComponent(Input);
    if (auto* LocalInput = GetLocalInput(GetController()))
    {
        LocalInput->AddMappingContext(PilotControls, 0);
    }
    Input->BindKey(EKeys::LeftMouseButton, IE_Pressed, this, &ANachtschichtPilot::StartFire);
    Input->BindKey(EKeys::LeftMouseButton, IE_Released, this, &ANachtschichtPilot::StopFire);
    Input->BindKey(EKeys::RightMouseButton, IE_Pressed, this, &ANachtschichtPilot::PreviewLeap);
    Input->BindKey(EKeys::RightMouseButton, IE_Released, this, &ANachtschichtPilot::ReleaseLeap);
    auto* Enhanced = CastChecked<UEnhancedInputComponent>(Input);
    Enhanced->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ANachtschichtPilot::Move);
    Enhanced->BindAction(ZoomAction, ETriggerEvent::Triggered, this, &ANachtschichtPilot::Zoom);
}

void ANachtschichtPilot::UnPossessed()
{
    if (auto* LocalInput = GetLocalInput(GetController()))
    {
        LocalInput->RemoveMappingContext(PilotControls);
    }
    Super::UnPossessed();
}

void ANachtschichtPilot::Move(const FInputActionValue& Value)
{
    if (IsTracking() || IsOverview()) FocusOn(nullptr);
    const FVector2D Axis = Value.Get<FVector2D>();
    const FRotator Heading(0.f, CameraArm->GetComponentRotation().Yaw, 0.f);
    const FVector Direction = Heading.RotateVector(FVector(Axis.Y, Axis.X, 0.0));
    AddMovementInput(Direction.GetSafeNormal(), FMath::Min(1.0, Direction.Size()));
}

void ANachtschichtPilot::Zoom(const FInputActionValue& Value)
{
    // Multiplicative changes give fine control at both ends of the zoom range.
    DesiredDistance = FMath::Clamp(DesiredDistance * FMath::Pow(0.85f, Value.Get<float>()), 1800.f, 22000.f);
}

void ANachtschichtPilot::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (OverviewCenter.IsSet())
    {
        CameraArm->TargetOffset = OverviewCenter.GetValue() - GetActorLocation();
    }
    else if (AActor* Target = CameraTarget.Get())
    {
        CameraArm->TargetOffset = Target->GetActorLocation() + FVector(0, 0, 105) - GetActorLocation();
    }
    else if (CameraTarget.IsStale())
    {
        FocusOn(nullptr);
    }
    CameraArm->TargetArmLength = FMath::FInterpTo(CameraArm->TargetArmLength, DesiredDistance, DeltaSeconds, 10.f);
    UpdateEffects(DeltaSeconds);
    AnimateExosuit(DeltaSeconds);
    UpdateBarrel();
}

void ANachtschichtPilot::FocusOn(AActor* Target)
{
    if (OverviewCenter.IsSet())
    {
        DesiredDistance = PreviousDistance;
        OverviewCenter.Reset();
    }
    CameraTarget = Target;
    CameraArm->bDoCollisionTest = !Target;
    CameraArm->TargetOffset = FVector::ZeroVector;
}

void ANachtschichtPilot::ShowOverview(const FVector& Center, float Distance)
{
    FocusOn(nullptr);
    // Leave room on the near side for the station beyond the end of the route.
    OverviewCenter = Center - CameraArm->GetForwardVector().GetSafeNormal2D() * 480.f;
    CameraArm->bDoCollisionTest = false;
    PreviousDistance = DesiredDistance;
    DesiredDistance = Distance;
}

bool ANachtschichtPilot::ReturnToStart()
{
    FocusOn(nullptr);
    EndLeap();
    GetCharacterMovement()->ClearAccumulatedForces();
    if (TeleportTo(SpawnTransform.GetLocation(), SpawnTransform.Rotator()))
    {
        GetCharacterMovement()->StopMovementImmediately();
        GetCharacterMovement()->SetMovementMode(MOVE_Falling);
        return true;
    }
    return false;
}

void ANachtschichtPilot::CapturePilot(FPilotCheckpoint& State) const
{
    State.Location = GetActorLocation();
    State.Rotation = GetActorRotation();
    State.Velocity = GetVelocity();
    State.bFalling = GetCharacterMovement()->IsFalling();
    State.bLeaping = bLeaping;
    State.bOverview = IsOverview();
    State.bTracking = IsTracking();
    State.PilotZoom = IsOverview() ? PreviousDistance : DesiredDistance;
    State.Zoom = DesiredDistance;
    State.LeapCooldown = LeapCooldown;
    State.ShotDelay = ShotDelay;
    State.Shots = Shots;
    State.Hits = Hits;
    State.Kills = Kills;
}

void ANachtschichtPilot::RestorePilot(const FPilotCheckpoint& State)
{
    // Do not replay held triggers or a pending leap on the load key.
    ResetEquipment();
    auto* Movement = GetCharacterMovement();
    Movement->ClearAccumulatedForces();
    Movement->StopMovementImmediately();
    SetActorLocationAndRotation(State.Location,State.Rotation,false,nullptr,ETeleportType::TeleportPhysics);
    if (State.bLeaping)
    {
        Leap.Velocity = State.Velocity;
        BeginLeap();
    }
    Movement->SetMovementMode(State.bFalling || State.bLeaping ? MOVE_Falling : MOVE_Walking);
    Movement->Velocity = State.Velocity;
    LeapCooldown = State.LeapCooldown;
    ShotDelay = State.ShotDelay;
    Shots = State.Shots;
    Hits = State.Hits;
    Kills = State.Kills;
    PreviousDistance = State.PilotZoom;
    CameraArm->TargetArmLength = DesiredDistance = State.Zoom;
}

void ANachtschichtPilot::FellOutOfWorld(const UDamageType& DamageType)
{
    // L_Rampe places Kill Z below the playable valley and above the ravine floor.
    if (!ReturnToStart()) Super::FellOutOfWorld(DamageType);
}
