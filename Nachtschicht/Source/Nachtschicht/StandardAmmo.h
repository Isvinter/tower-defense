#pragma once

#include "CoreMinimal.h"

struct FTurretMagazine
{
    static constexpr int32 Capacity = 96;
    static constexpr int32 ShortLoad = 72;
    int32 Rounds = Capacity;
    int32 Received = 0;
    static constexpr int32 LongWaveSpares = 3;
    int32 SparesUsed = 0;
    int32 LastDelivery = 0;
    double DeliveredAt = 0.;

    bool RequestsAmmo() const { return Rounds <= Capacity/2; }
    bool Spend()
    {
        if (!Rounds) return false;
        --Rounds;
        return true;
    }
};

// The foundry counts all ingots cast. Each completed or running press cycle
// owns exactly one of them. One case fits in the local station store.
struct FAmmoWorkshop
{
    static constexpr int32 CaseSize = 60;
    static constexpr double Duration = 2.;
    int32 Cases = 0;
    int32 Stock = 0;
    double Remaining = 0.;

    bool Active() const { return Remaining>0.; }
    double Progress() const { return Active() ? 1.-Remaining/Duration : 0.; }
    int32 Committed() const { return Cases+int32(Active()); }
    int32 Issued() const { return Cases*CaseSize-Stock; }

    void Start(int32 Cast)
    {
        if (!Active() && !Stock && Cast>Cases) Remaining = Duration;
    }

    void Advance(double Seconds)
    {
        if (!Active()) return;
        Remaining -= Seconds;
        if (Remaining > 1.e-8) return;
        Remaining = 0.;
        ++Cases;
        Stock = CaseSize;
    }

    // Snapshot both requests before dispatch. Top up the lower magazine first,
    // sharing a scarce case evenly when both guns are running low.
    void Supply(FTurretMagazine& A, FTurretMagazine& B, double Time)
    {
        if (!Stock) return;
        const bool RequestA = A.RequestsAmmo(), RequestB = B.RequestsAmmo();
        if (!RequestA && !RequestB) return;
        const int32 BeforeA = A.Rounds, BeforeB = B.Rounds;
        while (Stock)
        {
            const bool CanA = RequestA && A.Rounds<A.Capacity;
            const bool CanB = RequestB && B.Rounds<B.Capacity;
            if (!CanA && !CanB) break;
            auto& Next = CanA && (!CanB || A.Rounds<=B.Rounds) ? A : B;
            ++Next.Rounds;
            --Stock;
        }
        auto Record = [Time](FTurretMagazine& Magazine, int32 Before)
        {
            if (Magazine.Rounds==Before) return;
            Magazine.LastDelivery = Magazine.Rounds-Before;
            Magazine.Received += Magazine.LastDelivery;
            Magazine.DeliveredAt = Time;
        };
        Record(A,BeforeA);
        Record(B,BeforeB);
    }
};
