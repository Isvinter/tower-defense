#pragma once

#if WITH_DEV_AUTOMATION_TESTS

#include "../AlienRunner.h"
#include "../RampEncounter.h"
#include "Components/SplineComponent.h"
#include "DynamicRHI.h"
#include "Engine/World.h"
#include "RenderTimer.h"

// Optional load on the real breaker test. These extra actors animate and react to
// the breach, but cannot take hits or change the deterministic combat outcome.
class FBreachLoad
{
public:
    ~FBreachLoad() { Stop(); }

    void Start(ARampEncounter& Encounter)
    {
        int32 Count = 0;
        if (!FParse::Value(FCommandLine::Get(),TEXT("BreachLoad="),Count)) return;
        Count = FMath::Clamp(Count,0,300);
        Trial = &Encounter;
        Columns = Count > 100 ? 14 : 8;
        Pitch = 600.f/Columns;
        for (int32 I=0; I<Count; ++I)
        {
            auto* Actor = Encounter.GetWorld()->SpawnActor<AAlienRunner>();
            Actor->SetActorScale3D(FVector(Pitch/450.f));
            Actor->Restore();
            Actors.Add(Actor);
        }
        TickHandle = FWorldDelegates::OnWorldPostActorTick.AddRaw(this,&FBreachLoad::Tick);
    }

    void Stop()
    {
        if (!TickHandle.IsValid()) return;
        FWorldDelegates::OnWorldPostActorTick.Remove(TickHandle);
        TickHandle.Reset();
        for (auto Actor : Actors) if (Actor.IsValid()) Actor->Destroy();
        Actors.Reset();
    }

    bool IsActive() const { return TickHandle.IsValid(); }

private:
    void Tick(UWorld* World, ELevelTick, float)
    {
        if (!Trial.IsValid() || World != Trial->GetWorld()) return;
        const double Time = Trial->GetMission().Time;
        if (Time > 8.5 || Trial->GetWalls().IsEmpty()) return;
        const double Now = FPlatformTime::Seconds();
        const auto& Path = Trial->GetPath(false);
        const auto& Wall = Trial->GetWalls()[0];
        const bool bBreach = !Wall.Target.Health && !BreachAt;
        if (bBreach) BreachAt = Time;

        // A compact formation waits behind the ram, then streams through the gap.
        // Scale the meshes to fit the narrow test valley. No collision/target scans.
        const float Travel = BreachAt ? (Time-BreachAt)*415.f : 0.f;
        const float Front = Wall.Plan.Crossings[0].Stop - 190.f + Travel;
        for (int32 I=0; I<Actors.Num(); ++I)
        {
            const float X = ((I%Columns) - (Columns-1)*.5f)*Pitch;
            const float D = FMath::Max(0.f,Front - (I/Columns)*Pitch);
            Actors[I]->Pose(Path,D,Time,0,0,BreachAt ? 1.f : 0.f,X);
        }
        if (Time >= 2. && LastFrame)
        {
            const double Frame = 1000.*(Now-LastFrame);
            Frames.Add(Frame);
            if (Frame <= 1000./60.) ++WithinBudget;
            if (BreachAt && Time-BreachAt <= .25) WorstBreach = FMath::Max(WorstBreach,Frame);
            Game.Add(FPlatformTime::ToMilliseconds(GGameThreadTime));
            Render.Add(FPlatformTime::ToMilliseconds(GRenderThreadTime));
            GPU.Add(FPlatformTime::ToMilliseconds(RHIGetGPUFrameCycles()));
            Poses.Add(1000.*(FPlatformTime::Seconds()-Now));
        }
        LastFrame = Now;
    }

public:
    void Report(FAutomationTestBase& Test)
    {
        if (!IsActive()) return;
        if (!BreachAt || Frames.IsEmpty())
        {
            Test.AddError(TEXT("Missing breach timing samples"));
            return;
        }
        auto P95 = [](TArray<double>& Times)
        {
            Times.Sort();
            return Times[FMath::CeilToInt(.95*Times.Num())-1];
        };
        Test.AddInfo(FString::Printf(TEXT("BreachLoad actors=%d frames=%d <=16.67ms=%.1f%% p95ms frame=%.3f game=%.3f render=%.3f gpu=%.3f poses=%.3f breachMax=%.3f"),
            Actors.Num(),Frames.Num(),100.*WithinBudget/Frames.Num(),P95(Frames),P95(Game),P95(Render),P95(GPU),P95(Poses),WorstBreach));

        // Independent microbenchmark. Run outside the frame-time sample window.
        for (int32 Count : {100,300,1000,3000})
        {
            int32 Direct = 0;
            TArray<double> Times;
            for (int32 Pass=0; Pass<50; ++Pass)
            {
                const double StartTime = FPlatformTime::Seconds();
                for (int32 I=0; I<Count; ++I)
                    Direct += !Trial->PredictRoute().bEast;
                Times.Add(1000.*(FPlatformTime::Seconds()-StartTime));
            }
            Test.TestEqual(TEXT("All route queries see the breach"),Direct,Count*50);
            Test.AddInfo(FString::Printf(TEXT("BreachLoad route queries=%d p95ms=%.4f"),Count,P95(Times)));
        }
        Stop();
    }

private:
    FDelegateHandle TickHandle;
    TWeakObjectPtr<ARampEncounter> Trial;
    TArray<TWeakObjectPtr<AAlienRunner>> Actors;
    TArray<double> Frames,Game,Render,GPU,Poses;
    double BreachAt = 0., LastFrame = 0., WorstBreach = 0.;
    int32 Columns = 0, WithinBudget = 0;
    float Pitch = 0.f;
};

#endif
