#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "RampHUD.generated.h"

class ARampEncounter;
class ANachtschichtPilot;

UCLASS()
class NACHTSCHICHT_API ARampHUD : public AHUD
{
    GENERATED_BODY()

public:
    virtual void BeginPlay() override;
    virtual void DrawHUD() override;
    virtual void NotifyHitBoxClick(FName BoxName) override;

private:
    void DrawEquipment(const ANachtschichtPilot& Pilot, float Scale, float FontScale);
    void DrawPowerPlan(const ARampEncounter& Trial, float Scale, float FontScale);
    void DrawMission(const ARampEncounter& Trial, float Scale, float FontScale);
    void DrawProduction(const ARampEncounter& Trial, const ANachtschichtPilot* Pilot, float Scale, float FontScale);
    void DrawResults(const ARampEncounter& Trial, float Scale, float FontScale);
    void DrawPlan(const ARampEncounter& Trial, float Scale, float FontScale);
    void DrawWallPlan(const ARampEncounter& Trial, float Scale, float FontScale);
    bool bPlanning = false;
    bool bControlling = false;
    TWeakObjectPtr<ARampEncounter> Encounter;
};
