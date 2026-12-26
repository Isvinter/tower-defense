#include "../RampEncounter.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "../NachtschichtPilot.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/AutomationTest.h"
#include "UnrealClient.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FPowerRules, "Nachtschicht.Outpost.PowerRules",
    EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FPowerRules::RunTest(const FString& Parameters)
{
    FPowerRoute Plan;
    Plan.Points = {{780,1880,1410},{2660,-2110,1410}};
    TestFalse(TEXT("No support over the ravine"),Plan.AddPole({2100,700,800}));
    TestTrue(TEXT("Free placement on bridge"), Plan.AddPole({1705,2222,800}));
    TestFalse(TEXT("No coincident poles"),Plan.AddPole({1710,2223,800}));
    TestFalse(TEXT("No reverse run"),Plan.AddPole({1300,2290,800}));
    TestTrue(TEXT("Bend and second leg"), Plan.AddPole({3220,2200,800}) && Plan.AddPole({3150,200,800}));
    TestFalse(TEXT("Kit contains three poles"),Plan.AddPole({3200,-800,800}));
    TestTrue(TEXT("Deck placement keeps socket height"), Plan.Points[1]==FVector(1705,2222,1410));
    Plan.Points = {{780,2405,1410},{3600,-2575,1410}};
    TestTrue(TEXT("First pole on outer route"), Plan.AddPole({3380,2070,800}));
    // A longer hypothetical crossing fits directly, but not via the bend.
    Plan.Points = {{780,2405,1410},{3600,-4000,1410}};
    TestTrue(TEXT("Direct span fits"),Plan.Length()<Plan.Budget);
    TestFalse(TEXT("Reject a detour beyond budget"), Plan.AddPole({3380,2070,800}));

    FOreProduction Ore;
    Ore.Belt.Travel = 9.;
    Ore.Advance(100.,false);
    TestTrue(TEXT("No free work before installation"), !Ore.Stored && !Ore.Elapsed && !Ore.Delivered);
    Ore.Advance(7.5,true);
    Ore.Advance(60.,false);
    TestTrue(TEXT("Belt and furnace finish during outage"), Ore.Delivered==2 && Ore.Smelter.Ingots==1 &&
        !Ore.Stored && Ore.Belt.Arrivals.IsEmpty() && Ore.Elapsed==1.5);
    Ore.Belt.bPaused = true;
    Ore.Advance(1.49,true);
    TestFalse(TEXT("No catchup"),Ore.Stored>0);
    Ore.Advance(.01,true);
    TestTrue(TEXT("Preserve independent belt switch"),Ore.Stored==1 && Ore.Belt.bPaused);
    const double Progress = Ore.Elapsed;
    TestTrue(TEXT("New cycle starts at zero"),FMath::IsNearlyZero(Progress,1.e-8));
    Ore.Advance(20.,false);
    Ore.Load();
    TestTrue(TEXT("Manual access to unpowered buffer"),Ore.Carried==1 && !Ore.Stored && Ore.Elapsed==Progress);
    return true;
}

namespace
{
    class FPowerRun : public IAutomationLatentCommand
    {
        enum class EStep { Setup, Launch, Scan, Build, Plan, Aim, Place, Undo, Replace, Socket,
            Live, Cancel, Trip, SwitchOff, Restore, Resume, Check, Reset, Done };
    public:
        explicit FPowerRun(FAutomationTestBase& InTest) : Test(InTest) {}

        bool Update() override
        {
            UWorld* World = GEngine->GetCurrentPlayWorld();
            auto* PC = World ? World->GetFirstPlayerController() : nullptr;
            auto* Pilot = PC ? Cast<ANachtschichtPilot>(PC->GetPawn()) : nullptr;
            if (World && !Trial.IsValid())
                Trial = Cast<ARampEncounter>(UGameplayStatics::GetActorOfClass(World, ARampEncounter::StaticClass()));
            if (!Pilot || !Trial.IsValid() || (Step!=EStep::Setup && World->GetTimeSeconds()-Start>35.))
            {
                Test.AddError(FString::Printf(TEXT("Power test stalled at step %d"),int32(Step)));
                return true;
            }
            auto Press = [PC](FKey Key)
            {
                PC->InputKey(FInputKeyEventArgs::CreateSimulated(Key,IE_Pressed,1.f));
                PC->InputKey(FInputKeyEventArgs::CreateSimulated(Key,IE_Released,0.f));
            };
            auto Aim = [&](FVector Local)
            {
                if (!FParse::Param(FCommandLine::Get(),TEXT("RenderOffScreen")))
                {
                    Trial->TestPoleFoot = Local;
                    return;
                }
                FVector2D Pixel;
                if (PC->ProjectWorldLocationToScreen(Trial->GetActorTransform().TransformPosition(Local),Pixel))
                    PC->SetMouseLocation(FMath::RoundToInt(Pixel.X), FMath::RoundToInt(Pixel.Y));
            };
            auto Shot = [](const TCHAR* Name)
            {
                if (FParse::Param(FCommandLine::Get(),TEXT("OutpostScreenshots")))
                    FScreenshotRequest::RequestScreenshot(Name,false,false);
            };
            const auto& M = Trial->GetMission();
            const auto& Ore = M.Ore;
            const auto& Draft = Trial->GetDraft();
            switch (Step)
            {
            case EStep::Setup:
                Start = World->GetTimeSeconds();
                if (Trial->IsDrill()) Trial->ToggleDrill();
                for (int32 I=0; I<4; ++I) if (Trial->IsBuilt(I)) Trial->ToggleSite(I);
                Trial->ToggleSite(0);
                Trial->ToggleSite(1);
                if (!Trial->IsDefenseEnabled()) Press(EKeys::T);
                if (!M.bOutpost) Press(EKeys::E);
                Step = EStep::Launch;
                break;
            case EStep::Launch:
                Press(EKeys::SpaceBar);
                Test.TestTrue(TEXT("Reach scanner"),Pilot->TeleportTo(Trial->GetScanCenter()+FVector(0,395,185),{}));
                Step = EStep::Scan;
                break;
            case EStep::Scan:
                if (!M.ChoosingSite()) break;
                Press(EKeys::L);
                Press(EKeys::E);
                Step = EStep::Build;
                break;
            case EStep::Build:
                if (!M.StationAt || M.UnpoweredSeconds<1.) break;
                Test.TestTrue(TEXT("Activation alone leaves drill idle"), !Trial->IsRouting() && !M.Powered() && !Ore.Elapsed);
                Press(EKeys::L);
                Step = EStep::Plan;
                break;
            case EStep::Plan:
                if (M.UnpoweredSeconds<2.) break;
                Test.TestTrue(TEXT("Routing in overview"),Trial->IsRouting() && Pilot->IsOverview());
                Aim({3200,2200,800});
                Step = EStep::Aim;
                break;
            case EStep::Aim:
                Shot(TEXT("PowerPlan"));
                Step = EStep::Place;
                break;
            case EStep::Place:
                Press(EKeys::LeftMouseButton);
                Step = EStep::Undo;
                break;
            case EStep::Undo:
                Test.TestEqual(TEXT("One intermediate support"), Draft.Points.Num(),3);
                Press(EKeys::RightMouseButton);
                Step = EStep::Replace;
                break;
            case EStep::Replace:
                Test.TestTrue(TEXT("Undo without jumping"), Draft.Points.Num()==2 && !Pilot->IsLeaping());
                Press(EKeys::LeftMouseButton);
                Step = EStep::Socket;
                break;
            case EStep::Socket:
                if (!Test.TestTrue(TEXT("Draft available for socket selection"),Draft.Installed())) return true;
                Aim(Draft.Points.Last());
                Step = EStep::Live;
                break;
            case EStep::Live:
                Press(EKeys::LeftMouseButton);
                Step = EStep::Cancel;
                break;
            case EStep::Cancel:
                Test.TestTrue(TEXT("Socket commits bent line"), M.Powered() && !Trial->IsRouting() && M.Power.Points.Num()==3);
                Trial->TestPoleFoot.Reset();
                Aim({1400,300,800});
                Press(EKeys::L);
                Step = EStep::Trip;
                break;
            case EStep::Trip:
                if (Trial->IsRouting()) Press(EKeys::L);
                if (Ore.Elapsed<1.38 || Ore.Belt.Arrivals.IsEmpty()) break;
                Test.TestTrue(TEXT("Cancelled draft preserves power"),M.Powered() && M.Power.Points.Num()==3);
                Shot(TEXT("PowerLive"));
                Step = EStep::SwitchOff;
                break;
            case EStep::SwitchOff:
                Frozen = Ore.Elapsed;
                At = M.Time;
                Press(EKeys::P);
                Step = EStep::Restore;
                break;
            case EStep::Restore:
                if (M.Time-At < 7.) break;
                Test.TestTrue(TEXT("First crate arrives while drill waits"),!M.Powered() && Ore.Elapsed==Frozen &&
                    Ore.Delivered==1 && Ore.Smelter.Stock==1 && Ore.Belt.Running());
                Shot(TEXT("PowerOff"));
                Step = EStep::Resume;
                break;
            case EStep::Resume:
                At = M.Time;
                Press(EKeys::P);
                Step = EStep::Check;
                break;
            case EStep::Check:
                if (Ore.Belt.Arrivals.IsEmpty()) break;
                Test.TestTrue(TEXT("Only remaining drill time needed"), M.Powered() &&
                    FMath::IsNearlyEqual(M.Time-At,Ore.Cycle-Frozen,.04) && Ore.Delivered==1);
                Test.AddInfo(FString::Printf(TEXT("Line %.2f m, frozen %.3f s, resumed in %.3f s"),
                    M.Power.Length()/100.,Frozen,M.Time-At));
                Press(EKeys::R);
                Step = EStep::Reset;
                break;
            case EStep::Reset:
                Test.TestTrue(TEXT("Clear route and timers"), !M.Power.Installed() && !M.UnpoweredSeconds && !Trial->IsRouting());
                Press(EKeys::E);
                Trial->ToggleSite(0);
                Trial->ToggleSite(1);
                Step = EStep::Done;
                break;
            case EStep::Done:
                return true;
            }
            return false;
        }
    private:
        FAutomationTestBase& Test;
        TWeakObjectPtr<ARampEncounter> Trial;
        EStep Step = EStep::Setup;
        double Start = 0., At = 0., Frozen = 0.;
    };
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FPowerField, "Nachtschicht.Outpost.PowerField",
    EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FPowerField::RunTest(const FString& Parameters)
{
    ADD_LATENT_AUTOMATION_COMMAND(FPowerRun(*this));
    return true;
}
#endif
