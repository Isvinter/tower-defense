#include "RampEncounter.h"

#include "AlienRunner.h"
#include "ConstructionDrone.h"
#include "NachtschichtPilot.h"
#include "ValleyWall.h"
#include "Components/SplineComponent.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"

namespace
{
    // One forward and one reverse intersection give the bite point and the
    // clearance for a late build, even across a bend in a linear spline.
    FWallCrossing Crossing(const USplineComponent& Path, const FWallPlan& Plan)
    {
        const FVector Margin = Plan.Extent() + FVector(120,120,0);
        const FBox Bounds(Plan.Center()-Margin, Plan.Center()+Margin);
        const FBox Armour(Plan.Center()-Plan.Extent(), Plan.Center()+Plan.Extent());
        FWallCrossing Result;
        for (int32 I=1; I<Path.GetNumberOfSplinePoints(); ++I)
        {
            const FVector A = Path.GetLocationAtSplinePoint(I-1, ESplineCoordinateSpace::Local);
            const FVector B = Path.GetLocationAtSplinePoint(I, ESplineCoordinateSpace::Local);
            const float Length = FVector::Distance(A,B);
            FVector Hit, Normal;
            float Time;
            if (!Result.Blocks() && FMath::LineExtentBoxIntersection(Bounds,A,B,FVector::ZeroVector,Hit,Normal,Time))
            {
                Result.Stop = FMath::Max(0.f, Path.GetDistanceAlongSplineAtSplinePoint(I-1) + Time*Length - 80.f);
                Result.Impact = Armour.GetClosestPointTo(Hit + FVector(0,0,120));
            }
            if (FMath::LineExtentBoxIntersection(Bounds,B,A,FVector::ZeroVector,Hit,Normal,Time))
                Result.Exit = Path.GetDistanceAlongSplineAtSplinePoint(I) - Time*Length + 80.f;
        }
        return Result;
    }
}

FWallRoute ARampEncounter::PredictRoute(const FWallPlan* Extra) const
{
    // In a mixed wave the display predicts the runners. The breaker gets its own marker.
    const bool bSoloBreaker = bBreaker && bDrill;
    auto Evaluate = [&](bool bEast)
    {
        FWallRoute Choice;
        Choice.bEast = bEast;
        float FirstStop = TNumericLimits<float>::Max();
        auto Include = [&](const FWallPlan& Plan, int32 Index, int32 Health)
        {
            const auto& Hit = Plan.Crossings[bEast];
            if (!Health || !Hit.Blocks()) return;
            Choice.BiteSeconds += FMath::DivideAndRoundUp(Health, bSoloBreaker ? RamDamage : BiteDamage) * BiteInterval;
            if (Hit.Stop >= FirstStop) return;
            FirstStop = Hit.Stop;
            Choice.First = Index;
            Choice.Impact = Hit.Impact;
        };
        for (int32 I=0; I<Walls.Num(); ++I) Include(Walls[I].Plan,I,Walls[I].Target.Health);
        if (Extra) Include(*Extra,Walls.Num(),FRampTarget().MaxHealth);
        return Choice;
    };
    const auto Direct = Evaluate(false);
    if (bSoloBreaker || !Direct.Blocked()) return Direct;
    const auto East = Evaluate(true);
    if (!East.Blocked() || East.BiteSeconds + GetDetourSeconds() < Direct.BiteSeconds) return East;
    return Direct;
}

int32 ARampEncounter::NextWall(const FRampRunner& Runner) const
{
    int32 First = INDEX_NONE;
    float Stop = TNumericLimits<float>::Max();
    for (int32 I=0; I<Walls.Num(); ++I)
    {
        const auto& Hit = Walls[I].Plan.Crossings[Runner.bDetour];
        if (!Walls[I].Target.Health || !Hit.Blocks() || Hit.Stop < Runner.Distance || Hit.Stop >= Stop) continue;
        Stop = Hit.Stop;
        First = I;
    }
    return First;
}

int32 ARampEncounter::GetAttackedWall() const
{
    for (int32 I=0; I<Launched; ++I)
    {
        const auto& Runner = Runners[I];
        if (!Runner.Actor->IsAlive()) continue;
        const int32 Index = NextWall(Runner);
        if (Index != INDEX_NONE && Runner.Distance >= Walls[Index].Plan.Crossings[Runner.bDetour].Stop)
            return Index;
    }
    return INDEX_NONE;
}

int32 ARampEncounter::BreakerTarget() const
{
    if (!bBreaker || Runners.IsEmpty() || !Runners[0].Actor->IsAlive()) return INDEX_NONE;
    return NextWall(Runners[0]);
}

const USplineComponent& ARampEncounter::GetPath(bool bDetour) const
{
    return bDetour ? *Bypass : *Route;
}

float ARampEncounter::GetDetourSeconds() const
{
    return (Bypass->GetSplineLength()-Route->GetSplineLength()) / Speed;
}

bool ARampEncounter::FreeCell(const FWallPlan& Plan, bool bRebuild) const
{
    const FVector P = Plan.Center(), E = Plan.Extent();
    // The full footprint must fit on the flat valley floor, away from C and the spawn.
    if (Plan.Cell.Z != 0 || P.X-E.X < -1250 || P.X+E.X > 1850 ||
        P.Y-E.Y < -3450 || P.Y+E.Y > -1850 || (P.X-E.X < -750 && P.Y+E.Y > -1950)) return false;
    if (!bRebuild && Walls.Num() >= WallBudget) return false;
    FCollisionQueryParams Query(SCENE_QUERY_STAT(ValleyWall), false);
    const FTransform T = GetActorTransform();
    // Inset the query by 1 cm so flush neighbours fit. Clear the painted floor by 4 cm.
    return !GetWorld()->OverlapBlockingTestByChannel(T.TransformPosition(P+FVector(0,0,4)),
        T.GetRotation(), ECC_Pawn, FCollisionShape::MakeBox(E-FVector(1,1,4)), Query);
}

void ARampEncounter::RebuildGrid()
{
    Grid.Reset();
    for (int32 X = -12; X <= 18; ++X)
    {
        for (int32 Y = -34; Y <= -19; ++Y)
        {
            const FWallPlan Plan{FIntVector(X,Y,0), bAlong};
            if (FreeCell(Plan)) Grid.Add(GetActorTransform().TransformPosition(FVector(X*100,Y*100,8)));
        }
    }
}

void ARampEncounter::ToggleWallMode()
{
    if (Phase != ERampPhase::Ready) return;
    if (bWallMode) { CloseWallMode(); return; }
    OpenPlan();
    PlanHint.Reset();
    bWallMode = true;
    if (Order.IsSet()) return;
    bAlong = false;
    RebuildGrid();
    UpdatePreview();
}

void ARampEncounter::CloseWallMode()
{
    bWallMode = bValidCell = false;
    HoveredWall = INDEX_NONE;
    Preview.Reset();
    Grid.Reset();
}

void ARampEncounter::RotateWall()
{
    if (!bWallMode || Order.IsSet()) return;
    bAlong = !bAlong;
    RebuildGrid();
    UpdatePreview();
}

void ARampEncounter::UpdatePreview()
{
    HoveredWall = INDEX_NONE;
    Preview.Reset();
    bValidCell = false;
    auto* PC = GetWorld()->GetFirstPlayerController();
    auto* Pilot = PC ? Cast<ANachtschichtPilot>(PC->GetPawn()) : nullptr;
    if (!Pilot || !Pilot->IsOverview()) { CloseWallMode(); return; }
    if (Order.IsSet()) return;

    FVector Origin, Ray;
#if WITH_DEV_AUTOMATION_TESTS
    if (Pilot->TestAimPoint.IsSet())
    {
        Origin = Pilot->TestAimPoint.GetValue() + FVector(0,0,1000);
        Ray = FVector::DownVector;
    }
    else
#endif
    if (!PC->DeprojectMousePositionToWorld(Origin,Ray)) return;

    // Pick the visible armour for removal, but always snap new plans to the floor.
    FHitResult Pick;
    if (GetWorld()->LineTraceSingleByChannel(Pick,Origin,Origin+Ray*100000.,ECC_Visibility))
        HoveredWall = Walls.IndexOfByPredicate([&](const FWallSegment& Wall)
        {
            return Wall.Target.Sections.Contains(Pick.GetActor());
        });
    if (Ray.Z >= -UE_SMALL_NUMBER) return;
    const FVector Hit = Origin + Ray*((GetActorLocation().Z-Origin.Z)/Ray.Z);
    const FVector Local = GetActorTransform().InverseTransformPosition(Hit);
    if (Local.X < -1400 || Local.X > 2000 || Local.Y < -3600 || Local.Y > -1700) return;
    FWallPlan& Plan = Preview.Emplace();
    Plan.Cell = FIntVector(FMath::RoundToInt(Local.X/100.), FMath::RoundToInt(Local.Y/100.), 0);
    Plan.bAlong = bAlong;
    ComputeCrossings(Plan);
    bValidCell = FreeCell(Plan);
}

void ARampEncounter::ComputeCrossings(FWallPlan& Plan) const
{
    Plan.Crossings[0] = Crossing(*Route,Plan);
    Plan.Crossings[1] = Crossing(*Bypass,Plan);
}

void ARampEncounter::PlaceWall()
{
    if (!bWallMode || Phase != ERampPhase::Ready) return;
    UpdatePreview();
    if (!CanBuild()) return;
    if (!Drone) Drone = GetWorld()->SpawnActor<AConstructionDrone>();
    if (!Drone) return;
    FWallOrder& Job = Order.Emplace();
    Job.Plan = Preview.GetValue();
    Drone->Dispatch(GetActorTransform(), Job.Plan);
    CloseWallMode();
}

void ARampEncounter::RemoveWall()
{
    if (!bWallMode || Phase != ERampPhase::Ready) return;
    if (Order.IsSet()) CancelOrder();
    else
    {
        UpdatePreview();
        if (!Walls.IsValidIndex(HoveredWall)) return;
        for (AActor* Section : Walls[HoveredWall].Target.Sections) Section->Destroy();
        Walls.RemoveAt(HoveredWall);
        RefreshCoverage();
    }
    CloseWallMode();
}

void ARampEncounter::CancelOrder()
{
    Order.Reset();
    if (Drone) Drone->SetActorHiddenInGame(true);
}

bool ARampEncounter::ClearForRebuild(const FWallPlan& Plan) const
{
    // Let every enemy committed to this crossing pass before welding it shut.
    for (int32 I=0; I<Launched; ++I)
    {
        const auto& R = Runners[I];
        const auto& Crossing = Plan.Crossings[R.bDetour];
        if (R.Actor->IsAlive() && Crossing.Blocks() && R.Distance <= Crossing.Exit) return false;
    }
    return FreeCell(Plan,true);
}

void ARampEncounter::DispatchRebuild()
{
    if (!Drone || !Drone->IsHidden()) return;
    for (int32 I=0; I<Walls.Num(); ++I)
    {
        const auto& Wall = Walls[I];
        if (Wall.Target.Health || !ClearForRebuild(Wall.Plan)) continue;
        auto& Job = Order.Emplace();
        Job.Plan = Wall.Plan;
        Job.RebuildIndex = I;
        Drone->Dispatch(GetActorTransform(),Job.Plan);
        return;
    }
}

void ARampEncounter::AdvanceOrder(float Seconds)
{
    if (!Order.IsSet()) return;
    FWallOrder& Job = Order.GetValue();
    if (Job.IsRebuild())
    {
        // A repair must never hold back the next spawn. Pause the drone instead.
        Job.bPaused = !ClearForRebuild(Job.Plan);
        if (Job.bPaused) return;
        Job.Elapsed += Seconds;
        if (Job.Elapsed < FWallOrder::Travel + FWallOrder::Print) return;
        Walls[Job.RebuildIndex].Target.Restore();
        ++Mission.Rebuilt;
        Drone->Finish();
        Order.Reset();
        RefreshCoverage();
        return;
    }
    Job.Elapsed += Seconds;
    if (Job.Elapsed < FWallOrder::Travel + FWallOrder::Print) return;

    Job.bWaitingForRunner = false;
    if (!FreeCell(Job.Plan)) return;
    for (int32 I = 0; I < Launched; ++I)
    {
        const auto& R = Runners[I];
        const auto& Hit = Job.Plan.Crossings[R.bDetour];
        if (R.Actor->IsAlive() && Hit.Blocks() && R.Distance <= Hit.Exit)
        {
            Job.bWaitingForRunner = true;
            return;
        }
    }

    if (!AddWall(Job.Plan)) return;
    Drone->Finish();
    Order.Reset();
    CloseWallMode();
    RefreshCoverage();
}

bool ARampEncounter::AddWall(const FWallPlan& Plan)
{
    const FTransform Local(FRotator(0,Plan.bAlong ? 90 : 0,0),Plan.Center());
    auto* Body = GetWorld()->SpawnActor<AValleyWall>(AValleyWall::StaticClass(),Local * GetActorTransform());
    if (!Body) return false;
    auto& Wall = Walls.AddDefaulted_GetRef();
    Wall.Plan = Plan;
    Wall.Target.Sections.Add(Body);
    Wall.Target.Restore();
    return true;
}

void ARampEncounter::UpdateDrone(float Seconds)
{
    if (!Drone || Drone->IsHidden()) return;
    if (Order.IsSet()) Drone->Build(Order.GetValue());
    else Drone->Return(Seconds);
}
