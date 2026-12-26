#include "../RampEncounter.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "../AlienRunner.h"
#include "../NachtschichtPilot.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/AutomationTest.h"
#include "UnrealClient.h"

namespace
{
    // One segment per approach, then reinforce direct, then reinforce east.
    // The last run tests two consecutive obstructions in reverse build order.
    class FBlockadeTrial : public IAutomationLatentCommand
    {
        enum class EStep { Setup, Aim, Preview, Build, LateStart, LateClosure, Wait, Start, Attack, Reset, Remove, Verify };
    public:
        explicit FBlockadeTrial(FAutomationTestBase& InTest) : Test(InTest) {}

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
            const FVector Sites[] = {{-500,-2700,0},{1500,-2700,0},{-500,-3200,0},{1500,-3200,0}};
            const auto& Walls = Trial->GetWalls();
            const auto& Mission = Trial->GetMission();
            const auto& Route = Trial->GetWallRoute();
            const float Now = World->GetTimeSeconds();
            auto Fail = [&](const TCHAR* Error)
            {
                Pilot->TestAimPoint.Reset();
                Test.AddError(FString::Printf(TEXT("Blockade step %d, built %d/%d, t %.2f, east %d, first %d: %s"),
                    int32(Step),Walls.Num(),Count,Mission.Time,Route.bEast,Route.First,Error));
                return true;
            };
            auto Solid = [&](int32 I, ECollisionChannel Channel)
            {
                return World->LineTraceTestByChannel(Sites[I]+FVector(0,-100,130),Sites[I]+FVector(0,100,130),Channel);
            };
            if (Step != EStep::Setup && Now-Start > 150.f) return Fail(TEXT("timeout"));
            switch (Step)
            {
            case EStep::Setup:
                Start = Now;
                if (Trial->IsDrill()) Trial->ToggleDrill();
                for (int32 I=0; I<4; ++I) if (Trial->IsBuilt(I)) Trial->ToggleSite(I);
                Trial->ToggleSite(0);
                Trial->ToggleSite(2);
                if (Trial->IsDefenseEnabled()) Press(EKeys::T);
                Step = EStep::Aim;
                break;
            case EStep::Aim:
                Pilot->TestAimPoint = Sites[Count];
                Press(EKeys::M);
                Step = EStep::Preview;
                break;
            case EStep::Preview:
            {
                if (!Trial->CanBuild()) return Fail(TEXT("invalid test site"));
                const auto& Plan = Trial->GetPreview().GetValue();
                const auto Choice = Trial->PredictRoute(&Plan);
                if (!Plan.Crossings[Count%2].Blocks() || Choice.bEast != (Count%2 == 0) ||
                    Choice.First != Count-1 || !FMath::IsNearlyEqual(Choice.BiteSeconds,5.5f*((Count+1)/2)))
                    return Fail(TEXT("route prediction"));
                if (Count == 1) Capture(TEXT("BlockadePlan"));
                Step = EStep::Build;
                break;
            }
            case EStep::Build:
                Press(EKeys::LeftMouseButton);
                Step = Count == 1 ? EStep::LateStart : EStep::Wait;
                break;
            case EStep::LateStart:
                if (!Trial->GetOrder().IsSet() || !Route.bEast) return Fail(TEXT("missing east build"));
                Pilot->TestAimPoint.Reset();
                Press(EKeys::SpaceBar);
                Step = EStep::LateClosure;
                break;
            case EStep::LateClosure:
                // Two runners have committed to the east before the second wall closes.
                // Once the fork switches, only the new arrivals should bite the direct wall.
                if (!Mission.Breaches && Mission.Time < 20.) return false;
                if (Mission.East != 2 || !Mission.Direct || Mission.Breaches != 1 || Walls.Num()!=2 ||
                    Walls[0].Target.Health || Walls[1].Target.Health != 100 || !Trial->GetRunners()[1].bDetour ||
                    Trial->GetRunners()[2].bDetour) return Fail(TEXT("east closure during wave"));
                Press(EKeys::R);
                Step = EStep::Wait;
                break;
            case EStep::Wait:
                Pilot->TestAimPoint = Sites[Count];
                if (Trial->GetOrder().IsSet())
                {
                    if (Walls.Num()!=Count || Solid(Count,ECC_Pawn)) return Fail(TEXT("premature closure"));
                    return false;
                }
                if (Walls.Num()!=Count+1 || !Solid(Count,ECC_Pawn) || Route.First != Count-1)
                    return Fail(TEXT("result differs from preview"));
                ++Count;
                if (Count == 1) { Step = EStep::Aim; break; }
                Press(EKeys::M);
                Step = EStep::Start;
                break;
            case EStep::Start:
                if (Trial->CanBuild() || Trial->GetHoveredWall()!=Count-1) return Fail(TEXT("overlap / selection"));
                Press(EKeys::LeftMouseButton);
                Press(EKeys::SpaceBar);
                Step = EStep::Attack;
                break;
            case EStep::Attack:
            {
                Pilot->TestAimPoint.Reset();
                if (Trial->GetOrder().IsSet() || Walls.Num()!=Count) return Fail(TEXT("duplicate order"));
                const int32 First = Count-2;
                const int32 Expected = Mission.Breaches ? 0 : First;
                const int32 Target = Trial->GetAttackedWall();
                if (Target != INDEX_NONE && Target != Expected) return Fail(TEXT("wrong target"));
                if (Count == 2 && !bShot && Walls[0].Target.Health == 60)
                {
                    if (!Solid(0,ECC_Visibility) || Trial->GetGate().Health != 80) return Fail(TEXT("early breach"));
                    Capture(TEXT("BlockadeAttack"));
                    bShot = true;
                }
                if (!Mission.Breaches) return false;
                if (Solid(First,ECC_Pawn) || Solid(First,ECC_Visibility) || !Solid(Count-1,ECC_Pawn))
                    return Fail(TEXT("wrong collision after breach"));
                if (Count == 2 && !bRubble)
                {
                    Capture(TEXT("BlockadeBreach"));
                    bRubble = true;
                }
                if (!Mission.GateLostAt) return false;
                const int32 ExpectedBreaches = Count == 4 ? 2 : 1;
                const double ExpectedTime = 16.87 + (Count==3 ? Trial->GetDetourSeconds() : 0.) + 5.5*ExpectedBreaches;
                if (Mission.Breaches != ExpectedBreaches || Mission.GateBreaker!=1 ||
                    FMath::Abs(ExpectedTime-Mission.GateLostAt) > .06 || Route.Blocked() ||
                    (Count==3 ? Mission.Direct : Mission.East) != 0 || Trial->GetLaunched() < 3)
                    return Fail(TEXT("queue, route or gate timing"));
                Test.AddInfo(FString::Printf(TEXT("Blockade %d segments: first #%d, %d breaches, gate %.2fs, direct %d, east %d"),
                    Count,First+1,Mission.Breaches,Mission.GateLostAt,Mission.Direct,Mission.East));
                Press(EKeys::R);
                Step = EStep::Reset;
                break;
            }
            case EStep::Reset:
                if (Mission.Breaches || Trial->GetLaunched()) return Fail(TEXT("reset wave"));
                for (int32 I=0; I<Count; ++I)
                    if (Walls[I].Target.Health != 100 || !Solid(I,ECC_Pawn)) return Fail(TEXT("reset wall"));
                if (Count < 4) { Step = EStep::Aim; break; }
                if (!bShot || !bRubble) return Fail(TEXT("missed damage stages"));
                Step = EStep::Remove;
                break;
            case EStep::Remove:
                if (Walls.Num()!=Count) return Fail(TEXT("segment not removed"));
                if (!Count)
                {
                    Pilot->TestAimPoint.Reset();
                    Trial->ToggleSite(0);
                    Trial->ToggleSite(2);
                    if (!Trial->IsDefenseEnabled()) Press(EKeys::T);
                    return true;
                }
                Pilot->TestAimPoint = Sites[Count-1];
                Press(EKeys::M);
                Step = EStep::Verify;
                break;
            case EStep::Verify:
                if (Trial->GetHoveredWall()!=Count-1) return Fail(TEXT("wrong removal target"));
                Press(EKeys::RightMouseButton);
                --Count;
                Step = EStep::Remove;
                break;
            }
            return false;
        }
    private:
        FAutomationTestBase& Test;
        TWeakObjectPtr<ARampEncounter> Trial;
        EStep Step = EStep::Setup;
        int32 Count = 0;
        float Start = 0.f;
        bool bShot = false;
        bool bRubble = false;
    };
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FWallBlockade, "Nachtschicht.Wall.Blockade",
    EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FWallBlockade::RunTest(const FString& Parameters)
{
    ADD_LATENT_AUTOMATION_COMMAND(FBlockadeTrial(*this));
    return true;
}
#endif
