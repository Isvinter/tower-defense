#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Gondola.h"
#include "OreProduction.h"
#include "PowerRoute.h"
#include "RampEncounter.generated.h"

struct FRampCheckpoint;
class AAlienRunner;
class AAutocannon;
class AConstructionDrone;
class AFreightLine;
class AOreOutpost;
class AOreConveyor;
class ABaseSmelter;
class AOutpostCable;
class ANachtschichtPilot;
class UPointLightComponent;
class USplineComponent;
class UStaticMeshComponent;

USTRUCT()
struct FRampTarget
{
    GENERATED_BODY()

    UPROPERTY(EditInstanceOnly, Category="Defense", meta=(ClampMin="1"))
    int32 MaxHealth = 100;

    // References to level geometry, including the target's light.
    UPROPERTY(EditInstanceOnly, Category="Defense")
    TArray<TObjectPtr<AActor>> Sections;

    int32 Health = 0;
    void Restore();
    void ApplyHit(int32 Damage);

private:
    void SetIntact(bool bIntact);
};

struct FRampSample
{
    FVector Aim;
    uint8 VisibleFrom = 0;
    bool InSight(int32 Site) const { return (VisibleFrom & (1 << Site)) != 0; }
};

enum class ERampPhase : uint8
{
    Ready, Approach, BiteGate, Breach, BiteCore, AwaitSample, TimedOut, Defeat, Victory
};

// Sample time is independent of whether any runners are still alive.
struct FRampMission
{
    static constexpr int32 LongCount = 40;
    static constexpr double LongInterval = 4.25;
    bool bLongWave = false;
    double Deadline() const { return bLongWave ? 180. : 60.; }
    static constexpr double Duration = 3.;
    static constexpr double BuildDuration = 5.;
    bool bOutpost = false;
    int32 OutpostSite = 0;
    double BuildStartedAt = 0.;
    FVector KitOrigin = FVector::ZeroVector;
    double StationAt = 0.;
    static constexpr int32 SiteCount = 4;
    FTurretMagazine Magazines[SiteCount];
    bool bShortLoad = false;
    int32 StartingRounds() const { return bShortLoad ? FTurretMagazine::ShortLoad : FTurretMagazine::Capacity; }
    FGondola Gondola;
    FOreProduction Ore;
    FPowerRoute Power;
    bool bIsolated = false;
    double UnpoweredSeconds = 0.;
    bool Powered() const { return Power.Installed() && !bIsolated; }
    double Time = 0.;
    double Scan = 0.;
    double SampleAt = 0.;
    double GateLostAt = 0.;
    int32 GateBreaker = 0;
    double FirstAtCore = 0.;
    int32 AtCore = 0;
    int32 Direct = 0;
    int32 East = 0;
    int32 Breaches = 0;
    int32 Rebuilt = 0;
    bool HasSample() const { return Scan >= Duration; }
    bool ObjectiveDone() const
    {
        if (Gondola.bEnabled) return Gondola.Delivered()>0;
        return bOutpost ? StationAt > 0. : HasSample();
    }
    bool ChoosingSite() const { return bOutpost && HasSample() && !BuildStartedAt; }
    bool AwaitingActivation() const
    {
        return BuildStartedAt && !StationAt && Time >= BuildStartedAt + BuildDuration - 1.e-6;
    }
    double BuildProgress() const
    {
        return BuildStartedAt ? FMath::Clamp((Time-BuildStartedAt)/BuildDuration, 0., 1.) : 0.;
    }
    void Advance(double Seconds, bool bInRange);
    ERampPhase Resolve(ERampPhase Combat, bool bCoreIntact, bool bCleared, bool bDrill) const;
};

// Completed waves only. Keep values independent of actors reused on restart.
struct FRampResult
{
    FRampMission Mission;
    ERampPhase Outcome = ERampPhase::Ready;
    FString Sites;
    int32 GateCoverage = 0;
    int32 CoreHealth = 0;
    int32 PilotHits = 0;
    bool bDefenseEnabled = false;
    bool bWall = false;
    bool bDetour = false;
};

struct FWallCrossing
{
    float Stop = 0.f;
    float Exit = 0.f;
    FVector Impact = FVector::ZeroVector;
    bool Blocks() const { return Exit > 0.f; }
};

// Local grid indices in metres. Z identifies the terrace (valley = 0).
struct FWallPlan
{
    FIntVector Cell = FIntVector::ZeroValue;
    bool bAlong = false;
    FWallCrossing Crossings[2]; // direct, east

    FVector Center() const { return FVector(Cell.X*100., Cell.Y*100., 130.); }
    FVector Extent() const { return bAlong ? FVector(50,350,130) : FVector(350,50,130); }
};

USTRUCT()
struct FWallSegment
{
    GENERATED_BODY()

    FWallPlan Plan;
    UPROPERTY()
    FRampTarget Target;
};

struct FWallRoute
{
    bool bEast = false;
    int32 First = INDEX_NONE;
    FVector Impact = FVector::ZeroVector;
    float BiteSeconds = 0.f;
    bool Blocked() const { return First != INDEX_NONE; }
};

struct FWallOrder
{
    static constexpr double Travel = 1.8;
    static constexpr double Print = 3.7;
    FWallPlan Plan;
    double Elapsed = 0.;
    bool bWaitingForRunner = false;
    int32 RebuildIndex = INDEX_NONE;
    bool bPaused = false;
    bool IsRebuild() const { return RebuildIndex != INDEX_NONE; }
    float Progress() const { return FMath::Clamp((Elapsed-Travel)/Print, 0., 1.); }
};

USTRUCT()
struct FRampRunner
{
    GENERATED_BODY()

    UPROPERTY()
    TObjectPtr<AAlienRunner> Actor;

    float Distance = 0.f;
    float BiteClock = 0.f;
    float WalkBlend = 0.f;
    float ImpactAge = 1.f;
    float DeadTime = 0.f;
    bool bDetour = false;
};

UCLASS()
class NACHTSCHICHT_API ARampEncounter : public AActor
{
    GENERATED_BODY()

public:
    ARampEncounter();
    virtual void Tick(float DeltaSeconds) override;
    ERampPhase GetPhase() const { return Phase; }
    const FRampTarget& GetGate() const { return Gate; }
    const FRampTarget& GetCore() const { return Core; }
    const AAlienRunner* GetRunner() const;
    const TArray<FRampRunner>& GetRunners() const { return Runners; }
    int32 GetLaunched() const { return Launched; }
    int32 GetRemaining() const { return Total() - Killed; }
    int32 Total() const { return bDrill ? 1 : Mission.bLongWave ? FRampMission::LongCount : WaveSize; }
    bool IsDrill() const { return bDrill; }
    bool HasBreaker() const { return bBreaker; }
    bool AutoRebuild() const { return bAutoRebuild; }
    static constexpr int32 RepairBudget = 2;
    static constexpr int32 RamDamage = 50;
    int32 BreakerTarget() const;
    void ToggleDrill();
    const FString& GetSaveNotice() const { return SaveNotice; }
    bool HasCheckpoint() const { return bHasCheckpoint; }
    bool IsRunning() const;
    const FRampMission& GetMission() const { return Mission; }
    const TOptional<FRampResult>& GetResult() const { return Result; }
    const TOptional<FRampResult>& GetPreviousResult() const { return PreviousResult; }
    FVector GetScanCenter() const { return GetActorTransform().TransformPosition(ScanCenter); }
    float GetScanRadius() const { return ScanRadius; }
    bool AtScanner(const ANachtschichtPilot* Pilot) const;
    bool AtStorage(const ANachtschichtPilot* Pilot) const;
    bool CanDeliver(const ANachtschichtPilot* Pilot) const;
    const AOreOutpost* GetOutpost() const;
    const AFreightLine* GetFreightLine() const;
    const AOreConveyor* GetConveyor() const;
    bool IsRouting() const { return Draft.Installed(); }
    const FPowerRoute& GetDraft() const { return Draft; }
    const TOptional<FVector>& GetPoleCursor() const { return PoleCursor; }
#if WITH_DEV_AUTOMATION_TESTS
    TOptional<FVector> TestPoleFoot;
#endif
    static constexpr int32 SiteCount = FRampMission::SiteCount;
    static constexpr int32 Budget = 2;
    AAutocannon* GetTurret(int32 Site) const { return Turrets.IsValidIndex(Site) ? Turrets[Site].Get() : nullptr; }
    bool IsBuilt(int32 Site) const { return Built.Contains(Site); }
    int32 GetBuiltCount() const { return Built.Num(); }
    bool IsDefenseEnabled() const { return bDefenseEnabled; }
    void ToggleSite(int32 Site);
    const TArray<FRampSample>& GetCoverage() const { return Coverage; }
    const FRampSample& GetCheckpoint(int32 Index) const { return Coverage[Checkpoints[Index]]; }
    const FString& GetPlanHint() const { return PlanHint; }
    const USplineComponent& GetPath(bool bDetour) const;
    static constexpr int32 WallBudget = 4;
    bool UsesDetour() const { return ActiveRoute.bEast; }
    const FWallRoute& GetWallRoute() const { return ActiveRoute; }
    FWallRoute PredictRoute(const FWallPlan* Extra = nullptr) const;
    const TArray<FWallSegment>& GetWalls() const { return Walls; }
    int32 GetHoveredWall() const { return HoveredWall; }
    int32 GetAttackedWall() const;
    bool IsPlanningWall() const { return bWallMode; }
    const TOptional<FWallOrder>& GetOrder() const { return Order; }
    const TOptional<FWallPlan>& GetPreview() const { return Preview; }
    const TArray<FVector>& GetBuildGrid() const { return Grid; }
    bool CanBuild() const { return bWallMode && Preview.IsSet() && bValidCell; }
    float GetDetourSeconds() const;
    float GetDistance() const { return Runners.IsEmpty() ? 0.f : Runners[Lead].Distance; }

protected:
    virtual void BeginPlay() override;

private:
    void QuickSave();
    void QuickLoad();
    void CaptureCheckpoint(FRampCheckpoint& Save, const ANachtschichtPilot& Pilot) const;
    void RestoreCheckpoint(const FRampCheckpoint& Save, ANachtschichtPilot& Pilot);
    void NotifySave(const FString& Text);
    void DeployStation();
    void ActivateStation();
    void UpdateStation();
    void ComputeCrossings(FWallPlan& Plan) const;
    bool AddWall(const FWallPlan& Plan);
    void StartAttack();
    void ResetAttack();
    void QuitGame();
    void ToggleFocus();
    void ToggleOverview();
    void ShowBattlefield(ANachtschichtPilot& Pilot) const;
    void ToggleTurrets();
    void ToggleBreaker();
    void ToggleRebuild();
    void Interact();
    void ToggleWaveLength();
    void ToggleGondola();
    void ToggleRefinery();
    void LaunchReserve();
    void FireReserve();
    void ToggleConveyor();
    void ToggleLoad();
    void ToggleRouting();
    void ConfirmCable();
    void TogglePower();
    void UpdatePoleCursor();
    void PrimaryClick();
    void SecondaryClick();
    void CycleSiteOrRotate();
    void ChooseSite(FKey Key);
    void RefreshPlan();
    void RefreshCoverage();
    void AdvanceOrder(float Seconds);
    bool ClearForRebuild(const FWallPlan& Plan) const;
    void DispatchRebuild();
    void CancelOrder();
    void UpdateDrone(float Seconds);
    int32 NextWall(const FRampRunner& Runner) const;
    bool HasLaunchSpace() const;
    void ToggleWallMode();
    void CloseWallMode();
    void RotateWall();
    void PlaceWall();
    void RemoveWall();
    void UpdatePreview();
    void RebuildGrid();
    bool FreeCell(const FWallPlan& Plan, bool bRebuild = false) const;
    const USplineComponent& Path() const { return GetPath(UsesDetour()); }
    void OpenPlan();
    void Strike(FRampTarget& Target, FRampRunner& Runner, const FVector& Impact);
    void PrepareWave();
    void LaunchRunner();
    void StepWave(float Seconds);
    void RecordResult(int32 PilotHits);
    void MoveRunner(FRampRunner& Runner, float Seconds, float Limit);
    AAlienRunner* SelectTarget(const AAutocannon& Gun) const;
    void UpdatePoses(float Seconds);
    void UpdateImpact(float DeltaSeconds);
    void ClearImpact();

    UPROPERTY(VisibleAnywhere, Category="Encounter")
    TObjectPtr<USplineComponent> Route;

    UPROPERTY(VisibleAnywhere, Category="Encounter")
    TObjectPtr<USplineComponent> Bypass;

    UPROPERTY(Transient)
    TArray<FWallSegment> Walls;
    FWallRoute ActiveRoute;
    int32 HoveredWall = INDEX_NONE;
    TOptional<FWallOrder> Order;
    UPROPERTY(Transient)
    TObjectPtr<AConstructionDrone> Drone;
    TOptional<FWallPlan> Preview;
    TArray<FVector> Grid;
    bool bWallMode = false;
    bool bAlong = false;
    bool bValidCell = false;

    UPROPERTY(EditInstanceOnly, Category="Encounter")
    FRampTarget Gate;

    UPROPERTY(EditInstanceOnly, Category="Encounter")
    FRampTarget Core;

    UPROPERTY(EditAnywhere, Category="Encounter", meta=(ClampMin="1", Units="cm/s"))
    float Speed = 440.f;

    UPROPERTY(EditAnywhere, Category="Encounter", meta=(ClampMin="0.1", Units="s"))
    float BiteInterval = 1.1f;

    UPROPERTY(EditAnywhere, Category="Encounter", meta=(ClampMin="1"))
    int32 BiteDamage = 20;

    UPROPERTY(EditAnywhere, Category="Wave", meta=(ClampMin="1", ClampMax="12"))
    int32 WaveSize = 12;

    UPROPERTY(EditAnywhere, Category="Wave", meta=(ClampMin="1", Units="s"))
    float SpawnInterval = 3.f;

    UPROPERTY(EditAnywhere, Category="Wave", meta=(ClampMin="1"))
    int32 WaveHealth = 70;

    UPROPERTY(EditInstanceOnly, Category="Scan", meta=(MakeEditWidget="true"))
    FVector ScanCenter = FVector(3210, -2010, 800);

    UPROPERTY(EditAnywhere, Category="Scan", meta=(ClampMin="1", Units="cm"))
    float ScanRadius = 450.f;

    UPROPERTY(Transient)
    TArray<FRampRunner> Runners;

    UPROPERTY(Transient)
    TObjectPtr<AAlienRunner> Spare;

    UPROPERTY(Transient)
    TObjectPtr<AOreOutpost> Outpost;
    UPROPERTY(Transient)
    TObjectPtr<AOreConveyor> Conveyor;
    UPROPERTY(Transient)
    TObjectPtr<ABaseSmelter> Smelter;
    UPROPERTY(Transient)
    TObjectPtr<AOutpostCable> Cable;
    UPROPERTY(Transient)
    TObjectPtr<AFreightLine> FreightLine;
    FPowerRoute Draft;
    TOptional<FVector> PoleCursor;
    FRampMission Mission;
    TOptional<FRampResult> Result;
    TOptional<FRampResult> PreviousResult;
    double WaveRemainder = 0.;
    double NextLaunch = 0.;
    int32 Launched = 0;
    int32 Killed = 0;
    int32 Lead = 0;
    bool bDrill = false;
    bool bBreaker = false;
    bool bAutoRebuild = false;

    UPROPERTY(EditInstanceOnly, Category="Encounter")
    TArray<TObjectPtr<AAutocannon>> Turrets;

    TArray<int32> Built;
    TArray<FRampSample> Coverage;
    int32 Checkpoints[3] = {};
    FString PlanHint;
    bool bDefenseEnabled = true;
    bool bOpenPlan = true;
    bool bHasCheckpoint = false;
    float SaveNoticeTime = 0.f;
    FString SaveNotice;

    UPROPERTY()
    TObjectPtr<UPointLightComponent> Flash;

    UPROPERTY()
    TArray<TObjectPtr<UStaticMeshComponent>> Fragments;

    ERampPhase Phase = ERampPhase::Ready;
    float AnimationTime = 0.f;
    float ImpactAge = 1.f;
    bool bShattered = false;
};
