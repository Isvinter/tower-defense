#include "FreightLine.h"

#include "Gondola.h"
#include "Components/BoxComponent.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInterface.h"
#include "Sound/SoundWave.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
    // Western cliffs of L_Rampe, in encounter space. Both cable ends sit
    // above the loading deck. The suspended cradle stays level on the incline.
    const FVector LowerDock(-2890,-2110,-120);
    const FVector UpperDock(-3070,1870,800);
    constexpr double CableHeight = 570.;
    const FVector Well = LowerDock+FVector(-1190,620,0);
    const FVector Outlet = Well+FVector(0,0,96);
    const FVector Intake = LowerDock+FVector(-436,76,96);
    const FVector Plant = UpperDock+FVector(-810,470,0);
    const FVector Still = Plant+FVector(-146,94,0);
    const FVector Tank = Plant+FVector(146,-94,0);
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

    // Reciprocating wellhead on a separate ledge. The pulse follows a unit
    // of condensate from the pressure cylinder to the station manifold.
    auto* Barrel = Batch(TEXT("PumpHousing"),GetRootComponent(),Dark.Object,true);
    auto* Brass = Batch(TEXT("PumpCollars"),GetRootComponent(),Gold.Object,true);
    auto* Gauge = Batch(TEXT("SightGlass"),GetRootComponent(),Blue.Object,true);
    Part(Frame,Well-FVector(0,0,821),{486,467,1530},{0,16,0});
    Part(Deck,Well-FVector(0,0,42),{531,520,84});
    Part(Barrel,Well+FVector(0,0,89),{296,296,178});
    Part(Brass,Well+FVector(0,0,182),{315,315,38});
    Part(Gauge,Well+FVector(0,0,236),{205,205,76});
    Part(Hubs,Well+FVector(0,0,283),{268,268,29});
    for (double Side : {-1.,1.})
    {
        Part(Trim,Well+FVector(Side*181.,0,223),{46,62,446});
        Part(Frame,Well+FVector(Side*181.,0,32),{108,118,64});
    }
    Piston = Group(TEXT("Piston"),GetRootComponent(),Well);
    Part(Batch(TEXT("Rod"),Piston,White.Object,true),{0,0,238},{91,91,204});
    Part(Batch(TEXT("Crosshead"),Piston,Dark.Object),{0,0,357},{435,94,58});
    Part(Batch(TEXT("Indicator"),Piston,Blue.Object),{0,0,393},{208,70,19});

    const FVector PipeAxis = (Intake-Outlet).GetSafeNormal();
    const FRotator PipeRotation = FRotationMatrix::MakeFromZ(PipeAxis).Rotator();
    Part(Barrel,(Outlet+Intake)*.5,{76,76,FVector::Distance(Outlet,Intake)},PipeRotation);
    for (int32 I=1; I<=5; ++I)
        Part(Brass,FMath::Lerp(Outlet,Intake,I/5.),{93,93,22},PipeRotation);
    Part(Deck,Intake,{92,94,180});
    Pulse = Group(TEXT("Flow"),GetRootComponent(),Outlet);
    Part(Batch(TEXT("Condensate"),Pulse,Blue.Object,true),{0,0,0},{102,102,128},PipeRotation);

    // A band climbs the column as the batch heats.
    Part(Frame,Plant-FVector(0,0,1240),{603,470,2300});
    Part(Deck,Plant-FVector(0,0,45),{710,550,90});
    Beam(Frame,UpperDock+FVector(-345,203,-65),Plant+FVector(200,-91,-65),88.);
    const FVector Feed = Plant+FVector(195,126,32);
    Beam(Lights,UpperDock+FVector(-345,203,32),Feed,33.);
    Beam(Lights,Feed,Still+FVector(0,0,32),33.);
    Part(Barrel,Still+FVector(0,0,260),{218,218,520});
    for (double Z : {49.,155.,261.,367.,473.})
        Part(Hubs,Still+FVector(0,0,Z),{240,240,23});
    Part(Brass,Still+FVector(0,0,534),{194,194,44});
    const FVector Elbow = Tank+FVector(0,0,545);
    Beam(Trim,Still+FVector(0,0,545),Elbow,44.);
    Beam(Trim,Elbow,Tank+FVector(0,0,378),44.);
    Part(Barrel,Tank+FVector(0,0,206),{210,210,362});
    for (double Z : {34.,372.})
        Part(Hubs,Tank+FVector(0,0,Z),{292,292,52});
    HeatRing = Group(TEXT("BatchHeat"),GetRootComponent(),Still);
    Part(Batch(TEXT("HeatBand"),HeatRing,Gold.Object,true),{0,0,0},{263,263,65});
    TankLevel = Group(TEXT("TankLevel"),GetRootComponent(),Tank+FVector(0,0,60));
    Part(Batch(TEXT("Fuel"),TankLevel,Gold.Object,true),{0,0,143},{258,258,286});

    // The reserve launches from a separate pad east of the unloading bays.
    const FVector Pad = FDroneReserve::Dock()-FVector(0,0,136);
    Part(Frame,Pad-FVector(0,0,1270),{530,490,2400});
    Part(Deck,Pad-FVector(0,0,49),{666,592,98});
    Beam(Frame,UpperDock+FVector(376,-210,-85),Pad+FVector(-182,152,-85),145.);
    Beam(Trim,UpperDock+FVector(376,-210,-9),Pad+FVector(-182,152,-9),29.);
    Part(Brass,Pad+FVector(0,0,5),{545,545,12});
    Part(Barrel,Pad+FVector(0,0,14),{495,495,12});
    for (double Side : {-1.,1.})
    {
        Part(Lights,Pad+FVector(Side*287,0,9),{26,418,22});
        Part(Deck,Pad+FVector(Side*85,0,23),{35,223,6});
    }
    Part(Deck,Pad+FVector(0,0,23),{166,35,6});

    Interceptor = Group(TEXT("Interceptor"),GetRootComponent(),FDroneReserve::Dock());
    auto* Hull = Batch(TEXT("Airframe"),Interceptor,Dark.Object);
    auto* Armor = Batch(TEXT("Fairing"),Interceptor,White.Object);
    auto* Mark = Batch(TEXT("Markings"),Interceptor,Gold.Object);
    auto* Fans = Batch(TEXT("Ducts"),Interceptor,Steel.Object,true);
    auto* Vents = Batch(TEXT("Intakes"),Interceptor,Dark.Object,true);
    auto* HubsAir = Batch(TEXT("Spinner"),Interceptor,Gold.Object,true);
    Part(Hull,{0,0,0},{263,111,85});
    Part(Armor,{0,0,50},{183,120,42});
    Part(Mark,{32,0,78},{56,122,16});
    Part(Armor,{110,0,15},{72,95,67},{-17,0,0});
    Part(Hull,{0,0,-66},{94,86,52});
    Part(Mark,{0,0,-92},{66,68,16});
    Jets = Group(TEXT("Exhaust"),Interceptor,{0,0,0});
    auto* Plumes = Batch(TEXT("Plumes"),Jets,Blue.Object,true);
    for (double Side : {-1.,1.})
    {
        Part(Hull,{0,Side*101,0},{106,141,37});
        Part(Armor,{-95,Side*64,63},{102,18,106},{22,0,0});
        Part(Fans,{0,Side*170,0},{170,170,76});
        Part(Vents,{0,Side*170,40},{132,132,12});
        Part(HubsAir,{0,Side*170,52},{58,58,27});
        Part(Plumes,{0,Side*170,-64},{111,111,64});
        Part(Hull,{-15,Side*133,-78},{134,22,55});
    }
    static ConstructorHelpers::FObjectFinder<USoundWave> Shot(TEXT("/Game/Turret/S_Autocannon"));
    Report = Shot.Object;
    BeamRoot = Group(TEXT("ReserveFire"),GetRootComponent(),FVector::ZeroVector);
    auto* Tracer = Batch(TEXT("Tracer"),BeamRoot,Blue.Object);
    Tracer->SetCastShadow(false);
    Part(Tracer,{0,0,0},{100,14,14});

    // The gondola carries a full load. Each rack changes independently as
    // the pipe fills it or the refinery draws pairs of bottles.
    auto Slot = [](int32 I) { return FVector(I<2 ? -51 : 51,I%2 ? 56 : -56,0); };
    auto Canisters = [&](FString Id, USceneComponent* Parent, FVector At, int32 Count = FGondola::Load)
    {
        auto* Rack = Group(Id,Parent,At);
        auto* Bottles = Batch(Id+TEXT("Tanks"),Rack,Blue.Object,true);
        auto* Caps = Batch(Id+TEXT("Ends"),Rack,White.Object,true);
        auto* Rings = Batch(Id+TEXT("Bands"),Rack,Dark.Object,true);
        for (int32 I=0; I<Count; ++I)
        {
            const FVector Base = Count==1 ? FVector::ZeroVector : Slot(I);
            Part(Bottles,Base+FVector(0,0,84),{90,90,142});
            Part(Caps,Base+FVector(0,0,161),{77,77,20});
            Part(Rings,Base+FVector(0,0,178),{30,30,18});
            for (double Z : {16.,132.}) Part(Rings,Base+FVector(0,0,Z),{94,94,18});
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
            for (int32 I=0; I<FGondola::Load; ++I)
            {
                const FString Id = FString::Printf(TEXT("Rack%d"),Stock.Num());
                Stock.Add(Canisters(Id,GetRootComponent(),Bay+FVector(0,0,46)+Slot(I),1));
            }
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
    if (!Ride.bEnabled) return;
    const double Phase = FMath::Min(1.,Ride.FillTime/Ride.Stroke);
    Piston->SetRelativeLocation(Well+FVector(0,0,46.*(1.-FMath::Cos(2.*UE_PI*Phase))));
    if (Pulse->IsVisible()!=Ride.InPipe()) Pulse->SetVisibility(Ride.InPipe(),true);
    if (Ride.InPipe())
        Pulse->SetRelativeLocation(FMath::Lerp(Outlet,Intake,(Ride.FillTime-Ride.Stroke)/(Ride.Fill-Ride.Stroke)));
    const double T = Ride.Position();
    Car->SetRelativeLocation(Suspension(T));
    for (USceneComponent* Wheel : Wheels)
        Wheel->SetRelativeRotation(FRotator(0,0,FMath::RadiansToDegrees(T*FVector::Distance(LowerDock,UpperDock)/40.)));
    if (Freight->IsVisible()!=Ride.Outbound()) Freight->SetVisibility(Ride.Outbound(),true);
    const auto& R = Ride.Refinery;
    const bool bHot = R.Remaining>0.;
    if (HeatRing->IsVisible()!=bHot) HeatRing->SetVisibility(bHot,true);
    if (bHot) HeatRing->SetRelativeLocation(Still+FVector(0,0,61.+402.*R.Progress()));
    const int32 Fuel = Ride.TankFuel();
    if (TankLevel->IsVisible()!=(Fuel>0)) TankLevel->SetVisibility(Fuel>0,true);
    if (Fuel>0) TankLevel->SetRelativeScale3D(FVector(1.,1.,FMath::Min(1.,Fuel/24.)));
    PresentReserve(Ride.Reserve);
    for (int32 I=0; I<Stock.Num(); ++I)
    {
        const bool bFilled = I<Ride.Capacity ? I<Ride.Valley() : I-Ride.Capacity<Ride.SummitStock();
        if (Stock[I]->IsVisible()!=bFilled) Stock[I]->SetVisibility(bFilled,true);
    }
}

void AFreightLine::PlayShot(FVector Origin) const
{
    UGameplayStatics::PlaySoundAtLocation(this,Report,Origin,.32f,1.35f);
}

void AFreightLine::PresentReserve(const FDroneReserve& D)
{
    const double T = FMath::Min(D.Remaining,D.Duration-D.Remaining);
    const double Bank = FMath::Sin(UE_DOUBLE_PI*FMath::Min(1.,T/D.Travel));
    const double Yaw = D.Defending() && D.Cooldown>0. ? (D.Aim-D.Muzzle()).Rotation().Yaw : -53.;
    Interceptor->SetRelativeLocationAndRotation(D.Position(),FRotator(-12.*Bank,Yaw,7.*Bank));
    if (Jets->IsVisible()!=D.Flying()) Jets->SetVisibility(D.Flying(),true);
    const bool bFiring = D.Cooldown>D.FireInterval-.12;
    if (BeamRoot->IsVisible()!=bFiring) BeamRoot->SetVisibility(bFiring,true);
    if (bFiring)
    {
        const FVector Delta = D.Aim-D.Muzzle();
        BeamRoot->SetRelativeLocationAndRotation(D.Muzzle()+Delta*.5,Delta.Rotation());
        BeamRoot->SetRelativeScale3D({Delta.Size()/100.,1.,1.});
    }
}
