#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BaseSmelter.generated.h"

class UPointLightComponent;
class UStaticMeshComponent;
struct FOreProduction;

// Visual feedback only. The mission owns the ore, batch timer and ingots.
UCLASS()
class ABaseSmelter : public AActor
{
    GENERATED_BODY()

public:
    ABaseSmelter();
    void ResetPlant(bool bEnabled);
    void Present(const FOreProduction& Ore);

private:
    UPROPERTY()
    TObjectPtr<USceneComponent> Crucible;
    UPROPERTY()
    TObjectPtr<USceneComponent> Heat;
    UPROPERTY()
    TObjectPtr<UPointLightComponent> Glow;
    UPROPERTY()
    TObjectPtr<UStaticMeshComponent> Casting;
    UPROPERTY()
    TArray<TObjectPtr<UStaticMeshComponent>> Stream;
    UPROPERTY()
    TArray<TObjectPtr<UStaticMeshComponent>> Sparks;
    UPROPERTY()
    TArray<TObjectPtr<USceneComponent>> Rack;
    UPROPERTY()
    TObjectPtr<USceneComponent> Ram;
    UPROPERTY()
    TObjectPtr<USceneComponent> Blank;
    UPROPERTY()
    TArray<TObjectPtr<USceneComponent>> Clips;
    int32 ShownRounds = INDEX_NONE;
    int32 ShownIngots = INDEX_NONE;
    double LastRemaining = -1.;
};
