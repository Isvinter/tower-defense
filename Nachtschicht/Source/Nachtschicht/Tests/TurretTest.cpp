#include "../Autocannon.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "../AlienRunner.h"
#include "../NachtschichtPilot.h"
#include "../RampEncounter.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/AutomationTest.h"
#include "UnrealClient.h"

namespace
{
    class FTurretTrial : public IAutomationLatentCommand
    {
    public:
        explicit FTurretTrial(FAutomationTestBase& InTest) : Test(InTest) {}

        bool Update() override
        {
            UWorld* World = GEngine->GetCurrentPlayWorld();
            APlayerController* PC = World ? World->GetFirstPlayerController() : nullptr;
            if (!Trial.IsValid() && World)
            {
                Trial = Cast<ARampEncounter>(UGameplayStatics::GetActorOfClass(World, ARampEncounter::StaticClass()));
            }
            const auto* Pilot = PC ? Cast<ANachtschichtPilot>(PC->GetPawn()) : nullptr;
            if (!Pilot || !Trial.IsValid() || !Trial->GetRunner() || !Trial->GetTurret(1))
            {
                Test.AddError(TEXT("Run on L_Rampe with the autocannon on B."));
                return true;
            }

            const auto* Gun = Trial->GetTurret(1);
            const auto* Runner = Trial->GetRunner();
            const int32 Shots = Gun->GetShotsFired();
            const float Now = World->GetTimeSeconds();
            auto Press = [PC](const FKey& Key)
            {
                PC->InputKey(FInputKeyEventArgs::CreateSimulated(Key, IE_Pressed, 1.f));
                PC->InputKey(FInputKeyEventArgs::CreateSimulated(Key, IE_Released, 0.f));
            };
            if (!bStarted)
            {
                if (!Trial->IsDrill()) Trial->ToggleDrill();
                // Isolate B for the original single-turret regression.
                if (!Trial->IsBuilt(0)) Trial->ToggleSite(0);
                if (!Trial->IsBuilt(1)) Trial->ToggleSite(1);
                Trial->GetTurret(0)->SetEnabled(false);
                Test.TestTrue(TEXT("B is active"), Gun->IsEnabled());
                Test.TestTrue(TEXT("Idle until attack"), Shots == 0 && Trial->GetPhase() == ERampPhase::Ready);
                Test.TestTrue(TEXT("Out of range"), Gun->CheckShot(FVector(0, -9000, 100)) == EFireControl::OutOfRange);
                Press(EKeys::SpaceBar);
                Start = Now;
                bStarted = true;
                return false;
            }

            const float Time = Now - Start;
            if (Time > 18.f || Trial->GetPhase() == ERampPhase::Defeat)
            {
                Test.AddError(FString::Printf(TEXT("Turret test timeout after %d shots"), Shots));
                return true;
            }
            if (bReset)
            {
                if (Trial->GetPhase() != ERampPhase::Ready) return false;
                Test.TestTrue(TEXT("Reset opens planning"), Pilot->IsOverview());
                Test.TestTrue(TEXT("Restart restores health and clears fire state"),
                    Shots == 0 && Runner->GetHealth() == 100 && Gun->GetStatus() == EFireControl::Standby);
                return true;
            }
            if (Runner->GetHealth() != 100 - 5 * Shots)
            {
                Test.AddError(TEXT("Damage and shot count out of sync."));
                return true;
            }

            if (Shots != PreviousShots)
            {
                const FVector Muzzle = Gun->GetMuzzleLocation();
                FCollisionQueryParams Query;
                Query.AddIgnoredActor(Gun);
                Query.AddIgnoredActor(PC->GetPawn());
                Test.TestFalse(TEXT("Every shot has a clear path from the real muzzle"),
                    World->LineTraceTestByChannel(Muzzle, Runner->GetAimPoint(), ECC_Visibility, Query));
                if (Shots == 1)
                {
                    Log(TEXT("First hit"), Time, Shots);
                    Press(EKeys::T);
                    Test.TestTrue(TEXT("Overview enabled"), Pilot->IsOverview());
                }
                if (Shots == 2) Capture(TEXT("TurretOverview"));
                if (Shots == 3) Press(EKeys::F);
                if (Shots == 4)
                {
                    Test.TestTrue(TEXT("Fire resumes after cover"), LeftCover > EnteredCover && EnteredCover > 0);
                    Log(TEXT("Reacquired"), Time, Shots);
                }
                if (Shots == 7) Press(EKeys::B);
                if (Shots == 13) Capture(TEXT("TurretBurst"));
                PreviousShots = Shots;
            }
            if (Gun->GetStatus() == EFireControl::Obstructed)
            {
                if (EnteredCover < 0.f)
                {
                    EnteredCover = Time;
                    Log(TEXT("Behind rock"), Time, Shots);
                }
                if (Shots != 3 || Runner->GetHealth() != 85)
                {
                    Test.AddError(TEXT("Expected a single burst before cover and no damage in cover."));
                    return true;
                }
                if (!bCheckedRock && Time > EnteredCover + .45f)
                {
                    FHitResult Hit;
                    FCollisionQueryParams Query;
                    Query.AddIgnoredActor(Gun);
                    const bool bBlocked = World->LineTraceSingleByChannel(Hit, Gun->GetMuzzleLocation(),
                        Runner->GetAimPoint(), ECC_Visibility, Query);
                    Test.TestTrue(TEXT("World geometry blocks the target"), bBlocked);
#if WITH_EDITOR
                    Test.TestTrue(TEXT("The rock rib is the blocker"),
                        Hit.GetActor() && Hit.GetActor()->GetActorLabel() == TEXT("NS_Felsrippe"));
#endif
                    Test.TestTrue(TEXT("Follow replaces overview"), Pilot->IsTracking() && !Pilot->IsOverview());
                    Capture(TEXT("TurretCover"));
                    bCheckedRock = true;
                }
            }
            else if (EnteredCover > 0 && LeftCover < 0.f)
            {
                LeftCover = Time;
                Log(TEXT("Clear again"), Time, Shots);
            }

            if (Trial->GetPhase() == ERampPhase::Victory)
            {
                if (VictoryTime < 0.f)
                {
                    VictoryTime = Time;
                    Log(TEXT("Victory"), Time, Shots);
                    Test.TestTrue(TEXT("At least one second of cover"), bCheckedRock && LeftCover - EnteredCover > 1.f);
                    Test.TestTrue(TEXT("Gate and core intact"), Trial->GetGate().Health == 80 && Trial->GetCore().Health == 100);
                    Test.TestTrue(TEXT("Turret stayed active during combat"), Gun->IsEnabled());
                }
                if (!bCaptured && Time > VictoryTime + .7f)
                {
                    Test.TestTrue(TEXT("No shots after kill"), Shots == 20 && !Runner->IsAlive());
                    Capture(TEXT("TurretVictory"));
                    bCaptured = true;
                }
                if (Time > VictoryTime + .95f)
                {
                    Press(EKeys::R);
                    bReset = true;
                }
            }
            return false;
        }

    private:
        void Capture(const TCHAR* Name)
        {
            if (FParse::Param(FCommandLine::Get(), TEXT("RampScreenshots")))
            {
                FScreenshotRequest::RequestScreenshot(Name, false, false);
            }
        }

        void Log(const TCHAR* Event, float Time, int32 Shots)
        {
            Test.AddInfo(FString::Printf(TEXT("Turret test %s at %.2fs, %d shots"), Event, Time, Shots));
        }

        FAutomationTestBase& Test;
        TWeakObjectPtr<ARampEncounter> Trial;
        int32 PreviousShots = 0;
        float Start = 0.f;
        float EnteredCover = -1.f;
        float LeftCover = -1.f;
        float VictoryTime = -1.f;
        bool bStarted = false;
        bool bCheckedRock = false;
        bool bCaptured = false;
        bool bReset = false;
    };
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FTurretTest, "Nachtschicht.Turret.Cover",
    EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FTurretTest::RunTest(const FString& Parameters)
{
    ADD_LATENT_AUTOMATION_COMMAND(FTurretTrial(*this));
    return true;
}

#endif
