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

private:
    UPROPERTY()
    TObjectPtr<USceneComponent> Thorax;

    UPROPERTY()
    TObjectPtr<USceneComponent> Jaws[2];

    UPROPERTY()
    TObjectPtr<UStaticMeshComponent> Femurs[6];

    UPROPERTY()
    TObjectPtr<UStaticMeshComponent> Talons[6];
};
