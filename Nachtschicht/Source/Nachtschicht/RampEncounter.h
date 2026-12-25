#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RampEncounter.generated.h"

class AAlienRunner;
class AAutocannon;
class UPointLightComponent;
class USplineComponent;
class UStaticMeshComponent;

USTRUCT()
struct FRampTarget
{
    GENERATED_BODY()

    UPROPERTY(EditInstanceOnly, Category="Defense", meta=(ClampMin="1"))
    int32 MaxHealth = 100;

    // References to level geometry, including the target's light.
    UPROPERTY(EditInstanceOnly, Category="Defense")
    TArray<TObjectPtr<AActor>> Sections;

    int32 Health = 0;
    void Restore();
    void ApplyHit(int32 Damage);

private:
    void SetIntact(bool bIntact);
};

enum class ERampPhase : uint8
{
    Ready, Approach, BiteGate, Breach, BiteCore, Defeat, Victory
};

UCLASS()
class NACHTSCHICHT_API ARampEncounter : public AActor
{
    GENERATED_BODY()

public:
    ARampEncounter();
    virtual void Tick(float DeltaSeconds) override;
    ERampPhase GetPhase() const { return Phase; }
    const FRampTarget& GetGate() const { return Gate; }
    const FRampTarget& GetCore() const { return Core; }
    const AAlienRunner* GetRunner() const { return Runner; }
    const AAutocannon* GetTurret() const { return Turret; }
    float GetDistance() const { return Distance; }

protected:
    virtual void BeginPlay() override;

private:
    void StartAttack();
    void ResetAttack();
    void ToggleFocus();
    void ToggleOverview();
    void ToggleTurret();
    void Strike(FRampTarget& Target);
    void UpdateImpact(float DeltaSeconds);

    UPROPERTY(VisibleAnywhere, Category="Encounter")
    TObjectPtr<USplineComponent> Route;

    UPROPERTY(EditInstanceOnly, Category="Encounter")
    FRampTarget Gate;

    UPROPERTY(EditInstanceOnly, Category="Encounter")
    FRampTarget Core;

    UPROPERTY(EditAnywhere, Category="Encounter", meta=(ClampMin="1", Units="cm/s"))
    float Speed = 440.f;

    UPROPERTY(EditAnywhere, Category="Encounter", meta=(ClampMin="0.1", Units="s"))
    float BiteInterval = 1.1f;

    UPROPERTY(EditAnywhere, Category="Encounter", meta=(ClampMin="1"))
    int32 BiteDamage = 20;

    UPROPERTY(Transient)
    TObjectPtr<AAlienRunner> Runner;

    UPROPERTY(EditInstanceOnly, Category="Encounter")
    TObjectPtr<AAutocannon> Turret;

    UPROPERTY()
    TObjectPtr<UPointLightComponent> Flash;

    UPROPERTY()
    TArray<TObjectPtr<UStaticMeshComponent>> Fragments;

    ERampPhase Phase = ERampPhase::Ready;
    float GateStop = 0.f;
    float Distance = 0.f;
    float WalkBlend = 0.f;
    float BiteClock = 0.f;
    float Elapsed = 0.f;
    float ImpactAge = 1.f;
    bool bShattered = false;
};
