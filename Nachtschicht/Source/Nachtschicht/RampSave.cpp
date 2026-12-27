#include "RampCheckpoint.h"

#include "AlienRunner.h"
#include "Autocannon.h"
#include "BaseSmelter.h"
#include "ConstructionDrone.h"
#include "NachtschichtPilot.h"
#include "OreOutpost.h"
#include "OutpostCable.h"
#include "Components/SplineComponent.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"

void ARampEncounter::NotifySave(const FString& Text)
{
    SaveNotice = Text;
    SaveNoticeTime = 3.f;
}

void ARampEncounter::QuickSave()
{
    auto* Pilot = Cast<ANachtschichtPilot>(UGameplayStatics::GetPlayerPawn(this,0));
    if (!Pilot || !IsRunning() || bDrill)
    {
        NotifySave(TEXT("Speichern während einer laufenden Welle möglich"));
        return;
    }
    FRampCheckpoint Save;
    CaptureCheckpoint(Save,*Pilot);
    if (!Save.Write())
    {
        NotifySave(TEXT("Speichern fehlgeschlagen"));
        return;
    }
    bHasCheckpoint = true;
    NotifySave(FString::Printf(TEXT("Welle gespeichert   ·   %.1f s"),Mission.Time).Replace(TEXT("."),TEXT(",")));
}

void ARampEncounter::QuickLoad()
{
    auto* Pilot = Cast<ANachtschichtPilot>(UGameplayStatics::GetPlayerPawn(this,0));
    FRampCheckpoint Save;
    if (!Pilot || !Save.Read() || Save.WaveSize!=(Save.Mission.bLongWave ? FRampMission::LongCount : WaveSize) || Save.Core>Core.MaxHealth || Save.Gate>Gate.MaxHealth)
    {
        NotifySave(TEXT("Kein gültiger Spielstand gefunden"));
        return;
    }
    for (int32 I=0; I<Save.Enemies.Num(); ++I)
    {
        const auto& E = Save.Enemies[I];
        if (E.Health>(I==0 && Save.bBreaker ? 200 : WaveHealth) ||
            E.Distance>GetPath(E.bEast).GetSplineLength()+1.f)
        {
            NotifySave(TEXT("Spielstand passt nicht zur Rampe"));
            return;
        }
    }
    RestoreCheckpoint(Save,*Pilot);
    bHasCheckpoint = true;
    NotifySave(FString::Printf(TEXT("Welle geladen   ·   %.1f s"),Mission.Time).Replace(TEXT("."),TEXT(",")));
}

void ARampEncounter::CaptureCheckpoint(FRampCheckpoint& Save, const ANachtschichtPilot& Pilot) const
{
    Save.Mission = Mission;
    Save.Phase = Phase;
    Save.Remainder = WaveRemainder;
    Save.NextLaunch = NextLaunch;
    Save.Animation = AnimationTime;
    Save.Gate = Gate.Health;
    Save.Core = Core.Health;
    Save.Lead = Lead;
    Save.WaveSize = Total();
    Save.bDefense = bDefenseEnabled;
    Save.bBreaker = bBreaker;
    Save.bRebuild = bAutoRebuild;
    for (int32 I=0; I<Budget; ++I)
    {
        Save.Sites[I] = Built[I];
        Turrets[Built[I]]->CaptureGun(Save.Guns[I]);
    }
    Pilot.CapturePilot(Save.Pilot);
    for (int32 I=0; I<Launched; ++I)
    {
        const auto& R = Runners[I];
        Save.Enemies.Add({R.Actor->GetHealth(),R.Distance,R.BiteClock,R.WalkBlend,R.ImpactAge,R.DeadTime,R.bDetour});
    }
    for (const auto& Wall : Walls) Save.Walls.Add({Wall.Plan,Wall.Target.Health});
    Save.Order = Order;
    if (!Order.IsSet() && Drone && !Drone->IsHidden())
    {
        Save.ReturnTime = Drone->GetReturnTime();
        const auto Local = Drone->GetActorTransform().GetRelativeTransform(GetActorTransform());
        const auto P = Local.GetLocation();
        Save.ReturnFrom.Cell = {FMath::RoundToInt(P.X/100.),FMath::RoundToInt(P.Y/100.),0};
        Save.ReturnFrom.bAlong = FMath::Abs(Local.Rotator().Yaw)>45.;
    }
}

void ARampEncounter::RestoreCheckpoint(const FRampCheckpoint& Save, ANachtschichtPilot& Pilot)
{
    // Rebuild geometry before running any visibility or path queries.
    CloseWallMode();
    CancelOrder();
    if (Result.IsSet()) PreviousResult = MoveTemp(Result);
    Result.Reset();
    bOpenPlan = false;
    bDrill = false;
    bDefenseEnabled = Save.bDefense;
    bBreaker = Save.bBreaker;
    bAutoRebuild = Save.bRebuild;
    if (Runners[0].Actor->IsBreaker()!=bBreaker) Swap(Runners[0].Actor,Spare);
    Spare->SetActorHiddenInGame(true);
    for (auto& Wall : Walls)
        for (AActor* Section : Wall.Target.Sections) Section->Destroy();
    Walls.Reset();
    for (const auto& Saved : Save.Walls)
    {
        auto Plan = Saved.Plan;
        ComputeCrossings(Plan);
        if (AddWall(Plan)) Walls.Last().Target.ApplyHit(Walls.Last().Target.MaxHealth-Saved.Health);
    }
    if (!Drone && (Save.Order.IsSet() || !Walls.IsEmpty() || Save.ReturnTime>=0.))
        Drone = GetWorld()->SpawnActor<AConstructionDrone>();
    if (Save.Order.IsSet())
    {
        Order = Save.Order;
        ComputeCrossings(Order->Plan);
        Drone->Dispatch(GetActorTransform(),Order->Plan);
        Drone->Build(*Order);
    }
    else if (Save.ReturnTime>=0.)
    {
        Drone->Dispatch(GetActorTransform(),Save.ReturnFrom);
        Drone->Finish();
        Drone->Return(Save.ReturnTime);
    }
    Gate.Restore();
    Core.Restore();
    Gate.ApplyHit(Gate.MaxHealth-Save.Gate);
    Core.ApplyHit(Core.MaxHealth-Save.Core);
    ClearImpact();
    Built.Reset();
    for (int32 Site : Save.Sites) Built.Add(Site);
    PrepareWave();
    Mission = Save.Mission;
    Phase = Save.Phase;
    WaveRemainder = Save.Remainder;
    NextLaunch = Save.NextLaunch;
    AnimationTime = Save.Animation;
    Lead = Save.Lead;
    Launched = Save.Enemies.Num();
    for (int32 I=0; I<Launched; ++I)
    {
        const auto& E = Save.Enemies[I];
        auto& R = Runners[I];
        R.Actor->ResumeHealth(E.Health,E.Dead);
        R.Actor->SetActorHiddenInGame(!E.Health && E.Dead>2.f);
        R.Distance = E.Distance;
        R.BiteClock = E.Bite;
        R.WalkBlend = E.Walk;
        R.ImpactAge = E.Impact;
        R.DeadTime = E.Dead;
        R.bDetour = E.bEast;
        if (!E.Health) ++Killed;
    }
    UpdatePoses(0.f);

    Outpost->ResetSite(Mission.bOutpost);
    Smelter->ResetPlant(Mission.bOutpost);
    if (Mission.BuildStartedAt) DeployStation();
    if (Mission.StationAt) ActivateStation();
    if (Mission.Power.Installed())
    {
        if (!Cable) Cable = GetWorld()->SpawnActor<AOutpostCable>(GetActorLocation(),GetActorRotation());
        Cable->Install(Mission.Power);
        Cable->SetLive(Mission.Powered());
    }
    UpdateStation();
    RefreshPlan();
    for (int32 I=0; I<Budget; ++I) Turrets[Built[I]]->RestoreGun(Save.Guns[I]);

    if (Save.Pilot.bOverview) ShowBattlefield(Pilot);
    else Pilot.FocusOn(Save.Pilot.bTracking ? Runners[Lead].Actor.Get() : nullptr);
    Pilot.RestorePilot(Save.Pilot);
    Pilot.CarryKit(Mission.bOutpost && !Mission.BuildStartedAt);
    Pilot.CarryOre(Mission.Ore.Carried);
}
