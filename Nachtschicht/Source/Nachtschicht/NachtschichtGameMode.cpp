#include "NachtschichtGameMode.h"
#include "NachtschichtPilot.h"
#include "RampHUD.h"

ANachtschichtGameMode::ANachtschichtGameMode()
{
    DefaultPawnClass = ANachtschichtPilot::StaticClass();
    HUDClass = ARampHUD::StaticClass();
}
