#include "../RampEncounter.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "../Autocannon.h"
#include "../NachtschichtPilot.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/AutomationTest.h"
#include "UnrealClient.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FAmmoRules, "Nachtschicht.Outpost.AmmoRules",
    EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FAmmoRules::RunTest(const FString& Parameters)
{
    FOreProduction Ore;
    auto& Press = Ore.Workshop;
    Ore.Smelter.Receive(6);
    Ore.Advance(3.,false);
    TestTrue(TEXT("First bar committed exactly at pour completion"),Ore.Smelter.Ingots==1 &&
        !Ore.FreeIngots() && Press.Remaining==Press.Duration && !Press.Stock);
    Ore.Advance(1.99,false);
    TestTrue(TEXT("No early ammunition"),!Press.Stock && Press.Active());
    auto Small = Ore;
    Ore.Advance(20.,false);
    for (int32 I=0; I<2400; ++I) Small.Advance(1./120.,false);
    TestTrue(TEXT("Full store keeps unused bars"),Press.Stock==60 && !Press.Active() &&
        Ore.FreeIngots()==2 && Small.FreeIngots()==2 && Small.Workshop.Stock==Press.Stock);
    FTurretMagazine A, B;
    A.Rounds = A.Capacity/2 + 1;
    Press.Supply(A,B,1.);
    TestTrue(TEXT("Hold stock until half-empty"), Press.Stock==60 && !A.Received);
    A.Spend();
    Press.Supply(A,B,2.);
    TestTrue(TEXT("Cap magazine, keep surplus"),A.Rounds==A.Capacity && Press.Stock==12 && !B.Received);
    B.Rounds = 0;
    TestFalse(TEXT("Dry fire blocked"),B.Spend());
    Press.Supply(A,B,3.);
    TestTrue(TEXT("An empty gun can resume"), B.Received==12 && B.Spend() && B.Rounds==11 && !Press.Stock);
    Ore.Advance(Press.Duration,false);
    TestTrue(TEXT("Use another bar when store empties"), Press.Stock==60 && Ore.FreeIngots()==1);
    A.Rounds = 9;
    Press.Supply(A,B,4.);
    TestTrue(TEXT("Lower magazine first, share scarce stock"),A.Rounds==40 && B.Rounds==40 &&
        A.Received+B.Received==Press.Issued() && Press.Issued()==120 && !Press.Stock);
    Press.Supply(A,B,5.);
    TestTrue(TEXT("No duplicate transfer"), A.Rounds==40 && B.Rounds==40);
    return true;
}

namespace
{
    // Same physical walk and short magazines twice. Isolate only the drill
    // on the first run, leave the supply chain connected on the second.
    class FAmmoRun : public IAutomationLatentCommand
    {
        enum class EStep { Setup, Kit, Load, Launch, Walk, Turn, Stop, Survey, Build,
            Route, Connect, Switch, Fight, Result, Reset, Done };
    public:
        explicit FAmmoRun(FAutomationTestBase& InTest) : Test(InTest) {}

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
            auto Key = [PC](FKey Button, bool bDown)
            {
                PC->InputKey(FInputKeyEventArgs::CreateSimulated(Button,bDown ? IE_Pressed : IE_Released,bDown ? 1.f : 0.f));
            };
            auto Press = [&](FKey Button) { Key(Button,true); Key(Button,false); };
            auto Shot = [](const TCHAR* Name)
            {
                if (FParse::Param(FCommandLine::Get(),TEXT("OutpostScreenshots")))
                    FScreenshotRequest::RequestScreenshot(Name,false,false);
            };
            const auto& M = Trial->GetMission();
            const auto& Shop = M.Ore.Workshop;
            const auto& A = M.Magazines[0];
            const auto& B = M.Magazines[1];
            const FVector P = Pilot->GetActorLocation();
            if (Step!=EStep::Setup && World->GetTimeSeconds()-Start>130.)
            {
                for (FKey Button : {EKeys::S,EKeys::D,EKeys::W}) Key(Button,false);
                Test.AddError(FString::Printf(TEXT("Ammo test stalled at step %d"),int32(Step)));
                return true;
            }
            if (Trial->IsRunning())
            {
                if (M.Ore.FreeIngots()<0 || A.Received+B.Received!=Shop.Issued() ||
                    A.Rounds+Trial->GetTurret(0)->GetShotsFired()!=M.StartingRounds()+A.Received ||
                    B.Rounds+Trial->GetTurret(1)->GetShotsFired()!=M.StartingRounds()+B.Received)
                {
                    Test.AddError(TEXT("Round or ingot balance failed"));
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
                Step = EStep::Kit;
                break;
            case EStep::Kit:
                if (!M.bOutpost) Press(EKeys::E);
                Step = EStep::Load;
                break;
            case EStep::Load:
                Test.TestTrue(TEXT("Default full load"), M.bOutpost && M.StartingRounds()==96);
                Press(EKeys::N);
                Step = EStep::Launch;
                break;
            case EStep::Launch:
                Test.TestEqual(TEXT("Short load for both trials"),M.StartingRounds(),72);
                Press(EKeys::SpaceBar);
                Step = EStep::Walk;
                break;
            case EStep::Walk:
                if (M.Time<.5) break;
                Press(EKeys::N);
                Key(EKeys::S,true);
                Key(EKeys::D,true);
                Step = EStep::Turn;
                break;
            case EStep::Turn:
                if (P.X<3160) break;
                Key(EKeys::S,false);
                Key(EKeys::W,true);
                Step = EStep::Stop;
                break;
            case EStep::Stop:
                if (P.Y > -1690) break;
                Key(EKeys::W,false);
                Key(EKeys::D,false);
                Step = EStep::Survey;
                break;
            case EStep::Survey:
                if (!M.ChoosingSite()) break;
                Press(EKeys::E);
                Step = EStep::Build;
                break;
            case EStep::Build:
                if (!M.StationAt) break;
                Press(EKeys::L);
                Step = EStep::Route;
                break;
            case EStep::Route:
                if (M.UnpoweredSeconds<1.) break;
                Step = EStep::Connect;
                break;
            case EStep::Connect:
                Press(EKeys::Enter);
                Step = EStep::Switch;
                break;
            case EStep::Switch:
                Test.TestTrue(TEXT("Built line and locked load"),M.Powered() && M.bShortLoad);
                if (!bSupply) Press(EKeys::P);
                Step = EStep::Fight;
                break;
            case EStep::Fight:
                if (!bSupply && !A.Rounds && !B.Rounds && !bEmpty)
                {
                    bEmpty = true;
                    Shot(TEXT("AmmoEmpty"));
                }
                if (!bPressed && Shop.Progress()>.4)
                {
                    bPressed = true;
                    Shot(TEXT("AmmoPress"));
                }
                if (!FirstDelivery && Shop.Issued())
                {
                    FirstDelivery = M.Time;
                    Test.TestTrue(TEXT("First case reaches both magazines"),A.Received && B.Received &&
                        Shop.Issued()==Shop.CaseSize && !Shop.Stock);
                    Shot(TEXT("AmmoDelivery"));
                }
                if (Trial->IsRunning()) break;
                Test.TestTrue(TEXT("Wave snapshot"),Trial->GetResult().IsSet() && !Pilot->GetShots());
                if (bSupply)
                {
                    Test.TestTrue(TEXT("One working line saves the core"), Trial->GetPhase()==ERampPhase::Victory &&
                        bPressed && FirstDelivery>0. && A.Rounds && B.Rounds && M.Powered());
                    Shot(TEXT("AmmoResult"));
                }
                else Test.TestTrue(TEXT("No rounds conjured on outage"),bEmpty && !M.Powered() && !Shop.Cases &&
                    Trial->GetPhase()==ERampPhase::Defeat && !A.Rounds && !B.Rounds);
                Test.AddInfo(FString::Printf(TEXT("Ammo powered %d: delivered at %.3f, issued %d, remaining %d + %d, core %d at %.3f"),
                    int32(bSupply),FirstDelivery,Shop.Issued(),A.Rounds,B.Rounds,Trial->GetCore().Health,M.Time));
                Step = EStep::Result;
                break;
            case EStep::Result:
                Press(EKeys::R);
                Step = EStep::Reset;
                break;
            case EStep::Reset:
                Test.TestTrue(TEXT("Only history preserves ammo"), !Shop.Stock && !Shop.Active() && !Shop.Cases &&
                    !A.Received && !B.Received && Trial->GetPreviousResult().IsSet() &&
                    bool(Trial->GetPreviousResult()->Mission.Ore.Workshop.Issued())==bSupply);
                if (!bSupply)
                {
                    bSupply = true;
                    Step = EStep::Launch;
                    break;
                }
                Press(EKeys::E);
                Trial->ToggleSite(0);
                Trial->ToggleSite(1);
                Step = EStep::Done;
                break;
            case EStep::Done:
                Test.TestTrue(TEXT("Return to standard load"),!M.bOutpost && !M.bShortLoad);
                return true;
            }
            return false;
        }
    private:
        FAutomationTestBase& Test;
        TWeakObjectPtr<ARampEncounter> Trial;
        EStep Step = EStep::Setup;
        double Start = 0., FirstDelivery = 0.;
        bool bSupply = false, bEmpty = false, bPressed = false;
    };
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FAmmoField, "Nachtschicht.Outpost.AmmoField",
    EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FAmmoField::RunTest(const FString& Parameters)
{
    ADD_LATENT_AUTOMATION_COMMAND(FAmmoRun(*this));
    return true;
}
#endif
