#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OreConveyor.generated.h"

class UBoxComponent;
class UInstancedStaticMeshComponent;
struct FOreBelt;

// The mission owns the inventory. This actor follows the surveyed bridge edges
// and renders the belt and its cargo from the current simulation snapshot.
UCLASS()
class AOreConveyor : public AActor
{
    GENERATED_BODY()

public:
    AOreConveyor();
    static double PredictTravel(int32 Site, FVector Station);
    void Prepare(int32 Site, FVector Station);
    const UBoxComponent* OccupiedSection() const;
    void SetOnline(bool bOnline);
    double TravelTime() const;
    FVector Receiver() const { return Path.Last(); }
    void Present(const FOreBelt& Belt);

private:
    FTransform Along(double Distance) const;
    static constexpr int32 RoutePoints = 6;
    using FBridgePath = TArray<FVector,TInlineAllocator<RoutePoints>>;
    static double Layout(int32 Site, FVector Station, FBridgePath& Points);
    FBridgePath Path;
    double Length = 0.;
    double LastClock = -1.;

    // One box per span plus the receiver at the final point.
    UPROPERTY()
    TArray<TObjectPtr<UBoxComponent>> Barriers;
    UPROPERTY()
    TObjectPtr<UInstancedStaticMeshComponent> Tread;
    UPROPERTY()
    TObjectPtr<UInstancedStaticMeshComponent> Steel;
    UPROPERTY()
    TObjectPtr<UInstancedStaticMeshComponent> Trim;
    UPROPERTY()
    TObjectPtr<UInstancedStaticMeshComponent> Flow;
    UPROPERTY()
    TArray<TObjectPtr<USceneComponent>> Crates;
};
