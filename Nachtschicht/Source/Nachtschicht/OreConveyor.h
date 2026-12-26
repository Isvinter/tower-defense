#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OreConveyor.generated.h"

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
    double Connect(int32 Site, FVector Station);
    FVector Receiver() const { return Path.Last(); }
    void Present(const FOreBelt& Belt);

private:
    FTransform Along(double Distance) const;
    using FBridgePath = TArray<FVector,TInlineAllocator<6>>;
    static double Layout(int32 Site, FVector Station, FBridgePath& Points);
    FBridgePath Path;
    double Length = 0.;
    double LastClock = -1.;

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
