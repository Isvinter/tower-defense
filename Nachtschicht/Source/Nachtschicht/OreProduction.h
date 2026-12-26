#pragma once

#include "CoreMinimal.h"
#include "StandardAmmo.h"

// Arrival times run on the belt's own clock. Stopping it freezes both freight
// and loader spacing. The drill and the pilot can still use the same buffer.
struct FOreBelt
{
    static constexpr int32 Slots = 3;
    static constexpr double Speed = 750.; // cm/s
    static constexpr double Interval = 4.;
    double Travel = 0.;
    double Clock = 0.;
    double NextLoad = 0.;
    TArray<double, TInlineAllocator<Slots>> Arrivals;
    int32 Received = 0;
    bool bPaused = false;

    bool Running() const { return Travel > 0. && !bPaused; }
    double Progress(int32 I) const { return FMath::Clamp(1. - (Arrivals[I]-Clock)/Travel, 0., 1.); }
};

// Both delivery routes feed the same furnace. Reserve an entire batch
// when heating begins so a halted conveyor cannot interrupt a pour.
struct FAlloySmelter
{
    static constexpr int32 Cost = 2;
    static constexpr double Duration = 3.;
    static constexpr double PourStart = .55;
    int32 Stock = 0;
    int32 Ingots = 0;
    double Remaining = 0.;

    bool Active() const { return Remaining > 0.; }
    double Progress() const { return Active() ? 1.-Remaining/Duration : 0.; }
    int32 InProcess() const { return Active() ? Cost : 0; }

    void Receive(int32 Count)
    {
        Stock += Count;
        StartBatch();
    }

    void Advance(double Seconds)
    {
        while (Active() && Seconds > 0.)
        {
            const double Step = FMath::Min(Seconds,Remaining);
            Remaining -= Step;
            Seconds -= Step;
            if (Remaining > 1.e-8) break;
            Remaining = 0.;
            ++Ingots;
            StartBatch();
        }
    }

private:
    void StartBatch()
    {
        if (Active() || Stock < Cost) return;
        Stock -= Cost;
        Remaining = Duration;
    }
};

struct FOreProduction
{
    static constexpr int32 Capacity = 4;
    static constexpr int32 CargoLimit = 2;
    static constexpr double Cycle = 3.;

    int32 Stored = 0;
    int32 Carried = 0;
    int32 Delivered = 0; // cumulative, including ore already processed
    double Elapsed = 0.;
    FOreBelt Belt;
    FAlloySmelter Smelter;
    FAmmoWorkshop Workshop;
    int32 FreeIngots() const { return Smelter.Ingots-Workshop.Committed(); }

    bool Full() const { return Stored == Capacity; }
    double Progress() const { return Elapsed / Cycle; }
    int32 Loadable() const { return FMath::Min(Stored, CargoLimit - Carried); }

    void Advance(double Seconds, bool bPowered)
    {
        // Stop at each event so an item produced at the end of a step
        // cannot travel for that entire step, even during a long update.
        while (Seconds > 0.)
        {
            const bool bDrilling = bPowered && !Full();
            double Step = bDrilling ? FMath::Min(Seconds, Cycle-Elapsed) : Seconds;
            // The press can start only once the pour is complete.
            Workshop.Start(Smelter.Ingots);
            if (Smelter.Active()) Step = FMath::Min(Step,Smelter.Remaining);
            if (Belt.Running())
            {
                if (!Belt.Arrivals.IsEmpty())
                    Step = FMath::Min(Step, Belt.Arrivals[0]-Belt.Clock);
                if (Stored && Belt.Arrivals.Num() < Belt.Slots)
                    Step = FMath::Min(Step, FMath::Max(0., Belt.NextLoad-Belt.Clock));
                Belt.Clock += Step;
            }
            Seconds -= Step;
            Workshop.Advance(Step);
            Smelter.Advance(Step);
            Workshop.Start(Smelter.Ingots);
            if (bDrilling)
            {
                Elapsed += Step;
                if (Elapsed >= Cycle-1.e-8)
                {
                    Elapsed = 0.;
                    ++Stored;
                }
            }
            if (!Belt.Running()) continue;
            if (!Belt.Arrivals.IsEmpty() && Belt.Arrivals[0] <= Belt.Clock+1.e-8)
            {
                Belt.Arrivals.RemoveAt(0);
                ++Belt.Received;
                Receive(1);
            }
            if (Stored && Belt.Arrivals.Num() < Belt.Slots && Belt.NextLoad <= Belt.Clock+1.e-8)
            {
                --Stored;
                Belt.Arrivals.Add(Belt.Clock+Belt.Travel);
                Belt.NextLoad = Belt.Clock+Belt.Interval;
            }
        }
    }

    void Load()
    {
        const int32 Count = Loadable();
        Stored -= Count;
        Carried += Count;
    }

    void Unload()
    {
        Receive(Carried);
        Carried = 0;
    }

private:
    void Receive(int32 Count)
    {
        Delivered += Count;
        Smelter.Receive(Count);
    }
};
