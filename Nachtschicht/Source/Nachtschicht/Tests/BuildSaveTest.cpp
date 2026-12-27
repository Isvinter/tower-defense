#include "../RampCheckpoint.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "../AlienRunner.h"
#include "../NachtschichtPilot.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/AutomationTest.h"

namespace
{
    class FBuildSaveRun : public IAutomationLatentCommand
    {
        enum class EStep { Setup, Place, Start, Breach, Save, Reset, Remove, Load, Verify, Repair, Restart, Clear, Done };
    public:
        explicit FBuildSaveRun(FAutomationTestBase& InTest) : Test(InTest) {}

        bool Update() override
        {
            UWorld* World = GEngine->GetCurrentPlayWorld();
            auto* PC = World ? World->GetFirstPlayerController() : nullptr;
            auto* Pilot = PC ? Cast<ANachtschichtPilot>(PC->GetPawn()) : nullptr;
            if (World && !Trial.IsValid())
                Trial = Cast<ARampEncounter>(UGameplayStatics::GetActorOfClass(World,ARampEncounter::StaticClass()));
            if (!Pilot || !Trial.IsValid() || !GIsAutomationTesting ||
                (Step!=EStep::Setup && World->GetTimeSeconds()-Began>45.))
            {
                Test.AddError(FString::Printf(TEXT("Wall save stalled at step %d"),int32(Step)));
                return true;
            }
            auto Press = [PC](FKey Key)
            {
                PC->InputKey(FInputKeyEventArgs::CreateSimulated(Key,IE_Pressed,1.f));
                PC->InputKey(FInputKeyEventArgs::CreateSimulated(Key,IE_Released,0.f));
            };
            const auto& M = Trial->GetMission();
            const auto& Job = Trial->GetOrder();
            const auto& Walls = Trial->GetWalls();
            const FVector Site(-500,-2700,0);
            auto Solid = [&]()
            {
                return World->LineTraceTestByChannel(Site+FVector(0,-100,130),Site+FVector(0,100,130),ECC_Pawn);
            };
            switch (Step)
            {
            case EStep::Setup:
                Began = World->GetTimeSeconds();
                if (Trial->IsDrill()) Trial->ToggleDrill();
                for (int32 I=0; I<4; ++I) if (Trial->IsBuilt(I)) Trial->ToggleSite(I);
                Trial->ToggleSite(0);
                Trial->ToggleSite(2);
                if (Trial->IsDefenseEnabled()) Press(EKeys::T);
                if (!Trial->HasBreaker()) Press(EKeys::G);
                Pilot->TestAimPoint = Site;
                Press(EKeys::M);
                Step = EStep::Place;
                break;
            case EStep::Place:
                Press(EKeys::LeftMouseButton);
                Step = EStep::Start;
                break;
            case EStep::Start:
                Pilot->TestAimPoint.Reset();
                if (Job.IsSet()) break;
                if (!Test.TestTrue(TEXT("Built wall"),Walls.Num()==1 && Solid())) return true;
                Press(EKeys::SpaceBar);
                Step = EStep::Breach;
                break;
            case EStep::Breach:
                if (!Job.IsSet() || !Job->IsRebuild() || Job->Progress()<.3f || Job->bPaused) break;
                Press(EKeys::F6);
                Step = EStep::Save;
                break;
            case EStep::Save:
            {
                FRampCheckpoint Saved;
                if (!Test.TestTrue(TEXT("Saved incomplete repair"),Saved.Read() && Saved.Order.IsSet() &&
                    Saved.Order->IsRebuild() && Saved.Walls.Num()==1 && !Saved.Walls[0].Health)) return true;
                Elapsed = Saved.Order->Elapsed;
                SavedTime = Saved.Mission.Time;
                Press(EKeys::R);
                Step = EStep::Reset;
                break;
            }
            case EStep::Reset:
                Press(EKeys::G);
                Pilot->TestAimPoint = Site;
                Press(EKeys::M);
                Step = EStep::Remove;
                break;
            case EStep::Remove:
                Press(EKeys::RightMouseButton);
                Step = EStep::Load;
                break;
            case EStep::Load:
                Pilot->TestAimPoint.Reset();
                Test.TestTrue(TEXT("Removed original geometry"),Walls.IsEmpty() && !Solid() && !Trial->HasBreaker());
                Press(EKeys::F7);
                Step = EStep::Verify;
                break;
            case EStep::Verify:
                if (!Test.TestTrue(TEXT("Restored nonblocking breach and drone"),Walls.Num()==1 && !Solid() &&
                    Job.IsSet() && Job->RebuildIndex==0 && FMath::IsNearlyEqual(Job->Elapsed-Elapsed,M.Time-SavedTime,1.e-5) &&
                    Trial->GetRunners()[0].Actor->IsBreaker() && Trial->AutoRebuild() && M.Breaches==1)) return true;
                Step = EStep::Repair;
                break;
            case EStep::Repair:
                if (!M.Rebuilt) break;
                Test.TestTrue(TEXT("Exactly one restored segment blocks the path"),M.Rebuilt==1 && Walls.Num()==1 &&
                    Walls[0].Target.Health==100 && !Job.IsSet() && Solid() && Trial->UsesDetour());
                Test.AddInfo(FString::Printf(TEXT("Wall checkpoint %.3f, restored at %.3f"),SavedTime,M.Time));
                Press(EKeys::R);
                Step = EStep::Restart;
                break;
            case EStep::Restart:
                Press(EKeys::T);
                Press(EKeys::G);
                Pilot->TestAimPoint = Site;
                Press(EKeys::M);
                Step = EStep::Clear;
                break;
            case EStep::Clear:
                Press(EKeys::RightMouseButton);
                Step = EStep::Done;
                break;
            case EStep::Done:
                Pilot->TestAimPoint.Reset();
                Trial->ToggleSite(0);
                Trial->ToggleSite(2);
                Test.TestTrue(TEXT("Clean plan after wall save"),Walls.IsEmpty() && !Trial->HasBreaker());
                return true;
            }
            return false;
        }
    private:
        FAutomationTestBase& Test;
        TWeakObjectPtr<ARampEncounter> Trial;
        EStep Step = EStep::Setup;
        double Began = 0., Elapsed = 0., SavedTime = 0.;
    };
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FBuildSaveTest, "Nachtschicht.Outpost.BuildSave",
    EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FBuildSaveTest::RunTest(const FString& Parameters)
{
    ADD_LATENT_AUTOMATION_COMMAND(FBuildSaveRun(*this));
    return true;
}
#endif
