#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OutpostCable.generated.h"

class UInstancedStaticMeshComponent;
struct FPowerRoute;

UCLASS()
class AOutpostCable : public AActor
{
    GENERATED_BODY()

public:
    AOutpostCable();
    void Install(const FPowerRoute& Route);
    void SetLive(bool bPowered);
    void UpdateFlow(const FPowerRoute& Route, double Seconds);

private:
    UPROPERTY()
    TObjectPtr<UInstancedStaticMeshComponent> Frame;
    UPROPERTY()
    TObjectPtr<UInstancedStaticMeshComponent> Wire;
    UPROPERTY()
    TObjectPtr<UInstancedStaticMeshComponent> Indicator;
    UPROPERTY()
    TObjectPtr<UInstancedStaticMeshComponent> Flow;
    UPROPERTY()
    TObjectPtr<UMaterialInterface> Online;
    UPROPERTY()
    TObjectPtr<UMaterialInterface> Offline;
};
