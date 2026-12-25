#include "RampEncounter.h"

#include "AlienRunner.h"
#include "Autocannon.h"
#include "NachtschichtPilot.h"
#include "Components/InputComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/SplineComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"

void FRampTarget::SetIntact(bool bIntact)
{
    for (AActor* Section : Sections)
    {
        if (IsValid(Section))
        {
            Section->SetActorEnableCollision(bIntact);
            Section->SetActorHiddenInGame(!bIntact);
        }
    }
}

void FRampTarget::Restore()
{
    Health = MaxHealth;
    SetIntact(true);
}

void FRampTarget::ApplyHit(int32 Damage)
{
    if (Health <= 0) return;
    Health = FMath::Max(0, Health - Damage);
    if (!Health) SetIntact(false);
}

ARampEncounter::ARampEncounter()
{
    PrimaryActorTick.bCanEverTick = true;
    Gate.MaxHealth = 80;
    Route = CreateDefaultSubobject<USplineComponent>(TEXT("RunnerPath"));
    SetRootComponent(Route);
    Route->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    Flash = CreateDefaultSubobject<UPointLightComponent>(TEXT("Impact"));
    Flash->SetupAttachment(Route);
    Flash->SetLightColor(FLinearColor(1.f, .13f, .02f));
    Flash->SetAttenuationRadius(850.f);
    Flash->SetCastShadows(false);
    Flash->SetIntensity(0.f);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> Chip(TEXT("/Engine/BasicShapes/Cube"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Ember(TEXT("/Game/Runner/M_Ember"));
    for (int32 I = 0; I < 12; ++I)
    {
        auto* Piece = CreateDefaultSubobject<UStaticMeshComponent>(*FString::Printf(TEXT("Spark%d"), I));
        Piece->SetupAttachment(Flash);
        Piece->SetStaticMesh(Chip.Object);
        Piece->SetMaterial(0, Ember.Object);
        Piece->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Piece->SetCastShadow(false);
        Piece->SetVisibility(false);
        Fragments.Add(Piece);
    }
}

void ARampEncounter::BeginPlay()
{
    Super::BeginPlay();
    const int32 Count = Route->GetNumberOfSplinePoints();
    if (!ensure(Count >= 3 && !Gate.Sections.IsEmpty() && !Core.Sections.IsEmpty()))
    {
        SetActorTickEnabled(false);
        return;
    }

    // The final two spline points mark the striking positions at the gate and core.
    GateStop = Route->GetDistanceAlongSplineAtSplinePoint(Count - 2);
    Runner = GetWorld()->SpawnActor<AAlienRunner>();
    Runner->Restore();
    if (Turret) Turret->ResetWeapon();
    Gate.Restore();
    Core.Restore();
    Runner->Pose(*Route, 0, 0, 0, 0, 0);

    if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
    {
        EnableInput(PC);
        InputComponent->BindKey(EKeys::SpaceBar, IE_Pressed, this, &ARampEncounter::StartAttack);
        InputComponent->BindKey(EKeys::R, IE_Pressed, this, &ARampEncounter::ResetAttack);
        InputComponent->BindKey(EKeys::F, IE_Pressed, this, &ARampEncounter::ToggleFocus);
        InputComponent->BindKey(EKeys::B, IE_Pressed, this, &ARampEncounter::ToggleOverview);
        InputComponent->BindKey(EKeys::T, IE_Pressed, this, &ARampEncounter::ToggleTurret);
    }
}

void ARampEncounter::ToggleTurret()
{
    if (Turret && Phase == ERampPhase::Ready) Turret->SetEnabled(!Turret->IsEnabled());
}

void ARampEncounter::StartAttack()
{
    if (Phase == ERampPhase::Ready) Phase = ERampPhase::Approach;
}

void ARampEncounter::ToggleFocus()
{
    if (auto* Pilot = Cast<ANachtschichtPilot>(UGameplayStatics::GetPlayerPawn(this, 0)))
    {
        Pilot->FocusOn(Pilot->IsTracking() ? nullptr : Runner.Get());
    }
}

void ARampEncounter::ToggleOverview()
{
    if (auto* Pilot = Cast<ANachtschichtPilot>(UGameplayStatics::GetPlayerPawn(this, 0)))
    {
        if (Pilot->IsOverview()) Pilot->FocusOn(nullptr);
        else Pilot->ShowOverview(Route->Bounds.Origin);
    }
}

void ARampEncounter::ResetAttack()
{
    if (auto* Pilot = Cast<ANachtschichtPilot>(UGameplayStatics::GetPlayerPawn(this, 0)))
    {
        Pilot->ReturnToStart();
    }
    Gate.Restore();
    Core.Restore();
    Runner->Restore();
    if (Turret) Turret->ResetWeapon();
    Distance = BiteClock = Elapsed = WalkBlend = 0.f;
    Phase = ERampPhase::Ready;
    ImpactAge = 1.f;
    Flash->SetIntensity(0.f);
    for (UStaticMeshComponent* Piece : Fragments) Piece->SetVisibility(false);
    Runner->Pose(*Route, 0, 0, 0, 0, 0);
}

void ARampEncounter::Strike(FRampTarget& Target)
{
    Target.ApplyHit(BiteDamage);
    bShattered = Target.Health == 0;
    ImpactAge = 0.f;
    const FTransform Contact = Route->GetTransformAtDistanceAlongSpline(Distance, ESplineCoordinateSpace::World);
    Flash->SetWorldLocation(Contact.TransformPositionNoScale(FVector(225, 0, 125)));
    for (UStaticMeshComponent* Piece : Fragments) Piece->SetVisibility(true);
}

void ARampEncounter::UpdateImpact(float DeltaSeconds)
{
    if (ImpactAge >= 1.f) return;
    const float Duration = bShattered ? .65f : .32f;
    ImpactAge = FMath::Min(1.f, ImpactAge + DeltaSeconds / Duration);
    const float Fade = 1.f - ImpactAge;
    Flash->SetIntensity((bShattered ? 180000.f : 65000.f) * FMath::Pow(Fade, 5.f));
    for (int32 I = 0; I < Fragments.Num(); ++I)
    {
        auto* Piece = Fragments[I].Get();
        if (ImpactAge >= 1.f)
        {
            Piece->SetVisibility(false);
            continue;
        }
        const float Angle = I * 2.4f;
        const FVector Velocity(650 * FMath::Cos(Angle), -440 * FMath::Abs(FMath::Sin(Angle)), 280 + (I % 5) * 112);
        const float T = ImpactAge * Duration;
        Piece->SetRelativeLocationAndRotation(Velocity * T - FVector(0, 0, 760 * T * T),
            (Velocity - FVector(0, 0, 1520 * T)).Rotation());
        Piece->SetRelativeScale3D(FVector(.52, .085, .085) * Fade * (bShattered ? 2.f : 1.f));
    }
}

void ARampEncounter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    Elapsed += DeltaSeconds;
    UpdateImpact(DeltaSeconds);

    // Carry spare frame time into the next phase. A hit can only happen at a stop.
    float Remaining = DeltaSeconds;
    while (Remaining > 0.f && Phase != ERampPhase::Ready && Phase != ERampPhase::Defeat && Phase != ERampPhase::Victory)
    {
        const bool bGateIntact = Gate.Health > 0;
        if (Phase == ERampPhase::Approach || Phase == ERampPhase::Breach)
        {
            const float Stop = bGateIntact ? GateStop : Route->GetSplineLength();
            const float TravelTime = (Stop - Distance) / Speed;
            if (Remaining < TravelTime)
            {
                Distance += Speed * Remaining;
                break;
            }
            Distance = Stop;
            Remaining -= TravelTime;
            Phase = bGateIntact ? ERampPhase::BiteGate : ERampPhase::BiteCore;
        }
        else
        {
            const float UntilHit = BiteInterval - BiteClock;
            if (Remaining < UntilHit)
            {
                BiteClock += Remaining;
                break;
            }
            Remaining -= UntilHit;
            BiteClock = 0.f;
            FRampTarget& Target = bGateIntact ? Gate : Core;
            Strike(Target);
            if (!Target.Health) Phase = bGateIntact ? ERampPhase::Breach : ERampPhase::Defeat;
        }
    }
    const bool bMoving = Phase == ERampPhase::Approach || Phase == ERampPhase::Breach;
    WalkBlend = FMath::FInterpConstantTo(WalkBlend, bMoving ? 1.f : 0.f, DeltaSeconds, 7.f);
    Runner->Pose(*Route, Distance, Elapsed, BiteClock / BiteInterval, FMath::Max(0.f, 1.f - 2.f * ImpactAge), WalkBlend);
    if (Turret)
    {
        const bool bActive = Phase != ERampPhase::Ready && Phase != ERampPhase::Defeat && Runner->IsAlive();
        Turret->UpdateWeapon(DeltaSeconds, bActive ? Runner.Get() : nullptr);
        if (bActive && !Runner->IsAlive())
        {
            Phase = ERampPhase::Victory;
            BiteClock = 0.f;
        }
    }
}
