#pragma once

#include "CoreMinimal.h"

// Two prefilled batches for the ramp trial. The winch clock stops independently
// of combat. With no other producer or consumer it also determines all stocks.
struct FGondola
{
    static constexpr int32 Load = 4;
    static constexpr int32 Trips = 2;
    static constexpr double Depart = 2.;
    static constexpr double Arrive = Depart + 9.;
    static constexpr double Return = Arrive + 2.;
    static constexpr double Cycle = Return + 7.;
    static constexpr double Duration = Trips * Cycle;

    bool bEnabled = false;
    bool bPaused = false;
    double Clock = 0.;

    bool Done() const { return Clock >= Duration; }
    int32 CompletedTrips() const { return FMath::FloorToInt(Clock/Cycle); }
    double LegTime() const { return Clock - CompletedTrips()*Cycle; }
    bool Outbound() const { return LegTime()>=Depart && LegTime()<Arrive; }
    int32 Cargo() const { return Outbound() ? Load : 0; }
    int32 Summit() const { return (CompletedTrips() + (LegTime()>=Arrive ? 1 : 0))*Load; }
    int32 Valley() const { return bEnabled ? Trips*Load-Summit()-Cargo() : 0; }

    double Position() const
    {
        const double T = LegTime();
        if (T<Depart) return 0.;
        if (T<Arrive) return FMath::SmoothStep(Depart,Arrive,T);
        if (T<Return) return 1.;
        return 1.-FMath::SmoothStep(Return,Cycle,T);
    }

    void Advance(double Seconds)
    {
        if (!bEnabled || bPaused || Done()) return;
        Clock = FMath::Min(Clock+Seconds,Duration);
        // Keep exact handoffs on their simulation tick, including after a load.
        const double Whole = FMath::RoundToDouble(Clock);
        if (FMath::IsNearlyEqual(Clock,Whole,1.e-8)) Clock = Whole;
    }

    bool Valid(double MissionTime) const
    {
        if (!bEnabled) return !bPaused && Clock==0.;
        return Clock>=0. && Clock<=Duration && Clock<=MissionTime+1.e-6 && !(bPaused && Done());
    }
};
