#include "NachtschichtGameMode.h"
#include "NachtschichtPilot.h"

ANachtschichtGameMode::ANachtschichtGameMode()
{
    DefaultPawnClass = ANachtschichtPilot::StaticClass();
}
