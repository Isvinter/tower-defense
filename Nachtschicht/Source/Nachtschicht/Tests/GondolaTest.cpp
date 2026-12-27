#include "../RampCheckpoint.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "../FreightLine.h"
#include "../NachtschichtPilot.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/AutomationTest.h"
#include "UnrealClient.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FGondolaRules, "Nachtschicht.Supply.Handoffs",
    EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FGondolaRules::RunTest(const FString& Parameters)
{
    FGondola Continuous;
    Continuous.bEnabled = true;
    Continuous.Advance(16.);
    TestTrue(TEXT("Loading begins with the fourth arrival"),Continuous.Valley()==4 && !Continuous.Clock);
    Continuous.Advance(2.);
    TestTrue(TEXT("First dispatch after 18 seconds"),Continuous.Cargo()==4 && !Continuous.Valley());
    Continuous.Advance(9.);
    TestTrue(TEXT("First delivery after 27 seconds"),Continuous.Summit()==4 && Continuous.Valley()==2);

    FRampMission M;
    auto& Ride = M.Gondola;
    Ride.bEnabled = true;
    M.Advance(3.5,true);
    TestTrue(TEXT("First stroke is in the pipe"),Ride.InPipe() && !Ride.Valley() && !Ride.Clock);
    Ride.bPumpOff = true;
    M.Advance(5.,true);
    TestTrue(TEXT("Pipe drains once during shutdown"),Ride.Valley()==1 && !Ride.FillTime);
    Ride.bPumpOff = false;
    M.Advance(13.999,true);
    TestTrue(TEXT("Four full vessels still on deck"),Ride.Valley()==4 && !Ride.Cargo() && !Ride.Summit());
    M.Advance(.001,true);
    TestTrue(TEXT("Debit at dispatch"),!Ride.Valley() && Ride.Cargo()==4);
    M.Advance(8.999,true);
    TestTrue(TEXT("No early credit or survey"),!M.ObjectiveDone() && !M.HasSample() && !Ride.Summit());
    M.Advance(.001,true);
    TestTrue(TEXT("Transfer once at dock"),Ride.Summit()==4 && !Ride.Cargo() && Ride.Position()==1.);
    Ride.bPaused = true;
    M.Advance(60.,false);
    TestTrue(TEXT("Full buffer blocks the pump without accumulating work"),
        Ride.Valley()==8 && !Ride.FillTime && Ride.Received==12 && Ride.Summit()==4);
    Ride.bPaused = false;
    M.Advance(11.,false);
    TestTrue(TEXT("Next departure releases capacity"),Ride.Valley()==4 && Ride.Cargo()==4 && !Ride.FillTime);
    M.Advance(1.5,false);
    Ride.bPumpOff = true;
    M.Advance(25.,false);
    TestTrue(TEXT("Next trip uses the other batch and preserves partial stroke"),
        Ride.FillTime==1.5 && !Ride.Valley() && Ride.Cargo()==4 && Ride.Summit()==8);
    Ride.bPumpOff = false;
    M.Advance(2.5,false);
    TestTrue(TEXT("Complete the interrupted stroke"),Ride.Valley()==1 && !Ride.FillTime);
    FGondola Small = Ride;
    Ride.Advance(120.);
    for (int32 I=0; I<14400; ++I) Small.Advance(1./120.);
    TestTrue(TEXT("Long updates preserve every handoff"),Small.Received==Ride.Received &&
        Small.Summit()==Ride.Summit() && Small.Valley()==Ride.Valley() && Small.Clock==Ride.Clock);
    Ride.Received = Ride.Summit()+Ride.Cargo()+9;
    TestFalse(TEXT("Reject overflowing buffer"),Ride.Valid(500.));
    Ride.Received = 0;
    TestFalse(TEXT("Reject unaccounted freight"),Ride.Valid(500.));
    M = {};
    M.bLongWave = true;
    M.Gondola.bEnabled = M.Gondola.bPaused = true;
    M.Advance(61.,true);
    TestTrue(TEXT("Time to experiment beyond the short deadline"),
        M.Resolve(ERampPhase::Approach,true,false,false)==ERampPhase::Approach);
    M.Advance(119.,true);
    TestTrue(TEXT("Pause cannot stop the long deadline"),
        M.Resolve(ERampPhase::Approach,true,true,false)==ERampPhase::TimedOut);
    return true;
}

namespace
{
    class FGondolaRun : public IAutomationLatentCommand
    {
        enum class EStep { Setup, Plan, Preview, Short, Start, Depart, Pipe, Full, Release, Halfway, Stop, Save, Resume, Arrive, Return,
            Reset, Deselect, Load, Verify, Second, LateSave, Rewind, LateVerify, End, Cleanup, Done };

    public:
        explicit FGondolaRun(FAutomationTestBase& InTest) : Test(InTest) {}

        bool Update() override
        {
            UWorld* World = GEngine->GetCurrentPlayWorld();
            auto* PC = World ? World->GetFirstPlayerController() : nullptr;
            auto* Pilot = PC ? Cast<ANachtschichtPilot>(PC->GetPawn()) : nullptr;
            if (World && !Trial.IsValid())
                Trial = Cast<ARampEncounter>(UGameplayStatics::GetActorOfClass(World,ARampEncounter::StaticClass()));
            if (!Pilot || !Trial.IsValid() || !Trial->GetFreightLine() || !GIsAutomationTesting)
            {
                Test.AddError(TEXT("Run in automation on L_Rampe."));
                return true;
            }
            auto Press = [PC](FKey Key)
            {
                PC->InputKey(FInputKeyEventArgs::CreateSimulated(Key,IE_Pressed,1.f));
                PC->InputKey(FInputKeyEventArgs::CreateSimulated(Key,IE_Released,0.f));
            };
            auto Shot = [](const TCHAR* Name)
            {
                if (FParse::Param(FCommandLine::Get(),TEXT("GondolaScreenshots")))
                    FScreenshotRequest::RequestScreenshot(Name,false,false);
            };
            const auto& M = Trial->GetMission();
            const auto& Ride = M.Gondola;
            const auto* Line = Trial->GetFreightLine();
            if (Step!=EStep::Setup && World->GetTimeSeconds()-Start>250.)
            {
                Test.AddError(FString::Printf(TEXT("Gondola stalled in step %d at %.3f, clock %.3f, %s"),
                    int32(Step),M.Time,Ride.Clock,*Trial->GetSaveNotice()));
                return true;
            }
            if (Ride.bEnabled && Ride.Valley()+Ride.Cargo()+Ride.Summit()!=Ride.Received)
            {
                Test.AddError(TEXT("Lost or duplicated condensate"));
                return true;
            }
            switch (Step)
            {
            case EStep::Setup:
                Start = World->GetTimeSeconds();
                if (FParse::Param(FCommandLine::Get(),TEXT("ResumeGondolaTest")))
                {
                    if (!Test.TestTrue(TEXT("Previous process saved a gondola"),Saved.Read() &&
                        Saved.Mission.Gondola.Cargo()==4)) return true;
                    Step = EStep::Load;
                    return false;
                }
                if (Trial->IsDrill()) Trial->ToggleDrill();
                for (int32 I=0; I<4; ++I) if (Trial->IsBuilt(I)) Trial->ToggleSite(I);
                Trial->ToggleSite(0);
                Trial->ToggleSite(1);
                if (!Trial->IsDefenseEnabled()) Press(EKeys::T);
                if (M.bOutpost) Press(EKeys::E);
                break;
            case EStep::Plan:
                Test.TestTrue(TEXT("Optional line starts hidden"),Line->IsHidden() && !Ride.bEnabled);
                Press(EKeys::K);
                break;
            case EStep::Preview:
                Test.TestTrue(TEXT("Empty pier and long test by default"),Ride.bEnabled && !Ride.Valley() &&
                    !Line->IsHidden() && !Ride.Clock && !Ride.Cargo() && Trial->Total()==40);
                Press(EKeys::U);
                break;
            case EStep::Short:
                Test.TestTrue(TEXT("Optional short schedule"),Trial->Total()==12 && M.Deadline()==60.);
                Press(EKeys::U);
                Lower = Line->CarLocation();
                break;
            case EStep::Start:
                Shot(TEXT("FreightPlan"));
                Press(EKeys::SpaceBar);
                break;
            case EStep::Depart:
                if (M.Time<1.6) return false;
                Test.TestTrue(TEXT("Freight view"),Pilot->IsOverview() && !Ride.Cargo());
                for (bool bSummit : {false,true})
                {
                    const FVector Dock = Line->DockLocation(bSummit);
                    FHitResult Hit;
                    Test.TestTrue(TEXT("Both decks support the suit"),World->LineTraceSingleByChannel(Hit,
                        Dock+FVector(0,0,300),Dock-FVector(0,0,40),ECC_Pawn) && Hit.GetActor()==Line);
                }
                Press(EKeys::K);
                break;
            case EStep::Pipe:
                if (Ride.FillTime<3.45) return false;
                Test.TestTrue(TEXT("Independent pump feeds stopped gondola"),Ride.bPaused && Ride.InPipe());
                Shot(TEXT("PumpFlow"));
                break;
            case EStep::Full:
                if (M.Time<33.) return false;
                Test.TestTrue(TEXT("Pump stops at eight"),Ride.Full() && !Ride.FillTime && !Ride.Clock);
                Shot(TEXT("PumpFull"));
                break;
            case EStep::Release:
                Press(EKeys::K);
                break;
            case EStep::Halfway:
                if (Ride.Clock<6.45) return false;
                Test.TestTrue(TEXT("Loaded climb"),Ride.Valley()==5 && Ride.Cargo()==4 && !Ride.Summit() &&
                    Line->CarLocation().Z>Lower.Z+270.);
                Shot(TEXT("FreightClimb"));
                Press(EKeys::P);
                Press(EKeys::K);
                break;
            case EStep::Stop:
                Frozen = Line->CarLocation();
                Press(EKeys::F6);
                break;
            case EStep::Save:
                if (!Test.TestTrue(TEXT("Saved at midspan"),Saved.Read() && Saved.Mission.Gondola.bPaused &&
                    Saved.Mission.Gondola.Cargo()==4)) return true;
                break;
            case EStep::Resume:
                if (M.Time<Saved.Mission.Time+.5) return false;
                Test.TestTrue(TEXT("Only combat clock advances"),Frozen.Equals(Line->CarLocation(),.01) &&
                    Ride.Clock==Saved.Mission.Gondola.Clock && !Ride.Summit() && Ride.bPumpOff &&
                    Ride.FillTime==Saved.Mission.Gondola.FillTime);
                Press(EKeys::P);
                Press(EKeys::K);
                break;
            case EStep::Arrive:
                if (Ride.Clock<Ride.Arrive)
                {
                    if (Ride.Summit() || Ride.Cargo()!=4) return Fail(TEXT("Early transfer"));
                    return false;
                }
                Test.TestTrue(TEXT("Only the summit receives this batch"),Ride.Summit()==4 && !Ride.Cargo() &&
                    Ride.Valley()==6 && M.ObjectiveDone() && !M.Ore.Delivered && Ride.Clock<Ride.Arrive+.04);
                Test.AddInfo(FString::Printf(TEXT("First delivery at clock %.3f, wave %.3f, valley %d, summit %d"),
                    Ride.Clock,M.Time,Ride.Valley(),Ride.Summit()));
                Shot(TEXT("FreightSummit"));
                Step = bLoaded ? EStep::Second : EStep::Return;
                return false;
            case EStep::Return:
                if (Ride.Clock<(Ride.Return+Ride.Cycle)*.5) return false;
                Test.TestTrue(TEXT("Carrier returns empty"),Ride.Summit()==4 && !Ride.Cargo() &&
                    FMath::IsNearlyEqual(Ride.Position(),.5,.01) && Frozen.Equals(Line->CarLocation(),65.));
                Shot(TEXT("FreightReturn"));
                break;
            case EStep::Reset:
                Press(EKeys::R);
                break;
            case EStep::Deselect:
                Test.TestTrue(TEXT("Restart empties station"),!Ride.Received && !Ride.Clock && !Ride.bPaused &&
                    Lower.Equals(Line->CarLocation(),.01));
                Press(EKeys::K);
                break;
            case EStep::Load:
                Test.TestTrue(TEXT("No ghost line"),Line->IsHidden() && !Ride.bEnabled);
                Press(EKeys::F7);
                break;
            case EStep::Verify:
            {
                if (!Test.TestTrue(TEXT("Restore actual carrier, cargo and pause"),Ride.bEnabled && Ride.bPaused &&
                    !Line->IsHidden() && Pilot->IsOverview() && Ride.Clock==Saved.Mission.Gondola.Clock &&
                    Ride.Cargo()==4 && Ride.Valley()==5 && !Ride.Summit() && M.bLongWave &&
                    (Frozen.IsZero() || Frozen.Equals(Line->CarLocation(),.01)))) return true;
                // A fresh process has no pre-save position in memory. Confirm the
                // car is over the gorge, then measure drift from the restored pose.
                const FVector Mid = (Line->DockLocation(false)+Line->DockLocation(true))*.5;
                Test.TestTrue(TEXT("At midspan after load"),FVector::Dist2D(Line->CarLocation(),Mid)<65.);
                Frozen = Line->CarLocation();
                Shot(TEXT("FreightLoaded"));
                bLoaded = true;
                Step = EStep::Resume;
                return false;
            }
            case EStep::Second:
                if (Ride.Clock<31.) return false;
                Test.TestTrue(TEXT("Second shipment accounted for"),!Ride.Cargo() && Ride.Summit()==8);
                break;
            case EStep::LateSave:
                if (M.Time<102.) return false;
                Test.TestTrue(TEXT("More than twelve launches and spare magazines in use"),
                    Trial->GetLaunched()>12 && M.Magazines[0].SparesUsed+M.Magazines[1].SparesUsed>0);
                Press(EKeys::F6);
                break;
            case EStep::Rewind:
                if (M.Time<104.) return false;
                Press(EKeys::F7);
                break;
            case EStep::LateVerify:
                Test.TestTrue(TEXT("Late checkpoint restores longer schedule and ammo"),
                    Trial->Total()==40 && M.Time>=102. && M.Time<102.2 && Trial->GetLaunched()==25);
                if (!Saved.Write()) return Fail(TEXT("Keep the original midspan test slot"));
                Shot(TEXT("PumpLate"));
                break;
            case EStep::End:
                if (Trial->IsRunning()) return false;
                Test.TestTrue(TEXT("Defense and delivery win without a survey"),
                    Trial->GetPhase()==ERampPhase::Victory && !M.HasSample() && Trial->GetLaunched()==40 &&
                    M.Time>165. && Trial->GetResult().IsSet() && Trial->GetResult()->Mission.Gondola.Summit()>=28);
                Test.AddInfo(FString::Printf(TEXT("Pump trial %.3f s, launched %d, core %d, received %d, valley %d, car %d, summit %d, spares %d/%d"),
                    M.Time,Trial->GetLaunched(),Trial->GetCore().Health,Ride.Received,Ride.Valley(),Ride.Cargo(),Ride.Summit(),
                    M.Magazines[0].SparesUsed,M.Magazines[1].SparesUsed));
                Shot(TEXT("FreightResult"));
                break;
            case EStep::Cleanup:
                Press(EKeys::R);
                break;
            case EStep::Done:
                Press(EKeys::K);
                Trial->ToggleSite(0);
                Trial->ToggleSite(1);
                return true;
            }
            Step = EStep(int32(Step)+1);
            return false;
        }
    private:
        bool Fail(const TCHAR* Message) { Test.AddError(Message); return true; }
        FAutomationTestBase& Test;
        TWeakObjectPtr<ARampEncounter> Trial;
        EStep Step = EStep::Setup;
        double Start = 0.;
        bool bLoaded = false;
        FVector Lower = FVector::ZeroVector, Frozen = FVector::ZeroVector;
        FRampCheckpoint Saved;
    };
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FGondolaField, "Nachtschicht.Supply.Gondola",
    EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FGondolaField::RunTest(const FString& Parameters)
{
    ADD_LATENT_AUTOMATION_COMMAND(FGondolaRun(*this));
    return true;
}
#endif
