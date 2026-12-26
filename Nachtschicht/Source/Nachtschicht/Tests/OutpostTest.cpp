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
            Setup, Kit, Launch, Walk, Turn, Stop, Scan, Choose, Confirm, Print, Finish, Outcome,
            Reset, Second, Remote, Return, Occupy, Wait, Release, Drill, Cleanup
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
                for (FKey Button : {EKeys::S, EKeys::W, EKeys::D}) Key(Button, false);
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
                    M.BuildStartedAt == BuildStart && !Station->IsOnline());
                Shot(TEXT("OutpostPrint"));
                Step = EStep::Finish;
                break;
            case EStep::Finish:
                if (M.Time < BuildStart + M.BuildDuration + .5) break;
                Test.TestTrue(TEXT("Station online after five seconds"), Station->IsOnline() &&
                    FMath::IsNearlyEqual(M.StationAt-BuildStart,M.BuildDuration,1.e-5));
                Shot(TEXT("OutpostBuilt"));
                Step = EStep::Outcome;
                break;
            case EStep::Outcome:
                if (Trial->IsRunning()) break;
                Test.TestTrue(TEXT("A+B holds during expedition"), Trial->GetPhase() == ERampPhase::Victory &&
                    Trial->GetResult().IsSet() && Trial->GetResult()->Mission.StationAt > 0.);
                Test.AddInfo(FString::Printf(TEXT("Outpost: survey %.2f s, station %.2f s, wave %.2f s"),M.SampleAt,M.StationAt,M.Time));
                Shot(TEXT("OutpostResult"));
                Press(EKeys::R);
                Step = EStep::Reset;
                break;
            case EStep::Reset:
                Test.TestTrue(TEXT("Restart restores kit and removes station"), M.bOutpost && !M.HasSample() &&
                    !M.BuildStartedAt && !Station->IsOnline() && M.OutpostSite == 0);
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
                Test.TestTrue(TEXT("Pilot prevents activation"), !Station->Clear(0) && !M.ObjectiveDone() && !Station->IsOnline());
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
