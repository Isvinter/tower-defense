#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OreOutpost.generated.h"

class AConstructionDrone;
class UBoxComponent;
class UPointLightComponent;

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
    bool IsOnline() const;

private:
    UPROPERTY()
    TObjectPtr<USceneComponent> Station;
    UPROPERTY()
    TObjectPtr<UBoxComponent> Body;
    UPROPERTY()
    TObjectPtr<UBoxComponent> Deposit;
    UPROPERTY()
    TObjectPtr<UPointLightComponent> Beacon;
    UPROPERTY()
    TObjectPtr<AConstructionDrone> Drone;
    UPROPERTY()
    TArray<TObjectPtr<USceneComponent>> CoreParts;
};
