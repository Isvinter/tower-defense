#include "../RampCheckpoint.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "../AlienRunner.h"
#include "../Autocannon.h"
#include "../NachtschichtPilot.h"
#include "../OreConveyor.h"
#include "../OreOutpost.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/AutomationTest.h"
#include "Misc/FileHelper.h"
#include "UnrealClient.h"

namespace
{
    class FCheckpointRun : public IAutomationLatentCommand
    {
        enum class EStep { Setup, Launch, Scan, Build, Plan, Pole, Connect, Pour, Pressing, Stop,
            Save, Read, Corrupt, Refuse, Restore, Verify, Resume, Arrival, Finish, Reset, Load, Cleanup, Done };
    public:
        explicit FCheckpointRun(FAutomationTestBase& InTest) : Test(InTest) {}

        bool Update() override
        {
            UWorld* World = GEngine->GetCurrentPlayWorld();
            auto* PC = World ? World->GetFirstPlayerController() : nullptr;
            auto* Pilot = PC ? Cast<ANachtschichtPilot>(PC->GetPawn()) : nullptr;
            if (World && !Trial.IsValid())
                Trial = Cast<ARampEncounter>(UGameplayStatics::GetActorOfClass(World, ARampEncounter::StaticClass()));
            if (!Pilot || !Trial.IsValid() || !GIsAutomationTesting)
            {
                Test.AddError(TEXT("Run in automation on L_Rampe with the isolated test save slot."));
                return true;
            }
            auto Press = [PC](FKey Key)
            {
                PC->InputKey(FInputKeyEventArgs::CreateSimulated(Key,IE_Pressed,1.f));
                PC->InputKey(FInputKeyEventArgs::CreateSimulated(Key,IE_Released,0.f));
            };
            auto Shot = [](const TCHAR* Name)
            {
                if (FParse::Param(FCommandLine::Get(),TEXT("OutpostScreenshots")))
                    FScreenshotRequest::RequestScreenshot(Name,false,false);
            };
            const auto& M = Trial->GetMission();
            const auto& O = M.Ore;
            const auto& Belt = O.Belt;
            if (Step!=EStep::Setup && World->GetTimeSeconds()-Start>110.)
            {
                Test.AddError(FString::Printf(TEXT("Save test stalled at step %d, time %.3f, %s"),
                    int32(Step),M.Time,*Trial->GetSaveNotice()));
                return true;
            }
            switch (Step)
            {
            case EStep::Setup:
                Start = World->GetTimeSeconds();
                if (FParse::Param(FCommandLine::Get(),TEXT("ResumeRampTest")))
                {
                    if (!Test.TestTrue(TEXT("Prior process wrote a valid slot"),Saved.Read())) return true;
                    Step = EStep::Load;
                    break;
                }
                if (Trial->IsDrill()) Trial->ToggleDrill();
                for (int32 I=0; I<4; ++I) if (Trial->IsBuilt(I)) Trial->ToggleSite(I);
                Trial->ToggleSite(0);
                Trial->ToggleSite(1);
                if (!Trial->IsDefenseEnabled()) Press(EKeys::T);
                if (!M.bOutpost) Press(EKeys::E);
                Step = EStep::Launch;
                break;
            case EStep::Launch:
                Press(EKeys::SpaceBar);
                Test.TestTrue(TEXT("Reach scanner"),Pilot->TeleportTo(Trial->GetScanCenter()+FVector(0,395,185),{}));
                Step = EStep::Scan;
                break;
            case EStep::Scan:
                if (!M.ChoosingSite()) break;
                Press(EKeys::E);
                Step = EStep::Build;
                break;
            case EStep::Build:
                if (!M.StationAt) break;
                Press(EKeys::L);
                Step = EStep::Plan;
                break;
            case EStep::Plan:
                Trial->TestPoleFoot = FVector(3200,2200,800);
                Press(EKeys::LeftMouseButton);
                Step = EStep::Pole;
                break;
            case EStep::Pole:
                Trial->TestPoleFoot.Reset();
                Press(EKeys::Enter);
                Step = EStep::Connect;
                break;
            case EStep::Connect:
                Test.TestTrue(TEXT("Indirect power connection"),M.Powered() && M.Power.Points.Num()==3);
                Step = EStep::Pour;
                break;
            case EStep::Pour:
                if (O.Smelter.Progress()<.65) break;
                Press(EKeys::F6);
                Step = EStep::Pressing;
                break;
            case EStep::Pressing:
                if (O.Workshop.Progress()<.25) break;
                Test.TestTrue(TEXT("First save captured reserved ore"),Saved.Read() &&
                    Saved.Mission.Ore.Smelter.Active() && Saved.Mission.Ore.Smelter.InProcess()==2);
                Press(EKeys::P);
                Press(EKeys::C);
                Step = EStep::Stop;
                break;
            case EStep::Stop:
                Test.TestTrue(TEXT("Freight stopped"),!M.Powered() && Belt.bPaused && !Belt.Arrivals.IsEmpty());
                Press(EKeys::E);
                Step = EStep::Save;
                break;
            case EStep::Save:
                Test.TestTrue(TEXT("Manual cargo"),O.Carried>0);
                Press(EKeys::F6);
                Step = EStep::Read;
                break;
            case EStep::Read:
                if (!Test.TestTrue(TEXT("Second save replaced first"),Saved.Read() && Saved.Mission.Ore.Workshop.Active()
                    && Saved.Mission.Ore.Belt.bPaused && Saved.Mission.bIsolated)) return true;
                Shot(TEXT("CheckpointSaved"));
                Step = EStep::Corrupt;
                break;
            case EStep::Corrupt:
            {
                TArray<uint8> Bytes;
                if (!FFileHelper::LoadFileToArray(Bytes,*Saved.Path()) || Bytes.Num()<16) return Fail(TEXT("Read bytes"));
                Bytes[12] ^= 1;
                if (!FFileHelper::SaveArrayToFile(Bytes,*Saved.Path())) return Fail(TEXT("Damage test slot"));
                Press(EKeys::F7);
                Step = EStep::Refuse;
                break;
            }
            case EStep::Refuse:
                Test.TestTrue(TEXT("Invalid load leaves the running world untouched"),Trial->IsRunning() &&
                    Trial->GetSaveNotice().Contains(TEXT("gültiger")) && M.Time>Saved.Mission.Time &&
                    Belt.Arrivals==Saved.Mission.Ore.Belt.Arrivals);
                if (!Saved.Write()) return Fail(TEXT("Restore clean test slot"));
                Step = EStep::Restore;
                break;
            case EStep::Restore:
                // First finish without rewinding, then compare with a replay from disk.
                Step = EStep::Resume;
                break;
            case EStep::Verify:
            {
                const auto& Before = Saved.Mission.Ore;
                if (!Test.TestTrue(TEXT("Actual load from disk"),Trial->IsRunning() && Trial->GetOutpost()->IsOnline() &&
                    Trial->GetConveyor() && !Trial->GetConveyor()->IsHidden() && M.Time>=Saved.Mission.Time &&
                    M.Time-Saved.Mission.Time<.05 && Trial->GetSaveNotice().Contains(TEXT("geladen")))) return true;
                Test.TestTrue(TEXT("Restore station, camera, cargo and cable"),Trial->IsBuilt(0) && Trial->IsBuilt(1) &&
                    Pilot->IsOverview() && Trial->AtStorage(Pilot) && M.Power.Points==Saved.Mission.Power.Points &&
                    M.bIsolated && O.Elapsed==Before.Elapsed && O.Stored==Before.Stored && O.Carried==Before.Carried);
                Test.TestTrue(TEXT("Restore arrival schedule and press"),Belt.bPaused && Belt.Clock==Before.Belt.Clock &&
                    Belt.Arrivals==Before.Belt.Arrivals && Belt.NextLoad==Before.Belt.NextLoad &&
                    O.Delivered==Before.Delivered && O.Workshop.Active() && O.FreeIngots()==0 &&
                    FMath::IsNearlyEqual(Before.Workshop.Remaining-O.Workshop.Remaining,M.Time-Saved.Mission.Time,1.e-6));
                Test.TestEqual(TEXT("Same attackers"), Trial->GetLaunched(),Saved.Enemies.Num());
                Shot(TEXT("CheckpointLoaded"));
                Step = EStep::Resume;
                break;
            }
            case EStep::Resume:
                if (M.Time<Saved.Mission.Time+.5) break;
                if (Belt.Arrivals.IsEmpty()) return Fail(TEXT("Lost freight"));
                Due = Belt.Arrivals[0];
                Count = O.Delivered;
                Press(EKeys::C);
                Press(EKeys::P);
                Step = EStep::Arrival;
                break;
            case EStep::Arrival:
                if (Belt.Clock<Due-1.e-6)
                {
                    if (O.Delivered!=Count) return Fail(TEXT("Premature delivery"));
                    break;
                }
                Test.TestTrue(TEXT("Only one credit when crate arrives"), O.Delivered==Count+1 &&
                    Belt.Received==Saved.Mission.Ore.Belt.Received+1);
                Step = EStep::Finish;
                break;
            case EStep::Finish:
                if (Trial->IsRunning()) break;
                if (!Trial->GetResult().IsSet()) return Fail(TEXT("Missing result"));
                Test.AddInfo(FString::Printf(TEXT("Checkpoint %.3f: crates %d, delivery %d, issued %d, rounds %d + %d, core %d at %.3f"),
                    Saved.Mission.Time,Saved.Mission.Ore.Belt.Arrivals.Num(),O.Delivered,O.Workshop.Issued(),
                    M.Magazines[0].Rounds,M.Magazines[1].Rounds,Trial->GetCore().Health,M.Time));
                if (!bLoaded)
                {
                    Original = *Trial->GetResult();
                    bLoaded = true;
                    Step = EStep::Reset;
                }
                else
                {
                    if (Original.IsSet())
                    {
                        const auto& Ref = Original->Mission;
                        Test.TestTrue(TEXT("Replay matches combat and inventory"),Trial->GetPhase()==Original->Outcome &&
                            Trial->GetCore().Health==Original->CoreHealth && M.Time==Ref.Time &&
                            M.Magazines[0].Rounds==Ref.Magazines[0].Rounds && M.Magazines[1].Rounds==Ref.Magazines[1].Rounds &&
                            O.Delivered==Ref.Ore.Delivered && O.Smelter.Ingots==Ref.Ore.Smelter.Ingots &&
                            O.Workshop.Issued()==Ref.Ore.Workshop.Issued() && O.Stored==Ref.Ore.Stored);
                    }
                    Test.TestTrue(TEXT("Resumed production supplies the winning pair"),
                        Trial->GetPhase()==ERampPhase::Victory && O.Workshop.Issued()>0);
                    Step = EStep::Cleanup;
                }
                Press(EKeys::R);
                break;
            case EStep::Reset:
                Trial->ToggleSite(1);
                Trial->ToggleSite(2);
                Press(EKeys::E);
                Press(EKeys::G);
                Step = EStep::Load;
                break;
            case EStep::Load:
                bLoaded = true;
                Press(EKeys::F7);
                Step = EStep::Verify;
                break;
            case EStep::Cleanup:
                if (M.bOutpost) Press(EKeys::E);
                Trial->ToggleSite(0);
                Trial->ToggleSite(1);
                Step = EStep::Done;
                break;
            case EStep::Done:
                return true;
            }
            return false;
        }
    private:
        bool Fail(const TCHAR* What) { Test.AddError(What); return true; }
        FAutomationTestBase& Test;
        TWeakObjectPtr<ARampEncounter> Trial;
        FRampCheckpoint Saved;
        TOptional<FRampResult> Original;
        EStep Step = EStep::Setup;
        double Start = 0., Due = 0.;
        int32 Count = 0;
        bool bLoaded = false;
    };
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCheckpointTest, "Nachtschicht.Outpost.Checkpoint",
    EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FCheckpointTest::RunTest(const FString& Parameters)
{
    ADD_LATENT_AUTOMATION_COMMAND(FCheckpointRun(*this));
    return true;
}
#endif
