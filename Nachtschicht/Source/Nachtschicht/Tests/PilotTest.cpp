#include "../NachtschichtPilot.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Camera/CameraComponent.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "Misc/AutomationTest.h"

namespace
{
    // Run in a fresh -game session on L_Rampe. Drive the actual input mappings.
    class FPilotRoute : public IAutomationLatentCommand
    {
    public:
        explicit FPilotRoute(FAutomationTestBase& InTest) : Test(InTest) {}

        bool Update() override
        {
            UWorld* World = GEngine->GetCurrentPlayWorld();
            APlayerController* PC = World ? World->GetFirstPlayerController() : nullptr;
            auto* Pilot = PC ? Cast<ANachtschichtPilot>(PC->GetPawn()) : nullptr;
            if (!Pilot || !World->GetMapName().EndsWith(TEXT("L_Rampe")))
            {
                Test.AddError(TEXT("Launch on L_Rampe with the pilot possessed."));
                return true;
            }

            const FVector P = Pilot->GetActorLocation();
            const auto* Arm = Pilot->FindComponentByClass<USpringArmComponent>();
            const auto* Camera = Pilot->FindComponentByClass<UCameraComponent>();
            if (!Arm || !Camera)
            {
                Test.AddError(TEXT("Missing pilot camera or arm."));
                return true;
            }
            const float Now = World->GetTimeSeconds();
            const float Time = Now - Started;
            auto Key = [PC](const FKey& Button, bool bDown)
            {
                PC->InputKey(FInputKeyEventArgs::CreateSimulated(Button, bDown ? IE_Pressed : IE_Released, bDown ? 1.f : 0.f));
            };
            auto Wheel = [PC](float Steps)
            {
                PC->InputKey(FInputKeyEventArgs::CreateSimulated(EKeys::MouseWheelAxis, IE_Axis, Steps));
            };
            auto Release = [&]()
            {
                for (const FKey& Button : {EKeys::W, EKeys::A, EKeys::S, EKeys::D})
                {
                    Key(Button, false);
                }
            };
            if (Step > 0 && Time > 50.f)
            {
                Release();
                Test.AddError(FString::Printf(TEXT("Pilot route timeout at step %d, %s"), Step, *P.ToString()));
                return true;
            }

            switch (Step)
            {
            case 0:
                Start = P;
                Started = Now;
                Key(EKeys::S, true);
                Key(EKeys::D, true);
                Wheel(1.f);
                break;
            case 1:
                if (P.X < 3160) return false;
                Test.TestTrue(TEXT("Wheel zooms in"), Arm->TargetArmLength < 6000.f);
                Test.TestTrue(TEXT("Camera lags behind the walking pilot"),
                    Arm->GetUnfixedCameraPosition().X + Camera->GetForwardVector().X * Arm->TargetArmLength < P.X - 10);
                Key(EKeys::S, false);
                Key(EKeys::W, true);
                Wheel(-20.f);
                break;
            case 2:
            {
                if (P.Y > -1690) return false;
                Test.TestTrue(TEXT("On the measurement plateau"), FMath::Abs(P.X - 3210) < 150 && P.Z > 950);
                Test.TestTrue(TEXT("Walk takes 10-15 seconds"), Time >= 10.f && Time <= 15.f);
                Test.TestTrue(TEXT("Overview zoom"), Arm->TargetArmLength > 21000.f);
                // Project both landmarks into a 16:9 view without requiring a GPU.
                const FVector Eye = Camera->GetComponentLocation();
                for (const FVector& Target : {FVector(0, 2680, 1280), FVector(0, 1000, 810)})
                {
                    const FVector View = Camera->GetComponentTransform().InverseTransformPosition(Target);
                    const double HalfWidth = View.X * FMath::Tan(FMath::DegreesToRadians(Camera->FieldOfView * 0.5f));
                    Test.TestTrue(TEXT("Landmark in frame"),
                        FMath::Abs(View.Y) < HalfWidth && FMath::Abs(View.Z) < HalfWidth * 9.0 / 16.0);
                    FHitResult Hit;
                    if (World->LineTraceSingleByChannel(Hit, Eye, Target, ECC_Visibility))
                    {
                        Test.TestTrue(TEXT("Landmark unobstructed"), FVector::Dist(Hit.ImpactPoint, Target) < 400);
                    }
                }
                Key(EKeys::W, false);
                Key(EKeys::D, false);
                Key(EKeys::S, true);
                Key(EKeys::A, true);
                break;
            }
            case 3:
                if (P.Y < 2180) return false;
                Key(EKeys::S, false);
                Key(EKeys::W, true);
                break;
            case 4:
                if (P.X > 490) return false;
                Key(EKeys::W, false);
                Key(EKeys::A, false);
                Test.TestTrue(TEXT("Back at the core"), FVector::Dist(P, Start) < 165);
                // Walk across the unprotected edge east of the ramp.
                Pilot->TeleportTo(FVector(1650, 1300, 980), FRotator::ZeroRotator);
                Pilot->GetCharacterMovement()->StopMovementImmediately();
                Key(EKeys::S, true);
                Key(EKeys::D, true);
                break;
            case 5:
                if (P.Z > 200) return false;
                Release();
                break;
            case 6:
                if (!Pilot->GetCharacterMovement()->IsMovingOnGround()) return false;
                Test.TestTrue(TEXT("Falls return to the core"), FVector::Dist(P, Start) < 50);
                // Approach the gate from the valley via the incline.
                Pilot->TeleportTo(FVector(0, -1800, 180), FRotator::ZeroRotator);
                Key(EKeys::S, true);
                Key(EKeys::A, true);
                break;
            case 7:
                if (P.Y < -300) return false;
                Test.TestTrue(TEXT("Walk on ramp"), P.Z > 520 && P.Z < 600 && Pilot->GetCharacterMovement()->IsMovingOnGround());
                break;
            case 8:
                if (P.Y < 1250 || Pilot->GetVelocity().Size2D() > 5) return false;
                Release();
                Test.TestTrue(TEXT("Intact gate blocks the pilot"), P.Y < 1400 && FMath::Abs(P.Z - 977) < 5);
                Test.TestTrue(TEXT("Camera stays clear of the suit"), FVector::Dist(P, Camera->GetComponentLocation()) > 1500);
                return true;
            }
            Test.AddInfo(FString::Printf(TEXT("Pilot route %d at %.2fs: %s"), Step, Now - Started, *P.ToString()));
            ++Step;
            return false;
        }

    private:
        FAutomationTestBase& Test;
        FVector Start = FVector::ZeroVector;
        int32 Step = 0;
        float Started = 0.f;
    };
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FPilotRouteTest, "Nachtschicht.Pilot.Route",
    EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FPilotRouteTest::RunTest(const FString& Parameters)
{
    ADD_LATENT_AUTOMATION_COMMAND(FPilotRoute(*this));
    return true;
}

#endif
