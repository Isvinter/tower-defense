#include "../RampEncounter.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "../AlienRunner.h"
#include "../Autocannon.h"
#include "../NachtschichtPilot.h"
#include "../RampHUD.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/AutomationTest.h"

namespace
{
    // One interrupted assault, then one complete breakthrough and a second reset.
    class FRunnerTrial : public IAutomationLatentCommand
    {
    public:
        explicit FRunnerTrial(FAutomationTestBase& InTest) : Test(InTest) {}

        bool Update() override
        {
            UWorld* World = GEngine->GetCurrentPlayWorld();
            APlayerController* PC = World ? World->GetFirstPlayerController() : nullptr;
            auto* Pilot = PC ? Cast<ANachtschichtPilot>(PC->GetPawn()) : nullptr;
            if (!Trial.IsValid() && World)
            {
                Trial = Cast<ARampEncounter>(UGameplayStatics::GetActorOfClass(World, ARampEncounter::StaticClass()));
            }
            if (!Pilot || !Trial.IsValid() || !Trial->GetRunner())
            {
                Test.AddError(TEXT("Run on L_Rampe with the pilot and a runner."));
                return true;
            }

            const float Now = World->GetTimeSeconds();
            const auto Phase = Trial->GetPhase();
            const auto& Gate = Trial->GetGate();
            const auto& Core = Trial->GetCore();
            const FVector P = Trial->GetRunner()->GetActorLocation();
            auto Press = [PC](const FKey& Key)
            {
                PC->InputKey(FInputKeyEventArgs::CreateSimulated(Key, IE_Pressed, 1.f));
                PC->InputKey(FInputKeyEventArgs::CreateSimulated(Key, IE_Released, 0.f));
            };
            auto Blocked = [World](float Y)
            {
                return World->LineTraceTestByChannel(FVector(0, Y - 300, 930), FVector(0, Y, 930), ECC_Visibility);
            };
            if (Step > 0 && Now - Start > 50.f)
            {
                Test.AddError(FString::Printf(TEXT("Timeout at step %d, phase %d, %s"), Step, int32(Phase), *P.ToString()));
                return true;
            }
            if (Gate.Health > 0 && (Core.Health != Core.MaxHealth || P.Y > 1161))
            {
                Test.AddError(TEXT("Runner bypassed an intact gate."));
                return true;
            }

            switch (Step)
            {
            case 0:
                if (!Trial->IsDrill()) Trial->ToggleDrill();
                Start = Now;
                Test.TestNotNull(TEXT("Encounter HUD"), Cast<ARampHUD>(PC->GetHUD()));
                Test.TestTrue(TEXT("Ready at valley entrance"), Phase == ERampPhase::Ready && P.Y < -4000);
                Test.TestTrue(TEXT("Wall and core block shots"), Blocked(1510) && Blocked(2470));
                if (!Trial->IsBuilt(0)) Press(EKeys::One);
                if (!Trial->IsBuilt(1)) Press(EKeys::Two);
                if (Trial->IsDefenseEnabled()) Press(EKeys::T);
                Press(EKeys::F);
                Press(EKeys::SpaceBar);
                break;
            case 1:
                if (P.Y < -300) return false;
                Test.TestTrue(TEXT("Runner climbs the incline"), FMath::IsNearlyEqual(P.Z, (P.Y + 1400.) / 3., 1.));
                Test.TestTrue(TEXT("Follow mode"), Pilot->IsTracking());
                Press(EKeys::SpaceBar);
                break;
            case 2:
                if (Gate.Health == Gate.MaxHealth) return false;
                Test.TestTrue(TEXT("First bite at gate"), Phase == ERampPhase::BiteGate && Gate.Health == 60 &&
                    FMath::Abs(P.Y - 1160.) < 1. && Blocked(1510));
                Press(EKeys::R);
                break;
            case 3:
                if (Phase != ERampPhase::Ready) return false;
                Test.TestTrue(TEXT("Interrupted attack resets"), Gate.Health == Gate.MaxHealth && !Pilot->IsTracking()
                    && Trial->GetDistance() == 0.f && P.Y < -4000);
                Restart = Now;
                Press(EKeys::SpaceBar);
                break;
            case 4:
                if (Phase != ERampPhase::Breach) return false;
                Test.TestTrue(TEXT("Breach clears wall collision"), !Blocked(1510) && Gate.Health == 0);
                Test.TestTrue(TEXT("Core undamaged"), Core.Health == Core.MaxHealth);
                Test.TestTrue(TEXT("Four full bite intervals"), FMath::IsNearlyEqual(Now - Restart, 16.86f, .12f));
                break;
            case 5:
                if (Phase != ERampPhase::BiteCore) return false;
                Test.TestTrue(TEXT("Contact without pre-damage"), FMath::Abs(P.Y - 2120.) < 1. && Core.Health == Core.MaxHealth);
                break;
            case 6:
                if (Phase != ERampPhase::Defeat) return false;
                Test.TestTrue(TEXT("Core destroyed"), !Blocked(2470) && Core.Health == 0);
                Test.TestTrue(TEXT("Five more bites"), FMath::IsNearlyEqual(Now - Restart, 24.54f, .12f));
                Press(EKeys::R);
                break;
            case 7:
                if (Phase != ERampPhase::Ready) return false;
                Test.TestTrue(TEXT("Second reset restores both structures"), Blocked(1510) && Blocked(2470)
                    && Gate.Health == Gate.MaxHealth && Core.Health == Core.MaxHealth && P.Y < -4000);
                if (Trial->GetTurret(1))
                {
                    Test.TestFalse(TEXT("Offline setting survives reset"), Trial->GetTurret(1)->IsEnabled());
                    Test.TestEqual(TEXT("No shots in control run"), Trial->GetTurret(1)->GetShotsFired(), 0);
                    Press(EKeys::T);
                }
                return true;
            }
            Test.AddInfo(FString::Printf(TEXT("Ramp test %d: %.2fs %s, gate %d, core %d"),
                Step, Now - (Step >= 3 ? Restart : Start), *P.ToString(), Gate.Health, Core.Health));
            ++Step;
            return false;
        }

    private:
        FAutomationTestBase& Test;
        TWeakObjectPtr<ARampEncounter> Trial;
        int32 Step = 0;
        float Start = 0.f;
        float Restart = 0.f;
    };
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRunnerTest, "Nachtschicht.Runner.Breach",
    EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FRunnerTest::RunTest(const FString& Parameters)
{
    ADD_LATENT_AUTOMATION_COMMAND(FRunnerTrial(*this));
    return true;
}

#endif
