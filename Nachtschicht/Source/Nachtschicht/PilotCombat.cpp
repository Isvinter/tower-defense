#include "NachtschichtPilot.h"

#include "AlienRunner.h"
#include "RampEncounter.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"

namespace
{
    constexpr float LeapRange = 2700.f;
    constexpr float LeapGravity = 2.8f;
    constexpr float CannonRange = 2200.f;
    constexpr float PilotBarrelLength = 183.f;
    constexpr float KickTime = .12f;
}

void ANachtschichtPilot::StartFire()
{
    if (bEquipmentActive && !bPreviewLeap && !bLeaping) bFiring = bTrigger = true;
}

void ANachtschichtPilot::StopFire()
{
    bFiring = false;
}

void ANachtschichtPilot::PreviewLeap()
{
    if (!bEquipmentActive || bLeaping) return;
    bFiring = bTrigger = false;
    BurstLeft = 0;
    bPreviewLeap = true;
}

void ANachtschichtPilot::ReleaseLeap()
{
    bReleaseLeap = bPreviewLeap;
}

FLeapPlan ANachtschichtPilot::PlanLeap(const FHitResult& Floor) const
{
    FLeapPlan Plan;
    Plan.bHasSurface = Floor.IsValidBlockingHit();
    Plan.Landing = Floor.ImpactPoint;
    const auto* Movement = GetCharacterMovement();
    if (LeapCooldown > 0.f) { Plan.Check = ELeapCheck::Cooling; return Plan; }
    if (!Movement->IsMovingOnGround()) { Plan.Check = ELeapCheck::Airborne; return Plan; }
    if (!Plan.bHasSurface || !Movement->IsWalkable(Floor)) return Plan;

    const FVector Start = GetActorLocation();
    const float Radius = GetCapsuleComponent()->GetScaledCapsuleRadius();
    const float HalfHeight = GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
    const FVector End = Plan.Landing + FVector(0,0,HalfHeight+2.f);
    const FVector Delta = End - Start;
    if (Delta.Size2D() < 260.) { Plan.Check = ELeapCheck::TooNear; return Plan; }
    if (Delta.Size2D() > LeapRange) { Plan.Check = ELeapCheck::TooFar; return Plan; }
    if (FMath::Abs(Delta.Z) > 850.) { Plan.Check = ELeapCheck::TooHigh; return Plan; }

    const FCollisionQueryParams Query(SCENE_QUERY_STAT(PilotLanding), false, this);
    // Check support under both feet, including the rim of the landing pad.
    for (int32 I = 0; I < 8; ++I)
    {
        const double Angle = I * UE_PI / 4.;
        const FVector Foot = Plan.Landing + FVector(FMath::Cos(Angle), FMath::Sin(Angle), 0) * Radius;
        FHitResult Support;
        if (!GetWorld()->LineTraceSingleByChannel(Support, Foot + FVector(0,0,65), Foot - FVector(0,0,65),
            ECC_Pawn, Query) || !Movement->IsWalkable(Support)) return Plan;
    }

    // Use the movement component's ballistic acceleration for both preview and launch.
    const double Gravity = -GetWorld()->GetGravityZ() * LeapGravity;
    const double Apex = FMath::Max(Start.Z, End.Z) + 475.;
    const double UpTime = FMath::Sqrt(2. * (Apex - Start.Z) / Gravity);
    const double Duration = UpTime + FMath::Sqrt(2. * (Apex - End.Z) / Gravity);
    Plan.Velocity = FVector(Delta.X/Duration, Delta.Y/Duration, Gravity*UpTime);
    const auto Shape = FCollisionShape::MakeCapsule(Radius, HalfHeight);
    Plan.Arc.Add(Start);
    for (int32 I = 1; I <= 24; ++I)
    {
        const double T = Duration * I / 24.;
        const FVector P = Start + Plan.Velocity*T - FVector(0,0,.5*Gravity*T*T);
        FHitResult Obstacle;
        if (GetWorld()->SweepSingleByChannel(Obstacle, Plan.Arc.Last(), P, FQuat::Identity, ECC_Pawn, Shape, Query))
        {
            if (I != 24 || !Movement->IsWalkable(Obstacle) || FVector::Dist(Obstacle.Location, End) > 20.)
            {
                Plan.Check = ELeapCheck::Blocked;
                Plan.Arc.Add(Obstacle.Location);
                return Plan;
            }
        }
        Plan.Arc.Add(P);
    }
    Plan.Check = ELeapCheck::Valid;
    return Plan;
}

void ANachtschichtPilot::BeginLeap()
{
    auto* Movement = GetCharacterMovement();
    PreviousGravity = Movement->GravityScale;
    PreviousAirControl = Movement->AirControl;
    Movement->GravityScale = LeapGravity;
    Movement->AirControl = 0.f;
    bLeaping = true;
    LeapCooldown = 5.f;
    LaunchCharacter(Leap.Velocity, true, true);
}

void ANachtschichtPilot::EndLeap()
{
    if (!bLeaping) return;
    bLeaping = false;
    auto* Movement = GetCharacterMovement();
    Movement->GravityScale = PreviousGravity;
    Movement->AirControl = PreviousAirControl;
    Movement->StopMovementImmediately();
}

void ANachtschichtPilot::Landed(const FHitResult& Hit)
{
    if (bLeaping)
    {
        EndLeap();
        LandingAge = 0.f;
        ImpactLight->SetWorldLocation(Hit.ImpactPoint + FVector(0,0,65));
        UGameplayStatics::PlaySoundAtLocation(this, Report, Hit.ImpactPoint, .38f, .43f);
    }
    Super::Landed(Hit);
}

void ANachtschichtPilot::UpdateControls(const ARampEncounter& Trial, float Seconds)
{
    LeapCooldown = FMath::Max(0.f, LeapCooldown - Seconds);
    bEquipmentActive = Trial.IsRunning() && !IsTracking() && !Trial.IsRouting();
    Aim = {};
    auto* PC = Cast<APlayerController>(GetController());
    FVector Origin, Ray;
    bool bHasRay = bEquipmentActive && !bLeaping && PC && PC->DeprojectMousePositionToWorld(Origin, Ray);
#if WITH_DEV_AUTOMATION_TESTS
    if (bEquipmentActive && !bLeaping && TestAimPoint.IsSet())
    {
        Origin = Camera->GetComponentLocation();
        Ray = (TestAimPoint.GetValue() - Origin).GetSafeNormal();
        bHasRay = true;
    }
#endif
    if (!bHasRay)
    {
        bPreviewLeap = bReleaseLeap = bTrigger = bFiring = false;
        BurstLeft = 0;
        return;
    }
    FHitResult Surface;
    GetWorld()->LineTraceSingleByChannel(Surface, Origin, Origin + Ray*60000., ECC_Visibility,
                                         FCollisionQueryParams(SCENE_QUERY_STAT(PilotAim), false, this));
    if (bPreviewLeap)
    {
        Leap = PlanLeap(Surface);
        if (bReleaseLeap)
        {
            bPreviewLeap = bReleaseLeap = false;
            if (Leap.Check == ELeapCheck::Valid) BeginLeap();
        }
    }
    else if (Trial.GetRemaining())
    {
        AimCannon(Trial, Origin, Ray, Surface);
    }
}

void ANachtschichtPilot::AimCannon(const ARampEncounter& Trial, const FVector& Origin, const FVector& Ray,
                                  const FHitResult& Surface)
{
    Aim.bValid = Surface.IsValidBlockingHit();
    Aim.Point = Surface.ImpactPoint;
    const FCollisionQueryParams Query(SCENE_QUERY_STAT(PilotSight), false, this);
    // The leg meshes do not collide. Pick the closest visible body to the cursor ray.
    double Best = FMath::Square(125.);
    for (int32 I = 0; I < Trial.GetLaunched(); ++I)
    {
        auto* Enemy = Trial.GetRunners()[I].Actor.Get();
        if (!Enemy->IsAlive()) continue;
        const FVector Point = Enemy->GetAimPoint();
        const double Depth = FVector::DotProduct(Point - Origin, Ray);
        const double Offset = FVector::DistSquared(Origin + Depth * Ray, Point);
        if (Depth <= 0. || Offset >= Best || GetWorld()->LineTraceTestByChannel(Origin, Point, ECC_Visibility, Query)) continue;
        Best = Offset;
        Aim.bValid = true;
        Aim.Point = Point;
        Aim.Target = Enemy;
    }
    if (!Aim.bValid) return;
    AnimateExosuit(0.f);
    UpdateBarrel();
}

void ANachtschichtPilot::UpdateBarrel()
{
    if (!Aim.bValid)
    {
        Cannon->SetRelativeRotation(FRotator::ZeroRotator);
        return;
    }
    const FVector Pivot = Cannon->GetComponentLocation();
    const FVector Offset = Aim.Point - Pivot;
    Cannon->SetWorldRotation(Offset.Rotation());
    Aim.Distance = Offset.Size();
    Aim.bFar = Aim.Distance > CannonRange;
    const FCollisionQueryParams Query(SCENE_QUERY_STAT(PilotShot), false, this);
    // Test the whole barrel as well as the shot. A protruding muzzle cannot bypass cover.
    Aim.bBlocked = Aim.Distance < PilotBarrelLength + 5. ||
        GetWorld()->LineTraceTestByChannel(GetActorLocation(), Pivot, ECC_Visibility, Query) ||
        GetWorld()->LineTraceTestByChannel(Pivot, Aim.Point - Offset.GetSafeNormal()*2., ECC_Visibility, Query);
}

void ANachtschichtPilot::StepCannon(float Seconds)
{
    ShotDelay = FMath::Max(0.f, ShotDelay - Seconds);
    if (!Aim.bValid || bPreviewLeap || bLeaping)
    {
        BurstLeft = 0;
        bTrigger = false;
        return;
    }
    if (ShotDelay > 0.f) return;
    if (BurstLeft == 0)
    {
        if (!bTrigger && !bFiring) return;
        BurstLeft = 3;
        bTrigger = false;
    }
    if (AAlienRunner* Target = Aim.Target.Get())
    {
        if (!Target->IsAlive()) { BurstLeft = 0; return; }
        Aim.Point = Target->GetAimPoint();
    }
    UpdateBarrel();
    if (Aim.bBlocked || Aim.bFar) { BurstLeft = 0; return; }
    FireRound();
    ShotDelay = --BurstLeft ? .125f : .65f;
}

void ANachtschichtPilot::FireRound()
{
    const FVector Muzzle = Cannon->GetComponentLocation() + Cannon->GetForwardVector() * PilotBarrelLength;
    const FVector Beam = Aim.Point - Muzzle;
    Tracer->SetWorldLocationAndRotation(Muzzle + Beam*.5, Beam.Rotation());
    Tracer->SetWorldScale3D(FVector(Beam.Size(), 7, 7)/100.);
    ImpactLight->SetWorldLocation(Aim.Point);
    UGameplayStatics::PlaySoundAtLocation(this, Report, Muzzle, .65f, .79f);
    ShotAge = 0.f;
    UpdateEffects(0.f);
    ++Shots;
    if (AAlienRunner* Target = Aim.Target.Get())
    {
        Target->ApplyHit(15);
        ++Hits;
        if (!Target->IsAlive()) ++Kills;
    }
}

void ANachtschichtPilot::UpdateEffects(float Seconds)
{
    if (ShotAge >= KickTime && LandingAge >= .26f && Seconds > 0.f) return;
    ShotAge += Seconds;
    LandingAge += Seconds;
    const float Kick = FMath::Max(0.f, 1.f - ShotAge/KickTime);
    Slide->SetRelativeLocation(FVector(-17*Kick,0,0));
    Tracer->SetVisibility(ShotAge < .065f);
    Flash->SetVisibility(ShotAge < .07f);
    MuzzleLight->SetIntensity(85000.f * Kick*Kick);
    ImpactLight->SetIntensity(44000.f * Kick*Kick + 18000.f * FMath::Max(0.f, 1.f - LandingAge/.26f));
}

void ANachtschichtPilot::ResetEquipment()
{
#if WITH_DEV_AUTOMATION_TESTS
    TestAimPoint.Reset();
#endif
    EndLeap();
    Leap = {};
    Aim = {};
    bPreviewLeap = bReleaseLeap = bTrigger = bFiring = bEquipmentActive = false;
    Shots = Hits = Kills = BurstLeft = 0;
    ShotDelay = LeapCooldown = 0.f;
    ShotAge = LandingAge = 1.f;
    UpdateEffects(0.f);
}
