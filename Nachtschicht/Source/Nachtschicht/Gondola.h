#pragma once

#include "CoreMinimal.h"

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

    int32 CompletedTrips() const { return FMath::FloorToInt(Clock/Cycle); }
    double LegTime() const { return Clock - CompletedTrips()*Cycle; }
    bool Outbound() const { return LegTime()>=Depart && LegTime()<Arrive; }
    int32 Cargo() const { return Outbound() ? Load : 0; }
    int32 Summit() const { return (CompletedTrips() + (LegTime()>=Arrive ? 1 : 0))*Load; }
    int32 Valley() const { return Received-Summit()-Cargo(); }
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
        // Stop at each handoff. A dispatch can unblock the pump, and a pipe
        // delivery can start loading, even within a single large update.
        while (Seconds>1.e-9)
        {
            const bool bFeed = !Full() && (!bPumpOff || InPipe());
            const bool bMove = !bPaused && !Waiting();
            if (!bFeed && !bMove) break;
            double Step = bFeed ? FMath::Min(Seconds,Fill-FillTime) : Seconds;
            if (bMove)
            {
                const double T = LegTime();
                const double Next = T<Depart ? Depart : T<Arrive ? Arrive : Cycle;
                Step = FMath::Min(Step,Next-T);
                Clock += Step;
                const double Whole = FMath::RoundToDouble(Clock);
                if (FMath::IsNearlyEqual(Clock,Whole,1.e-8)) Clock = Whole;
            }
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
        if (!bEnabled) return !bPaused && Clock==0. && !bPumpOff && !Received && !FillTime;
        if (!(Clock>=0. && Clock<=MissionTime+1.e-6 && FillTime>=0. && FillTime<Fill) ||
            Received<0 || Received>Capacity+MissionTime/Fill+1.e-6) return false;
        return Valley()>=0 && Valley()<=Capacity && (!Full() || FillTime==0.) &&
            (LegTime()==0. || LegTime()>=Depart || Valley()>=Load);
    }
};
