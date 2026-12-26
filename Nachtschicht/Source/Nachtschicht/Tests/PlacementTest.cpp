#include "../RampEncounter.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "../AlienRunner.h"
#include "../Autocannon.h"
#include "GameFramework/Pawn.h"
#include "../RampHUD.h"
#include "Components/SplineComponent.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/AutomationTest.h"
#include "UnrealClient.h"

namespace
{
    class FPlacementTrial : public IAutomationLatentCommand
    {
    public:
        explicit FPlacementTrial(FAutomationTestBase& InTest) : Test(InTest) {}

        bool Update() override
        {
            UWorld* World = GEngine->GetCurrentPlayWorld();
            APlayerController* PC = World ? World->GetFirstPlayerController() : nullptr;
            if (!Trial.IsValid() && World)
            {
                Trial = Cast<ARampEncounter>(UGameplayStatics::GetActorOfClass(World, ARampEncounter::StaticClass()));
            }
            auto* HUD = PC ? Cast<ARampHUD>(PC->GetHUD()) : nullptr;
            if (!HUD || !PC->GetPawn() || !Trial.IsValid() || !Trial->GetRunner() || Trial->GetCoverage().IsEmpty())
            {
                Test.AddError(TEXT("Run placement on L_Rampe."));
                return true;
            }

            const float Now = World->GetTimeSeconds();
            if (Step && Now - Start > 35.f)
            {
                Test.AddError(FString::Printf(TEXT("Placement timeout in step %d, pair %d"), Step, Pair));
                return true;
            }
            auto Press = [PC](const FKey& Key)
            {
                PC->InputKey(FInputKeyEventArgs::CreateSimulated(Key, IE_Pressed, 1.f));
                PC->InputKey(FInputKeyEventArgs::CreateSimulated(Key, IE_Released, 0.f));
            };
            const FKey Keys[] = { EKeys::One, EKeys::Two, EKeys::Three, EKeys::Four };
            const int32 Pairs[][2] = { {0,1}, {0,2}, {0,3}, {1,2}, {1,3}, {2,3} };
            const int32 A = Pairs[Pair][0], B = Pairs[Pair][1];
            const bool bReady = Trial->GetPhase() == ERampPhase::Ready;
            const bool bScreens = FParse::Param(FCommandLine::Get(), TEXT("PlanScreenshots"));

            switch (Step)
            {
            case 0:
                if (!Trial->IsDrill()) Trial->ToggleDrill();
                Start = Now;
                for (int32 I = 0; I < 4; ++I) if (Trial->IsBuilt(I)) Trial->ToggleSite(I);
                if (!Trial->IsDefenseEnabled()) Press(EKeys::T);
                {
                    APawn* Pilot = PC->GetPawn();
                    const FVector StartPosition = Pilot->GetActorLocation();
                    const FVector NearPad = Trial->GetTurret(0)->GetActorLocation() + FVector(175, 0, 0);
                    Pilot->SetActorLocation(NearPad);
                    Trial->ToggleSite(0);
                    Test.TestFalse(TEXT("Do not build through the pilot"), Trial->IsBuilt(0));
                    Pilot->SetActorLocation(StartPosition);
                }
                Press(EKeys::SpaceBar);
                break;
            case 1:
                if (Now - Start < .75f) return false;
                Test.TestTrue(TEXT("No start on an empty plan"), bReady && !Trial->GetBuiltCount());
                if (bScreens)
                {
                    FScreenshotRequest::RequestScreenshot(TEXT("PlanFirst"), false, false);
                    int32 Width, Height;
                    PC->GetViewportSize(Width, Height);
                    const float Scale = FMath::Min(Width / 1440.f, Height / 810.f);
                    Test.TestTrue(TEXT("Panel click"), HUD->UpdateAndDispatchHitBoxClickEvents(
                        FVector2D(80, 120) * Scale, IE_Pressed));
                }
                else Press(EKeys::One);
                Press(EKeys::SpaceBar);
                break;
            case 2:
                Test.TestTrue(TEXT("One gun cannot start"), bReady && Trial->IsBuilt(0) && Trial->GetBuiltCount() == 1);
                if (bScreens)
                {
                    FVector2D Pad;
                    PC->ProjectWorldLocationToScreen(Trial->GetTurret(1)->GetActorLocation(), Pad);
                    Test.TestTrue(TEXT("World pad click"), HUD->UpdateAndDispatchHitBoxClickEvents(Pad, IE_Pressed));
                }
                else Press(EKeys::Two);
                break;
            case 3:
                if (bScreens && !bCaptured)
                {
                    // Clear any hover left by the desktop cursor for the combined view.
                    HUD->UpdateHitBoxCandidates({});
                    FScreenshotRequest::RequestScreenshot(FString::Printf(TEXT("Plan%c%c"), 'A'+A, 'A'+B), false, false);
                    bCaptured = true;
                    return false;
                }
                for (int32 I = 0; I < 4; ++I)
                {
                    if (I != A && I != B) { Press(Keys[I]); break; }
                }
                break;
            case 4:
                Test.TestTrue(TEXT("Exactly the chosen pair"), bReady && Trial->GetBuiltCount() == 2 &&
                    Trial->IsBuilt(A) && Trial->IsBuilt(B));
                for (int32 I = 0; I < 4; ++I)
                {
                    const auto* Gun = Trial->GetTurret(I);
                    const bool bPlaced = I == A || I == B;
                    Test.TestTrue(TEXT("Only built guns are solid, visible and active"),
                        Gun->IsHidden() != bPlaced && Gun->GetActorEnableCollision() == bPlaced && Gun->IsEnabled() == bPlaced);
                }
                CheckPreview(*World, A, B);
                break;
            case 5:
                Start = Now;
                Press(EKeys::SpaceBar);
                break;
            case 6:
                Press(Keys[A]);
                Press(EKeys::T);
                break;
            case 7:
                if (Trial->GetPhase() != ERampPhase::Victory) return false;
                Test.TestTrue(TEXT("Combat locks the plan"), Trial->IsBuilt(A) && Trial->IsBuilt(B) && Trial->IsDefenseEnabled());
                {
                    const int32 First = Trial->GetTurret(A)->GetShotsFired();
                    const int32 Second = Trial->GetTurret(B)->GetShotsFired();
                    Test.TestTrue(TEXT("Both fire, no overkill"), First > 0 && Second > 0 && First+Second == 20);
                    Test.AddInfo(FString::Printf(TEXT("Placement %c%c: %.2fs, hits %d + %d"), 'A'+A, 'A'+B, Now-Start, First, Second));
                }
                Press(EKeys::R);
                break;
            case 8:
                if (!bReady) return false;
                Test.TestTrue(TEXT("Reset preserves pair and clears shots"), Trial->IsBuilt(A) && Trial->IsBuilt(B)
                    && Trial->GetTurret(A)->GetShotsFired() == 0 && Trial->GetTurret(B)->GetShotsFired() == 0);
                if (Pair == 5)
                {
                    Trial->ToggleSite(A);
                    Trial->ToggleSite(B);
                    return true;
                }
                ++Pair;
                bCaptured = false;
                Press(Keys[A]);
                Press(Keys[B]);
                Step = 9;
                return false;
            case 9:
                Test.TestEqual(TEXT("Removed both sites"), Trial->GetBuiltCount(), 0);
                Press(Keys[A]);
                Press(Keys[B]);
                Step = 3;
                return false;
            }
            ++Step;
            return false;
        }

    private:
        // A live pair usually kills the runner before the gate. Hold a separate
        // target at each landmark to verify shots independently of burst timing.
        void CheckPreview(UWorld& World, int32 A, int32 B)
        {
            const auto* Route = &Trial->GetPath(false);
            auto* Probe = World.SpawnActor<AAlienRunner>();
            const int32 Points[] = { 0, 3, 6 };
            const bool Expected[][3] = { {true,false,true}, {true,true,true}, {true,true,false}, {false,false,true} };
            for (int32 K = 0; K < 3; ++K)
            {
                Probe->Pose(*Route, Route->GetDistanceAlongSplineAtSplinePoint(Points[K]), 0, 0, 0, 0);
                const auto& Sample = Trial->GetCheckpoint(K);
                Test.TestTrue(TEXT("Preview tracks runner height"), Probe->GetAimPoint().Equals(Sample.Aim, .1));
                for (int32 Site : {A, B})
                {
                    Probe->Restore();
                    AAutocannon* Gun = Trial->GetTurret(Site);
                    FTurretMagazine Magazine;
                    Gun->UpdateWeapon(2.f, Probe, Magazine);
                    const bool bHit = Probe->GetHealth() < Probe->GetMaxHealth();
                    const FString Key = FString::Printf(TEXT("Site %c at landmark %d"), 'A'+Site, K);
                    Test.TestEqual(Key + TEXT(" preview agrees with shot"), bHit, Sample.InSight(Site));
                    Test.TestEqual(Key + TEXT(" intended sightline"), bHit, Expected[Site][K]);
                    Test.TestEqual(Key + TEXT(" only real shots consume ammo"),Magazine.Rounds,Magazine.Capacity-int32(bHit));
                    Gun->ResetWeapon();
                    if (bHit)
                    {
                        Probe->Restore();
                        Magazine.Rounds = 0;
                        Gun->UpdateWeapon(2.f,Probe,Magazine);
                        Test.TestTrue(Key + TEXT(" empty magazine blocks fire"),Gun->GetStatus()==EFireControl::Empty &&
                            !Gun->GetShotsFired() && Probe->GetHealth()==Probe->GetMaxHealth());
                        Magazine.Rounds = 1;
                        Gun->UpdateWeapon(2.f,Probe,Magazine);
                        Test.TestTrue(Key + TEXT(" one round restores fire"),!Magazine.Rounds && Gun->GetShotsFired()==1);
                        Gun->ResetWeapon();
                    }
                }
            }
            Probe->Destroy();
        }

        FAutomationTestBase& Test;
        TWeakObjectPtr<ARampEncounter> Trial;
        int32 Step = 0;
        int32 Pair = 0;
        bool bCaptured = false;
        float Start = 0.f;
    };
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FPlacementTest, "Nachtschicht.Placement.AllPairs",
    EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FPlacementTest::RunTest(const FString& Parameters)
{
    ADD_LATENT_AUTOMATION_COMMAND(FPlacementTrial(*this));
    return true;
}

#endif
