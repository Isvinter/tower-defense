#include "../OreProduction.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Misc/AutomationTest.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSmelterRules, "Nachtschicht.Outpost.Smelter",
    EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FSmelterRules::RunTest(const FString& Parameters)
{
    FAlloySmelter Furnace;
    Furnace.Receive(1);
    Furnace.Advance(100.);
    TestTrue(TEXT("No banked time waiting for ore"),Furnace.Stock==1 && !Furnace.Active() && !Furnace.Ingots);
    Furnace.Receive(1);
    Furnace.Advance(2.);
    Furnace.Receive(3);
    TestTrue(TEXT("Later arrivals queue without resetting work"), Furnace.Remaining==1. &&
        Furnace.Stock==3 && !Furnace.Ingots);
    Furnace.Advance(1.);
    TestTrue(TEXT("Next batch starts on completion"),Furnace.Ingots==1 && Furnace.Stock==1 &&
        Furnace.Remaining==Furnace.Duration);
    Furnace.Advance(50.);
    TestTrue(TEXT("One leftover after two batches"),Furnace.Ingots==2 && Furnace.Stock==1 && !Furnace.Active());

    // Mix hand and belt deliveries. The second crate arrives at the very
    // end of an update, so the first batch must still have its full duration.
    FOreProduction Ore;
    Ore.Advance(3.,true);
    Ore.Load();
    Ore.Unload();
    Ore.Belt.Travel = 10.;
    Ore.Advance(13.,true);
    TestTrue(TEXT("One pilot crate and one automatic arrival"), Ore.Delivered==2 &&
        Ore.Belt.Received==1 && Ore.Smelter.Remaining==3. && !Ore.Smelter.Ingots);
    auto Fixed = Ore;
    Ore.Advance(36.,true);
    for (int32 I=0; I<4320; ++I) Fixed.Advance(1./120.,true);
    TestTrue(TEXT("Long and fixed updates agree"), Ore.Smelter.Stock==Fixed.Smelter.Stock &&
        Ore.Smelter.Ingots==Fixed.Smelter.Ingots && FMath::IsNearlyEqual(Ore.Smelter.Remaining,Fixed.Smelter.Remaining,1.e-6));
    return true;
}
#endif
