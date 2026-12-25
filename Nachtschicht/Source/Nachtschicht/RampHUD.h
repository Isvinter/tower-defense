#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "RampHUD.generated.h"

class ARampEncounter;

UCLASS()
class NACHTSCHICHT_API ARampHUD : public AHUD
{
    GENERATED_BODY()

public:
    virtual void BeginPlay() override;
    virtual void DrawHUD() override;

private:
    TWeakObjectPtr<ARampEncounter> Encounter;
};
