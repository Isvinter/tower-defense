#include "RampCheckpoint.h"

#include "HAL/PlatformFileManager.h"
#include "Misc/Crc.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Serialization/MemoryReader.h"
#include "Serialization/MemoryWriter.h"

namespace
{
    constexpr uint32 RampMagic = 0x4e535250;
    constexpr uint32 RampVersion = 5;
    constexpr int32 MaxSaveBytes = 32768;

    // Reject oversized counts before allocating or indexing any data from disk.
    template<typename ArrayType>
    bool ResizeForArchive(FArchive& Ar, ArrayType& Items, int32 Limit)
    {
        int32 Count = Items.Num();
        Ar << Count;
        if (Ar.IsError() || Count<0 || Count>Limit)
        {
            Ar.SetError();
            return false;
        }
        if (Ar.IsLoading()) Items.SetNum(Count);
        return true;
    }

    void SerializePlan(FArchive& Ar, FWallPlan& Plan)
    {
        Ar << Plan.Cell << Plan.bAlong;
    }
}

FString FRampCheckpoint::Path()
{
    // Tests have their own persistent slot, including in packaged builds.
    return FPaths::ProjectSavedDir() / (GIsAutomationTesting ? TEXT("Automation") : TEXT("SaveGames")) / TEXT("Rampe.sav");
}

bool FRampCheckpoint::Write()
{
    if (!Valid()) return false;
    TArray<uint8> Bytes;
    FMemoryWriter Writer(Bytes,true);
    uint32 Magic = RampMagic, Version = RampVersion;
    Writer << Magic << Version;
    Serialize(Writer,Version);
    uint32 Checksum = FCrc::MemCrc32(Bytes.GetData(),Bytes.Num());
    Writer << Checksum;
    if (Writer.IsError() || Bytes.Num()>MaxSaveBytes) return false;

    const FString Slot = Path(), Temp = Slot+TEXT(".tmp");
    auto& Files = FPlatformFileManager::Get().GetPlatformFile();
    if (!Files.CreateDirectoryTree(*FPaths::GetPath(Slot))) return false;
    // On Linux the final rename in the same directory replaces the slot atomically.
    return FFileHelper::SaveArrayToFile(Bytes,*Temp) && Files.MoveFile(*Slot,*Temp);
}

bool FRampCheckpoint::Read()
{
    const FString Slot = Path();
    const int64 Size = FPlatformFileManager::Get().GetPlatformFile().FileSize(*Slot);
    TArray<uint8> Bytes;
    if (Size<12 || Size>MaxSaveBytes || !FFileHelper::LoadFileToArray(Bytes,*Slot) || Bytes.Num()!=Size)
        return false;
    FMemoryReader Reader(Bytes,true);
    uint32 Magic = 0, Version = 0, Checksum = 0;
    Reader << Magic << Version;
    if (Magic!=RampMagic || Version<1 || Version>RampVersion) return false;
    Reader.Seek(Size-4);
    Reader << Checksum;
    if (Checksum!=FCrc::MemCrc32(Bytes.GetData(),Bytes.Num()-4)) return false;
    Reader.Seek(8);
    Serialize(Reader,Version);
    return !Reader.IsError() && Reader.Tell()==Size-4 && Valid();
}

void FRampCheckpoint::Serialize(FArchive& Ar, uint32 Version)
{
    uint8 PhaseCode = uint8(Phase);
    Ar << PhaseCode << Remainder << NextLaunch << Animation << Gate << Core << Lead << WaveSize;
    Phase = ERampPhase(PhaseCode);
    Ar << bDefense << bBreaker << bRebuild;
    for (int32& Site : Sites) Ar << Site;
    for (auto& Gun : Guns) Ar << Gun.Yaw << Gun.Pitch << Gun.Shots << Gun.Burst << Gun.Cooldown;
    Ar << Pilot.Location << Pilot.Velocity << Pilot.Rotation << Pilot.Zoom << Pilot.PilotZoom;
    Ar << Pilot.LeapCooldown << Pilot.ShotDelay << Pilot.Shots << Pilot.Hits << Pilot.Kills;
    Ar << Pilot.bFalling << Pilot.bLeaping << Pilot.bOverview << Pilot.bTracking;

    auto& M = Mission;
    Ar << M.bOutpost << M.OutpostSite << M.BuildStartedAt << M.KitOrigin << M.StationAt << M.bShortLoad;
    Ar << M.Time << M.Scan << M.SampleAt << M.GateLostAt << M.GateBreaker << M.FirstAtCore;
    Ar << M.AtCore << M.Direct << M.East << M.Breaches << M.Rebuilt;
    Ar << M.bIsolated << M.UnpoweredSeconds;
    if (!ResizeForArchive(Ar,M.Power.Points,FPowerRoute::MaxPoles+2)) return;
    for (FVector& Point : M.Power.Points) Ar << Point;

    auto& Ore = M.Ore;
    Ar << Ore.Stored << Ore.Carried << Ore.Delivered << Ore.Elapsed;
    auto& Belt = Ore.Belt;
    Ar << Belt.Clock << Belt.NextLoad << Belt.Received << Belt.bPaused;
    if (!ResizeForArchive(Ar,Belt.Arrivals,Belt.Slots)) return;
    for (double& Arrival : Belt.Arrivals) Ar << Arrival;
    Ar << Ore.Smelter.Stock << Ore.Smelter.Ingots << Ore.Smelter.Remaining;
    Ar << Ore.Workshop.Cases << Ore.Workshop.Stock << Ore.Workshop.Remaining;
    for (auto& Mag : M.Magazines)
        Ar << Mag.Rounds << Mag.Received << Mag.LastDelivery << Mag.DeliveredAt;

    if (!ResizeForArchive(Ar,Enemies,Version>=3 ? FRampMission::LongCount : 12)) return;
    for (auto& Enemy : Enemies)
        Ar << Enemy.Health << Enemy.Distance << Enemy.Bite << Enemy.Walk << Enemy.Impact << Enemy.Dead << Enemy.bEast;
    if (!ResizeForArchive(Ar,Walls,ARampEncounter::WallBudget)) return;
    for (auto& Wall : Walls)
    {
        SerializePlan(Ar,Wall.Plan);
        Ar << Wall.Health;
    }
    bool bOrder = Order.IsSet();
    Ar << bOrder;
    if (bOrder)
    {
        if (Ar.IsLoading()) Order.Emplace();
        SerializePlan(Ar,Order->Plan);
        Ar << Order->Elapsed << Order->bWaitingForRunner << Order->RebuildIndex << Order->bPaused;
    }
    else Order.Reset();
    Ar << ReturnTime;
    if (ReturnTime>=0.) SerializePlan(Ar,ReturnFrom);
    if (Version>=2) Ar << M.Gondola.bEnabled << M.Gondola.bPaused << M.Gondola.Clock;
    else M.Gondola = {};
    if (Version>=3)
    {
        Ar << M.Gondola.bPumpOff << M.Gondola.FillTime << M.Gondola.Received;
        for (auto& Mag : M.Magazines) Ar << Mag.SparesUsed;
    }
    else
    {
        // 4a started with eight units already delivered to the valley.
        M.Gondola.Received = M.Gondola.bEnabled ? M.Gondola.Capacity : 0;
        M.Gondola.FillTime = 0.;
        M.Gondola.bPumpOff = false;
        for (auto& Mag : M.Magazines) Mag.SparesUsed = 0;
    }
    if (Ar.IsLoading()) M.bLongWave = Version>=3 && WaveSize==FRampMission::LongCount;
    auto& Refinery = M.Gondola.Refinery;
    if (Version>=4) Ar << Refinery.bPaused << Refinery.Remaining << Refinery.Fuel;
    else Refinery = {}; // All previous deliveries are available for the first batch.
    auto& D = M.Gondola.Reserve;
    if (Version>=5) Ar << D.Flights << D.Shots << D.Kills << D.Remaining << D.Cooldown << D.Aim;
    else D = {};
}

bool FRampCheckpoint::Valid() const
{
    const auto& M = Mission;
    const auto& O = M.Ore;
    const auto& W = O.Workshop;
    const auto& S = O.Smelter;
    const auto& Belt = O.Belt;
    if (Phase<ERampPhase::Approach || Phase>ERampPhase::AwaitSample ||
        !Enemies.IsValidIndex(Lead) || Enemies.Num()>WaveSize || (M.bLongWave ? WaveSize!=M.LongCount : WaveSize>12) ||
        Sites[0]<0 || Sites[0]>=Sites[1] || Sites[1]>=M.SiteCount ||
        Gate<0 || Core<=0 || Pilot.Location.ContainsNaN() || Pilot.Velocity.ContainsNaN() ||
        Pilot.Rotation.ContainsNaN() || !(Pilot.Zoom>=1800.f && Pilot.Zoom<=22000.f) ||
        !(M.Time>=0. && M.Time<86400.) || !(Remainder>=0. && Remainder<1.) ||
        !FMath::IsFinite(NextLaunch) || M.OutpostSite<0 || M.OutpostSite>1 ||
        (M.BuildStartedAt && !M.bOutpost) || (M.StationAt && !M.BuildStartedAt)) return false;
    if (!M.Gondola.Valid(M.Time) || (M.Gondola.bEnabled && (M.bOutpost || M.Scan || M.SampleAt))) return false;
    if (M.Power.Points.Num()==1 || (M.Power.Installed() && !M.StationAt) ||
        (M.bIsolated && !M.Power.Installed())) return false;
    if (M.Power.Installed())
    {
        FPowerRoute Route;
        const auto& Points = M.Power.Points;
        for (auto P : Points) if (P.ContainsNaN()) return false;
        Route.Points = {Points[0],Points.Last()};
        for (int32 I=1; I<Points.Num()-1; ++I)
            if (!Route.AddPole(Points[I]) || !Route.Points[I].Equals(Points[I])) return false;
        if (Route.Length()<300. || Route.Length()>Route.Budget) return false;
    }
    if (O.Stored<0 || O.Stored>O.Capacity || O.Carried<0 || O.Carried>O.CargoLimit ||
        !(O.Elapsed>=0. && O.Elapsed<O.Cycle) || !(Belt.Clock>=0. && Belt.Clock<=M.Time+1.e-6) ||
        !FMath::IsFinite(Belt.NextLoad) || Belt.Received<0 || Belt.Received>O.Delivered ||
        (!M.StationAt && !Belt.Arrivals.IsEmpty())) return false;
    double Last = Belt.Clock;
    for (double Arrival : Belt.Arrivals)
    {
        if (!(Arrival>Last && Arrival<=Belt.Clock+60.)) return false;
        Last = Arrival;
    }
    if (!(S.Remaining>=0. && S.Remaining<=S.Duration) || !(W.Remaining>=0. && W.Remaining<=W.Duration) ||
        S.Stock<0 || S.Ingots<0 || S.Ingots>100000 || W.Cases<0 || W.Cases>100000 ||
        W.Stock<0 || W.Stock>W.CaseSize || (W.Stock && W.Active()) || O.FreeIngots()<0 ||
        O.Delivered!=int64(S.Stock)+S.InProcess()+S.Cost*S.Ingots) return false;
    int64 Issued = 0;
    for (int32 I=0; I<ARampEncounter::Budget; ++I)
    {
        const auto& Mag = M.Magazines[Sites[I]];
        if (Mag.SparesUsed<0 || Mag.SparesUsed>(M.bLongWave ? Mag.LongWaveSpares : 0) ||
            Mag.Rounds<0 || Mag.Rounds>Mag.Capacity || Mag.Received<0 || Guns[I].Shots<0 ||
            Guns[I].Yaw.ContainsNaN() || Guns[I].Pitch.ContainsNaN() || !FMath::IsFinite(Guns[I].Cooldown) ||
            int64(Mag.Rounds)+Guns[I].Shots!=int64(M.StartingRounds())+Mag.Received+Mag.SparesUsed*Mag.Capacity) return false;
        Issued += Mag.Received;
    }
    if (Issued!=W.Issued()) return false;
    for (const auto& E : Enemies)
        if (E.Health<0 || !(E.Distance>=0.f && E.Distance<100000.f) || !FMath::IsFinite(E.Bite)) return false;
    for (const auto& Wall : Walls)
        if (Wall.Health<0 || Wall.Health>100 || Wall.Plan.Cell.Z!=0) return false;
    return !Order.IsSet() || (Order->Elapsed>=0. && (!Order->IsRebuild() || Walls.IsValidIndex(Order->RebuildIndex)));
}
