#include "../NachtschichtPilot.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "../AlienRunner.h"
#include "../RampEncounter.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/AutomationTest.h"
#include "UnrealClient.h"

namespace
{
    class FRescueRun : public IAutomationLatentCommand
    {
    public:
        explicit FRescueRun(FAutomationTestBase& InTest) : Test(InTest) {}

        bool Update() override
        {
            UWorld* World = GEngine->GetCurrentPlayWorld();
            auto* PC = World ? World->GetFirstPlayerController() : nullptr;
            auto* Pilot = PC ? Cast<ANachtschichtPilot>(PC->GetPawn()) : nullptr;
            if (World && !Trial.IsValid())
                Trial = Cast<ARampEncounter>(UGameplayStatics::GetActorOfClass(World, ARampEncounter::StaticClass()));
            if (!Pilot || !Trial.IsValid() || !Trial->GetRunner())
            {
                Test.AddError(TEXT("Run in a fresh game on L_Rampe."));
                return true;
            }
            auto Key = [PC](const FKey& Button, bool bDown)
            {
                PC->InputKey(FInputKeyEventArgs::CreateSimulated(Button, bDown ? IE_Pressed : IE_Released, bDown ? 1.f : 0.f));
            };
            auto Press = [&](const FKey& Button) { Key(Button, true); Key(Button, false); };
            auto PointAt = [PC,Pilot](const FVector& Target)
            {
                if (!FParse::Param(FCommandLine::Get(), TEXT("RenderOffScreen")))
                {
                    Pilot->TestAimPoint = Target;
                    return;
                }
                FVector2D Pixel;
                if (PC->ProjectWorldLocationToScreen(Target, Pixel))
                    PC->SetMouseLocation(FMath::RoundToInt(Pixel.X), FMath::RoundToInt(Pixel.Y));
            };
            auto Capture = [](const TCHAR* Name)
            {
                if (FParse::Param(FCommandLine::Get(), TEXT("RescueScreenshots")))
                    FScreenshotRequest::RequestScreenshot(Name, false, false);
            };

            const auto& Mission = Trial->GetMission();
            const auto& Plan = Pilot->GetLeapPlan();
            const auto& Aim = Pilot->GetAim();
            const FVector P = Pilot->GetActorLocation();
            const double T = Mission.Time;
            const FVector Cliff(1350,-360,800);
            const FVector Station(1030,1980,800);
            const auto Phase = Trial->GetPhase();
            auto Fail = [&](const TCHAR* Message)
            {
                Pilot->TestAimPoint.Reset();
                for (const FKey& Button : {EKeys::W,EKeys::A,EKeys::S,EKeys::D,EKeys::RightMouseButton,EKeys::LeftMouseButton})
                    Key(Button, false);
                Test.AddError(FString::Printf(TEXT("Rescue %s step %d at %.2fs: pilot %s, plan %d at %s, aim %s shots %d hits %d"),
                    Message, Step, T, *P.ToString(), int32(Plan.Check), *Plan.Landing.ToString(),
                    *Aim.Point.ToString(), Pilot->GetShots(), Pilot->GetHits()));
                return true;
            };
            if (Step && (World->GetTimeSeconds() - Start > 65.f || Phase == ERampPhase::Defeat))
                return Fail(TEXT("did not rescue core"));

            switch (Step)
            {
            case 0:
                Start = World->GetTimeSeconds();
                if (Trial->IsDrill()) Trial->ToggleDrill();
                for (int32 I = 0; I < 4; ++I) if (Trial->IsBuilt(I)) Trial->ToggleSite(I);
                Trial->ToggleSite(0);
                Trial->ToggleSite(2);
                if (!Trial->IsDefenseEnabled()) Press(EKeys::T);
                Press(EKeys::SpaceBar);
                break;
            case 1:
                if (T < .5) return false;
                Key(EKeys::S,true);
                Key(EKeys::D,true);
                break;
            case 2:
                if (P.X < 3160) return false;
                Key(EKeys::S,false);
                Key(EKeys::W,true);
                break;
            case 3:
                if (P.Y > -1690) return false;
                Key(EKeys::W,false);
                Key(EKeys::D,false);
                break;
            case 4:
                if (!Mission.HasSample()) return false;
                Press(EKeys::B);
                break;
            case 5:
                if (T < 16.5) return false;
                PointAt(FVector(0,1160,800));
                Key(EKeys::RightMouseButton, true);
                break;
            case 6:
                if (T < 16.7) return false;
                if (!Pilot->IsPreviewingLeap() || Plan.Check != ELeapCheck::TooFar) return Fail(TEXT("expected range warning"));
                Capture(TEXT("RescueRange"));
                Key(EKeys::RightMouseButton, false);
                break;
            case 7:
                Test.TestTrue(TEXT("Invalid jump costs no charge"), !Pilot->IsLeaping() && Pilot->GetLeapCooldown() == 0.f);
                PointAt(Cliff);
                Key(EKeys::RightMouseButton,true);
                break;
            case 8:
                if (T < 17.) return false;
                if (Plan.Check != ELeapCheck::Valid) return Fail(TEXT("cliff preview"));
                Capture(TEXT("RescueArc"));
                break;
            case 9:
                Key(EKeys::RightMouseButton,false);
                JumpTime = T;
                break;
            case 10:
                if (T < JumpTime + .55) return false;
                if (!Pilot->IsLeaping() || P.Z < 1350) return Fail(TEXT("expected flight"));
                Capture(TEXT("RescueAir"));
                break;
            case 11:
                if (Pilot->IsLeaping()) return false;
                if (FVector::Dist2D(P,Cliff) > 40. || P.Z < 950.) return Fail(TEXT("cliff landing"));
                Test.AddInfo(FString::Printf(TEXT("Rescue landed at %s after %.2fs"), *P.ToString(), T-JumpTime));
                PointAt(Station);
                Press(EKeys::RightMouseButton);
                break;
            case 12:
                if (Pilot->IsLeaping()) return Fail(TEXT("cooldown ignored"));
                if (T < 23.) return false;
                PointAt(Station);
                Key(EKeys::RightMouseButton,true);
                break;
            case 13:
                if (T < 23.2) return false;
                if (Plan.Check != ELeapCheck::Valid) return Fail(TEXT("station preview"));
                Key(EKeys::RightMouseButton,false);
                break;
            case 14:
                if (T < 25.) return false;
                if (FVector::Dist2D(P,Station) > 40.) return Fail(TEXT("station landing"));
                // The wall blocks a shot toward the upper ramp.
                PointAt(FVector(0,640,680));
                break;
            case 15:
                if (T < 25.3) return false;
                if (!Aim.bBlocked) return Fail(TEXT("wall failed to block"));
                Press(EKeys::LeftMouseButton);
                break;
            case 16:
                if (T < 26.) return false;
                Test.TestEqual(TEXT("No rounds through the wall"), Pilot->GetShots(), 0);
                Press(EKeys::B);
                break;
            case 17:
                if (Trial->GetRemaining() != 1 || Phase != ERampPhase::BiteCore) return false;
                PointAt(Trial->GetRunner()->GetAimPoint());
                break;
            case 18:
                if (!Aim.Target.IsValid() || Aim.bBlocked || Aim.bFar) return Fail(TEXT("target not acquired"));
                Press(EKeys::LeftMouseButton);
                break;
            case 19:
                if (!Pilot->GetHits()) return false;
                Capture(TEXT("RescueFire"));
                break;
            case 20:
                if (Phase != ERampPhase::Victory) return false;
                Test.TestTrue(TEXT("Sample, breach and surviving core"), Mission.HasSample() &&
                    Mission.GateLostAt > 0. && Trial->GetCore().Health > 0 && !Trial->GetRemaining());
                Test.TestTrue(TEXT("Short burst"), Pilot->GetHits() <= 3 && Pilot->GetShots() == Pilot->GetHits());
                Test.TestEqual(TEXT("Pilot finished the last runner"), Pilot->GetKills(), 1);
                Test.TestTrue(TEXT("Rescue recorded"), Trial->GetResult().IsSet() && Trial->GetResult()->PilotHits == Pilot->GetHits()
                    && Trial->GetResult()->Sites == TEXT("A+C") && Mission.SampleAt < Mission.GateLostAt);
                Test.AddInfo(FString::Printf(TEXT("Rescue scan %.2fs breach %.2fs by #%d at core %d from %.2fs"),
                    Mission.SampleAt, Mission.GateLostAt, Mission.GateBreaker, Mission.AtCore, Mission.FirstAtCore));
                Test.AddInfo(FString::Printf(TEXT("Rescue AC: %d hits, %d kills, core %d at %.2fs"),
                    Pilot->GetHits(), Pilot->GetKills(), Trial->GetCore().Health, T));
                Capture(TEXT("RescueResult"));
                break;
            case 21:
                Press(EKeys::R);
                break;
            case 22:
                if (Phase != ERampPhase::Ready) return false;
                Test.TestTrue(TEXT("Pilot ready after reset"), !Pilot->IsLeaping() && !Pilot->GetLeapCooldown()
                    && !Pilot->GetShots() && !Pilot->GetHits() && !Pilot->GetKills());
                Press(EKeys::SpaceBar);
                break;
            case 23:
                if (T < .6) return false;
                PointAt(FVector(1850,1700,800));
                Key(EKeys::RightMouseButton,true);
                break;
            case 24:
                if (T < .8) return false;
                if (!Plan.bHasSurface || Plan.Check != ELeapCheck::NoFloor) return Fail(TEXT("unsafe cliff edge"));
                PointAt(Station);
                break;
            case 25:
                if (T < 1.) return false;
                if (Plan.Check != ELeapCheck::Valid) return Fail(TEXT("second launch preview"));
                Key(EKeys::RightMouseButton,false);
                break;
            case 26:
                if (T < 1.4) return false;
                if (!Pilot->IsLeaping()) return Fail(TEXT("reset needs active flight"));
                Press(EKeys::R);
                break;
            case 27:
                // ReturnToStart drops the capsule from its spawn height onto the platform.
                if (Phase != ERampPhase::Ready || !Pilot->GetCharacterMovement()->IsMovingOnGround()) return false;
                Test.TestTrue(TEXT("Aborted attempt keeps previous result"), Trial->GetPreviousResult().IsSet()
                    && Trial->GetPreviousResult()->PilotHits > 0 && Trial->GetPreviousResult()->Outcome == ERampPhase::Victory);
                Test.TestTrue(TEXT("Reset cancels flight"), !Pilot->IsLeaping() && !Pilot->GetLeapCooldown()
                    && Pilot->GetVelocity().IsNearlyZero() && FVector::Dist(P, FVector(440,2230,977)) < 30.);
                Trial->ToggleSite(0);
                Trial->ToggleSite(2);
                return true;
            }
            ++Step;
            return false;
        }
    private:
        FAutomationTestBase& Test;
        TWeakObjectPtr<ARampEncounter> Trial;
        int32 Step = 0;
        double JumpTime = 0.;
        double Start = 0.;
    };
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FPilotRescue, "Nachtschicht.Intervention.Rescue",
    EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FPilotRescue::RunTest(const FString& Parameters)
{
    ADD_LATENT_AUTOMATION_COMMAND(FRescueRun(*this));
    return true;
}

#endif
