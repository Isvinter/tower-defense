#include "FreightLine.h"

#include "Gondola.h"
#include "Components/BoxComponent.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
    // Western cliffs of L_Rampe, in encounter space. Both cable ends sit
    // above the loading deck. The suspended cradle stays level on the incline.
    const FVector LowerDock(-2890,-2110,-120);
    const FVector UpperDock(-3070,1870,800);
    constexpr double CableHeight = 570.;
    FVector Suspension(double T)
    {
        return FMath::Lerp(LowerDock,UpperDock,T)+FVector(0,0,CableHeight-4.*150.*T*(1.-T));
    }
}

AFreightLine::AFreightLine()
{
    SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("FreightLine")));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Box(TEXT("/Engine/BasicShapes/Cube"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Drum(TEXT("/Engine/BasicShapes/Cylinder"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Dark(TEXT("/Game/Blockout/MI_Basalt"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Steel(TEXT("/Game/Blockout/MI_Deck"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> White(TEXT("/Game/Blockout/MI_Chalk"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Gold(TEXT("/Game/Blockout/MI_Amber"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Blue(TEXT("/Game/Blockout/MI_Ice"));

    auto Group = [&](FString Id, USceneComponent* Parent, FVector At)
    {
        auto* Root = CreateDefaultSubobject<USceneComponent>(*Id);
        Root->SetupAttachment(Parent);
        Root->SetRelativeLocation(At);
        return Root;
    };
    auto Batch = [&](FString Id, USceneComponent* Parent, UMaterialInterface* Material, bool bRound=false)
    {
        auto* Mesh = CreateDefaultSubobject<UInstancedStaticMeshComponent>(*Id);
        Mesh->SetupAttachment(Parent);
        Mesh->SetStaticMesh(bRound ? Drum.Object : Box.Object);
        Mesh->SetMaterial(0,Material);
        Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Mesh->SetCanEverAffectNavigation(false);
        Mesh->SetGenerateOverlapEvents(false);
        return Mesh;
    };
    auto Part = [](UInstancedStaticMeshComponent* Mesh, FVector At, FVector Size, FRotator Rotation = FRotator::ZeroRotator)
    {
        Mesh->AddInstance(FTransform(Rotation,At,Size/100.));
    };
    auto Beam = [&](UInstancedStaticMeshComponent* Mesh, FVector A, FVector B, double Width)
    {
        Part(Mesh,(A+B)*.5,{FVector::Distance(A,B)+1.,Width,Width},(B-A).Rotation());
    };

    auto* Frame = Batch(TEXT("Trestles"),GetRootComponent(),Dark.Object);
    auto* Deck = Batch(TEXT("Deck"),GetRootComponent(),Steel.Object);
    auto* Trim = Batch(TEXT("Safety"),GetRootComponent(),Gold.Object);
    auto* Lights = Batch(TEXT("Guides"),GetRootComponent(),Blue.Object);
    auto* Hubs = Batch(TEXT("Hubs"),GetRootComponent(),White.Object,true);
    auto* Cable = Batch(TEXT("Cable"),GetRootComponent(),Dark.Object);
    for (double Side : {-1.,1.})
        for (int32 I=0; I<32; ++I)
        {
            const FVector Offset(Side*74.,0,0);
            Beam(Cable,Suspension(I/32.)+Offset,Suspension((I+1)/32.)+Offset,13.);
        }

    // Raised landing on the west rim. The delivery pipes meet the existing
    // saddle behind the approach to the core.
    Part(Frame,UpperDock+FVector(0,0,-1280),{750,540,2450});
    Part(Deck,UpperDock+FVector(0,0,-175),{790,590,160});
    Part(Frame,LowerDock+FVector(0,0,-106),{810,590,135});
    for (double Side : {-1.,1.})
    {
        Part(Frame,UpperDock+FVector(770,Side*64.,-105),{900,87,104});
        Part(Trim,UpperDock+FVector(770,Side*64.,-55),{900,44,19});
    }

    // A group of four pressure vessels is a single dispatchable load.
    auto Canisters = [&](FString Id, USceneComponent* Parent, FVector At)
    {
        auto* Rack = Group(Id,Parent,At);
        auto* Bottles = Batch(Id+TEXT("Tanks"),Rack,Blue.Object,true);
        auto* Caps = Batch(Id+TEXT("Ends"),Rack,White.Object,true);
        auto* Rings = Batch(Id+TEXT("Bands"),Rack,Dark.Object,true);
        for (double X : {-51.,51.})
            for (double Y : {-56.,56.})
            {
                Part(Bottles,{X,Y,84},{90,90,142});
                Part(Caps,{X,Y,161},{77,77,20});
                Part(Rings,{X,Y,178},{30,30,18});
                for (double Z : {16.,132.}) Part(Rings,{X,Y,Z},{94,94,18});
            }
        return Rack;
    };

    for (int32 End=0; End<2; ++End)
    {
        const FVector Dock = End ? UpperDock : LowerDock;
        const double Back = End ? 1. : -1.;
        auto* Foundation = CreateDefaultSubobject<UBoxComponent>(End ? TEXT("SummitPier") : TEXT("ValleyPier"));
        Foundation->SetupAttachment(GetRootComponent());
        const double Depth = End ? 1260. : 90.;
        Foundation->SetRelativeLocation(Dock-FVector(0,0,Depth));
        Foundation->InitBoxExtent({474,321,Depth});
        Foundation->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
        Foundation->SetCollisionResponseToAllChannels(ECR_Block);
        Foundation->SetCollisionResponseToChannel(ECC_Camera,ECR_Ignore);
        Foundation->SetGenerateOverlapEvents(false);
        Foundation->SetCanEverAffectNavigation(false);
        Part(Deck,Dock+FVector(0,0,-44),{948,642,88});
        Part(Frame,Dock+FVector(0,0,10),{320,300,20});
        Part(Trim,Dock+FVector(0,-Back*302,2),{932,36,12});
        for (double Side : {-1.,1.})
        {
            const FVector Foot = Dock+FVector(Side*180.,Back*150.,0);
            Part(Frame,Foot+FVector(0,0,309),{62,72,618});
            Beam(Deck,Foot+FVector(0,Back*121.,0),Foot+FVector(0,0,393),40.);
            Part(Trim,Foot+FVector(0,0,116),{81,85,224});
            Part(Lights,Foot+FVector(0,0,537),{71,81,76});
            // The uphill gantry faces the camera. Keep both unloading bays
            // on its near side so the portal cannot hide the first delivery.
            const FVector Bay = Dock+(End ? FVector(337,Side*151.,0) : FVector(Side*327.,0,0));
            Part(Deck,Bay+FVector(0,0,23),{242,263,46});
            const FString Id = FString::Printf(TEXT("Rack%d"),Stock.Num());
            Stock.Add(Canisters(Id,GetRootComponent(),Bay+FVector(0,0,46)));
            Part(Frame,Dock+FVector(Side*74.,Back*92.,CableHeight),{36,212,31});
            Part(Hubs,Dock+FVector(Side*74.,Back*155.,CableHeight+18),{114,114,52},{90,0,0});
        }
        Part(Frame,Dock+FVector(0,Back*150.,623),{488,186,63});
        Part(Trim,Dock+FVector(0,Back*150.,668),{514,216,34});
        Part(Lights,Dock+FVector(0,Back*150.,690),{232,90,12});
    }

    Car = Group(TEXT("Carrier"),GetRootComponent(),Suspension(0.));
    auto* Yoke = Batch(TEXT("Suspension"),Car,Dark.Object);
    auto* Cradle = Batch(TEXT("Cradle"),Car,Gold.Object);
    auto* Enamel = Batch(TEXT("Panels"),Car,White.Object);
    Part(Yoke,{0,0,9},{215,112,38});
    Part(Cradle,{0,0,-398},{263,292,40});
    Part(Enamel,{0,0,-373},{233,266,16});
    for (double Side : {-1.,1.})
    {
        Part(Yoke,{Side*119.,0,-196},{19,39,373});
        for (double Y : {-123.,123.})
            Beam(Yoke,{Side*119.,0,-139},{Side*119.,Y,-380},14.);
        Part(Cradle,{Side*119.,0,-329},{27,286,79});
        Part(Enamel,{Side*119.,0,-280},{29,289,19});
        Part(Cradle,{0,Side*135.,-338},{246,20,61});
        const FString Id = FString::Printf(TEXT("Pulley%d"),Wheels.Num());
        auto* Wheel = Group(Id,Car,{Side*74.,0,39});
        Wheels.Add(Wheel);
        Part(Batch(Id+TEXT("Rim"),Wheel,Gold.Object,true),{0,0,0},{80,80,56},{90,0,0});
        Part(Batch(Id+TEXT("Spoke"),Wheel,Dark.Object),{Side*29.,0,0},{7,15,67});
    }
    Freight = Canisters(TEXT("Payload"),Car,{0,0,-365});
    SetActorHiddenInGame(true);
    SetActorEnableCollision(false);
}

FVector AFreightLine::DockLocation(bool bSummit) const
{
    return GetActorTransform().TransformPosition(bSummit ? UpperDock : LowerDock);
}

void AFreightLine::Present(const FGondola& Ride)
{
    if (IsHidden()==Ride.bEnabled)
    {
        SetActorHiddenInGame(!Ride.bEnabled);
        SetActorEnableCollision(Ride.bEnabled);
    }
    if (!Ride.bEnabled || LastClock==Ride.Clock) return;
    LastClock = Ride.Clock;
    const double T = Ride.Position();
    Car->SetRelativeLocation(Suspension(T));
    for (USceneComponent* Wheel : Wheels)
        Wheel->SetRelativeRotation(FRotator(0,0,FMath::RadiansToDegrees(T*FVector::Distance(LowerDock,UpperDock)/40.)));
    if (Freight->IsVisible()!=Ride.Outbound()) Freight->SetVisibility(Ride.Outbound(),true);
    for (int32 I=0; I<Stock.Num(); ++I)
    {
        const int32 Count = I<2 ? Ride.Valley() : Ride.Summit();
        const bool bFilled = I%2<Count/Ride.Load;
        if (Stock[I]->IsVisible()!=bFilled) Stock[I]->SetVisibility(bFilled,true);
    }
}
