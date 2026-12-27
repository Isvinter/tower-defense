#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Autocannon.generated.h"

class AAlienRunner;
struct FTurretMagazine;
struct FGunCheckpoint;
class UPointLightComponent;
class USoundBase;
class UStaticMeshComponent;

enum class EFireControl : uint8
{
    Offline, Standby, OutOfRange, Obstructed, Turning, Firing, Cooling, Empty
};

UCLASS()
class NACHTSCHICHT_API AAutocannon : public AActor
{
    GENERATED_BODY()

public:
    AAutocannon();
    void ResetWeapon();
    void CaptureGun(FGunCheckpoint& State) const;
    void RestoreGun(const FGunCheckpoint& State);
    void SetEnabled(bool bNewEnabled);
    void UpdateWeapon(float DeltaSeconds, AAlienRunner* Target, FTurretMagazine& Magazine);
    EFireControl CheckShot(const FVector& AimPoint) const;
    EFireControl GetStatus() const { return Status; }
    bool IsEnabled() const { return bEnabled; }
    int32 GetShotsFired() const { return ShotsFired; }
    FVector GetMuzzleLocation() const;

private:
    void Fire(AAlienRunner& Target);
    void UpdateEffects(float DeltaSeconds);

    UPROPERTY(EditAnywhere, Category="Weapon", meta=(ClampMin="1", Units="cm"))
    float Range = 4500.f;

    UPROPERTY(EditAnywhere, Category="Weapon", meta=(ClampMin="1"))
    int32 Damage = 5;

    UPROPERTY(EditAnywhere, Category="Weapon", meta=(ClampMin="1"))
    int32 BurstSize = 3;

    UPROPERTY(EditAnywhere, Category="Weapon", meta=(ClampMin="0.05", Units="s"))
    float ShotInterval = .14f;

    UPROPERTY(EditAnywhere, Category="Weapon", meta=(ClampMin="0.05", Units="s"))
    float BurstPause = 1.45f;

    UPROPERTY(EditAnywhere, Category="Weapon", meta=(ClampMin="1"))
    float DegreesPerSecond = 135.f;

    UPROPERTY()
    TObjectPtr<USceneComponent> Turntable;
    UPROPERTY()
    TObjectPtr<USceneComponent> Elevation;
    UPROPERTY()
    TObjectPtr<USceneComponent> Slide;
    UPROPERTY()
    TObjectPtr<UStaticMeshComponent> Lamp;
    UPROPERTY()
    TObjectPtr<UStaticMeshComponent> Tracer;
    UPROPERTY()
    TObjectPtr<UStaticMeshComponent> Flash;
    UPROPERTY()
    TObjectPtr<UPointLightComponent> MuzzleLight;
    UPROPERTY()
    TObjectPtr<UPointLightComponent> HitLight;
    UPROPERTY()
    TObjectPtr<USoundBase> Report;

    EFireControl Status = EFireControl::Standby;
    bool bEnabled = true;
    int32 ShotsFired = 0;
    int32 BurstCount = 0;
    float Cooldown = 0.f;
    float ShotAge = 1.f;
};
