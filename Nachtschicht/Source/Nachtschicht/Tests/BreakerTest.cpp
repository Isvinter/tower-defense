#include "../RampEncounter.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "../AlienRunner.h"
#include "../NachtschichtPilot.h"
#include "BreachLoad.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/AutomationTest.h"
#include "UnrealClient.h"

namespace
{
    class FBreakerTrial : public IAutomationLatentCommand
    {
        enum class EStep { Setup, Place, Wait, Start, Attack, Restored, Reset, Disabled, Abort,
                           Reinforce, Confirm, Print, Budget, Remove, Done };

    public:
        explicit FBreakerTrial(FAutomationTestBase& InTest) : Test(InTest) {}

        bool Update() override
        {
            auto* World = GEngine->GetCurrentPlayWorld();
            auto* PC = World ? World->GetFirstPlayerController() : nullptr;
            auto* Pilot = PC ? Cast<ANachtschichtPilot>(PC->GetPawn()) : nullptr;
            if (World && !Trial.IsValid())
                Trial = Cast<ARampEncounter>(UGameplayStatics::GetActorOfClass(World, ARampEncounter::StaticClass()));
            if (!Pilot || !Trial.IsValid() || !Trial->GetRunner())
            {
                Test.AddError(TEXT("Run on L_Rampe."));
                return true;
            }
            auto Press = [PC](const FKey& Key)
            {
                PC->InputKey(FInputKeyEventArgs::CreateSimulated(Key, IE_Pressed, 1.f));
                PC->InputKey(FInputKeyEventArgs::CreateSimulated(Key, IE_Released, 0.f));
            };
            auto Capture = [](const TCHAR* Id)
            {
                if (FParse::Param(FCommandLine::Get(),TEXT("WallScreenshots")))
                    FScreenshotRequest::RequestScreenshot(Id,false,false);
            };
            const auto& M = Trial->GetMission();
            const auto& Walls = Trial->GetWalls();
            const auto& Job = Trial->GetOrder();
            const auto& Group = Trial->GetRunners();
            const FVector Site(-500,-2700,0);
            auto Solid = [&](ECollisionChannel Channel)
            {
                return World->LineTraceTestByChannel(Site+FVector(0,-100,130),Site+FVector(0,100,130),Channel);
            };
            auto Fail = [&](const TCHAR* Message)
            {
                Pilot->TestAimPoint.Reset();
                Test.AddError(FString::Printf(TEXT("Breaker step %d at %.2fs: %s (%d started, %d lost, %d rebuilt)"),
                    int32(Step),M.Time,Message,Trial->GetLaunched(),M.Breaches,M.Rebuilt));
                return true;
            };
            if (Step!=EStep::Setup && World->GetTimeSeconds()-Start > 110.f) return Fail(TEXT("timeout"));
            switch (Step)
            {
            case EStep::Setup:
                Start = World->GetTimeSeconds();
                if (Trial->IsDrill()) Trial->ToggleDrill();
                for (int32 I=0; I<4; ++I) if (Trial->IsBuilt(I)) Trial->ToggleSite(I);
                Trial->ToggleSite(0);
                Trial->ToggleSite(2);
                if (Trial->IsDefenseEnabled()) Press(EKeys::T);
                Press(EKeys::G);
                Pilot->TestAimPoint = Site;
                Press(EKeys::M);
                Step = EStep::Place;
                break;
            case EStep::Place:
                Press(EKeys::LeftMouseButton);
                Step = EStep::Wait;
                break;
            case EStep::Wait:
                Pilot->TestAimPoint.Reset();
                if (Job.IsSet()) return false;
                if (Walls.Num()!=1 || !Trial->UsesDetour() || Trial->BreakerTarget()!=0 ||
                    !Trial->GetRunner()->IsBreaker() || !Trial->AutoRebuild()) return Fail(TEXT("target marking"));
                Original = Walls[0].Target.Sections[0];
                Capture(TEXT("BreakerPlan"));
                Step = EStep::Start;
                break;
            case EStep::Start:
                Load.Start(*Trial);
                if ((!Load.IsActive() && FParse::Param(FCommandLine::Get(),TEXT("WallScreenshots"))) ||
                    FParse::Param(FCommandLine::Get(),TEXT("BreachFollow"))) Press(EKeys::F);
                Press(EKeys::SpaceBar);
                Step = EStep::Attack;
                break;
            case EStep::Attack:
                if (Load.IsActive() && M.Time>8.5) Load.Report(Test);
                if (Pilot->IsTracking() && M.Time>8.6) Press(EKeys::B);
                if (M.Time < 3.2) return false;
                if (Group[0].bDetour || !Group[1].bDetour || Group[1].Actor->IsBreaker())
                    return Fail(TEXT("breaker and runner did not split"));
                if (!FirstHit && Walls[0].Target.Health==50)
                {
                    if (!Solid(ECC_Pawn) || Trial->GetAttackedWall()!=0) return Fail(TEXT("first ram"));
                    Capture(Load.IsActive() ? TEXT("BreakerLoad") : TEXT("BreakerRam"));
                    FirstHit = M.Time;
                }
                if (!M.Breaches) return false;
                if (!Breach)
                {
                    Breach = M.Time;
                    if (!FirstHit || FMath::Abs(Breach-FirstHit-1.1)>.09 || Job.IsSet())
                        return Fail(TEXT("second ram or premature repair"));
                }
                if (!M.Rebuilt)
                {
                    if (Solid(ECC_Pawn) || Solid(ECC_Visibility)) return Fail(TEXT("solid breach"));
                    if (Job.IsSet())
                    {
                        if (!Job->IsRebuild() || Job->RebuildIndex!=0) return Fail(TEXT("wrong blueprint"));
                        if (Job->bPaused)
                        {
                            if (PausedAt && PausedAt!=Job->Elapsed) return Fail(TEXT("progress during pause"));
                            PausedAt = Job->Elapsed;
                        }
                        if (!bPrint && Job->Progress()>.52f && !Job->bPaused)
                        {
                            bPrint = true;
                            Capture(TEXT("BreakerRebuild"));
                        }
                    }
                    return false;
                }
                if (Walls.Num()!=1 || !Original.IsValid() || Original.Get()!=Walls[0].Target.Sections[0] ||
                    !PausedAt || !bPrint || M.Rebuilt!=1 || !Trial->UsesDetour() || Walls[0].Target.Health!=100 ||
                    !Solid(ECC_Pawn) || !Solid(ECC_Visibility) || Trial->GetLaunched()!=4)
                    return Fail(TEXT("rebuild did not restore original segment"));
                Rebuilt = M.Time;
                Step = EStep::Restored;
                break;
            case EStep::Restored:
                if (Trial->GetLaunched()<5) return false;
                if (!Group[4].bDetour || Group[2].bDetour || Group[3].bDetour || M.Breaches!=1)
                    return Fail(TEXT("reinforcement route"));
                Test.AddInfo(FString::Printf(TEXT("Breaker: ram %.2f breach %.2f restored %.2f reinforcement %.2f"),
                    FirstHit,Breach,Rebuilt,M.Time));
                Press(EKeys::R);
                Step = EStep::Reset;
                break;
            case EStep::Reset:
                if (M.Breaches || M.Rebuilt || Job.IsSet() || Trial->BreakerTarget()!=0) return Fail(TEXT("reset"));
                Press(EKeys::H);
                Step = EStep::Disabled;
                break;
            case EStep::Disabled:
                if (Trial->AutoRebuild()) return Fail(TEXT("repair switch"));
                Press(EKeys::SpaceBar);
                Step = EStep::Abort;
                break;
            case EStep::Abort:
                if (M.Time<21.) return false;
                if (Job.IsSet() || M.Rebuilt || !M.Breaches || Solid(ECC_Pawn)) return Fail(TEXT("unwanted repair"));
                Press(EKeys::R);
                Step = EStep::Reinforce;
                break;
            case EStep::Reinforce:
                // Solo breaker against three successive segments. Two repair kits must suffice for exactly two.
                if (!Trial->IsDrill()) Press(EKeys::V);
                if (!Trial->AutoRebuild()) Press(EKeys::H);
                Pilot->TestAimPoint = FVector(-500,Walls.Num()==1 ? -3200 : -2200,0);
                Press(EKeys::M);
                Step = EStep::Confirm;
                break;
            case EStep::Confirm:
                if (!Trial->CanBuild()) return Fail(TEXT("reinforcement site"));
                Press(EKeys::LeftMouseButton);
                Step = EStep::Print;
                break;
            case EStep::Print:
                if (Job.IsSet()) return false;
                if (Walls.Num()==2) { Step = EStep::Reinforce; break; }
                if (Walls.Num()!=3 || Trial->BreakerTarget()!=1 || Trial->UsesDetour() ||
                    !FMath::IsNearlyEqual(Trial->GetWallRoute().BiteSeconds,6.6f,.001f))
                    return Fail(*FString::Printf(TEXT("solo prediction: walls %d target %d east %d delay %.4f"),
                        Walls.Num(),Trial->BreakerTarget(),Trial->UsesDetour(),Trial->GetWallRoute().BiteSeconds));
                Pilot->TestAimPoint.Reset();
                Press(EKeys::SpaceBar);
                Step = EStep::Budget;
                break;
            case EStep::Budget:
                if (M.Time<29.) return false;
                if (M.Breaches!=3 || M.Rebuilt!=2 || Job.IsSet() || Walls[2].Target.Health ||
                    !Walls[0].Target.Health || !Walls[1].Target.Health) return Fail(TEXT("repair budget"));
                Test.AddInfo(TEXT("Breaker: three breaches, two rebuilds, last gap remains open"));
                Press(EKeys::R);
                Step = EStep::Remove;
                break;
            case EStep::Remove:
                if (Trial->HasBreaker()) Press(EKeys::G);
                if (Trial->IsDrill()) Press(EKeys::V);
                Pilot->TestAimPoint = Walls.Last().Plan.Center();
                Press(EKeys::M);
                Step = EStep::Done;
                break;
            case EStep::Done:
                if (!Walls.IsEmpty())
                {
                    Press(EKeys::RightMouseButton);
                    if (Walls.Num()>1) Step = EStep::Remove;
                    return false;
                }
                Pilot->TestAimPoint.Reset();
                Trial->ToggleSite(0);
                Trial->ToggleSite(2);
                if (!Trial->IsDefenseEnabled()) Press(EKeys::T);
                Test.TestFalse(TEXT("Original runner restored"),Trial->GetRunner()->IsBreaker());
                return true;
            }
            return false;
        }
    private:
        FAutomationTestBase& Test;
        FBreachLoad Load;
        TWeakObjectPtr<ARampEncounter> Trial;
        TWeakObjectPtr<AActor> Original;
        EStep Step = EStep::Setup;
        double Start = 0., FirstHit = 0., Breach = 0., Rebuilt = 0., PausedAt = 0.;
        bool bPrint = false;
    };
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FWallBreaker, "Nachtschicht.Wall.Breaker",
    EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FWallBreaker::RunTest(const FString& Parameters)
{
    ADD_LATENT_AUTOMATION_COMMAND(FBreakerTrial(*this));
    return true;
}
#endif
