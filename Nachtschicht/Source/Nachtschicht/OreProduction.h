#pragma once

#include "CoreMinimal.h"

// One fissure, one buffer and a short manual delivery route on L_Rampe.
struct FOreProduction
{
    static constexpr int32 Capacity = 4;
    static constexpr int32 CargoLimit = 2;
    static constexpr double Cycle = 3.;

    int32 Stored = 0;
    int32 Carried = 0;
    int32 Delivered = 0;
    double Elapsed = 0.;

    bool Full() const { return Stored == Capacity; }
    double Progress() const { return Elapsed / Cycle; }
    int32 Loadable() const { return FMath::Min(Stored, CargoLimit - Carried); }

    void Advance(double Seconds)
    {
        if (Full() || Seconds <= 0.) return;
        Elapsed += Seconds;
        while (!Full() && Elapsed >= Cycle - 1.e-6)
        {
            Elapsed = FMath::Max(0., Elapsed - Cycle);
            ++Stored;
        }
        // Time spent with a full buffer cannot pay for the next cycle.
        if (Full()) Elapsed = 0.;
    }

    void Load()
    {
        const int32 Count = Loadable();
        Stored -= Count;
        Carried += Count;
    }

    void Unload()
    {
        Delivered += Carried;
        Carried = 0;
    }
};
