#include "../RampEncounter.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "../NachtschichtPilot.h"
#include "../OreConveyor.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/AutomationTest.h"
#include "UnrealClient.h"

namespace
{
    class FBeltCollisionRun : public IAutomationLatentCommand
    {
        enum class EStep { Setup, Launch, Scan, Build, Occupy, Wait, Release, Reload, Vacate,
            Depart, Turn, Mast, Return, Depot, Contact, Save, Reset, Load, Verify, Cleanup, Done };

    public:
        explicit FBeltCollisionRun(FAutomationTestBase& InTest) : Test(InTest) {}

        bool Update() override
        {
            UWorld* World = GEngine->GetCurrentPlayWorld();
            auto* PC = World ? World->GetFirstPlayerController() : nullptr;
            auto* Pilot = PC ? Cast<ANachtschichtPilot>(PC->GetPawn()) : nullptr;
            if (World && !Trial.IsValid())
                Trial = Cast<ARampEncounter>(UGameplayStatics::GetActorOfClass(World, ARampEncounter::StaticClass()));
            if (!Pilot || !Trial.IsValid() || !GIsAutomationTesting)
            {
                Test.AddError(TEXT("Run in automation on L_Rampe."));
                return true;
            }
            auto Press = [PC](FKey Key)
            {
                PC->InputKey(FInputKeyEventArgs::CreateSimulated(Key,IE_Pressed,1.f));
                PC->InputKey(FInputKeyEventArgs::CreateSimulated(Key,IE_Released,0.f));
            };
            const auto& M = Trial->GetMission();
            const auto* Belt = Trial->GetConveyor();
            const FVector P = Pilot->GetActorLocation();
            const double RailX = Site ? 3600. : 2850.;
            const FVector Dock(780,Site ? 2405. : 1880.,800);
            auto HitBelt = [&](FVector Foot, ECollisionChannel Channel = ECC_Pawn)
            {
                FHitResult Hit;
                return World->LineTraceSingleByChannel(Hit,Foot+FVector(0,0,350),Foot,Channel,
                    FCollisionQueryParams(NAME_None,false,Pilot)) && Hit.GetActor()==Belt;
            };
            auto BothSolid = [&]() { return HitBelt(Dock) && HitBelt({RailX,0,800}); };
            auto BothClear = [&]() { return !HitBelt(Dock) && !HitBelt({RailX,0,800}); };
            if (Step!=EStep::Setup && World->GetTimeSeconds()-Start>100.)
            {
                Test.AddError(FString::Printf(TEXT("Route %d stalled at step %d, %s, time %.2f"),
                    Site+1,int32(Step),*P.ToString(),M.Time));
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
                if (!M.bOutpost) Press(EKeys::E);
                break;
            case EStep::Launch:
                Press(EKeys::SpaceBar);
                Test.TestTrue(TEXT("Reach scanner"),Pilot->TeleportTo(Trial->GetScanCenter()+FVector(0,395,185),{}));
                break;
            case EStep::Scan:
                if (!M.ChoosingSite()) return false;
                if (Site) Press(EKeys::Q);
                break;
            case EStep::Build:
                Press(EKeys::E);
                break;
            case EStep::Occupy:
                // Stand across the future inside rail or inside the outer receiving gate.
                Test.TestTrue(TEXT("Enter construction area"),M.BuildStartedAt && M.OutpostSite==Site &&
                    Pilot->TeleportTo(Site ? Dock+FVector(0,0,185) : FVector(3000,0,985),{}));
                break;
            case EStep::Wait:
                if (M.Time<M.BuildStartedAt+5.25) return false;
                Test.TestTrue(TEXT("Occupied route delays activation without trapping the pilot"),
                    M.AwaitingActivation() && Belt && Belt->IsHidden() && Belt->OccupiedSection() && BothClear());
                if (FParse::Param(FCommandLine::Get(),TEXT("OutpostScreenshots")))
                    FScreenshotRequest::RequestScreenshot(Site ? TEXT("OccupiedGate") : TEXT("OccupiedRail"),false,false);
                Press(EKeys::F6);
                break;
            case EStep::Release:
                Test.TestTrue(TEXT("Vacate build"),Pilot->ReturnToStart());
                break;
            case EStep::Reload:
                Test.TestTrue(TEXT("Both structures active"),M.StationAt && BothSolid());
                Press(EKeys::F7);
                break;
            case EStep::Vacate:
                Test.TestTrue(TEXT("Load before activation removes collision"),M.AwaitingActivation() && BothClear());
                Test.TestTrue(TEXT("Return to depot"),Pilot->ReturnToStart());
                break;
            case EStep::Depart:
                Test.TestTrue(TEXT("Recommission without camera obstruction"),M.StationAt && BothSolid() &&
                    !HitBelt(Dock,ECC_Camera) && !HitBelt({RailX,0,800},ECC_Camera));
                Press(EKeys::L);
                Press(EKeys::Enter);
                Departed = M.Time;
                break;
            case EStep::Turn:
                if (P.X<3160) { Pilot->AddMovementInput(FVector::ForwardVector); return false; }
                break;
            case EStep::Mast:
                if (P.Y>-1690) { Pilot->AddMovementInput(-FVector::RightVector); return false; }
                Test.TestTrue(TEXT("Walk to live station"),Trial->AtStorage(Pilot) && !M.Ore.Belt.Arrivals.IsEmpty());
                Reached = M.Time;
                break;
            case EStep::Return:
                if (P.Y<2180) { Pilot->AddMovementInput(FVector::RightVector); return false; }
                break;
            case EStep::Depot:
                if (P.X>740) { Pilot->AddMovementInput(-FVector::ForwardVector); return false; }
                Test.TestTrue(TEXT("Walk back to depot"),Pilot->AtDepot() && M.Ore.Delivered>0);
                Returned = M.Time;
                Pilot->GetCharacterMovement()->StopMovementImmediately();
                Test.TestTrue(TEXT("Start on bridge"),Pilot->TeleportTo({3210,0,985},{}));
                break;
            case EStep::Contact:
                if (M.Time-Returned<1.)
                {
                    Pilot->AddMovementInput(FVector(Site ? 1 : -1,0,0));
                    return false;
                }
                Contact = P;
                Test.TestTrue(TEXT("Suit stops against rail at deck height"),
                    FMath::IsNearlyEqual(FMath::Abs(P.X-RailX),176.5,3.) && FMath::Abs(P.Z-977.)<4.);
                Press(EKeys::C);
                break;
            case EStep::Save:
                Test.TestTrue(TEXT("Stationary rail still solid"),M.Ore.Belt.bPaused && BothSolid());
                Press(EKeys::F6);
                break;
            case EStep::Reset:
                Press(EKeys::R);
                break;
            case EStep::Load:
                Test.TestTrue(TEXT("Reset clears rail and gate"),BothClear());
                Press(EKeys::F7);
                break;
            case EStep::Verify:
                Test.TestTrue(TEXT("Restore beside paused rail"),M.Ore.Belt.bPaused && BothSolid() &&
                    P.Equals(Contact,2.) && Pilot->GetCharacterMovement()->IsMovingOnGround());
                Test.AddInfo(FString::Printf(TEXT("Belt route %d: outbound %.3f s, return %.3f s, rail contact %s"),
                    Site+1,Reached-Departed,Returned-Reached,*P.ToString()));
                if (FParse::Param(FCommandLine::Get(),TEXT("OutpostScreenshots")))
                    FScreenshotRequest::RequestScreenshot(Site ? TEXT("OuterRail") : TEXT("InnerRail"),false,false);
                break;
            case EStep::Cleanup:
                Press(EKeys::R);
                break;
            case EStep::Done:
                if (!Site)
                {
                    Site = 1;
                    Step = EStep::Launch;
                    return false;
                }
                Press(EKeys::E);
                Trial->ToggleSite(0);
                Trial->ToggleSite(1);
                return true;
            }
            Step = EStep(int32(Step)+1);
            return false;
        }
    private:
        FAutomationTestBase& Test;
        TWeakObjectPtr<ARampEncounter> Trial;
        EStep Step = EStep::Setup;
        int32 Site = 0;
        double Start = 0., Departed = 0., Reached = 0., Returned = 0.;
        FVector Contact = FVector::ZeroVector;
    };
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FBeltCollisionTest, "Nachtschicht.Outpost.BeltCollision",
    EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FBeltCollisionTest::RunTest(const FString& Parameters)
{
    ADD_LATENT_AUTOMATION_COMMAND(FBeltCollisionRun(*this));
    return true;
}
#endif
