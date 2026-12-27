#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "NachtschichtPilot.generated.h"

struct FPilotCheckpoint;
class AAlienRunner;
class ARampEncounter;
class UPointLightComponent;
class USoundBase;
class UStaticMeshComponent;
class UCameraComponent;
class UInputAction;
class UInputMappingContext;
class USpringArmComponent;
struct FInputActionValue;

enum class ELeapCheck : uint8
{
    Valid, NoFloor, TooNear, TooFar, TooHigh, Blocked, Cooling, Airborne
};

struct FLeapPlan
{
    ELeapCheck Check = ELeapCheck::NoFloor;
    bool bHasSurface = false;
    FVector Landing = FVector::ZeroVector;
    FVector Velocity = FVector::ZeroVector;
    TArray<FVector, TInlineAllocator<25>> Arc;
};

struct FPilotAim
{
    FVector Point = FVector::ZeroVector;
    TWeakObjectPtr<AAlienRunner> Target;
    float Distance = 0.f;
    bool bValid = false;
    bool bBlocked = false;
    bool bFar = false;
};

UCLASS()
class NACHTSCHICHT_API ANachtschichtPilot : public ACharacter
{
    GENERATED_BODY()

public:
    ANachtschichtPilot();

    virtual void Tick(float DeltaSeconds) override;
    virtual void FellOutOfWorld(const UDamageType& DamageType) override;
    bool ReturnToStart();
    bool AtDepot() const { return FVector::DistSquared(GetActorLocation(), SpawnTransform.GetLocation()) <= 600.*600.; }
    void CarryKit(bool bCarry);
    void CarryOre(int32 Count);
    virtual void Landed(const FHitResult& Hit) override;

    void UpdateControls(const ARampEncounter& Trial, float Seconds);
    void StepCannon(float Seconds);
    void ResetEquipment();
    void CapturePilot(FPilotCheckpoint& State) const;
    void RestorePilot(const FPilotCheckpoint& State);
#if WITH_DEV_AUTOMATION_TESTS
    // Headless runs have no hardware pointer.
    TOptional<FVector> TestAimPoint;
#endif
    const FLeapPlan& GetLeapPlan() const { return Leap; }
    const FPilotAim& GetAim() const { return Aim; }
    bool IsPreviewingLeap() const { return bPreviewLeap; }
    bool IsLeaping() const { return bLeaping; }
    float GetLeapCooldown() const { return LeapCooldown; }
    int32 GetShots() const { return Shots; }
    int32 GetHits() const { return Hits; }
    int32 GetKills() const { return Kills; }
    void FocusOn(AActor* Target);
    void ShowOverview(const FVector& Center, float Distance = 14600.f);
    bool IsOverview() const { return OverviewCenter.IsSet(); }
    bool IsTracking() const { return CameraTarget.IsValid(); }

protected:
    virtual void BeginPlay() override;
    virtual void SetupPlayerInputComponent(UInputComponent* Input) override;
    virtual void UnPossessed() override;

private:
    void Move(const FInputActionValue& Value);
    void Zoom(const FInputActionValue& Value);

    UPROPERTY(VisibleAnywhere, Category="Pilot")
    TObjectPtr<USpringArmComponent> CameraArm;

    UPROPERTY(VisibleAnywhere, Category="Pilot")
    TObjectPtr<UCameraComponent> Camera;

    UPROPERTY(EditDefaultsOnly, Category="Pilot|Input")
    TObjectPtr<UInputMappingContext> PilotControls;

    UPROPERTY(EditDefaultsOnly, Category="Pilot|Input")
    TObjectPtr<UInputAction> MoveAction;

    UPROPERTY(EditDefaultsOnly, Category="Pilot|Input")
    TObjectPtr<UInputAction> ZoomAction;

    TOptional<FVector> OverviewCenter;
    float PreviousDistance = 0.f;
    float DesiredDistance = 0.f;
    TWeakObjectPtr<AActor> CameraTarget;
    FTransform SpawnTransform;

    void BuildExosuit();
    void AnimateExosuit(float DeltaSeconds);

    UPROPERTY()
    TObjectPtr<USceneComponent> Torso;
    UPROPERTY()
    TObjectPtr<USceneComponent> Kit;
    UPROPERTY()
    TArray<TObjectPtr<USceneComponent>> Cargo;

    UPROPERTY()
    TObjectPtr<USceneComponent> Shoulders[2];

    UPROPERTY()
    TObjectPtr<USceneComponent> Hips[2];

    UPROPERTY()
    TObjectPtr<USceneComponent> Knees[2];

    UPROPERTY()
    TObjectPtr<USceneComponent> Ankles[2];

    UPROPERTY()
    TObjectPtr<USceneComponent> Cannon;
    UPROPERTY()
    TObjectPtr<USceneComponent> Slide;
    UPROPERTY()
    TObjectPtr<UStaticMeshComponent> Tracer;
    UPROPERTY()
    TObjectPtr<UStaticMeshComponent> Flash;
    UPROPERTY()
    TObjectPtr<UPointLightComponent> MuzzleLight;
    UPROPERTY()
    TObjectPtr<UPointLightComponent> ImpactLight;
    UPROPERTY()
    TObjectPtr<USoundBase> Report;

    void StartFire();
    void StopFire();
    void PreviewLeap();
    void ReleaseLeap();
    FLeapPlan PlanLeap(const FHitResult& Floor) const;
    void BeginLeap();
    void EndLeap();
    void FireRound();
    void UpdateEffects(float Seconds);
    void AimCannon(const ARampEncounter& Trial, const FVector& Origin, const FVector& Ray,
                   const FHitResult& Surface);
    void UpdateBarrel();

    FPilotAim Aim;
    FLeapPlan Leap;
    bool bEquipmentActive = false;
    bool bPreviewLeap = false;
    bool bReleaseLeap = false;
    bool bLeaping = false;
    bool bFiring = false;
    bool bTrigger = false;
    float PreviousGravity = 1.f;
    float PreviousAirControl = 0.f;
    float LeapCooldown = 0.f;
    float LandingAge = 1.f;
    float ShotAge = 1.f;
    float ShotDelay = 0.f;
    int32 BurstLeft = 0;
    int32 Shots = 0;
    int32 Hits = 0;
    int32 Kills = 0;

    float StridePhase = 0.f;
    float WalkBlend = 0.f;
};
