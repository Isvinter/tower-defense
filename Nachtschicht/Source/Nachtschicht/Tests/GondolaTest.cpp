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
    FRampMission M;
    auto& Ride = M.Gondola;
    Ride.bEnabled = true;
    M.Advance(1.999,true);
    TestTrue(TEXT("Until departure all stock remains below"), Ride.Valley()==8 && !Ride.Cargo() && !Ride.Summit());
    M.Advance(.001,true);
    TestTrue(TEXT("Dispatch debits the valley"), Ride.Valley()==4 && Ride.Cargo()==4 && !Ride.Summit());
    M.Advance(8.999,true);
    TestTrue(TEXT("No early credit or survey"), !M.ObjectiveDone() && !M.HasSample() && !Ride.Summit());
    M.Advance(.001,true);
    TestTrue(TEXT("Dock transfers once"), M.ObjectiveDone() && Ride.Summit()==4 && !Ride.Cargo() && Ride.Position()==1.);
    M.Advance(5.,true);
    TestTrue(TEXT("Empty return"), Ride.Position()>0. && Ride.Position()<1. && !Ride.Cargo() && Ride.Summit()==4);
    M.Advance(6.,true);
    TestTrue(TEXT("Second departure"), Ride.Valley()==0 && Ride.Cargo()==4 && Ride.Summit()==4);
    M.Advance(200.,false);
    TestTrue(TEXT("No invented third shipment"), Ride.Done() && !Ride.Cargo() && Ride.Summit()==8 && Ride.Position()==0.);
    TestFalse(TEXT("Reject clock beyond end"), FGondola{true,false,42.}.Valid(50.));
    TestFalse(TEXT("Reject clock ahead of combat"), FGondola{true,false,5.}.Valid(4.));
    M = {};
    M.Gondola.bEnabled = M.Gondola.bPaused = true;
    M.Advance(60.,true);
    TestTrue(TEXT("Holding the winch does not freeze the deadline"),
        M.Resolve(ERampPhase::Approach,true,true,false)==ERampPhase::TimedOut);
    return true;
}

namespace
{
    class FGondolaRun : public IAutomationLatentCommand
    {
        enum class EStep { Setup, Plan, Preview, Start, Depart, Halfway, Stop, Save, Resume, Arrive, Return,
            Reset, Deselect, Load, Verify, Second, End, Cleanup, Done };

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
            if (Step!=EStep::Setup && World->GetTimeSeconds()-Start>90.)
            {
                Test.AddError(FString::Printf(TEXT("Gondola stalled in step %d at %.3f, clock %.3f, %s"),
                    int32(Step),M.Time,Ride.Clock,*Trial->GetSaveNotice()));
                return true;
            }
            if (Ride.bEnabled && Ride.Valley()+Ride.Cargo()+Ride.Summit()!=8)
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
                Test.TestTrue(TEXT("Full valley stock and empty carrier"),Ride.bEnabled && Ride.Valley()==8 &&
                    !Line->IsHidden() && !Ride.Clock && !Ride.Cargo());
                Lower = Line->CarLocation();
                Shot(TEXT("FreightPlan"));
                break;
            case EStep::Start:
                Press(EKeys::SpaceBar);
                break;
            case EStep::Depart:
                if (Ride.Clock<1.6) return false;
                Test.TestTrue(TEXT("Freight view"),Pilot->IsOverview() && !Ride.Cargo());
                for (bool bSummit : {false,true})
                {
                    const FVector Dock = Line->DockLocation(bSummit);
                    FHitResult Hit;
                    Test.TestTrue(TEXT("Both decks support the suit"),World->LineTraceSingleByChannel(Hit,
                        Dock+FVector(0,0,300),Dock-FVector(0,0,40),ECC_Pawn) && Hit.GetActor()==Line);
                }
                Shot(TEXT("FreightValley"));
                break;
            case EStep::Halfway:
                if (Ride.Clock<6.45) return false;
                Test.TestTrue(TEXT("Loaded climb"),Ride.Valley()==4 && Ride.Cargo()==4 && !Ride.Summit() &&
                    Line->CarLocation().Z>Lower.Z+270.);
                Shot(TEXT("FreightClimb"));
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
                    Ride.Clock==Saved.Mission.Gondola.Clock && !Ride.Summit());
                Press(EKeys::K);
                break;
            case EStep::Arrive:
                if (Ride.Clock<Ride.Arrive)
                {
                    if (Ride.Summit() || Ride.Cargo()!=4) return Fail(TEXT("Early transfer"));
                    return false;
                }
                Test.TestTrue(TEXT("Only the summit receives this batch"),Ride.Summit()==4 && !Ride.Cargo() &&
                    Ride.Valley()==4 && M.ObjectiveDone() && !M.Ore.Delivered && Ride.Clock<Ride.Arrive+.04);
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
                Test.TestTrue(TEXT("Restart reclaims both batches"),Ride.Valley()==8 && !Ride.Clock && !Ride.bPaused &&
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
                    Ride.Cargo()==4 && Ride.Valley()==4 && !Ride.Summit() &&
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
                Test.TestTrue(TEXT("Second shipment accounted for"),!Ride.Valley() && !Ride.Cargo() && Ride.Summit()==8);
                break;
            case EStep::End:
                if (Trial->IsRunning()) return false;
                Test.TestTrue(TEXT("Defense and delivery win without a survey"),
                    Trial->GetPhase()==ERampPhase::Victory && !M.HasSample() && Ride.Done() &&
                    Trial->GetResult().IsSet() && Trial->GetResult()->Mission.Gondola.Summit()==8);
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
