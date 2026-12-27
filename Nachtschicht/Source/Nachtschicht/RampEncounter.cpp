#include "RampEncounter.h"
#include "RampCheckpoint.h"
#include "HAL/FileManager.h"

#include "AlienRunner.h"
#include "Autocannon.h"
#include "NachtschichtPilot.h"
#include "OreOutpost.h"
#include "OreConveyor.h"
#include "BaseSmelter.h"
#include "FreightLine.h"
#include "OutpostCable.h"
#include "Components/InputComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/SplineComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
    const FKey SiteKeys[] = { EKeys::One, EKeys::Two, EKeys::Three, EKeys::Four };
    constexpr float RunnerSpacing = 405.f;

    float GateDistance(const USplineComponent& Path)
    {
        return Path.GetDistanceAlongSplineAtSplinePoint(Path.GetNumberOfSplinePoints()-2);
    }
}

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
    Bypass = CreateDefaultSubobject<USplineComponent>(TEXT("EastPath"));
    Bypass->SetupAttachment(Route);
    Bypass->SetCollisionEnabled(ECollisionEnabled::NoCollision);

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
    TSet<AAutocannon*> Unique;
    for (AAutocannon* Gun : Turrets) if (IsValid(Gun)) Unique.Add(Gun);
    if (!ensure(Count >= 6 && Bypass->GetNumberOfSplinePoints() >= 9
        && !Gate.Sections.IsEmpty() && !Core.Sections.IsEmpty()
        && Turrets.Num() == SiteCount && Unique.Num() == SiteCount))
    {
        SetActorTickEnabled(false);
        return;
    }

    for (int32 I = 0; I < FRampMission::LongCount; ++I)
    {
        Runners.AddDefaulted_GetRef().Actor = GetWorld()->SpawnActor<AAlienRunner>();
    }
    Spare = GetWorld()->SpawnActor<AAlienBreaker>();
    Spare->SetActorHiddenInGame(true);
    FreightLine = GetWorld()->SpawnActor<AFreightLine>(GetActorLocation(),GetActorRotation());
    Outpost = GetWorld()->SpawnActor<AOreOutpost>(GetScanCenter(), GetActorRotation());
    const FVector Foundry = GetActorTransform().TransformPosition({580,3340,800});
    Smelter = GetWorld()->SpawnActor<ABaseSmelter>(Foundry, GetActorRotation());
    Gate.Restore();
    Core.Restore();
    RefreshPlan();
    PrepareWave();

    if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
    {
        EnableInput(PC);
        bHasCheckpoint = IFileManager::Get().FileExists(*FRampCheckpoint::Path());
        InputComponent->BindKey(EKeys::F6, IE_Pressed, this, &ARampEncounter::QuickSave);
        InputComponent->BindKey(EKeys::F7, IE_Pressed, this, &ARampEncounter::QuickLoad);
        InputComponent->BindKey(EKeys::SpaceBar, IE_Pressed, this, &ARampEncounter::StartAttack);
        InputComponent->BindKey(EKeys::R, IE_Pressed, this, &ARampEncounter::ResetAttack);
        if (FPlatformProperties::RequiresCookedData())
            InputComponent->BindKey(EKeys::Escape, IE_Pressed, this, &ARampEncounter::QuitGame);
        InputComponent->BindKey(EKeys::F, IE_Pressed, this, &ARampEncounter::ToggleFocus);
        InputComponent->BindKey(EKeys::B, IE_Pressed, this, &ARampEncounter::ToggleOverview);
        InputComponent->BindKey(EKeys::T, IE_Pressed, this, &ARampEncounter::ToggleTurrets);
        InputComponent->BindKey(EKeys::V, IE_Pressed, this, &ARampEncounter::ToggleDrill);
        InputComponent->BindKey(EKeys::G, IE_Pressed, this, &ARampEncounter::ToggleBreaker);
        InputComponent->BindKey(EKeys::H, IE_Pressed, this, &ARampEncounter::ToggleRebuild);
        InputComponent->BindKey(EKeys::M, IE_Pressed, this, &ARampEncounter::ToggleWallMode);
        InputComponent->BindKey(EKeys::E, IE_Pressed, this, &ARampEncounter::Interact);
        InputComponent->BindKey(EKeys::U, IE_Pressed, this, &ARampEncounter::ToggleWaveLength);
        InputComponent->BindKey(EKeys::K, IE_Pressed, this, &ARampEncounter::ToggleGondola);
        InputComponent->BindKey(EKeys::J, IE_Pressed, this, &ARampEncounter::ToggleRefinery);
        InputComponent->BindKey(EKeys::X, IE_Pressed, this, &ARampEncounter::LaunchReserve);
        InputComponent->BindKey(EKeys::C, IE_Pressed, this, &ARampEncounter::ToggleConveyor);
        InputComponent->BindKey(EKeys::N, IE_Pressed, this, &ARampEncounter::ToggleLoad);
        InputComponent->BindKey(EKeys::L, IE_Pressed, this, &ARampEncounter::ToggleRouting);
        InputComponent->BindKey(EKeys::Enter, IE_Pressed, this, &ARampEncounter::ConfirmCable);
        InputComponent->BindKey(EKeys::P, IE_Pressed, this, &ARampEncounter::TogglePower);
        InputComponent->BindKey(EKeys::Q, IE_Pressed, this, &ARampEncounter::CycleSiteOrRotate);
        InputComponent->BindKey(EKeys::LeftMouseButton, IE_Pressed, this, &ARampEncounter::PrimaryClick).bConsumeInput = false;
        InputComponent->BindKey(EKeys::RightMouseButton, IE_Pressed, this, &ARampEncounter::SecondaryClick).bConsumeInput = false;
        for (const FKey& Key : SiteKeys)
        {
            InputComponent->BindKey(Key, IE_Pressed, this, &ARampEncounter::ChooseSite);
        }
    }
}

void ARampEncounter::OpenPlan()
{
    if (auto* Pilot = Cast<ANachtschichtPilot>(UGameplayStatics::GetPlayerPawn(this, 0)))
    {
        if (!Pilot->IsOverview()) Pilot->ShowOverview(Route->Bounds.Origin);
        bOpenPlan = false;
    }
}

void ARampEncounter::ChooseSite(FKey Key)
{
    for (int32 I = 0; I < SiteCount; ++I)
    {
        if (SiteKeys[I] == Key) ToggleSite(I);
    }
}

void ARampEncounter::ToggleSite(int32 Site)
{
    if (Phase != ERampPhase::Ready || !GetTurret(Site)) return;
    OpenPlan();
    if (!Built.RemoveSingle(Site))
    {
        if (Built.Num() >= Budget)
        {
            PlanHint = TEXT("Zuerst einen Turm entfernen");
            return;
        }
        // A pilot can walk onto an empty pad before switching to the overview.
        const APawn* Pilot = UGameplayStatics::GetPlayerPawn(this, 0);
        const AAutocannon* Gun = GetTurret(Site);
        float Radius, HalfHeight;
        Gun->GetRootComponent()->CalcBoundingCylinder(Radius, HalfHeight);
        if (Pilot && FMath::Abs(Pilot->GetActorLocation().Z - Gun->GetActorLocation().Z)
            < HalfHeight + Pilot->GetSimpleCollisionHalfHeight()
            && FVector::Dist2D(Pilot->GetActorLocation(), Gun->GetActorLocation())
            < Pilot->GetSimpleCollisionRadius() + Radius)
        {
            PlanHint = TEXT("Pilot steht auf dem Bauplatz");
            return;
        }
        Built.Add(Site);
        Built.Sort();
    }
    RefreshPlan();
}

void ARampEncounter::RefreshPlan()
{
    PlanHint.Reset();
    for (int32 I = 0; I < SiteCount; ++I)
    {
        Turrets[I]->SetActorHiddenInGame(!IsBuilt(I));
        Turrets[I]->SetActorEnableCollision(IsBuilt(I));
        Turrets[I]->SetEnabled(IsBuilt(I) && bDefenseEnabled);
    }

    RefreshCoverage();
}

void ARampEncounter::RefreshCoverage()
{
    ActiveRoute = PredictRoute();
    // Use a landmark on each approach and sample up to the shared gate.
    // Rebuild only when the layout changes. No traces are performed by the HUD.
    const auto& Active = Path();
    const float GateStop = GateDistance(Active);
    const float Foot = Active.GetDistanceAlongSplineAtSplinePoint(UsesDetour() ? 6 : 3);
    const float Stops[] = { 0.f, Foot, GateStop };
    Coverage.Reset();
    for (int32 I = 0; I < 3; ++I)
    {
        const float From = I ? Stops[I-1] : 0.f;
        const int32 Steps = FMath::Max(1, FMath::CeilToInt((Stops[I] - From) / 25.f));
        for (int32 J = 1; J <= Steps; ++J)
        {
            const float DistanceAlong = FMath::Lerp(From, Stops[I], float(J) / Steps);
            FRampSample& Sample = Coverage.AddDefaulted_GetRef();
            Sample.Aim = AAlienRunner::AimAlongRoute(Active, DistanceAlong);
            for (int32 Site = 0; Site < SiteCount; ++Site)
            {
                if (Turrets[Site]->CheckShot(Sample.Aim) == EFireControl::Firing)
                {
                    Sample.VisibleFrom |= 1 << Site;
                }
            }
        }
        Checkpoints[I] = Coverage.Num() - 1;
    }
}

void ARampEncounter::ToggleTurrets()
{
    if (Phase != ERampPhase::Ready) return;
    bDefenseEnabled = !bDefenseEnabled;
    for (int32 Site : Built) Turrets[Site]->SetEnabled(bDefenseEnabled);
}

void ARampEncounter::StartAttack()
{
    if (Phase != ERampPhase::Ready) return;
    if (Built.Num() != Budget)
    {
        CloseWallMode();
        OpenPlan();
        PlanHint = TEXT("Zwei Plätze zum Starten wählen");
        return;
    }
    CloseWallMode();
    for (int32 Site : Built) Mission.Magazines[Site].Rounds = Mission.StartingRounds();
    LaunchRunner();
    Phase = ERampPhase::Approach;
    if (Mission.Gondola.bEnabled)
        if (auto* Pilot = Cast<ANachtschichtPilot>(UGameplayStatics::GetPlayerPawn(this,0)))
            ShowBattlefield(*Pilot);
}

void ARampEncounter::LaunchRunner()
{
    FRampRunner& Runner = Runners[Launched++];
    // The breaker commits to the direct approach even when the east path is open.
    Runner.bDetour = !Runner.Actor->IsBreaker() && UsesDetour();
    Runner.Actor->SetActorHiddenInGame(false);
    if (Runner.bDetour) ++Mission.East;
    else ++Mission.Direct;
    NextLaunch += Mission.bLongWave ? FRampMission::LongInterval : SpawnInterval;
    // Leave a construction window between the advance group and reinforcements.
    if (bBreaker && Launched == 4) NextLaunch += 7.;
}

bool ARampEncounter::HasLaunchSpace() const
{
    // Keep launch order even if the last build makes the shorter route preferable.
    for (int32 I=Launched-1; I>=0; --I)
    {
        const auto& R = Runners[I];
        if (!R.Actor->IsAlive()) continue;
        const float Remaining = GetPath(R.bDetour).GetSplineLength() - R.Distance;
        return Path().GetSplineLength() >= Remaining + RunnerSpacing;
    }
    return true;
}

void ARampEncounter::ToggleFocus()
{
    if (!GetRemaining() || !GetRunner()->IsAlive()) return;
    if (auto* Pilot = Cast<ANachtschichtPilot>(UGameplayStatics::GetPlayerPawn(this, 0)))
    {
        Pilot->FocusOn(Pilot->IsTracking() ? nullptr : Runners[Lead].Actor.Get());
    }
}

void ARampEncounter::ShowBattlefield(ANachtschichtPilot& Pilot) const
{
    // Include the outer conveyor bend on the near side of the bridge.
    if (Mission.Gondola.bEnabled && Phase!=ERampPhase::Ready)
        Pilot.ShowOverview(GetActorTransform().TransformPosition({-2670,-200,370}),11200.f);
    else if (Mission.StationAt) Pilot.ShowOverview(GetActorTransform().TransformPosition({1050,250,375}),18700.f);
    else Pilot.ShowOverview(Route->Bounds.Origin);
}

void ARampEncounter::ToggleOverview()
{
    if (auto* Pilot = Cast<ANachtschichtPilot>(UGameplayStatics::GetPlayerPawn(this, 0)))
    {
        if (Pilot->IsOverview()) Pilot->FocusOn(nullptr);
        else ShowBattlefield(*Pilot);
    }
}

void ARampEncounter::QuitGame()
{
    UKismetSystemLibrary::QuitGame(this, GetWorld()->GetFirstPlayerController(), EQuitPreference::Quit, false);
}

void ARampEncounter::ResetAttack()
{
    CloseWallMode();
    CancelOrder();
    for (auto& Wall : Walls) Wall.Target.Restore();
    if (Result.IsSet())
    {
        PreviousResult = MoveTemp(Result);
        Result.Reset();
    }
    if (auto* Pilot = Cast<ANachtschichtPilot>(UGameplayStatics::GetPlayerPawn(this, 0)))
    {
        Pilot->ResetEquipment();
        Pilot->ReturnToStart();
    }
    Gate.Restore();
    Core.Restore();
    RefreshPlan();
    Phase = ERampPhase::Ready;
    OpenPlan();
    ClearImpact();
    PrepareWave();
}

void ARampEncounter::ClearImpact()
{
    ImpactAge = 1.f;
    Flash->SetIntensity(0.f);
    for (UStaticMeshComponent* Piece : Fragments) Piece->SetVisibility(false);
}

void ARampEncounter::Strike(FRampTarget& Target, FRampRunner& Runner, const FVector& Impact)
{
    Runner.ImpactAge = 0.f;
    const bool bRam = Runner.Actor->IsBreaker() && &Target != &Gate && &Target != &Core;
    Target.ApplyHit(bRam ? RamDamage : BiteDamage);
    bShattered = Target.Health == 0;
    ImpactAge = 0.f;
    Flash->SetWorldLocation(Impact);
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

void FRampMission::Advance(double Seconds, bool bInRange)
{
    const double Available = FMath::Clamp(Deadline() - Time, 0., Seconds);
    Time += Seconds;
    if (Gondola.bEnabled)
    {
        Gondola.Advance(Seconds);
        return;
    }
    if (HasSample()) return;
    Scan = bInRange ? Scan + Available : 0.;
    if (Scan >= Duration - 1.e-6)
    {
        SampleAt = Time - Seconds + Available - (Scan - Duration);
        Scan = Duration;
    }
}

ERampPhase FRampMission::Resolve(ERampPhase Combat, bool bCoreIntact, bool bCleared, bool bDrill) const
{
    if (!bCoreIntact) return ERampPhase::Defeat;
    if (bDrill || ObjectiveDone()) return bCleared ? ERampPhase::Victory : Combat;
    if (Time >= Deadline() - 1.e-6) return ERampPhase::TimedOut;
    return bCleared ? ERampPhase::AwaitSample : Combat;
}

const AAlienRunner* ARampEncounter::GetRunner() const
{
    return Runners.IsValidIndex(Lead) ? Runners[Lead].Actor.Get() : nullptr;
}

bool ARampEncounter::IsRunning() const
{
    return Phase != ERampPhase::Ready && Phase != ERampPhase::Defeat
        && Phase != ERampPhase::TimedOut && Phase != ERampPhase::Victory;
}

void ARampEncounter::ToggleDrill()
{
    if (Phase != ERampPhase::Ready) return;
    bDrill = !bDrill;
    RefreshCoverage();
    PrepareWave();
}

void ARampEncounter::ToggleBreaker()
{
    if (Phase != ERampPhase::Ready) return;
    bBreaker = !bBreaker;
    bAutoRebuild = bBreaker;
    OpenPlan();
    Swap(Runners[0].Actor,Spare);
    Spare->SetActorHiddenInGame(true);
    RefreshCoverage();
    PrepareWave();
}

void ARampEncounter::ToggleRebuild()
{
    if (Phase == ERampPhase::Ready) bAutoRebuild = !bAutoRebuild;
}

const AOreOutpost* ARampEncounter::GetOutpost() const
{
    return Outpost;
}

bool ARampEncounter::AtScanner(const ANachtschichtPilot* Pilot) const
{
    const FVector Center = GetScanCenter();
    return Pilot && Pilot->GetCharacterMovement()->IsMovingOnGround()
        && FVector::DistSquared2D(Pilot->GetActorLocation(), Center) <= FMath::Square(ScanRadius)
        && FMath::Abs(Pilot->GetCharacterMovement()->GetActorFeetLocation().Z - Center.Z) < 120.f;
}

void ARampEncounter::CycleSiteOrRotate()
{
    if (Phase == ERampPhase::Ready) return RotateWall();
    if (IsRunning() && Mission.ChoosingSite() && AtScanner(Cast<ANachtschichtPilot>(UGameplayStatics::GetPlayerPawn(this, 0))))
        Mission.OutpostSite = 1 - Mission.OutpostSite;
}

bool ARampEncounter::AtStorage(const ANachtschichtPilot* Pilot) const
{
    if (!Mission.StationAt || !Pilot || !Pilot->GetCharacterMovement()->IsMovingOnGround()) return false;
    const FVector Feet = Pilot->GetCharacterMovement()->GetActorFeetLocation();
    const FVector Site = Outpost->Site(Mission.OutpostSite);
    return AtScanner(Pilot) || (FMath::Abs(Feet.Z - Site.Z) < 120. && FVector::DistSquared2D(Feet, Site) <= 400.*400.);
}

bool ARampEncounter::CanDeliver(const ANachtschichtPilot* Pilot) const
{
    return Mission.Ore.Carried && Pilot && Pilot->AtDepot() && Pilot->GetCharacterMovement()->IsMovingOnGround();
}

void ARampEncounter::Interact()
{
    auto* Pilot = Cast<ANachtschichtPilot>(UGameplayStatics::GetPlayerPawn(this, 0));
    if (!Pilot || bDrill) return;
    if (Phase == ERampPhase::Ready && Pilot->AtDepot() && !Mission.Gondola.bEnabled)
    {
        Mission.bOutpost = !Mission.bOutpost;
        Mission.bShortLoad = false;
        Pilot->CarryKit(Mission.bOutpost);
        Outpost->ResetSite(Mission.bOutpost);
        Smelter->ResetPlant(Mission.bOutpost);
    }
    else if (IsRunning() && Mission.ChoosingSite() && AtScanner(Pilot) && Outpost->Clear(Mission.OutpostSite))
    {
        Mission.BuildStartedAt = Mission.Time;
        Pilot->CarryKit(false);
        Mission.KitOrigin = Pilot->GetActorLocation();
        DeployStation();
    }
    else if (IsRunning() && Mission.StationAt)
    {
        if (AtStorage(Pilot)) Mission.Ore.Load();
        else if (CanDeliver(Pilot)) Mission.Ore.Unload();
        Pilot->CarryOre(Mission.Ore.Carried);
    }
}

const AOreConveyor* ARampEncounter::GetConveyor() const
{
    return Conveyor;
}

const AFreightLine* ARampEncounter::GetFreightLine() const
{
    return FreightLine;
}

void ARampEncounter::ToggleWaveLength()
{
    if (Phase==ERampPhase::Ready && !bDrill) Mission.bLongWave = !Mission.bLongWave;
}

void ARampEncounter::LaunchReserve()
{
    if (IsRunning()) Mission.Gondola.LaunchDrone();
}

void ARampEncounter::FireReserve()
{
    auto& D = Mission.Gondola.Reserve;
    if (!D.Defending() || D.Cooldown>0. || !Core.Health) return;
    const FVector Origin = GetActorTransform().TransformPosition(D.Muzzle());
    FCollisionQueryParams Query(SCENE_QUERY_STAT(ReserveSight),false,this);
    Query.AddIgnoredActor(UGameplayStatics::GetPlayerPawn(this,0));
    // Launch order is preserved on both approaches. Take the first visible threat.
    for (int32 I=0; I<Launched; ++I)
    {
        auto& Enemy = *Runners[I].Actor;
        if (!Enemy.IsAlive()) continue;
        const FVector Aim = Enemy.GetAimPoint();
        if (FVector::DistSquared(Origin,Aim)>FMath::Square(D.Range) ||
            GetWorld()->LineTraceTestByChannel(Origin,Aim,ECC_Visibility,Query)) continue;
        D.Aim = GetActorTransform().InverseTransformPosition(Aim);
        D.Cooldown = D.FireInterval;
        ++D.Shots;
        Enemy.ApplyHit(D.Damage);
        if (!Enemy.IsAlive()) ++D.Kills;
        FreightLine->PlayShot(Origin);
        return;
    }
}

void ARampEncounter::ToggleRefinery()
{
    auto& Plant = Mission.Gondola.Refinery;
    if (IsRunning() && Mission.Gondola.bEnabled) Plant.bPaused = !Plant.bPaused;
}

void ARampEncounter::ToggleGondola()
{
    auto& Ride = Mission.Gondola;
    if (Phase==ERampPhase::Ready && !bDrill && !Mission.bOutpost)
    {
        Ride.bEnabled = !Ride.bEnabled;
        Mission.bLongWave = Ride.bEnabled;
    }
    else if (IsRunning() && Ride.bEnabled)
        Ride.bPaused = !Ride.bPaused;
}

void ARampEncounter::ToggleLoad()
{
    if (Phase==ERampPhase::Ready && Mission.bOutpost) Mission.bShortLoad = !Mission.bShortLoad;
}

void ARampEncounter::ToggleConveyor()
{
    if (IsRunning() && Mission.StationAt) Mission.Ore.Belt.bPaused = !Mission.Ore.Belt.bPaused;
}

void ARampEncounter::ToggleRouting()
{
    if (!IsRunning() || !Mission.StationAt) return;
    if (IsRouting())
    {
        Draft = {};
        return;
    }
    auto* Pilot = Cast<ANachtschichtPilot>(UGameplayStatics::GetPlayerPawn(this,0));
    if (!Pilot || Pilot->IsLeaping()) return;
    ShowBattlefield(*Pilot);
    const FVector Station = GetActorTransform().InverseTransformPosition(Outpost->Site(Mission.OutpostSite));
    const FVector Receiver = Conveyor->Receiver();
    Draft.Points.Add({Receiver.X,Receiver.Y,Station.Z+Draft.Height});
    Draft.Points.Add(Station+FVector(0,0,Draft.Height));
    PoleCursor.Reset();
}

void ARampEncounter::UpdatePoleCursor()
{
    PoleCursor.Reset();
#if WITH_DEV_AUTOMATION_TESTS
    if (TestPoleFoot.IsSet())
    {
        PoleCursor = TestPoleFoot;
        return;
    }
#endif
    const auto* PC = GetWorld()->GetFirstPlayerController();
    FVector Origin, Ray;
    if (!PC || !PC->DeprojectMousePositionToWorld(Origin,Ray)) return;
    Origin = GetActorTransform().InverseTransformPosition(Origin);
    Ray = GetActorTransform().InverseTransformVector(Ray);
    if (Ray.Z >= -1.e-6) return;
    // Snap to the raised socket as well as the footprint under it.
    const double Z = Draft.Points[0].Z;
    const FVector Head = Origin+Ray*((Z-Origin.Z)/Ray.Z);
    PoleCursor = Draft.AtSocket(Head) ? Head : Origin+Ray*((Z-Draft.Height-Origin.Z)/Ray.Z);
}

void ARampEncounter::PrimaryClick()
{
    if (!IsRouting()) return PlaceWall();
    UpdatePoleCursor();
    if (!PoleCursor.IsSet()) return;
    if (Draft.AtSocket(*PoleCursor)) ConfirmCable();
    else Draft.AddPole(*PoleCursor);
}

void ARampEncounter::SecondaryClick()
{
    if (!IsRouting()) return RemoveWall();
    if (Draft.Points.Num()>2) Draft.Points.RemoveAt(Draft.Points.Num()-2);
    else Draft = {};
}

void ARampEncounter::ConfirmCable()
{
    if (!IsRunning() || !IsRouting()) return;
    if (!Cable) Cable = GetWorld()->SpawnActor<AOutpostCable>(GetActorLocation(),GetActorRotation());
    if (!Cable) return;
    Mission.Power = Draft;
    Mission.bIsolated = false;
    Draft = {};
    Cable->Install(Mission.Power);
}

void ARampEncounter::TogglePower()
{
    if (IsRunning() && Mission.Gondola.bEnabled)
    {
        Mission.Gondola.bPumpOff = !Mission.Gondola.bPumpOff;
        return;
    }
    if (!IsRunning() || IsRouting() || !Mission.Power.Installed()) return;
    Mission.bIsolated = !Mission.bIsolated;
    Cable->SetLive(Mission.Powered());
}

void ARampEncounter::PrepareWave()
{
    Draft = {};
    if (Cable) Cable->SetActorHiddenInGame(true);
    const bool bLong = !bDrill && Mission.bLongWave;
    const bool bFreight = !bDrill && Mission.Gondola.bEnabled;
    const bool bCarry = !bDrill && Mission.bOutpost;
    const bool bShortLoad = bCarry && Mission.bShortLoad;
    Mission = {};
    Mission.bLongWave = bLong;
    Mission.Gondola.bEnabled = bFreight;
    Mission.bOutpost = bCarry;
    Mission.bShortLoad = bShortLoad;
    Outpost->ResetSite(bCarry);
    Smelter->ResetPlant(bCarry);
    if (Conveyor) Conveyor->SetOnline(false);
    if (auto* Pilot = Cast<ANachtschichtPilot>(UGameplayStatics::GetPlayerPawn(this, 0)))
    {
        Pilot->CarryKit(bCarry);
        Pilot->CarryOre(0);
    }
    WaveRemainder = 0.;
    NextLaunch = 0.;
    Lead = Launched = Killed = 0;
    AnimationTime = 0.f;
    for (int32 I = 0; I < Runners.Num(); ++I)
    {
        AAlienRunner* Actor = Runners[I].Actor;
        Runners[I] = FRampRunner();
        Runners[I].Actor = Actor;
        Actor->Restore(Actor->IsBreaker() ? 200 : bDrill ? 100 : WaveHealth);
        Actor->SetActorHiddenInGame(I != 0);
    }
    Runners[0].Actor->Pose(GetPath(!bBreaker && UsesDetour()), 0, 0, 0, 0, 0);
}

void ARampEncounter::MoveRunner(FRampRunner& Runner, float Seconds, float Limit)
{
    const auto& Approach = GetPath(Runner.bDetour);
    const float MoveSpeed = Runner.Actor->IsBreaker() ? Speed*.8f : Speed;
    // Queue behind the preceding survivor. Only the front runner can bite.
    while (Seconds > 0.f && Core.Health > 0)
    {
        const int32 Blocker = NextWall(Runner);
        const float Stop = Blocker != INDEX_NONE ? Walls[Blocker].Plan.Crossings[Runner.bDetour].Stop :
            Gate.Health ? GateDistance(Approach) : Approach.GetSplineLength();
        const float End = FMath::Min(Stop, Limit);
        const float TravelTime = FMath::Max(0.f, End - Runner.Distance) / MoveSpeed;
        if (Seconds < TravelTime)
        {
            Runner.Distance = FMath::Min(End, Runner.Distance + MoveSpeed * Seconds);
            return;
        }
        Runner.Distance = End;
        if (End < Stop) return;
        Seconds -= TravelTime;
        const float UntilHit = BiteInterval - Runner.BiteClock;
        if (Seconds < UntilHit)
        {
            Runner.BiteClock += Seconds;
            return;
        }
        Seconds -= UntilHit;
        Runner.BiteClock = 0.f;
        if (Blocker != INDEX_NONE)
        {
            auto& Wall = Walls[Blocker];
            Strike(Wall.Target,Runner,GetActorTransform().TransformPosition(Wall.Plan.Crossings[Runner.bDetour].Impact));
            if (!Wall.Target.Health)
            {
                ++Mission.Breaches;
                RefreshCoverage();
            }
            else ActiveRoute = PredictRoute();
        }
        else
        {
            const auto Contact = Approach.GetTransformAtDistanceAlongSpline(Runner.Distance, ESplineCoordinateSpace::World);
            Strike(Gate.Health ? Gate : Core,Runner,Contact.TransformPositionNoScale(FVector(225,0,125)));
        }
    }
}

AAlienRunner* ARampEncounter::SelectTarget(const AAutocannon& Gun) const
{
    // No overtaking. Spawn order also breaks ties. Keep the first blocker
    // for the HUD if no live target has a clear shot.
    AAlienRunner* First = nullptr;
    for (int32 I = 0; I < Launched; ++I)
    {
        AAlienRunner* Candidate = Runners[I].Actor;
        if (!Candidate->IsAlive()) continue;
        if (!First) First = Candidate;
        if (Gun.CheckShot(Candidate->GetAimPoint()) == EFireControl::Firing) return Candidate;
    }
    return First;
}

void ARampEncounter::UpdatePoses(float Seconds)
{
    for (int32 I = 0; I < FMath::Max(1, Launched); ++I)
    {
        FRampRunner& R = Runners[I];
        if (R.Actor->IsHidden()) continue;
        if (!R.Actor->IsAlive())
        {
            R.DeadTime += Seconds;
            if (!bDrill && R.DeadTime > 2.f)
            {
                R.Actor->SetActorHiddenInGame(true);
                continue;
            }
        }
        if (!IsRunning() || !R.Actor->IsAlive())
        {
            R.WalkBlend = FMath::Max(0.f, R.WalkBlend - 7.f * Seconds);
            R.BiteClock = 0.f;
        }
        R.ImpactAge += Seconds;
        R.Actor->Pose(GetPath(Launched ? R.bDetour : !bBreaker && UsesDetour()), R.Distance, AnimationTime, R.BiteClock / BiteInterval,
            FMath::Max(0.f, 1.f - 2.f * R.ImpactAge), R.WalkBlend);
    }
}

void ARampEncounter::StepWave(float Seconds)
{
    auto* Pilot = Cast<ANachtschichtPilot>(UGameplayStatics::GetPlayerPawn(this, 0));
    Mission.Advance(Seconds, !bDrill && AtScanner(Pilot));
    if (Mission.StationAt)
    {
        if (!Mission.Powered()) Mission.UnpoweredSeconds += Seconds;
        Mission.Ore.Advance(Seconds,Mission.Powered());
    }
    else if (Mission.AwaitingActivation() && Mission.Time <= Mission.Deadline() + 1.e-6 &&
        Outpost->Clear(Mission.OutpostSite) && !Conveyor->OccupiedSection())
    {
        Mission.StationAt = Mission.Time;
        ActivateStation();
        if (Pilot && Pilot->IsOverview()) ShowBattlefield(*Pilot);
    }
    if (bAutoRebuild && !Order.IsSet() && Mission.Breaches > Mission.Rebuilt && Mission.Rebuilt < RepairBudget)
        DispatchRebuild();
    AdvanceOrder(Seconds);

    const int32 Previous = Launched;
    const double Departure = NextLaunch;
    if (Launched < Total() && Mission.Time >= NextLaunch - 1.e-6)
    {
        if ((Order.IsSet() && Order->bWaitingForRunner) || !HasLaunchSpace()) NextLaunch = Mission.Time;
        else LaunchRunner();
    }
    float Limit = TNumericLimits<float>::Max();
    float PreviousEnd = 0.f;
    for (int32 I = 0; I < Launched; ++I)
    {
        FRampRunner& R = Runners[I];
        if (!R.Actor->IsAlive()) continue;
        const float End = GetPath(R.bDetour).GetSplineLength();
        // Both approaches share the last stretch. Compare distances from the core.
        if (PreviousEnd > 0.f) Limit += End - PreviousEnd;
        PreviousEnd = End;
        const float Old = R.Distance;
        const bool bGateIntact = Gate.Health > 0;
        const float MoveTime = I < Previous ? Seconds : FMath::Max(0.f, float(Mission.Time - Departure));
        MoveRunner(R, MoveTime, Limit);
        if (bGateIntact && !Gate.Health)
        {
            Mission.GateLostAt = Mission.Time;
            Mission.GateBreaker = I + 1;
        }
        // Count each arrival once, even if a turret kills it before its first bite.
        if (Old < End && R.Distance >= End)
        {
            if (!Mission.AtCore) Mission.FirstAtCore = Mission.Time;
            ++Mission.AtCore;
        }
        R.WalkBlend = FMath::FInterpConstantTo(R.WalkBlend, R.Distance > Old ? 1.f : 0.f, Seconds, 7.f);
        Limit = FMath::Max(0.f, R.Distance - RunnerSpacing);
    }
    UpdatePoses(Seconds);
    if (Pilot && Core.Health) Pilot->StepCannon(Seconds);
    if (Mission.Gondola.bEnabled) FireReserve();
    for (int32 Site : Built)
    {
        AAutocannon* Gun = Turrets[Site];
        AAlienRunner* Target = Core.Health ? SelectTarget(*Gun) : nullptr;
        auto& Mag = Mission.Magazines[Site];
        // The long playtest carries sealed spares, independent of the ore press.
        if (Mission.bLongWave && !Mag.Rounds && Mag.SparesUsed<Mag.LongWaveSpares)
        {
            Mag.Rounds = Mag.Capacity;
            ++Mag.SparesUsed;
        }
        Gun->UpdateWeapon(Seconds, Target, Mag);
    }

    if (Mission.StationAt && bDefenseEnabled && Core.Health && Built.Num()==Budget)
    {
        auto& Ore = Mission.Ore;
        Ore.Workshop.Supply(Mission.Magazines[Built[0]],Mission.Magazines[Built[1]],Mission.Time);
        Ore.Workshop.Start(Ore.Smelter.Ingots);
    }

    Killed = 0;
    for (int32 I = 0; I < Launched; ++I)
    {
        if (!Runners[I].Actor->IsAlive()) ++Killed;
    }
    const int32 PreviousLead = Lead;
    ERampPhase Combat = Gate.Health ? ERampPhase::Approach : ERampPhase::Breach;
    for (int32 I = 0; I < Launched; ++I)
    {
        const FRampRunner& R = Runners[I];
        if (!R.Actor->IsAlive()) continue;
        Lead = I;
        const auto& Approach = GetPath(R.bDetour);
        if (R.Distance >= (Gate.Health ? GateDistance(Approach) : Approach.GetSplineLength()))
            Combat = Gate.Health ? ERampPhase::BiteGate : ERampPhase::BiteCore;
        break;
    }
    if (Pilot && Pilot->IsTracking())
    {
        if (!GetRemaining() && !bDrill) ShowBattlefield(*Pilot);
        else if (Lead != PreviousLead) Pilot->FocusOn(Runners[Lead].Actor);
    }
    Phase = Mission.Resolve(Combat, Core.Health > 0, GetRemaining() == 0, bDrill);
    if (!IsRunning())
    {
        if (Order.IsSet() && Order->IsRebuild()) CancelOrder();
        if (!bDrill) RecordResult(Pilot ? Pilot->GetHits() : 0);
    }
}

void ARampEncounter::RecordResult(int32 PilotHits)
{
    Draft = {};
    FRampResult& Wave = Result.Emplace();
    Wave.Mission = Mission;
    Wave.Outcome = Phase;
    Wave.CoreHealth = Core.Health;
    Wave.PilotHits = PilotHits;
    Wave.bDefenseEnabled = bDefenseEnabled;
    Wave.bWall = !Walls.IsEmpty();
    Wave.bDetour = UsesDetour();
    for (int32 Site : Built)
    {
        if (!Wave.Sites.IsEmpty()) Wave.Sites += TEXT("+");
        Wave.Sites.AppendChar(TCHAR('A' + Site));
        if (GetCheckpoint(2).InSight(Site)) ++Wave.GateCoverage;
    }
}

void ARampEncounter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (SaveNoticeTime>0.f && (SaveNoticeTime-=DeltaSeconds)<=0.f) SaveNotice.Reset();
    if (bOpenPlan && Phase == ERampPhase::Ready) OpenPlan();
    if (bWallMode) UpdatePreview();
    if (auto* Pilot = Cast<ANachtschichtPilot>(UGameplayStatics::GetPlayerPawn(this, 0)))
    {
        if (IsRouting())
        {
            if (Pilot->IsOverview()) UpdatePoleCursor();
            else Draft = {};
        }
        Pilot->UpdateControls(*this, DeltaSeconds);
    }
    AnimationTime += DeltaSeconds;
    UpdateImpact(DeltaSeconds);
    if (IsRunning() && !bDrill)
    {
        // Keep the order of bites and killing blows independent of render FPS.
        constexpr double Step = 1. / 120.;
        WaveRemainder += DeltaSeconds;
        while (WaveRemainder >= Step && IsRunning())
        {
            WaveRemainder -= Step;
            StepWave(Step);
        }
    }
    else if (IsRunning())
    {
        StepWave(DeltaSeconds);
    }
    else
    {
        if (Phase == ERampPhase::Ready) AdvanceOrder(DeltaSeconds);
        UpdatePoses(DeltaSeconds);
        for (int32 Site : Built) Turrets[Site]->UpdateWeapon(DeltaSeconds, nullptr, Mission.Magazines[Site]);
    }
    UpdateDrone(DeltaSeconds);
    UpdateStation();
}

void ARampEncounter::DeployStation()
{
    Outpost->Deploy(Mission.OutpostSite,Mission.KitOrigin);
    if (!Conveyor) Conveyor = GetWorld()->SpawnActor<AOreConveyor>(GetActorLocation(),GetActorRotation());
    const FVector Site = GetActorTransform().InverseTransformPosition(Outpost->Site(Mission.OutpostSite));
    Conveyor->Prepare(Mission.OutpostSite,Site);
}

void ARampEncounter::ActivateStation()
{
    Outpost->Activate();
    Conveyor->SetOnline(true);
    Mission.Ore.Belt.Travel = Conveyor->TravelTime();
}

void ARampEncounter::UpdateStation()
{
    FreightLine->Present(Mission.Gondola);
    if (Mission.StationAt)
    {
        if (Mission.Powered())
            Cable->UpdateFlow(Mission.Power,Mission.Time-Mission.StationAt-Mission.UnpoweredSeconds);
        Outpost->UpdateProduction(Mission.Ore,Mission.Powered());
        Conveyor->Present(Mission.Ore.Belt);
        Smelter->Present(Mission.Ore);
    }
    else if (Mission.BuildStartedAt) Outpost->Print(Mission.BuildProgress());
}
