#pragma once

#include "CoreMinimal.h"
#include "DroneReserve.h"

// A batch reserves its input until completion, including across manual stops.
// Delivered is cumulative, so neither loading a save nor stopping the winch
// can put consumed condensate back on the dock.
struct FCondensateRefinery
{
    static constexpr int32 Cost = 2;
    static constexpr double Duration = 8.;
    bool bPaused = false;
    double Remaining = 0.;
    int32 Fuel = 0;

    int32 InProcess() const { return Remaining>0. ? Cost : 0; }
    double Progress() const { return Remaining>0. ? 1.-Remaining/Duration : 0.; }

    void Advance(double Seconds, int32 Delivered)
    {
        if (bPaused) return;
        while (Fuel<Delivered/Cost)
        {
            if (Remaining==0.) Remaining = Duration;
            if (Seconds<Remaining-1.e-8)
            {
                Remaining -= Seconds;
                break;
            }
            Seconds = FMath::Max(0.,Seconds-Remaining);
            Remaining = 0.;
            ++Fuel;
        }
    }
};

// The pump and the winch can stop independently. A completed stroke feeds one
// unit into the pipe. Only its arrival makes it available to the loader.
struct FGondola
{
    static constexpr int32 Load = 4;
    static constexpr int32 Capacity = 2*Load;
    static constexpr double Stroke = 3.;
    static constexpr double Fill = Stroke + 1.;
    static constexpr double Depart = 2.;
    static constexpr double Arrive = Depart + 9.;
    static constexpr double Return = Arrive + 2.;
    static constexpr double Cycle = Return + 7.;

    bool bEnabled = false;
    bool bPaused = false;
    double Clock = 0.;
    bool bPumpOff = false;
    double FillTime = 0.;
    int32 Received = 0; // cumulative at pipe outlet, including any imported 4a stock
    FCondensateRefinery Refinery;
    FDroneReserve Reserve;

    int32 TankFuel() const { return bEnabled ? Reserve.Fuel(Refinery.Fuel) : 0; }
    bool LaunchDrone() { return bEnabled && Reserve.Launch(Refinery.Fuel); }

    int32 CompletedTrips() const { return FMath::FloorToInt(Clock/Cycle); }
    double LegTime() const { return Clock - CompletedTrips()*Cycle; }
    bool Outbound() const { return LegTime()>=Depart && LegTime()<Arrive; }
    int32 Cargo() const { return Outbound() ? Load : 0; }
    int32 Delivered() const { return (CompletedTrips() + (LegTime()>=Arrive ? 1 : 0))*Load; }
    int32 Valley() const { return Received-Delivered()-Cargo(); }
    int32 SummitStock() const { return Delivered()-Refinery.Fuel*Refinery.Cost-Refinery.InProcess(); }
    double SupplySeconds() const { return Refinery.Remaining+(SummitStock()/Refinery.Cost)*Refinery.Duration; }
    bool Full() const { return Valley()==Capacity; }
    bool InPipe() const { return FillTime>=Stroke; }
    bool Waiting() const { return LegTime()==0. && Valley()<Load; }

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
        if (!bEnabled) return;
        Reserve.Advance(Seconds);
        // Stop at each handoff. A dispatch can unblock the pump, and a pipe
        // delivery can start loading, even within a single large update.
        while (Seconds>1.e-9)
        {
            const bool bFeed = !Full() && (!bPumpOff || InPipe());
            const bool bMove = !bPaused && !Waiting();
            double Step = bFeed ? FMath::Min(Seconds,Fill-FillTime) : Seconds;
            const int32 Before = Delivered();
            if (bMove)
            {
                const double T = LegTime();
                const double Next = T<Depart ? Depart : T<Arrive ? Arrive : Cycle;
                Step = FMath::Min(Step,Next-T);
                Clock += Step;
                const double Whole = FMath::RoundToDouble(Clock);
                if (FMath::IsNearlyEqual(Clock,Whole,1.e-8)) Clock = Whole;
            }
            // Only stock already on the summit can be processed during Step.
            Refinery.Advance(Step,Before);
            if (Delivered()!=Before) Refinery.Advance(0.,Delivered());
            if (bFeed)
            {
                FillTime += Step;
                if (FMath::IsNearlyEqual(FillTime,Stroke,1.e-8)) FillTime = Stroke;
                if (FillTime>=Fill-1.e-8)
                {
                    FillTime = 0.;
                    ++Received;
                }
            }
            Seconds -= Step;
        }
    }

    bool Valid(double MissionTime) const
    {
        if (!bEnabled) return !bPaused && Clock==0. && !bPumpOff && !Received && !FillTime &&
            !Refinery.bPaused && !Refinery.Fuel && !Refinery.Remaining && !Reserve.Flights && Reserve.Valid(0,0.);
        if (!(Clock>=0. && Clock<=MissionTime+1.e-6 && FillTime>=0. && FillTime<Fill) ||
            Received<0 || Received>Capacity+MissionTime/Fill+1.e-6) return false;
        if (!(Refinery.Remaining>=0. && Refinery.Remaining<=Refinery.Duration) ||
            Refinery.Fuel<0 || Refinery.Fuel>Delivered()/Refinery.Cost || SummitStock()<0) return false;
        return Reserve.Valid(Refinery.Fuel,MissionTime) &&
            Valley()>=0 && Valley()<=Capacity && (!Full() || FillTime==0.) &&
            (LegTime()==0. || LegTime()>=Depart || Valley()>=Load);
    }
};
