#pragma once

#include "CoreMinimal.h"

// Local deck coordinates in cm. Points include the two automatic sockets.
// A draft is independent of the installed line until the player confirms.
struct FPowerRoute
{
    static constexpr int32 MaxPoles = 3;
    static constexpr double Budget = 8000.;
    static constexpr double Height = 610.;
    static constexpr double Snap = 260.;
    TArray<FVector,TInlineAllocator<MaxPoles+2>> Points;

    bool Installed() const { return Points.Num() >= 2; }
    double Length() const
    {
        double Total = 0.;
        for (int32 I=1; I<Points.Num(); ++I) Total += FVector::Distance(Points[I-1], Points[I]);
        return Total;
    }

    // Only the two clear strips between the surveyed conveyor lanes on L_Rampe
    // support pylons. Cable can span the ravine without a foundation.
    static FBox2D Deck(int32 Leg)
    {
        return Leg ? FBox2D({3040,-1300},{3380,2070}) : FBox2D({1250,2070},{3380,2330});
    }

    bool AtSocket(FVector Foot) const
    {
        return Installed() && FVector::DistSquared2D(Foot,Points.Last()) <= Snap*Snap;
    }

    bool AddPole(FVector Foot)
    {
        if (!Installed() || Points.Num() >= MaxPoles+2) return false;
        const FVector2D XY(Foot);
        if (!Deck(0).IsInsideOrOn(XY) && !Deck(1).IsInsideOrOn(XY)) return false;
        const FVector Pole(Foot.X,Foot.Y,Points[0].Z);
        for (const FVector& Point : Points)
            if (FVector::DistSquared(Point,Pole) < 300.*300.) return false;
        const FVector& From = Points.Last(1);
        const FVector& To = Points.Last();
        // Keep the run moving from base to mine, avoiding loops and backtracking.
        if (FVector::DotProduct(Pole-From,To-Points[0]) <= 0.) return false;
        if (Length()-FVector::Distance(From,To)+FVector::Distance(From,Pole)+FVector::Distance(Pole,To)>Budget)
            return false;
        Points.Insert(Pole,Points.Num()-1);
        return true;
    }
};
