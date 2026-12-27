#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ConstructionDrone.generated.h"

class UPointLightComponent;
class UStaticMeshComponent;
struct FWallOrder;
struct FWallPlan;

// Visuals only. RampEncounter owns the order and the actual blocking geometry.
UCLASS()
class AConstructionDrone : public AActor
{
    GENERATED_BODY()

public:
    AConstructionDrone();
    void Dispatch(const FTransform& Ramp, const FWallPlan& Plan);
    void Build(const FWallOrder& Job);
    void Finish();
    float GetReturnTime() const { return ReturnTime; }
    void Return(float Seconds);
    void LaunchKit(const FTransform& Foundation, FVector Origin);
    void PrintCore(double Travel, double Fraction, double Height);

private:
    void Fly(float Alpha, FVector Destination);
    void WeldAt(FVector Tip, bool bPrinting, double Time);

    UPROPERTY()
    TObjectPtr<USceneComponent> Site;
    UPROPERTY()
    TObjectPtr<USceneComponent> Hull;
    UPROPERTY()
    TArray<TObjectPtr<USceneComponent>> Arms;
    UPROPERTY()
    TArray<TObjectPtr<UStaticMeshComponent>> Beams;
    UPROPERTY()
    TArray<TObjectPtr<UStaticMeshComponent>> PrintLayers;
    UPROPERTY()
    TObjectPtr<UStaticMeshComponent> Seam;
    UPROPERTY()
    TObjectPtr<UPointLightComponent> Weld;

    FVector Dock = FVector::ZeroVector;
    float ReturnTime = 0.f;
};
