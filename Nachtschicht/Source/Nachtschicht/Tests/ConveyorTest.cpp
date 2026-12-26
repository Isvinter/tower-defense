#include "../RampEncounter.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "../NachtschichtPilot.h"
#include "../OreConveyor.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/AutomationTest.h"
#include "UnrealClient.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FBeltRules, "Nachtschicht.Outpost.BeltRules",
    EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FBeltRules::RunTest(const FString& Parameters)
{
    FOreProduction Ore;
    auto& Belt = Ore.Belt;
    Belt.Travel = 10.;
    Ore.Advance(3.,true);
    TestTrue(TEXT("Debit exactly once on dispatch"), !Ore.Stored && !Ore.Delivered &&
        Belt.Arrivals.Num()==1 && Belt.Progress(0)==0.);
    Ore.Advance(9.,true);
    TestTrue(TEXT("Three separate crates, no premature credit"), Belt.Arrivals.Num()==3 &&
        Ore.Stored==1 && !Ore.Delivered && Belt.Progress(0)>Belt.Progress(1));
    Belt.bPaused = true;
    const auto Before = Belt.Arrivals;
    Ore.Advance(60.,true);
    TestTrue(TEXT("Belt freezes while drill fills buffer"), Ore.Full() && Belt.Clock==12. && Belt.Arrivals==Before);
    Ore.Load();
    Ore.Unload();
    TestTrue(TEXT("Manual delivery cannot withdraw freight"), Ore.Stored==2 && Ore.Delivered==2 && !Belt.Received);
    Belt.bPaused = false;
    Ore.Advance(.99,true);
    TestEqual(TEXT("No catchup credit"),Ore.Delivered,2);
    Ore.Advance(.01,true);
    TestTrue(TEXT("First arrival credited once"), Ore.Delivered==3 && Belt.Received==1 && Belt.Arrivals.Num()==2);
    FOreProduction SmallSteps = Ore;
    Ore.Advance(36.,true);
    for (int32 I=0; I<4320; ++I) SmallSteps.Advance(1./120.,true);
    TestTrue(TEXT("Long updates preserve inventory and departure timing"), Ore.Stored==SmallSteps.Stored &&
        Ore.Delivered==SmallSteps.Delivered && Belt.Arrivals.Num()==SmallSteps.Belt.Arrivals.Num() &&
        FMath::IsNearlyEqual(Belt.NextLoad,SmallSteps.Belt.NextLoad,1.e-6));
    return true;
}

namespace
{
    class FConveyorRun : public IAutomationLatentCommand
    {
        enum class EStep { Setup, Launch, Survey, Build, Connect, Depart, Pause, Resume, Receive,
            Heat, Pour, Cast, Pressing, WaitForOre, NextBatch, Result, Reset, Check, Done };
    public:
        explicit FConveyorRun(FAutomationTestBase& InTest) : Test(InTest) {}

        bool Update() override
        {
            UWorld* World = GEngine->GetCurrentPlayWorld();
            auto* PC = World ? World->GetFirstPlayerController() : nullptr;
            auto* Pilot = PC ? Cast<ANachtschichtPilot>(PC->GetPawn()) : nullptr;
            if (World && !Trial.IsValid())
                Trial = Cast<ARampEncounter>(UGameplayStatics::GetActorOfClass(World, ARampEncounter::StaticClass()));
            if (!Pilot || !Trial.IsValid())
            {
                Test.AddError(TEXT("Run in a fresh game on L_Rampe."));
                return true;
            }
            auto Press = [PC](FKey Key)
            {
                PC->InputKey(FInputKeyEventArgs::CreateSimulated(Key,IE_Pressed,1.f));
                PC->InputKey(FInputKeyEventArgs::CreateSimulated(Key,IE_Released,0.f));
            };
            auto Shot = [](const TCHAR* Name)
            {
                if (FParse::Param(FCommandLine::Get(),TEXT("OutpostScreenshots")))
                    FScreenshotRequest::RequestScreenshot(Name,false,false);
            };
            const auto& M = Trial->GetMission();
            const auto& Ore = M.Ore;
            const auto& Belt = Ore.Belt;
            const auto& Furnace = Ore.Smelter;
            const double Active = M.Time-M.StationAt-M.UnpoweredSeconds;
            if (Step != EStep::Setup && World->GetTimeSeconds()-Start > 100.)
            {
                Test.AddError(FString::Printf(TEXT("Conveyor test stalled at step %d, time %.2f"),int32(Step),M.Time));
                return true;
            }
            if (Ore.Delivered != Furnace.Stock + Furnace.InProcess() + Furnace.Cost*Furnace.Ingots)
            {
                Test.AddError(TEXT("Smelter balance differs from cumulative deliveries"));
                return true;
            }
            if (M.StationAt && !Site)
            {
                const int32 Produced = FMath::FloorToInt((Active+1.e-6)/Ore.Cycle);
                if (Produced != Ore.Stored+Ore.Carried+Belt.Arrivals.Num()+Ore.Delivered)
                {
                    Test.AddError(TEXT("Lost or duplicated ore during automatic operation"));
                    return true;
                }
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
                Press(EKeys::E);
                Step = EStep::Launch;
                break;
            case EStep::Launch:
                Test.TestTrue(TEXT("No freight before commissioning"), !Belt.Running() && M.bOutpost);
                Press(EKeys::C);
                Press(EKeys::SpaceBar);
                Test.TestTrue(TEXT("Enter survey circle"),Pilot->TeleportTo(Trial->GetScanCenter()+FVector(0,395,185),{}));
                Step = EStep::Survey;
                break;
            case EStep::Survey:
                if (!M.ChoosingSite()) break;
                if (Site) Press(EKeys::Q);
                Step = EStep::Build;
                break;
            case EStep::Build:
                Test.TestEqual(TEXT("Planned foundation"),M.OutpostSite,Site);
                Press(EKeys::E);
                Step = EStep::Connect;
                break;
            case EStep::Connect:
                if (!M.StationAt) break;
                InstalledAt = Belt.Clock;
                Press(EKeys::L);
                Press(EKeys::Enter);
                Step = EStep::Depart;
                break;
            case EStep::Depart:
                if (!M.StationAt || Active < 5.) break;
                Test.TestTrue(TEXT("First load leaves automatically"), Belt.Running() && Belt.Arrivals.Num()==1 &&
                    !Ore.Stored && !Ore.Delivered && Trial->GetConveyor() && !Trial->GetConveyor()->IsHidden());
                if (Site)
                {
                    Test.TestTrue(TEXT("Cliff route is longer"),Belt.Travel > ShortTravel);
                    Press(EKeys::C);
                    Step = EStep::Pause;
                }
                else
                {
                    ShortTravel = Belt.Travel;
                    if (!Pilot->IsOverview()) Press(EKeys::B);
                    Step = EStep::Receive;
                }
                break;
            case EStep::Pause:
                Frozen = Belt.Clock;
                Shot(TEXT("ConveyorPaused"));
                Step = EStep::Resume;
                break;
            case EStep::Resume:
                if (Active < 10.) break;
                Test.TestTrue(TEXT("Pause holds cargo while drilling"), Belt.bPaused && Belt.Clock==Frozen &&
                    Belt.Arrivals.Num()==1 && Ore.Stored==2 && !Ore.Delivered);
                Press(EKeys::C);
                Step = EStep::Receive;
                break;
            case EStep::Receive:
                if (!Ore.Delivered) break;
                Test.TestTrue(TEXT("One credit at actual arrival"), Belt.Received==1 && Ore.Delivered==1 &&
                    FMath::IsNearlyEqual(Belt.Clock,InstalledAt+Ore.Cycle+Belt.Travel,.05));
                Test.AddInfo(FString::Printf(TEXT("Conveyor site %d: trip %.3f s, first credit at belt time %.3f s"),
                    Site+1,Belt.Travel,Belt.Clock));
                Shot(Site ? TEXT("ConveyorOuter") : TEXT("ConveyorInner"));
                Test.TestTrue(TEXT("First crate waits for a second"),Furnace.Stock==1 && !Furnace.Active());
                Step = EStep::Heat;
                break;
            case EStep::Heat:
                if (!Furnace.Active()) break;
                Test.TestTrue(TEXT("Second arrival starts furnace"),Ore.Delivered==2 && !Furnace.Stock &&
                    !Furnace.Ingots && Furnace.InProcess()==2);
                HeatingAt = M.Time;
                if (Site) Press(EKeys::C);
                Step = EStep::Pour;
                break;
            case EStep::Pour:
                if (Furnace.Progress() < .72) break;
                Test.TestTrue(TEXT("No credit while pouring"), !Furnace.Ingots && Belt.bPaused==bool(Site));
                Shot(Site ? TEXT("SmelterStoppedBelt") : TEXT("SmelterOverview"));
                Step = EStep::Cast;
                break;
            case EStep::Cast:
                if (!Furnace.Ingots) break;
                Test.TestTrue(TEXT("Committed batch finishes even with stopped belt"),Furnace.Ingots==1 &&
                    !Furnace.Active() && FMath::IsNearlyEqual(M.Time-HeatingAt,Furnace.Duration,.04));
                Test.AddInfo(FString::Printf(TEXT("Smelter site %d: started %.3f s, first ingot %.3f s"),
                    Site+1,HeatingAt,M.Time));
                Test.TestTrue(TEXT("Press commits one bar"),Ore.Workshop.Active() && !Ore.FreeIngots());
                if (Site) Test.TestTrue(TEXT("Inspect press at depot"),Pilot->ReturnToStart());
                Step = EStep::Pressing;
                break;
            case EStep::Pressing:
                if (Ore.Workshop.Progress()<.48) break;
                Test.TestTrue(TEXT("No rounds before press completes"), !Ore.Workshop.Cases && !Ore.Workshop.Stock);
                if (Site) Shot(TEXT("AmmoClose"));
                Step = Site ? EStep::WaitForOre : EStep::Result;
                break;
            case EStep::WaitForOre:
                if (M.Time < HeatingAt+5.) break;
                Test.TestTrue(TEXT("No new batch without deliveries"), Belt.bPaused && Ore.Delivered==2 &&
                    Furnace.Ingots==1 && !Furnace.Active());
                Shot(TEXT("SmelterWaiting"));
                Press(EKeys::C);
                Step = EStep::NextBatch;
                break;
            case EStep::NextBatch:
                if (!Furnace.Active()) break;
                Test.TestTrue(TEXT("Supply restarts production"),Ore.Delivered==4 && Furnace.Ingots==1);
                Step = EStep::Reset;
                break;
            case EStep::Result:
                if (Trial->IsRunning()) break;
                Test.TestTrue(TEXT("Wave ends with live freight in snapshot"), Trial->GetPhase()==ERampPhase::Victory &&
                    Trial->GetResult().IsSet() && !Trial->GetResult()->Mission.Ore.Belt.Arrivals.IsEmpty() &&
                    Trial->GetResult()->Mission.Ore.Smelter.Ingots>0);
                Shot(TEXT("ConveyorResult"));
                Step = EStep::Reset;
                break;
            case EStep::Reset:
                Test.TestTrue(TEXT("Reset with moving freight"), !Belt.Arrivals.IsEmpty());
                Press(EKeys::R);
                Step = EStep::Check;
                break;
            case EStep::Check:
                Test.TestTrue(TEXT("Reset clears only current freight"), !Belt.Travel && !Belt.Received &&
                    Belt.Arrivals.IsEmpty() && !Ore.Delivered && Trial->GetConveyor()->IsHidden() &&
                    !Furnace.Active() && !Furnace.Stock && !Furnace.Ingots &&
                    Trial->GetPreviousResult().IsSet() && Trial->GetPreviousResult()->Mission.Ore.Belt.Received>0 &&
                    Trial->GetPreviousResult()->Mission.Ore.Smelter.Ingots>0);
                if (!Site)
                {
                    Site = 1;
                    Step = EStep::Launch;
                    break;
                }
                Press(EKeys::E);
                Trial->ToggleSite(0);
                Trial->ToggleSite(1);
                Step = EStep::Done;
                break;
            case EStep::Done:
                Test.TestFalse(TEXT("Manual tests can start fresh"),M.bOutpost);
                return true;
            }
            return false;
        }
    private:
        FAutomationTestBase& Test;
        TWeakObjectPtr<ARampEncounter> Trial;
        EStep Step = EStep::Setup;
        int32 Site = 0;
        double Start = 0., InstalledAt = 0., ShortTravel = 0., Frozen = 0., HeatingAt = 0.;
    };
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FConveyorField, "Nachtschicht.Outpost.Conveyor",
    EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FConveyorField::RunTest(const FString& Parameters)
{
    ADD_LATENT_AUTOMATION_COMMAND(FConveyorRun(*this));
    return true;
}
#endif
