#include "OreOutpost.h"

#include "ConstructionDrone.h"
#include "OreProduction.h"
#include "Components/BoxComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
    const FVector Footprint(176,176,174);
    constexpr double PrintHeight = 456.;
}

AOreOutpost::AOreOutpost()
{
    SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Survey")));
    Station = CreateDefaultSubobject<USceneComponent>(TEXT("Station"));
    Station->SetupAttachment(GetRootComponent());
    Body = CreateDefaultSubobject<UBoxComponent>(TEXT("Hull"));
    Body->SetupAttachment(Station);
    Body->InitBoxExtent(Footprint);
    Body->SetRelativeLocation({0,0,Footprint.Z});
    Body->SetCollisionResponseToAllChannels(ECR_Block);
    Body->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
    Body->SetGenerateOverlapEvents(false);
    Body->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> Box(TEXT("/Engine/BasicShapes/Cube"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Drum(TEXT("/Engine/BasicShapes/Cylinder"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Dark(TEXT("/Game/Blockout/MI_Basalt"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Steel(TEXT("/Game/Blockout/MI_Deck"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Armor(TEXT("/Game/Blockout/MI_Chalk"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Amber(TEXT("/Game/Blockout/MI_Amber"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Ice(TEXT("/Game/Blockout/MI_Ice"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Ember(TEXT("/Game/Runner/M_Ember"));

    auto Part = [this](const FString& Id, FVector Center, FVector Size, UMaterialInterface* Material,
                       bool bRound = false, USceneComponent* Parent = nullptr)
    {
        auto* Mesh = CreateDefaultSubobject<UStaticMeshComponent>(*Id);
        Mesh->SetupAttachment(Parent ? Parent : Station.Get());
        Mesh->SetStaticMesh(bRound ? Drum.Object : Box.Object);
        Mesh->SetMaterial(0, Material);
        Mesh->SetRelativeLocation(Center);
        Mesh->SetRelativeScale3D(Size/100.);
        Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Mesh->SetGenerateOverlapEvents(false);
        Mesh->SetCanEverAffectNavigation(false);
        if (!Parent) CoreParts.Add(Mesh);
        return Mesh;
    };

    // Tilted, interleaved veins along the back edge of the plateau.
    Deposit = CreateDefaultSubobject<UBoxComponent>(TEXT("Deposit"));
    Deposit->SetupAttachment(GetRootComponent());
    Deposit->InitBoxExtent({245,108,105});
    Deposit->SetRelativeLocation({-485,-707,105});
    Deposit->SetCollisionResponseToAllChannels(ECR_Block);
    Deposit->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
    Deposit->SetGenerateOverlapEvents(false);
    Deposit->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    for (int32 I=0; I<7; ++I)
    {
        const double H = 95. + (I*97)%217;
        const FVector Base(-660.+I*68., -745.+(I%2)*76., 0);
        const FRotator Tilt(18.+I*3., 25.-I*8., -12.);
        const FString Id = FString::FromInt(I);
        Part(TEXT("Rock")+Id, Base+FVector(0,0,29), {150,150,95}, Dark.Object, false, GetRootComponent())
            ->SetRelativeRotation({0,I*23.,0});
        for (int32 J=0; J<3; ++J)
        {
            const FVector Offset = Tilt.RotateVector({(J-1)*38.,0,H*.39});
            Part(TEXT("Vein")+Id+FString::FromInt(J), Base+Offset, {J==1 ? 14. : 59.,77,H},
                 J==1 ? Ember.Object : J==0 ? Amber.Object : Steel.Object, false, GetRootComponent())->SetRelativeRotation(Tilt);
        }
    }

    // The two fixed guide rails carry a reciprocating motor and a rotating auger.
    Rig = CreateDefaultSubobject<UBoxComponent>(TEXT("Rig"));
    Rig->SetupAttachment(GetRootComponent());
    Rig->InitBoxExtent({167,90,175});
    Rig->SetRelativeLocation(Deposit->GetRelativeLocation()+FVector(0,0,280));
    Rig->SetCollisionResponseToAllChannels(ECR_Block);
    Rig->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
    Rig->SetGenerateOverlapEvents(false);
    Rig->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    for (int32 Side : {-1,1})
    {
        const FString Id = FString::FromInt(Side);
        Part(TEXT("Jaw")+Id,{Side*137.,0,-179},{76,177,154},Steel.Object,false,Rig);
        Part(TEXT("Piston")+Id,{Side*137.,0,16},{42,42,255},Armor.Object,true,Rig);
        Part(TEXT("Post")+Id,{Side*137.,-55,2},{55,52,299},Dark.Object,false,Rig);
        Part(TEXT("Lamp")+Id,{Side*137.,-25,12},{26,10,212},Ice.Object,false,Rig);
        Part(TEXT("Lock")+Id,{Side*137.,0,150},{74,165,46},Amber.Object,false,Rig);
    }
    Part(TEXT("Crosshead"),{0,-58,150},{239,49,44},Steel.Object,false,Rig);
    Carriage = CreateDefaultSubobject<USceneComponent>(TEXT("Carriage"));
    Carriage->SetupAttachment(Rig);
    Part(TEXT("Yoke"),{0,0,0},{321,70,44},Steel.Object,false,Carriage);
    Part(TEXT("Motor"),{0,0,0},{163,163,105},Amber.Object,true,Carriage);
    Part(TEXT("Vent"),{0,0,58},{142,142,19},Dark.Object,true,Carriage);
    Part(TEXT("Rotor"),{0,0,71},{89,89,13},Armor.Object,true,Carriage);
    Spindle = CreateDefaultSubobject<USceneComponent>(TEXT("Spindle"));
    Spindle->SetupAttachment(Carriage);
    Part(TEXT("Shaft"),{0,0,-169},{54,54,243},Dark.Object,true,Spindle);
    Part(TEXT("Drive"),{0,0,82},{109,23,14},Amber.Object,false,Spindle);
    for (int32 I=0; I<10; ++I)
        Part(TEXT("Flute")+FString::FromInt(I),{0,0,-66.-I*21},{113,30,19},
            I%2 ? Steel.Object : Armor.Object,false,Spindle)->SetRelativeRotation({0,I*38.,16});
    WorkLight = CreateDefaultSubobject<UPointLightComponent>(TEXT("DrillLight"));
    WorkLight->SetupAttachment(Rig);
    WorkLight->SetRelativeLocation({0,92,-97});
    WorkLight->SetAttenuationRadius(345.f);
    WorkLight->SetLightColor(FLinearColor(1.f,.22f,.04f));
    WorkLight->SetCastShadows(false);

    Part(TEXT("Skid"), {0,0,18}, {360,360,36}, Dark.Object);
    Part(TEXT("Base"), {0,0,48}, {352,352,26}, Steel.Object);
    Part(TEXT("Reactor"), {0,0,148}, {282,282,180}, Dark.Object, true);
    for (int32 I=0; I<3; ++I)
        Part(TEXT("Band")+FString::FromInt(I), {0,0,93.+49*I}, {290,290,15}, Ice.Object, true);
    for (int32 X : {-1,1})
    {
        const FString Id = FString::FromInt(X);
        for (int32 Y : {-1,1})
        {
            const FString Leg = Id+FString::FromInt(Y);
            Part(TEXT("Brace")+Leg, {X*133.,Y*133.,140}, {79,79,192}, Steel.Object);
            Part(TEXT("Cover")+Leg, {X*144.,Y*144.,161}, {74,74,112}, Armor.Object);
            Part(TEXT("Cap")+Leg, {X*135.,Y*135.,234}, {84,84,39}, Amber.Object);
            auto* Bin = CreateDefaultSubobject<USceneComponent>(*(TEXT("Bin")+Leg));
            Bin->SetupAttachment(Station);
            Bin->SetRelativeLocation({X*137.,Y*137.,298});
            Part(TEXT("Container")+Leg,{}, {85,85,90}, Dark.Object,false,Bin);
            Part(TEXT("Trim")+Leg,{0,0,32}, {92,92,22}, Amber.Object,false,Bin);
            Part(TEXT("Load")+Leg,{0,0,57}, {67,63,38}, Ember.Object,false,Bin)
                ->SetRelativeRotation({12,18,0});
            Containers.Add(Bin);
        }
        Part(TEXT("Shield")+Id, {X*146.,0,159}, {45,140,144}, Amber.Object);
        Part(TEXT("Stripe")+Id, {X*171.,0,159}, {7,42,144}, Armor.Object);
    }
    Part(TEXT("Seal"), {0,0,247}, {311,311,39}, Steel.Object, true);
    Part(TEXT("Collar"), {0,0,274}, {288,288,23}, Armor.Object, true);
    Part(TEXT("Capstan"), {0,0,301}, {202,202,36}, Dark.Object, true);
    Part(TEXT("Port"), {0,0,324}, {166,166,19}, Amber.Object, true);
    Part(TEXT("Relay"), {0,0,378}, {40,40,103}, Steel.Object, true);
    Part(TEXT("Signal"), {0,0,433}, {70,70,44}, Ice.Object, true);
    Beacon = CreateDefaultSubobject<UPointLightComponent>(TEXT("Online"));
    Beacon->SetupAttachment(Station);
    Beacon->SetRelativeLocation({0,0,455});
    Beacon->SetLightColor(FLinearColor(.04f,.78f,1.f));
    Beacon->SetAttenuationRadius(740.f);
    Beacon->SetCastShadows(false);
}

FVector AOreOutpost::Site(int32 Index) const
{
    return GetActorTransform().TransformPosition(Index ? FVector(390,-565,0) : FVector(-550,-100,0));
}

bool AOreOutpost::Clear(int32 Index) const
{
    auto Occupied = [this](FVector Center, FVector Extent)
    {
        return GetWorld()->OverlapAnyTestByObjectType(Center, GetActorQuat(),
            FCollisionObjectQueryParams(ECC_Pawn), FCollisionShape::MakeBox(Extent));
    };
    return !Occupied(Site(Index)+FVector(0,0,Footprint.Z),Footprint)
        && !Occupied(Rig->GetComponentLocation(),Rig->GetScaledBoxExtent());
}

void AOreOutpost::ResetSite(bool bExpedition)
{
    if (Drone) Drone->SetActorHiddenInGame(true);
    Station->SetVisibility(false,true);
    Rig->SetVisibility(false,true);
    Rig->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    ShownStock = INDEX_NONE;
    Deposit->SetCollisionEnabled(bExpedition ? ECollisionEnabled::QueryAndPhysics : ECollisionEnabled::NoCollision);
    Body->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    SetActorHiddenInGame(!bExpedition);
}

void AOreOutpost::Deploy(int32 Index, FVector Origin)
{
    Station->SetWorldLocation(Site(Index));
    if (!Drone) Drone = GetWorld()->SpawnActor<AConstructionDrone>();
    Drone->LaunchKit(Station->GetComponentTransform(), Origin);
    Print(0.);
}

void AOreOutpost::Print(double Progress)
{
    const double Fraction = FMath::Max(0., (Progress-.2)/.8);
    const double Height = Fraction*PrintHeight;
    for (USceneComponent* Part : CoreParts)
        Part->SetVisibility(Part->GetRelativeLocation().Z <= Height);
    Drone->PrintCore(FMath::Min(1.,Progress*5.), Fraction, Height);
}

void AOreOutpost::Activate()
{
    Station->SetVisibility(true,true);
    Rig->SetVisibility(true,true);
    Rig->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    Body->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    Drone->SetActorHiddenInGame(true);
}

void AOreOutpost::UpdateProduction(const FOreProduction& Ore, bool bPowered)
{
    if (ShownStock != Ore.Stored || bWasPowered != bPowered)
    {
        bWasPowered = bPowered;
        ShownStock = Ore.Stored;
        for (int32 I=0; I<Containers.Num(); ++I)
            Containers[Containers.Num()-1-I]->SetVisibility(I<ShownStock,true);
        Beacon->SetLightColor(!bPowered ? FLinearColor(1.f,.025f,.01f) :
            Ore.Full() ? FLinearColor(1.f,.32f,.03f) : FLinearColor(.04f,.78f,1.f));
    }
    const double Phase = Ore.Progress();
    const double Stroke = .5 - .5*FMath::Cos(2.*UE_DOUBLE_PI*Phase);
    Carriage->SetRelativeLocation({0,0,75.-145.*Stroke});
    Spindle->SetRelativeRotation({0,Phase*1440.,0});
    WorkLight->SetIntensity(!bPowered || Ore.Full() ? 0.f : 600.f + 3200.f*Stroke);
}

bool AOreOutpost::IsOnline() const
{
    return Body->GetCollisionEnabled() != ECollisionEnabled::NoCollision;
}
