#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AlienRunner.generated.h"

class USplineComponent;
class UStaticMeshComponent;

// The origin is a ground contact, so path length is independent of the animated pose.
UCLASS()
class NACHTSCHICHT_API AAlienRunner : public AActor
{
    GENERATED_BODY()

public:
    AAlienRunner();
    virtual bool IsBreaker() const { return false; }
    void Pose(const USplineComponent& Route, float Distance, float Time, float BitePhase, float Recoil, float WalkBlend, float Lateral = 0.f);
    FVector GetAimPoint() const;
    static FVector AimAlongRoute(const USplineComponent& Route, float Distance);
    void ApplyHit(int32 Damage);
    void ResumeHealth(int32 SavedHealth, float DeadTime);
    void Restore(int32 NewMaxHealth = 100);
    int32 GetHealth() const { return Health; }
    int32 GetMaxHealth() const { return MaxHealth; }
    bool IsAlive() const { return Health > 0; }

private:
    int32 MaxHealth = 100;

    int32 Health = 0;
    float HitTime = -1.f;

protected:
    UPROPERTY()
    TObjectPtr<USceneComponent> Thorax;

private:
    UPROPERTY()
    TObjectPtr<USceneComponent> Jaws[2];

    UPROPERTY()
    TObjectPtr<UStaticMeshComponent> Femurs[6];

    UPROPERTY()
    TObjectPtr<UStaticMeshComponent> Talons[6];
};

UCLASS()
class NACHTSCHICHT_API AAlienBreaker : public AAlienRunner
{
    GENERATED_BODY()

public:
    AAlienBreaker();
    virtual bool IsBreaker() const override { return true; }
};
