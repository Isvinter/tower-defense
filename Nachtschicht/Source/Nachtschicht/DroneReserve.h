#pragma once

#include "CoreMinimal.h"

// One interceptor per hangar. Flight time includes both transfers. The return
// is prepaid, so losing the supply line cannot strand the aircraft.
struct FDroneReserve
{
    static constexpr int32 Cost = 6;
    static constexpr int32 StartingFuel = 6;
    static constexpr double Travel = 3.;
    static constexpr double Duration = 30.;
    static constexpr double FireInterval = .75;
    static constexpr double Range = 3900.;
    static constexpr int32 Damage = 10;

    int32 Flights = 0;
    int32 Shots = 0;
    int32 Kills = 0;
    double Remaining = 0.;
    double Cooldown = 0.;
    FVector Aim = FVector::ZeroVector; // ramp coordinates

    bool Flying() const { return Remaining>0.; }
    bool Defending() const { return Remaining<=Duration-Travel && Remaining>Travel; }
    int32 Fuel(int32 Produced) const { return StartingFuel+Produced-Flights*Cost; }
    bool Launch(int32 Produced)
    {
        if (Flying() || Fuel(Produced)<Cost) return false;
        ++Flights;
        Remaining = Duration;
        return true;
    }

    void Advance(double Seconds)
    {
        if (!Flying()) return;
        Remaining = FMath::Max(0.,Remaining-Seconds);
        if (FMath::IsNearlyEqual(Remaining,Duration-Travel,1.e-8)) Remaining = Duration-Travel;
        if (FMath::IsNearlyEqual(Remaining,Travel,1.e-8)) Remaining = Travel;
        if (Remaining<1.e-8) Remaining = 0.;
        Cooldown = Defending() ? FMath::Max(0.,Cooldown-Seconds) : 0.;
        if (Cooldown<1.e-8) Cooldown = 0.;
    }

    static FVector Dock() { return {-2230,1200,936}; }
    FVector Position() const
    {
        const double T = FMath::SmoothStep(0.,Travel,FMath::Min(Duration-Remaining,Remaining));
        const double Hover = FMath::Sin((Duration-Remaining)*2.)*21.;
        return FMath::Lerp(Dock(),FVector(-1430,480,1580+Hover),T)+FVector(0,0,4.*T*(1.-T)*350.);
    }
    FVector Muzzle() const { return Position()-FVector(0,0,90); }

    bool Valid(int32 Produced, double Time) const
    {
        if (Flights<0 || Flights>(StartingFuel+Produced)/Cost || Shots<0 || Kills<0 || Kills>Shots ||
            Shots>Flights*((Duration-2*Travel)/FireInterval) || Aim.ContainsNaN() ||
            !(Remaining>=0. && Remaining<=Duration && Cooldown>=0. && Cooldown<=FireInterval)) return false;
        return (!Flying() || Flights>0) && (!Cooldown || (Defending() && Shots>0)) &&
            Flights*Duration-Remaining<=Time+1.e-5;
    }
};
