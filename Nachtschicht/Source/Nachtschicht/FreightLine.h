#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FreightLine.generated.h"

struct FGondola;
struct FDroneReserve;
class USoundBase;

UCLASS()
class AFreightLine : public AActor
{
    GENERATED_BODY()

public:
    AFreightLine();
    void Present(const FGondola& Ride);
    void PlayShot(FVector Origin) const;
    FVector DroneLocation() const { return Interceptor->GetComponentLocation(); }
    FVector DockLocation(bool bSummit) const;
    FVector CarLocation() const { return Car->GetComponentLocation(); }

private:
    void PresentReserve(const FDroneReserve& Reserve);
    UPROPERTY()
    TObjectPtr<USceneComponent> Interceptor;
    UPROPERTY()
    TObjectPtr<USceneComponent> Jets;
    UPROPERTY()
    TObjectPtr<USceneComponent> BeamRoot;
    UPROPERTY()
    TObjectPtr<USoundBase> Report;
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
