#include "../RampEncounter.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "../AlienRunner.h"
#include "../NachtschichtPilot.h"
#include "Components/SplineComponent.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/AutomationTest.h"
#include "UnrealClient.h"

namespace
{
    class FWallTrial : public IAutomationLatentCommand
    {
    public:
        explicit FWallTrial(FAutomationTestBase& InTest) : Test(InTest) {}

        bool Update() override
        {
            UWorld* World = GEngine->GetCurrentPlayWorld();
            auto* PC = World ? World->GetFirstPlayerController() : nullptr;
            auto* Pilot = PC ? Cast<ANachtschichtPilot>(PC->GetPawn()) : nullptr;
            if (World && !Trial.IsValid())
                Trial = Cast<ARampEncounter>(UGameplayStatics::GetActorOfClass(World, ARampEncounter::StaticClass()));
            if (!Pilot || !Trial.IsValid() || !Trial->GetRunner())
            {
                Test.AddError(TEXT("Run on L_Rampe."));
                return true;
            }

            auto Press = [PC](const FKey& Key)
            {
                PC->InputKey(FInputKeyEventArgs::CreateSimulated(Key, IE_Pressed, 1.f));
                PC->InputKey(FInputKeyEventArgs::CreateSimulated(Key, IE_Released, 0.f));
            };
            auto Aim = [Pilot,PC](FVector Point)
            {
                if (!FParse::Param(FCommandLine::Get(),TEXT("RenderOffScreen")))
                {
                    Pilot->TestAimPoint = Point;
                    return;
                }
                FVector2D Pixel;
                if (PC->ProjectWorldLocationToScreen(Point,Pixel))
                    PC->SetMouseLocation(FMath::RoundToInt(Pixel.X), FMath::RoundToInt(Pixel.Y));
            };
            auto Capture = [](const TCHAR* Name)
            {
                if (FParse::Param(FCommandLine::Get(),TEXT("WallScreenshots")))
                    FScreenshotRequest::RequestScreenshot(Name,false,false);
            };
            auto Blocked = [&](ECollisionChannel Channel)
            {
                return World->LineTraceTestByChannel(FVector(-500,-2900,125),FVector(-500,-2500,125),Channel);
            };
            const auto& Ghost = Trial->GetPreview();
            const auto& Mission = Trial->GetMission();
            const auto Phase = Trial->GetPhase();
            const FVector Runner = Trial->GetRunner()->GetActorLocation();
            const float Now = World->GetTimeSeconds();
            auto Fail = [&](const TCHAR* Message)
            {
                Test.AddError(FString::Printf(TEXT("Wall step %d: %s, cell %s, valid %d, east %d, runner %s"),
                    Step,Message, Ghost.IsSet() ? *Ghost->Cell.ToString() : TEXT("none"), Trial->CanBuild(),
                    Trial->UsesDetour(),*Runner.ToString()));
                Pilot->TestAimPoint.Reset();
                return true;
            };
            if (Step && Now-Start > 67.f) return Fail(TEXT("timeout"));

            switch (Step)
            {
            case 0:
                Start = Now;
                if (!Trial->IsDrill()) Trial->ToggleDrill();
                for (int32 I=0; I<4; ++I) if (Trial->IsBuilt(I)) Trial->ToggleSite(I);
                Trial->ToggleSite(0);
                Trial->ToggleSite(2);
                if (Trial->IsDefenseEnabled()) Press(EKeys::T);
                Press(EKeys::M);
                break;
            case 1:
                if (Now-Start < 1.f) return false;
                if (!Trial->IsPlanningWall() || Trial->GetBuildGrid().IsEmpty()) return Fail(TEXT("no build grid"));
                Aim({700,-2400,0});
                break;
            case 2:
                if (!Ghost.IsSet() || Trial->CanBuild()) return Fail(TEXT("rock accepted"));
                Press(EKeys::LeftMouseButton);
                break;
            case 3:
                if (!Trial->GetWalls().IsEmpty() || Trial->GetOrder().IsSet()) return Fail(TEXT("invalid click built a wall"));
                Aim({-495,-2710,0});
                break;
            case 4:
                if (!Trial->CanBuild() || Ghost->Cell != FIntVector(-5,-27,0) || !Ghost->Crossings[0].Blocks())
                    return Fail(TEXT("expected east preview"));
                Test.TestTrue(TEXT("Preview leaves direct route open"), !Trial->UsesDetour() && !Blocked(ECC_Pawn));
                Test.TestTrue(TEXT("No ghost cover"), !Blocked(ECC_Visibility));
                Capture(TEXT("WallPreview"));
                break;
            case 5:
                Press(EKeys::LeftMouseButton);
                break;
            case 6:
                if (Trial->GetOrder().IsSet())
                {
                    if (Blocked(ECC_Visibility) || Blocked(ECC_Pawn) || Trial->UsesDetour() || Mission.Time > 0.)
                        return Fail(TEXT("construction changed route, collision or mission clock"));
                    const auto& Job = Trial->GetOrder().GetValue();
                    if (!bFlight && Job.Elapsed > .86) { Capture(TEXT("DroneFlight")); bFlight = true; }
                    if (!bPrint && Job.Progress() > .58f) { Capture(TEXT("DronePrint")); bPrint = true; }
                    return false;
                }
                if (!bFlight || !bPrint) return Fail(TEXT("missing construction stages"));
                if (!Trial->UsesDetour() || !Blocked(ECC_Visibility) || !Blocked(ECC_Pawn)) return Fail(TEXT("no solid wall"));
                {
                    const auto& East = Trial->GetPath(true);
                    for (int32 I=1; I<East.GetNumberOfSplinePoints()-2; ++I)
                    {
                        const FVector Height(0,0,145);
                        const FVector A = East.GetLocationAtSplinePoint(I-1,ESplineCoordinateSpace::World)+Height;
                        const FVector B = East.GetLocationAtSplinePoint(I,ESplineCoordinateSpace::World)+Height;
                        FHitResult Hit;
                        if (World->SweepSingleByChannel(Hit,A,B,FQuat::Identity,ECC_Pawn,FCollisionShape::MakeSphere(80)))
                        {
                            Test.AddError(FString::Printf(TEXT("Segment %d hit %s at %s"),I,*GetNameSafe(Hit.GetActor()),*Hit.ImpactPoint.ToString()));
                            return Fail(TEXT("obstacle on east approach"));
                        }
                    }
                }
                Test.TestTrue(TEXT("Coverage follows east path"), Trial->GetCoverage().ContainsByPredicate(
                    [](const FRampSample& S){ return S.Aim.X > 1400 && S.Aim.Y < -2300; }));
                Capture(TEXT("WallBuilt"));
                break;
            case 7:
                if (Phase == ERampPhase::Ready) { Press(EKeys::SpaceBar); return false; }
                if (Runner.X < 1400) return false;
                Capture(TEXT("WallDetour"));
                Press(EKeys::M);
                break;
            case 8:
                if (!Trial->UsesDetour() || Trial->IsPlanningWall()) return Fail(TEXT("combat allowed replanning"));
                if (Phase != ERampPhase::BiteGate) return false;
                EastTime = Mission.Time;
                Test.TestTrue(TEXT("Detour rejoins at gate"), FVector::Dist(Runner,FVector(0,1160,800)) < 2.);
                break;
            case 9:
                if (Phase != ERampPhase::Defeat) return false;
                Test.TestTrue(TEXT("Gate falls before core"), Mission.GateLostAt > EastTime && Mission.AtCore == 1);
                Press(EKeys::R);
                break;
            case 10:
                if (Phase != ERampPhase::Ready) return false;
                if (!Trial->UsesDetour() || !Blocked(ECC_Pawn)) return Fail(TEXT("restart lost wall"));
                Press(EKeys::M);
                break;
            case 11:
                Aim({-500,-2700,130});
                break;
            case 12:
                Press(EKeys::RightMouseButton);
                break;
            case 13:
                if (!Trial->GetWalls().IsEmpty() || Blocked(ECC_Pawn)) return Fail(TEXT("remove detour"));
                Press(EKeys::M);
                break;
            case 14:
                Aim({-900,-2600,0});
                Press(EKeys::Q);
                break;
            case 15:
                if (!Trial->CanBuild() || !Ghost->bAlong || Ghost->Crossings[0].Blocks()) return Fail(TEXT("side placement"));
                Press(EKeys::LeftMouseButton);
                break;
            case 16:
                if (Trial->GetOrder().IsSet()) return false;
                if (Trial->GetWalls().IsEmpty() || Trial->UsesDetour() || Blocked(ECC_Pawn)) return Fail(TEXT("direct route not restored"));
                Press(EKeys::M);
                break;
            case 17:
                Aim({-900,-2600,130});
                Press(EKeys::RightMouseButton);
                break;
            case 18:
                if (!Trial->GetWalls().IsEmpty() || Trial->IsPlanningWall()) return Fail(TEXT("remove wall"));
                Press(EKeys::SpaceBar);
                break;
            case 19:
                if (Phase != ERampPhase::BiteGate) return false;
                Test.TestTrue(TEXT("Predicted delay matches arrival"), Trial->GetDetourSeconds() > 0.f &&
                    FMath::Abs(EastTime-Mission.Time-Trial->GetDetourSeconds()) < .06);
                Test.AddInfo(FString::Printf(TEXT("Wall gate contact: direct %.2fs, east %.2fs, predicted +%.2fs"),
                    Mission.Time,EastTime,Trial->GetDetourSeconds()));
                Press(EKeys::R);
                break;
            case 20:
                Pilot->TestAimPoint.Reset();
                if (Phase != ERampPhase::Ready) return false;
                Trial->ToggleSite(0);
                Trial->ToggleSite(2);
                if (!Trial->IsDefenseEnabled()) Press(EKeys::T);
                Trial->ToggleDrill();
                return true;
            }
            ++Step;
            return false;
        }
    private:
        FAutomationTestBase& Test;
        TWeakObjectPtr<ARampEncounter> Trial;
        int32 Step = 0;
        float Start = 0.f;
        double EastTime = 0.;
        bool bFlight = false;
        bool bPrint = false;
    };
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FWallDetour, "Nachtschicht.Wall.Detour",
    EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FWallDetour::RunTest(const FString& Parameters)
{
    ADD_LATENT_AUTOMATION_COMMAND(FWallTrial(*this));
    return true;
}

namespace
{
    class FConstructionTrial : public IAutomationLatentCommand
    {
    public:
        explicit FConstructionTrial(FAutomationTestBase& InTest) : Test(InTest) {}

        bool Update() override
        {
            auto* World = GEngine->GetCurrentPlayWorld();
            auto* PC = World ? World->GetFirstPlayerController() : nullptr;
            auto* Pilot = PC ? Cast<ANachtschichtPilot>(PC->GetPawn()) : nullptr;
            if (World && !Trial.IsValid())
                Trial = Cast<ARampEncounter>(UGameplayStatics::GetActorOfClass(World, ARampEncounter::StaticClass()));
            if (!Pilot || !Trial.IsValid() || !Trial->GetRunner())
            {
                Test.AddError(TEXT("Run on L_Rampe."));
                return true;
            }
            auto Press = [PC](const FKey& Key)
            {
                PC->InputKey(FInputKeyEventArgs::CreateSimulated(Key, IE_Pressed, 1.f));
                PC->InputKey(FInputKeyEventArgs::CreateSimulated(Key, IE_Released, 0.f));
            };
            const auto& Job = Trial->GetOrder();
            const auto& M = Trial->GetMission();
            const auto& Runners = Trial->GetRunners();
            const float Now = World->GetTimeSeconds();
            auto Fail = [&](const TCHAR* Error)
            {
                Pilot->TestAimPoint.Reset();
                Test.AddError(FString::Printf(TEXT("Construction step %d at %.2f s: %s"),Step,M.Time,Error));
                return true;
            };
            if (Step && Now-Start > 42.f) return Fail(TEXT("timeout"));
            switch (Step)
            {
            case 0:
                Start = Now;
                if (Trial->IsDrill()) Trial->ToggleDrill();
                for (int32 I=0; I<4; ++I) if (Trial->IsBuilt(I)) Trial->ToggleSite(I);
                Trial->ToggleSite(0);
                Trial->ToggleSite(2);
                if (Trial->IsDefenseEnabled()) Press(EKeys::T);
                Pilot->TestAimPoint = FVector(-500,-2700,0);
                Press(EKeys::M);
                break;
            case 1:
            case 5:
            case 8:
                Press(EKeys::LeftMouseButton);
                break;
            case 2:
                if (!Job.IsSet()) return Fail(TEXT("missing reservation"));
                if (Job->Progress() < .25f) return false;
                Press(EKeys::M);
                break;
            case 3:
                if (!Trial->IsPlanningWall() || Trial->CanBuild()) return Fail(TEXT("duplicate allowed"));
                Press(EKeys::RightMouseButton);
                break;
            case 4:
            case 7:
                if (Job.IsSet() || !Trial->GetWalls().IsEmpty() || Trial->GetLaunched()) return Fail(TEXT("stale job"));
                Pilot->TestAimPoint = FVector(-500,-2700,0);
                Press(EKeys::M);
                break;
            case 6:
                if (!Job.IsSet()) return Fail(TEXT("reorder failed"));
                if (Job->Elapsed < 1.)
                {
                    Pilot->SetActorLocation(FVector(-500,-2700,160));
                    return false;
                }
                if (Job->Elapsed < 6.) return false;
                if (Trial->UsesDetour() || Job->bWaitingForRunner) return Fail(TEXT("pilot in foundation"));
                Press(EKeys::R);
                break;
            case 9:
                if (!Job.IsSet()) return Fail(TEXT("reset lost placement controls"));
                Pilot->TestAimPoint.Reset();
                Press(EKeys::SpaceBar);
                break;
            case 10:
                if (Job.IsSet() && Job->bWaitingForRunner) bWaited = true;
                if (M.Time < 6.) return false;
                if (Trial->UsesDetour() || !bWaited || M.Direct != 2 || M.East != 0)
                    return Fail(TEXT("closed early or admitted a third runner"));
                break;
            case 11:
                if (!Trial->UsesDetour()) return false;
                Closed = M.Time;
                if (Runners[1].Actor->GetActorLocation().Y < -2460 || M.Direct != 2)
                    return Fail(TEXT("wall closed on a runner"));
                break;
            case 12:
                if (M.Time < 10.) return false;
                if (Runners[0].bDetour || Runners[1].bDetour || !Runners[2].bDetour || M.East < 1 ||
                    Runners[2].Actor->GetActorLocation().X < 0.)
                    return Fail(TEXT("wrong paths after completion"));
                if (FParse::Param(FCommandLine::Get(),TEXT("WallScreenshots")))
                    FScreenshotRequest::RequestScreenshot(TEXT("DroneSplit"),false,false);
                break;
            case 13:
                if (!Trial->GetResult().IsSet()) return false;
                Test.TestTrue(TEXT("Direct lead breaks gate on schedule"), M.GateBreaker == 1 &&
                    FMath::Abs(M.GateLostAt-16.86) < .06 && M.AtCore == 1);
                Test.TestTrue(TEXT("Result counts actual departures"), Trial->GetResult()->Mission.Direct == 2 &&
                    M.East == Trial->GetLaunched()-2 && M.East > 1);
                Test.AddInfo(FString::Printf(TEXT("Construction: closed %.2fs, direct %d, east %d, breach %.2fs"),
                    Closed,M.Direct,M.East,M.GateLostAt));
                Press(EKeys::R);
                break;
            case 14:
                if (!Trial->UsesDetour() || M.Direct || M.East || Job.IsSet()) return Fail(TEXT("reset after completion"));
                Pilot->TestAimPoint = FVector(-500,-2700,130);
                Press(EKeys::M);
                break;
            case 15:
                Press(EKeys::RightMouseButton);
                break;
            case 16:
                Pilot->TestAimPoint.Reset();
                Trial->ToggleSite(0);
                Trial->ToggleSite(2);
                if (!Trial->IsDefenseEnabled()) Press(EKeys::T);
                return true;
            }
            ++Step;
            return false;
        }

    private:
        FAutomationTestBase& Test;
        TWeakObjectPtr<ARampEncounter> Trial;
        int32 Step = 0;
        float Start = 0.f;
        bool bWaited = false;
        double Closed = 0.;
    };
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FWallConstruction, "Nachtschicht.Wall.Construction",
    EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FWallConstruction::RunTest(const FString& Parameters)
{
    ADD_LATENT_AUTOMATION_COMMAND(FConstructionTrial(*this));
    return true;
}

#endif
