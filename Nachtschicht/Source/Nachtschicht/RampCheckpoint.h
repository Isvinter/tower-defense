#pragma once

#include "RampEncounter.h"

// Values only. Site numbers, wall order and launch order are stable on L_Rampe.
// No actor addresses, mesh state or presentation-only effects cross the disk boundary.
struct FGunCheckpoint
{
    FRotator Yaw = FRotator::ZeroRotator, Pitch = FRotator::ZeroRotator;
    int32 Shots = 0, Burst = 0;
    float Cooldown = 0.f;
};

struct FPilotCheckpoint
{
    FVector Location = FVector::ZeroVector, Velocity = FVector::ZeroVector;
    FRotator Rotation = FRotator::ZeroRotator;
    float Zoom = 0.f, PilotZoom = 0.f, LeapCooldown = 0.f, ShotDelay = 0.f;
    int32 Shots = 0, Hits = 0, Kills = 0;
    bool bFalling = false, bLeaping = false, bOverview = false, bTracking = false;
};

struct FRampCheckpoint
{
    struct FEnemy
    {
        int32 Health = 0;
        float Distance = 0.f, Bite = 0.f, Walk = 0.f, Impact = 0.f, Dead = 0.f;
        bool bEast = false;
    };
    struct FWall
    {
        FWallPlan Plan;
        int32 Health = 0;
    };

    FRampMission Mission;
    ERampPhase Phase = ERampPhase::Ready;
    double Remainder = 0., NextLaunch = 0.;
    float Animation = 0.f;
    int32 Gate = 0, Core = 0, Lead = 0, WaveSize = 0;
    bool bDefense = false, bBreaker = false, bRebuild = false;
    int32 Sites[ARampEncounter::Budget] = {};
    FGunCheckpoint Guns[ARampEncounter::Budget];
    FPilotCheckpoint Pilot;
    TArray<FEnemy> Enemies;
    TArray<FWall> Walls;
    TOptional<FWallOrder> Order;
    // A returning drone delays the next repair even after its order is done.
    double ReturnTime = -1.;
    FWallPlan ReturnFrom;

    static FString Path();
    bool Write();
    bool Read();

private:
    void Serialize(FArchive& Ar, uint32 Version);
    bool Valid() const;
};
