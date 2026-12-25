#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "NachtschichtPilot.generated.h"

class UCameraComponent;
class UInputAction;
class UInputMappingContext;
class USpringArmComponent;
struct FInputActionValue;

UCLASS()
class NACHTSCHICHT_API ANachtschichtPilot : public ACharacter
{
    GENERATED_BODY()

public:
    ANachtschichtPilot();

    virtual void Tick(float DeltaSeconds) override;
    virtual void FellOutOfWorld(const UDamageType& DamageType) override;
    bool ReturnToStart();
    void FocusOn(AActor* Target);
    void ShowOverview(const FVector& Center);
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
    TObjectPtr<USceneComponent> Shoulders[2];

    UPROPERTY()
    TObjectPtr<USceneComponent> Hips[2];

    UPROPERTY()
    TObjectPtr<USceneComponent> Knees[2];

    UPROPERTY()
    TObjectPtr<USceneComponent> Ankles[2];

    float StridePhase = 0.f;
    float WalkBlend = 0.f;
};
