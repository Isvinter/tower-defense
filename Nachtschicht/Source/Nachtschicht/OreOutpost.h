#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OreOutpost.generated.h"

class AConstructionDrone;
class UBoxComponent;
class UPointLightComponent;
struct FOreProduction;

// Two surveyed foundations on the far ledge of L_Rampe, relative to the mast.
UCLASS()
class AOreOutpost : public AActor
{
    GENERATED_BODY()

public:
    AOreOutpost();
    FVector Site(int32 Index) const;
    bool Clear(int32 Index) const;
    void ResetSite(bool bExpedition);
    void Deploy(int32 Index, FVector Origin);
    void Print(double Progress);
    void Activate();
    void UpdateProduction(const FOreProduction& Ore, bool bPowered);
    bool IsOnline() const;

private:
    UPROPERTY()
    TObjectPtr<USceneComponent> Station;
    UPROPERTY()
    TObjectPtr<UBoxComponent> Body;
    UPROPERTY()
    TObjectPtr<UBoxComponent> Deposit;
    UPROPERTY()
    TObjectPtr<UBoxComponent> Rig;
    UPROPERTY()
    TObjectPtr<USceneComponent> Carriage;
    UPROPERTY()
    TObjectPtr<USceneComponent> Spindle;
    UPROPERTY()
    TObjectPtr<UPointLightComponent> WorkLight;
    UPROPERTY()
    TArray<TObjectPtr<USceneComponent>> Containers;
    bool bWasPowered = false;
    int32 ShownStock = INDEX_NONE;
    UPROPERTY()
    TObjectPtr<UPointLightComponent> Beacon;
    UPROPERTY()
    TObjectPtr<AConstructionDrone> Drone;
    UPROPERTY()
    TArray<TObjectPtr<USceneComponent>> CoreParts;
};
