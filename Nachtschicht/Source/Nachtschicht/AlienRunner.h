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
    void Pose(const USplineComponent& Route, float Distance, float Time, float BitePhase, float Recoil, float WalkBlend);
    FVector GetAimPoint() const;
    static FVector AimAlongRoute(const USplineComponent& Route, float Distance);
    void ApplyHit(int32 Damage);
    void Restore();
    int32 GetHealth() const { return Health; }
    int32 GetMaxHealth() const { return MaxHealth; }
    bool IsAlive() const { return Health > 0; }

private:
    UPROPERTY(EditDefaultsOnly, Category="Runner", meta=(ClampMin="1"))
    int32 MaxHealth = 100;

    int32 Health = 0;
    float HitTime = -1.f;

    UPROPERTY()
    TObjectPtr<USceneComponent> Thorax;

    UPROPERTY()
    TObjectPtr<USceneComponent> Jaws[2];

    UPROPERTY()
    TObjectPtr<UStaticMeshComponent> Femurs[6];

    UPROPERTY()
    TObjectPtr<UStaticMeshComponent> Talons[6];
};
