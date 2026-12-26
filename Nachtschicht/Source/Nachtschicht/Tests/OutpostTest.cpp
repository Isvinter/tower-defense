#include "../RampEncounter.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "../NachtschichtPilot.h"
#include "../OreOutpost.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/AutomationTest.h"
#include "UnrealClient.h"

namespace
{
    class FOutpostRun : public IAutomationLatentCommand
    {
        enum class EStep
        {
            Setup, Kit, Launch, Walk, Turn, Stop, Scan, Choose, Confirm, Print, Finish, Connected,
            FirstOre, Full, Collect, Depart, Bridge, Back, Deliver, Pour, Outcome,
            Restart, Reset, Second, Remote, Return, Occupy, Wait, Release, Drill, Cleanup
        };

    public:
        explicit FOutpostRun(FAutomationTestBase& InTest) : Test(InTest) {}

        bool Update() override
        {
            UWorld* World = GEngine->GetCurrentPlayWorld();
            auto* PC = World ? World->GetFirstPlayerController() : nullptr;
            auto* Pilot = PC ? Cast<ANachtschichtPilot>(PC->GetPawn()) : nullptr;
            if (World && !Trial.IsValid())
                Trial = Cast<ARampEncounter>(UGameplayStatics::GetActorOfClass(World, ARampEncounter::StaticClass()));
            if (!Pilot || !Trial.IsValid() || !Trial->GetOutpost())
            {
                Test.AddError(TEXT("Run in a fresh game on L_Rampe."));
                return true;
            }
            const auto& M = Trial->GetMission();
            const auto* Station = Trial->GetOutpost();
            const FVector P = Pilot->GetActorLocation();
            auto Key = [PC](FKey Button, bool bDown)
            {
                PC->InputKey(FInputKeyEventArgs::CreateSimulated(Button, bDown ? IE_Pressed : IE_Released, bDown ? 1.f : 0.f));
            };
            auto Press = [&](FKey Button) { Key(Button, true); Key(Button, false); };
            auto Shot = [](const TCHAR* Name)
            {
                if (FParse::Param(FCommandLine::Get(), TEXT("OutpostScreenshots")))
                    FScreenshotRequest::RequestScreenshot(Name, false, false);
            };
            if (Step != EStep::Setup && World->GetTimeSeconds()-Start > 90.)
            {
                for (FKey Button : {EKeys::S, EKeys::W, EKeys::D, EKeys::A}) Key(Button, false);
                Test.AddError(FString::Printf(TEXT("Outpost stalled at step %d, %s, time %.2f"),int32(Step),*P.ToString(),M.Time));
                return true;
            }
            switch (Step)
            {
            case EStep::Setup:
                Start = World->GetTimeSeconds();
                if (Trial->IsDrill()) Trial->ToggleDrill();
                for (int32 I=0; I<4; ++I) if (Trial->IsBuilt(I)) Trial->ToggleSite(I);
                Trial->ToggleSite(0);
                Trial->ToggleSite(1);
                if (!Trial->IsDefenseEnabled()) Press(EKeys::T);
                Test.TestTrue(TEXT("Standard mission"), !M.bOutpost && Station->IsHidden());
                Press(EKeys::E);
                Step = EStep::Kit;
                break;
            case EStep::Kit:
                Test.TestTrue(TEXT("Kit from depot"), M.bOutpost && !Station->IsHidden());
                Shot(TEXT("OutpostKit"));
                Step = EStep::Launch;
                break;
            case EStep::Launch:
                Press(EKeys::SpaceBar);
                Step = EStep::Walk;
                break;
            case EStep::Walk:
                if (M.Time < .5) break;
                Press(EKeys::E);
                Press(EKeys::Q);
                Key(EKeys::S,true);
                Key(EKeys::D,true);
                Step = EStep::Turn;
                break;
            case EStep::Turn:
                if (P.X < 3160) break;
                Key(EKeys::S,false);
                Key(EKeys::W,true);
                Step = EStep::Stop;
                break;
            case EStep::Stop:
                if (P.Y > -1690) break;
                Key(EKeys::W,false);
                Key(EKeys::D,false);
                Press(EKeys::E);
                Step = EStep::Scan;
                break;
            case EStep::Scan:
                if (!M.HasSample()) break;
                Test.TestTrue(TEXT("Survey required before site selection"), M.ChoosingSite() && M.OutpostSite == 0);
                Test.TestTrue(TEXT("Clear alone insufficient"), M.Resolve(ERampPhase::Approach,true,true,false) == ERampPhase::AwaitSample);
                Shot(TEXT("OutpostSurvey"));
                Press(EKeys::Q);
                Step = EStep::Choose;
                break;
            case EStep::Choose:
                Test.TestEqual(TEXT("Second site selected"),M.OutpostSite,1);
                Press(EKeys::E);
                Step = EStep::Confirm;
                break;
            case EStep::Confirm:
                BuildStart = M.BuildStartedAt;
                Test.TestTrue(TEXT("Pilot deployed kit"), BuildStart >= M.SampleAt);
                Press(EKeys::E);
                Press(EKeys::Q);
                Step = EStep::Print;
                break;
            case EStep::Print:
                if (M.BuildProgress() < .72) break;
                Test.TestTrue(TEXT("Single order, no early collision"), M.OutpostSite == 1 &&
                    M.BuildStartedAt == BuildStart && !Station->IsOnline() && M.Ore.Elapsed == 0.);
                Shot(TEXT("OutpostPrint"));
                Step = EStep::Finish;
                break;
            case EStep::Finish:
                if (M.Time < BuildStart + M.BuildDuration + .5) break;
                Test.TestTrue(TEXT("Station online after five seconds"), Station->IsOnline() &&
                    FMath::IsNearlyEqual(M.StationAt-BuildStart,M.BuildDuration,1.e-5));
                Test.TestTrue(TEXT("No ore without a line"),!M.Powered() && !M.Ore.Elapsed && M.UnpoweredSeconds>=.49);
                Shot(TEXT("OutpostBuilt"));
                Press(EKeys::L);
                Press(EKeys::Enter);
                Step = EStep::Connected;
                break;
            case EStep::Connected:
                Test.TestTrue(TEXT("Direct line supplies the drill"),M.Powered() && M.Power.Points.Num()==2);
                Press(EKeys::B);
                // Keep the manual delivery comparison from 3b.
                Press(EKeys::C);
                Press(EKeys::E);
                Step = EStep::FirstOre;
                break;
            case EStep::FirstOre:
                if (!M.Ore.Stored) break;
                Test.TestTrue(TEXT("First ore after one full cycle"), M.Ore.Belt.bPaused && M.Ore.Stored == 1 && !M.Ore.Carried &&
                    FMath::IsNearlyEqual(M.Time-M.StationAt-M.UnpoweredSeconds, M.Ore.Cycle, .04));
                Step = EStep::Full;
                break;
            case EStep::Full:
                if (!M.Ore.Full()) break;
                Test.TestTrue(TEXT("Buffer fills on fourth cycle"),
                    FMath::IsNearlyEqual(M.Time-M.StationAt-M.UnpoweredSeconds,M.Ore.Cycle*M.Ore.Capacity,.04));
                Test.AddInfo(FString::Printf(TEXT("Buffer full at %.2f s"),M.Time));
                Shot(TEXT("OreFull"));
                Step = EStep::Collect;
                break;
            case EStep::Collect:
                if (M.Time < M.StationAt + M.UnpoweredSeconds + M.Ore.Cycle*M.Ore.Capacity + .75) break;
                Test.TestTrue(TEXT("Full buffer suspends drill"), M.Ore.Full() && M.Ore.Elapsed == 0.);
                Press(EKeys::E);
                Step = EStep::Depart;
                break;
            case EStep::Depart:
                if (M.Ore.Elapsed < .8) break;
                Test.TestTrue(TEXT("Drill restarts after pickup"), M.Ore.Stored == 2 && M.Ore.Carried == 2);
                Shot(TEXT("OreLoaded"));
                Key(EKeys::A,true);
                Key(EKeys::S,true);
                Step = EStep::Bridge;
                break;
            case EStep::Bridge:
                if (P.Y < 2180) break;
                Test.TestTrue(TEXT("Refill without pilot"), M.Ore.Full() && !Trial->AtStorage(Pilot) && !Pilot->AtDepot());
                Press(EKeys::E);
                Key(EKeys::S,false);
                Key(EKeys::W,true);
                Step = EStep::Back;
                break;
            case EStep::Back:
                if (P.X > 760) break;
                Key(EKeys::A,false);
                Key(EKeys::W,false);
                Test.TestTrue(TEXT("No delivery in transit"), !M.Ore.Delivered && M.Ore.Carried == 2 && Pilot->AtDepot());
                Press(EKeys::E);
                Step = EStep::Deliver;
                break;
            case EStep::Deliver:
                Test.TestTrue(TEXT("Manual delivery feeds furnace"), M.Ore.Delivered == 2 && !M.Ore.Carried &&
                    M.Ore.Smelter.InProcess() == 2 && !M.Ore.Smelter.Stock);
                Test.AddInfo(FString::Printf(TEXT("Delivery at %.2f s"),M.Time));
                Shot(TEXT("OreDelivered"));
                Press(EKeys::E);
                Step = EStep::Pour;
                break;
            case EStep::Pour:
                if (M.Ore.Smelter.Progress() < .73) break;
                Shot(TEXT("SmelterPour"));
                Step = EStep::Outcome;
                break;
            case EStep::Outcome:
                if (Trial->IsRunning()) break;
                Test.TestTrue(TEXT("A+B holds during expedition"), Trial->GetPhase() == ERampPhase::Victory &&
                    Trial->GetResult().IsSet() && Trial->GetResult()->Mission.StationAt > 0. &&
                    Trial->GetResult()->Mission.Ore.Delivered == 2 && M.Ore.Full() &&
                    Trial->GetResult()->Mission.Ore.Smelter.Ingots == 1);
                Test.AddInfo(FString::Printf(TEXT("Outpost: survey %.2f s, station %.2f s, wave %.2f s"),M.SampleAt,M.StationAt,M.Time));
                Shot(TEXT("OutpostResult"));
                Step = EStep::Restart;
                break;
            case EStep::Restart:
                Press(EKeys::R);
                Step = EStep::Reset;
                break;
            case EStep::Reset:
                Test.TestTrue(TEXT("Restart restores kit and removes station"), M.bOutpost && !M.HasSample() &&
                    !M.BuildStartedAt && !Station->IsOnline() && M.OutpostSite == 0);
                Test.TestTrue(TEXT("New stocks empty, previous result preserved"), !M.Ore.Delivered &&
                    !M.Ore.Carried && !M.Ore.Stored && !M.Ore.Elapsed && Trial->GetPreviousResult().IsSet() &&
                    Trial->GetPreviousResult()->Mission.Ore.Delivered == 2);
                Press(EKeys::SpaceBar);
                Test.TestTrue(TEXT("Return to plateau"), Pilot->TeleportTo(Trial->GetScanCenter()+FVector(0,395,185),{}));
                Step = EStep::Second;
                break;
            case EStep::Second:
                if (!M.HasSample()) break;
                Test.TestTrue(TEXT("Leave scanner"), Pilot->ReturnToStart());
                Press(EKeys::E);
                Press(EKeys::Q);
                Step = EStep::Remote;
                break;
            case EStep::Remote:
                Test.TestTrue(TEXT("Remote deployment rejected"), M.ChoosingSite() && M.OutpostSite == 0);
                Test.TestTrue(TEXT("Return to scanner"), Pilot->TeleportTo(Trial->GetScanCenter()+FVector(0,395,185),{}));
                Step = EStep::Return;
                break;
            case EStep::Return:
                if (!Trial->AtScanner(Pilot)) break;
                Press(EKeys::E);
                Step = EStep::Occupy;
                break;
            case EStep::Occupy:
                Test.TestTrue(TEXT("Enter site during assembly"), M.BuildStartedAt > 0. &&
                    Pilot->TeleportTo(Station->Site(0)+FVector(0,0,180),{}));
                Step = EStep::Wait;
                break;
            case EStep::Wait:
                if (M.Time-M.BuildStartedAt < 5.3) break;
                Test.TestTrue(TEXT("Pilot prevents activation"), !Station->Clear(0) && !M.ObjectiveDone() &&
                    !Station->IsOnline() && !M.Ore.Elapsed);
                Test.TestTrue(TEXT("Vacate"), Pilot->ReturnToStart());
                Step = EStep::Release;
                break;
            case EStep::Release:
                Test.TestTrue(TEXT("Autonomous completion"), Station->IsOnline() && M.ObjectiveDone());
                Press(EKeys::R);
                Step = EStep::Drill;
                break;
            case EStep::Drill:
                Trial->ToggleDrill();
                Press(EKeys::E);
                Step = EStep::Cleanup;
                break;
            case EStep::Cleanup:
                Test.TestTrue(TEXT("Drill clears kit"), !M.bOutpost && Station->IsHidden() && !Station->IsOnline());
                Trial->ToggleDrill();
                Trial->ToggleSite(0);
                Trial->ToggleSite(1);
                return true;
            }
            return false;
        }

    private:
        FAutomationTestBase& Test;
        TWeakObjectPtr<ARampEncounter> Trial;
        EStep Step = EStep::Setup;
        double Start = 0., BuildStart = 0.;
    };
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FOreRulesTest, "Nachtschicht.Outpost.Production",
    EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FOreRulesTest::RunTest(const FString& Parameters)
{
    FOreProduction Ore;
    Ore.Advance(3.5,true);
    Ore.Load();
    TestTrue(TEXT("Partial pickup preserves cycle"), Ore.Carried == 1 && !Ore.Stored && Ore.Elapsed == .5);
    Ore.Advance(6.,true);
    Ore.Load();
    Ore.Load();
    TestTrue(TEXT("No overloading"), Ore.Carried == 2 && Ore.Stored == 1);
    Ore.Unload();
    Ore.Unload();
    TestTrue(TEXT("No double delivery"), Ore.Delivered == 2 && !Ore.Carried);
    Ore.Advance(60.,true);
    Ore.Advance(60.,true);
    TestTrue(TEXT("Large time steps respect cap"), Ore.Full() && Ore.Elapsed == 0.);
    Ore.Load();
    Ore.Advance(Ore.Cycle-.01,true);
    TestEqual(TEXT("No banked time"), Ore.Stored,2);
    Ore.Advance(.01,true);
    TestEqual(TEXT("Resume after a complete cycle"), Ore.Stored,3);
    TestEqual(TEXT("All seven units accounted for"), Ore.Stored+Ore.Carried+Ore.Delivered,7);
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FOutpostFieldTest, "Nachtschicht.Outpost.Field",
    EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FOutpostFieldTest::RunTest(const FString& Parameters)
{
    FRampMission Late;
    Late.bOutpost = true;
    Late.Advance(52.1, false);
    Late.Advance(3., true);
    Late.BuildStartedAt = Late.Time;
    Late.Advance(4.9, false);
    TestTrue(TEXT("A survey and partial build cannot win at the deadline"), Late.HasSample() &&
        !Late.AwaitingActivation() && Late.Resolve(ERampPhase::Approach,true,true,false) == ERampPhase::TimedOut);
    ADD_LATENT_AUTOMATION_COMMAND(FOutpostRun(*this));
    return true;
}
#endif
