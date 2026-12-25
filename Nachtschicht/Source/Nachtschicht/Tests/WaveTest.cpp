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
    TestTrue(TEXT("Combat continues with sample"), M.Resolve(Phase::Breach, true, false, false) == Phase::Breach);
    return true;
}

namespace
{
    class FWaveRun : public IAutomationLatentCommand
    {
    public:
        explicit FWaveRun(FAutomationTestBase& InTest) : Test(InTest) {}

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
            auto Press = [&](FKey Key)
            {
                PC->InputKey(FInputKeyEventArgs::CreateSimulated(Key, IE_Pressed, 1.f));
                PC->InputKey(FInputKeyEventArgs::CreateSimulated(Key, IE_Released, 0.f));
            };
            const auto& Mission = Trial->GetMission();
            if (Step == 0)
            {
                if (Trial->IsDrill()) Trial->ToggleDrill();
                Test.TestTrue(TEXT("Clean plan"), Trial->GetPhase() == ERampPhase::Ready &&
                    Trial->GetLaunched() == 0 && Mission.Time == 0. && Mission.Scan == 0. &&
                    Trial->GetCore().Health == 100 && Trial->GetGate().Health == 80);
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
                Test.AddError(TEXT("Wave stalled"));
                return true;
            }
            if (Step == 1)
            {
                Test.TestTrue(TEXT("First runner starts immediately"), Trial->GetLaunched() == 1);
                const FVector Destination = Trial->GetScanCenter() + FVector(0, 390, 225);
                Test.TestTrue(TEXT("Reach scanner"), Pilot->TeleportTo(Destination, FRotator::ZeroRotator));
                Step = 2;
            }
            if (Trial->IsRunning())
            {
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
            if (Step == 2)
            {
                const bool Won = Trial->GetPhase() == ERampPhase::Victory;
                if (!Mission.HasSample()) Test.AddInfo(FString::Printf(TEXT("Miss %s center %s scan %.3f"), *Pilot->GetActorLocation().ToString(), *Trial->GetScanCenter().ToString(), Mission.Scan));
                Test.TestTrue(TEXT("Pilot collected sample"), Mission.HasSample());
                Test.TestTrue(TEXT("All twelve started"), Trial->GetLaunched() == 12);
                Test.TestTrue(TEXT("Wave resolved"), Won ? Trial->GetRemaining() == 0 &&
                    Trial->GetLaunched() == 12 && Trial->GetCore().Health > 0 : Trial->GetCore().Health == 0);
                Wins += int32(Won);
                Test.AddInfo(FString::Printf(TEXT("Wave %c%c %.2fs: breach %.2fs core %d remaining %d hits %d + %d"),
                    'A'+A, 'A'+B, Mission.Time, Mission.GateLostAt, Trial->GetCore().Health, Trial->GetRemaining(),
                    Trial->GetTurret(A)->GetShotsFired(), Trial->GetTurret(B)->GetShotsFired()));
                Press(EKeys::R);
                Step = 3;
                return false;
            }
            if (Trial->GetPhase() != ERampPhase::Ready) return false;
            if (++Pair == 6)
            {
                Trial->ToggleSite(A);
                Trial->ToggleSite(B);
                Test.TestTrue(TEXT("At least one layout holds without pilot fire"), Wins > 0);
                return true;
            }
            Step = 0;
            return false;
        }

    private:
        FAutomationTestBase& Test;
        TWeakObjectPtr<ARampEncounter> Trial;
        int32 Step = 0;
        int32 Pair = 0;
        int32 Wins = 0;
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
