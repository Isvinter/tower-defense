#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FreightLine.generated.h"

struct FGondola;

UCLASS()
class AFreightLine : public AActor
{
    GENERATED_BODY()

public:
    AFreightLine();
    void Present(const FGondola& Ride);
    FVector DockLocation(bool bSummit) const;
    FVector CarLocation() const { return Car->GetComponentLocation(); }

private:
    UPROPERTY()
    TObjectPtr<USceneComponent> Piston;
    UPROPERTY()
    TObjectPtr<USceneComponent> Pulse;
    UPROPERTY()
    TObjectPtr<USceneComponent> HeatRing;
    UPROPERTY()
    TObjectPtr<USceneComponent> TankLevel;
    UPROPERTY()
    TObjectPtr<USceneComponent> Car;
    UPROPERTY()
    TObjectPtr<USceneComponent> Freight;
    UPROPERTY()
    TArray<TObjectPtr<USceneComponent>> Stock;
    UPROPERTY()
    TArray<TObjectPtr<USceneComponent>> Wheels;
};
