#include "../RampEncounter.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "../AlienRunner.h"
#include "../Autocannon.h"
#include "../NachtschichtPilot.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/AutomationTest.h"
#include "UnrealClient.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FMissionRules, "Nachtschicht.Wave.Rules",
    EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FMissionRules::RunTest(const FString& Parameters)
{
    using Phase = ERampPhase;
    FRampMission M;
    M.Advance(2.9, true);
    M.Advance(.1, false);
    TestEqual(TEXT("Leaving cancels progress"), M.Scan, 0.);
    TestEqual(TEXT("Interrupted sample has no timestamp"), M.SampleAt, 0.);
    M.Advance(54., false);
    TestTrue(TEXT("Early clear keeps scanner active"), M.Resolve(Phase::Approach, true, true, false) == Phase::AwaitSample);
    auto Late = M;
    Late.Advance(.01, false);
    Late.Advance(3., true);
    TestTrue(TEXT("Cannot finish after deadline"), !Late.HasSample() &&
        Late.Resolve(Phase::Approach, true, true, false) == Phase::TimedOut);
    M.Advance(3., true);
    TestTrue(TEXT("Last instant counts"), M.Resolve(Phase::Approach, true, true, false) == Phase::Victory);
    TestTrue(TEXT("Core loss takes priority"), M.Resolve(Phase::Approach, false, true, false) == Phase::Defeat);
    M.Advance(10., false);
    TestEqual(TEXT("Timestamp frozen at deadline"), M.SampleAt, 60.);
    TestTrue(TEXT("Combat continues with sample"), M.Resolve(Phase::Breach, true, false, false) == Phase::Breach);
    return true;
}

namespace
{
    class FWaveRun : public IAutomationLatentCommand
    {
    public:
        explicit FWaveRun(FAutomationTestBase& InTest, bool bFortified = false)
            : Test(InTest), bWall(bFortified) {}

        bool Update() override
        {
            UWorld* World = GEngine->GetCurrentPlayWorld();
            auto* PC = World ? World->GetFirstPlayerController() : nullptr;
            auto* Pilot = PC ? Cast<ANachtschichtPilot>(PC->GetPawn()) : nullptr;
            if (World && !Trial.IsValid())
                Trial = Cast<ARampEncounter>(UGameplayStatics::GetActorOfClass(World, ARampEncounter::StaticClass()));
            if (!Pilot || !Trial.IsValid() || !Trial->GetRunner())
            {
                Test.AddError(TEXT("Run in a fresh game on L_Rampe."));
                return true;
            }
            const int32 Pairs[][2] = { {0,1},{0,2},{0,3},{1,2},{1,3},{2,3} };
            const int32 A = Pairs[Pair][0], B = Pairs[Pair][1];
            auto Key = [PC](const FKey& Button, bool bDown)
            {
                PC->InputKey(FInputKeyEventArgs::CreateSimulated(Button, bDown ? IE_Pressed : IE_Released, bDown ? 1.f : 0.f));
            };
            auto Press = [&](FKey Button) { Key(Button, true); Key(Button, false); };
            const auto& Mission = Trial->GetMission();
            // Same walk, wave and towers as Wave.Pairs, with one wall across the valley.
            if (bWall && Pair == 0 && Setup < 3)
            {
                if (Setup == 0)
                {
                    Pilot->TestAimPoint = FVector(-500,-2700,0);
                    Press(EKeys::M);
                }
                else if (Setup == 1)
                {
                    Start = World->GetTimeSeconds();
                    Press(EKeys::LeftMouseButton);
                }
                else
                {
                    Pilot->TestAimPoint.Reset();
                    if (Trial->GetOrder().IsSet() && World->GetTimeSeconds()-Start < 10.f) return false;
                    if (!Trial->UsesDetour()) { Test.AddError(TEXT("Wall failed to divert wave")); return true; }
                }
                ++Setup;
                return false;
            }
            if (Step == 9)
            {
                Press(EKeys::RightMouseButton);
                Step = 10;
                return false;
            }
            if (Step == 10)
            {
                Pilot->TestAimPoint.Reset();
                Test.TestTrue(TEXT("Restored valley"), Trial->GetWalls().IsEmpty());
                return true;
            }
            if (Step == 0)
            {
                if (Trial->IsDrill()) Trial->ToggleDrill();
                Test.TestTrue(TEXT("Clean plan"), Trial->GetPhase() == ERampPhase::Ready &&
                    Trial->GetLaunched() == 0 && Mission.Time == 0. && Mission.Scan == 0. &&
                    Trial->GetCore().Health == 100 && Trial->GetGate().Health == 80 && !Trial->GetResult().IsSet()
                    && !Mission.SampleAt && !Mission.AtCore && !Mission.GateBreaker);
                for (int32 I = 0; I < 4; ++I) if (Trial->IsBuilt(I)) Trial->ToggleSite(I);
                Trial->ToggleSite(A);
                Trial->ToggleSite(B);
                if (!Trial->IsDefenseEnabled()) Press(EKeys::T);
                Press(EKeys::SpaceBar);
                Start = World->GetTimeSeconds();
                Step = 1;
                return false;
            }
            if (World->GetTimeSeconds() - Start > 90.f)
            {
                for (FKey Button : {EKeys::S, EKeys::W, EKeys::D}) Key(Button, false);
                Test.AddError(TEXT("Wave stalled"));
                return true;
            }
            if (Step == 1)
            {
                Test.TestTrue(TEXT("First runner starts immediately"), Trial->GetLaunched() == 1);
                Step = 2;
            }
            if (Trial->IsRunning())
            {
                // Follow the same two walkway legs as Intervention.Rescue for every pair.
                const FVector P = Pilot->GetActorLocation();
                if (Step == 2 && Mission.Time >= .5)
                {
                    Key(EKeys::S, true);
                    Key(EKeys::D, true);
                    Step = 3;
                }
                else if (Step == 3 && P.X >= 3160)
                {
                    Key(EKeys::S, false);
                    Key(EKeys::W, true);
                    Step = 4;
                }
                else if (Step == 4 && P.Y <= -1690)
                {
                    Key(EKeys::W, false);
                    Key(EKeys::D, false);
                    Step = 5;
                }
                else if (Step == 5 && Mission.HasSample())
                {
                    Press(EKeys::B);
                    Step = 6;
                }
                if (Trial->GetLaunched() != FMath::Min(12, 1 + FMath::FloorToInt((Mission.Time+1.e-6)/3.)))
                {
                    Test.AddError(TEXT("Unexpected spawn time"));
                    return true;
                }
                float Front = 10000.f;
                for (int32 I = 0; I < Trial->GetLaunched(); ++I)
                {
                    const auto& R = Trial->GetRunners()[I];
                    if (!R.Actor->IsAlive()) continue;
                    if (Front - R.Distance < 404.f)
                    {
                        Test.AddError(TEXT("Runners overlap in queue"));
                        return true;
                    }
                    Front = R.Distance;
                }
                return false;
            }
            if (Step < 7)
            {
                const bool Won = Trial->GetPhase() == ERampPhase::Victory;
                if (Step != 6 || !Trial->GetResult().IsSet())
                {
                    for (FKey Button : {EKeys::S, EKeys::W, EKeys::D}) Key(Button, false);
                    Test.AddError(FString::Printf(TEXT("Incomplete %c%c walk at %s, step %d"), 'A'+A, 'A'+B, *Pilot->GetActorLocation().ToString(), Step));
                    return true;
                }
                const auto& Result = Trial->GetResult().GetValue();
                Test.TestTrue(TEXT("Recorded approach"), Result.bWall == bWall && Result.bDetour == bWall);
                if (!Pair) SampleTime = Mission.SampleAt;
                Test.TestTrue(TEXT("Same scan on foot"), Mission.HasSample() && Mission.SampleAt > 10. &&
                    FMath::IsNearlyEqual(Mission.SampleAt, SampleTime, .05));
                Test.TestTrue(TEXT("Recorded unattended layout"), Result.Sites == FString::Printf(TEXT("%c+%c"), 'A'+A, 'A'+B)
                    && Result.bDefenseEnabled && Pilot->GetShots() == 0 && Result.PilotHits == 0
                    && Result.CoreHealth == Trial->GetCore().Health && Result.Outcome == Trial->GetPhase());
                const auto& Gate = Trial->GetCheckpoint(2);
                Test.TestEqual(TEXT("Gate coverage matches preview"), Result.GateCoverage, int32(Gate.InSight(A)) + int32(Gate.InSight(B)));
                Test.TestEqual(TEXT("Snapshot preserves first breach"), Result.Mission.GateBreaker, Mission.GateBreaker);
                Test.TestTrue(TEXT("Breach precedes core contact"), (Mission.GateBreaker > 0) == !Trial->GetGate().Health &&
                    (!Mission.AtCore || (Mission.GateLostAt > 0. && Mission.FirstAtCore > Mission.GateLostAt)));
                Test.TestTrue(TEXT("Core damage needs a runner"), Result.CoreHealth == 100 || Mission.AtCore > 0);
                Test.TestTrue(TEXT("All twelve started"), Trial->GetLaunched() == 12);
                Test.TestTrue(TEXT("Wave resolved"), Won ? Trial->GetRemaining() == 0 &&
                    Trial->GetLaunched() == 12 && Trial->GetCore().Health > 0 : Trial->GetCore().Health == 0);
                Wins += int32(Won);
                Test.AddInfo(FString::Printf(TEXT("%s %c%c %.2fs: sample %.2fs breach %.2fs by #%d coverage %d at core %d from %.2fs core %d remaining %d hits %d + %d"),
                    bWall ? TEXT("East") : TEXT("Wave"), 'A'+A, 'A'+B, Mission.Time, Mission.SampleAt, Mission.GateLostAt, Mission.GateBreaker,
                    Result.GateCoverage, Mission.AtCore, Mission.FirstAtCore, Trial->GetCore().Health, Trial->GetRemaining(),
                    Trial->GetTurret(A)->GetShotsFired(), Trial->GetTurret(B)->GetShotsFired()));
                if (!bWall && Pair == 2 && FParse::Param(FCommandLine::Get(), TEXT("ComparisonScreenshots")))
                    FScreenshotRequest::RequestScreenshot(TEXT("RampComparison"), false, false);
                Step = 7;
                return false;
            }
            if (Step == 7)
            {
                Press(EKeys::R);
                Step = 8;
                return false;
            }
            if (Trial->GetPhase() != ERampPhase::Ready) return false;
            Test.TestTrue(TEXT("Completed wave survives reset"), !Trial->GetResult().IsSet() && Trial->GetPreviousResult().IsSet()
                && Trial->GetPreviousResult()->Sites == FString::Printf(TEXT("%c+%c"), 'A'+A, 'A'+B));
            if (Pair == 5)
            {
                Trial->ToggleSite(A);
                Trial->ToggleSite(B);
                if (bWall)
                {
                    Pilot->TestAimPoint = FVector(-500,-2700,130);
                    Press(EKeys::M);
                    Step = 9;
                    return false;
                }
                Test.TestTrue(TEXT("At least one layout holds without pilot fire"), Wins > 0);
                Test.TestTrue(TEXT("At least one layout needs help"), Wins < 6);
                return true;
            }
            ++Pair;
            Step = 0;
            return false;
        }

    private:
        FAutomationTestBase& Test;
        const bool bWall;
        int32 Setup = 0;
        TWeakObjectPtr<ARampEncounter> Trial;
        int32 Step = 0;
        int32 Pair = 0;
        int32 Wins = 0;
        double SampleTime = 0.;
        float Start = 0;
    };
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FWavePairs, "Nachtschicht.Wave.Pairs",
    EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FWavePairs::RunTest(const FString& Parameters)
{
    ADD_LATENT_AUTOMATION_COMMAND(FWaveRun(*this));
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FWallPairs, "Nachtschicht.Wall.Pairs",
    EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FWallPairs::RunTest(const FString& Parameters)
{
    ADD_LATENT_AUTOMATION_COMMAND(FWaveRun(*this, true));
    return true;
}

namespace
{
    class FFieldRun : public IAutomationLatentCommand
    {
    public:
        explicit FFieldRun(FAutomationTestBase& InTest) : Test(InTest) {}

        bool Update() override
        {
            UWorld* World = GEngine->GetCurrentPlayWorld();
            auto* PC = World ? World->GetFirstPlayerController() : nullptr;
            auto* Pilot = PC ? Cast<ANachtschichtPilot>(PC->GetPawn()) : nullptr;
            if (World && !Trial.IsValid())
                Trial = Cast<ARampEncounter>(UGameplayStatics::GetActorOfClass(World, ARampEncounter::StaticClass()));
            if (!Pilot || !Trial.IsValid() || !Trial->GetRunner())
            {
                Test.AddError(TEXT("Run field test on L_Rampe."));
                return true;
            }

            auto Key = [PC](const FKey& Button, bool bDown)
            {
                PC->InputKey(FInputKeyEventArgs::CreateSimulated(Button, bDown ? IE_Pressed : IE_Released, bDown ? 1.f : 0.f));
            };
            auto Press = [&](FKey Button) { Key(Button, true); Key(Button, false); };
            const auto& Mission = Trial->GetMission();
            const auto Phase = Trial->GetPhase();
            const FVector P = Pilot->GetActorLocation();
            const float Now = World->GetTimeSeconds();
            const bool bCapture = FParse::Param(FCommandLine::Get(), TEXT("WaveScreenshots"));
            auto Capture = [bCapture](const TCHAR* Name)
            {
                if (bCapture) FScreenshotRequest::RequestScreenshot(Name, false, false);
            };
            if (Step && Now - Start > 68.f)
            {
                for (const FKey& Button : {EKeys::W, EKeys::A, EKeys::S, EKeys::D}) Key(Button, false);
                Test.AddError(FString::Printf(TEXT("Field step %d stalled at %s, scan %.2f, phase %d"),
                    Step, *P.ToString(), Mission.Scan, int32(Phase)));
                return true;
            }

            switch (Step)
            {
            case 0:
                Start = Now;
                if (Trial->IsDrill()) Trial->ToggleDrill();
                for (int32 I = 0; I < 4; ++I) if (Trial->IsBuilt(I)) Trial->ToggleSite(I);
                Trial->ToggleSite(0);
                Trial->ToggleSite(3);
                if (!Trial->IsDefenseEnabled()) Press(EKeys::T);
                break;
            case 1:
                if (Now - Start < 1.f) return false;
                Test.TestTrue(TEXT("No clock or scan before launch"), !Mission.Time && !Mission.Scan);
                Capture(TEXT("WavePlan"));
                break;
            case 2:
                Press(EKeys::SpaceBar);
                break;
            case 3:
                if (Mission.Time < .5) return false;
                Key(EKeys::S, true);
                Key(EKeys::D, true);
                break;
            case 4:
                if (P.X < 3160) return false;
                Capture(TEXT("WaveBridge"));
                Key(EKeys::S, false);
                Key(EKeys::W, true);
                break;
            case 5:
                if (P.Y > -1690) return false;
                Key(EKeys::W, false);
                Key(EKeys::D, false);
                Test.TestTrue(TEXT("Reached via walkway"), Mission.Time > 10. && Mission.Time < 16.);
                break;
            case 6:
                if (Mission.Scan < 1.5) return false;
                Capture(TEXT("WaveScan"));
                break;
            case 7:
                if (!Mission.HasSample()) return false;
                Test.AddInfo(FString::Printf(TEXT("Field scan secured at %.2fs after walking"), Mission.Time));
                Test.TestTrue(TEXT("Wave continues after sample"), Trial->GetRemaining() > 0 && Trial->IsRunning());
                Press(EKeys::B);
                break;
            case 8:
                if (Mission.Time < 34.) return false;
                Capture(TEXT("WaveFight"));
                break;
            case 9:
                if (Trial->IsRunning()) return false;
                Test.TestTrue(TEXT("AD victory with sample"), Phase == ERampPhase::Victory && Mission.HasSample());
                Capture(TEXT("WaveResult"));
                break;
            case 10:
                Press(EKeys::R);
                break;
            case 11:
                if (Phase != ERampPhase::Ready) return false;
                Test.TestTrue(TEXT("Reset clears mission"), !Mission.Time && !Mission.Scan && !Trial->GetLaunched());
                if (bCapture)
                {
                    Trial->ToggleSite(0);
                    Trial->ToggleSite(3);
                    return true;
                }
                Start = Now;
                Press(EKeys::SpaceBar);
                break;
            case 12:
                if (Trial->GetRemaining()) return false;
                Test.TestTrue(TEXT("Still time after last kill"), Phase == ERampPhase::AwaitSample && Mission.Time < 60.);
                break;
            case 13:
                if (Phase != ERampPhase::TimedOut) return false;
                Test.TestTrue(TEXT("Missed scan fails despite intact core"), Trial->GetCore().Health > 0 &&
                    FMath::IsNearlyEqual(Mission.Time, 60., .04));
                Test.TestTrue(TEXT("Timeout is a completed attempt"), Trial->GetResult().IsSet()
                    && Trial->GetResult()->Outcome == ERampPhase::TimedOut && !Trial->GetResult()->Mission.SampleAt);
                Press(EKeys::R);
                break;
            case 14:
                if (Phase != ERampPhase::Ready) return false;
                Start = Now;
                Press(EKeys::SpaceBar);
                break;
            case 15:
                if (Trial->GetRemaining()) return false;
                Pilot->TeleportTo(Trial->GetScanCenter()+FVector(0,390,225), FRotator::ZeroRotator);
                break;
            case 16:
                if (Mission.Scan < 1.) return false;
                Pilot->ReturnToStart();
                break;
            case 17:
                if (Mission.Scan != 0.) return false;
                Test.TestTrue(TEXT("Leaving interrupts the scan"), !Mission.HasSample() && Phase == ERampPhase::AwaitSample);
                Pilot->TeleportTo(Trial->GetScanCenter()+FVector(0,390,225), FRotator::ZeroRotator);
                break;
            case 18:
                if (Phase != ERampPhase::Victory) return false;
                Test.TestTrue(TEXT("Late scan succeeds"), Mission.HasSample() && Mission.Time < 60.);
                Test.TestTrue(TEXT("Compare with prior timeout"), Trial->GetPreviousResult().IsSet()
                    && Trial->GetPreviousResult()->Outcome == ERampPhase::TimedOut && Trial->GetResult().IsSet()
                    && Trial->GetResult()->Mission.SampleAt > 0.);
                Press(EKeys::R);
                break;
            case 19:
                if (Phase != ERampPhase::Ready) return false;
                Start = Now;
                Press(EKeys::SpaceBar);
                break;
            case 20:
                if (Trial->GetLaunched() < 3) return false;
                Press(EKeys::R);
                Start = Now;
                break;
            case 21:
                if (Now - Start < 3.5f) return false;
                Test.TestTrue(TEXT("No queued spawns after abort"), Phase == ERampPhase::Ready &&
                    Trial->GetLaunched() == 0 && Trial->GetRemaining() == Trial->Total() &&
                    !Mission.Scan && !Mission.Time && !Mission.GateLostAt);
                for (int32 I = 1; I < Trial->Total(); ++I)
                    Test.TestTrue(TEXT("Unused actors hidden"), Trial->GetRunners()[I].Actor->IsHidden());
                Trial->ToggleSite(0);
                Trial->ToggleSite(3);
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
    };
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FFirstWaveField, "Nachtschicht.Wave.Field",
    EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FFirstWaveField::RunTest(const FString& Parameters)
{
    ADD_LATENT_AUTOMATION_COMMAND(FFieldRun(*this));
    return true;
}

#endif
