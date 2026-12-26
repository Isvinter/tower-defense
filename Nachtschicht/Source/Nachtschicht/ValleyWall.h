#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ValleyWall.generated.h"

// One collision body and its armour, toggled together by the segment's FRampTarget.
UCLASS()
class AValleyWall : public AActor
{
    GENERATED_BODY()

public:
    AValleyWall();
};
