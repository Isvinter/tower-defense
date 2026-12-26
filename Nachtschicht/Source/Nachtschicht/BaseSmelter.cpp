#include "BaseSmelter.h"

#include "OreProduction.h"
#include "Components/BoxComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
    const FVector LadleAxis(-135,-25,292);
    const FVector PourLip(166,0,97);
    const FVector MoldCenter(129,-25,131);
}

ABaseSmelter::ABaseSmelter()
{
    SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Foundry")));
    auto* Base = GetRootComponent();
    auto* Hull = CreateDefaultSubobject<UBoxComponent>(TEXT("Footprint"));
    Hull->SetupAttachment(Base);
    Hull->InitBoxExtent({303,210,200});
    Hull->SetRelativeLocation({0,0,200});
    Hull->SetCollisionResponseToAllChannels(ECR_Block);
    Hull->SetCollisionResponseToChannel(ECC_Camera,ECR_Ignore);
    Hull->SetGenerateOverlapEvents(false);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> Box(TEXT("/Engine/BasicShapes/Cube"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Drum(TEXT("/Engine/BasicShapes/Cylinder"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Dark(TEXT("/Game/Blockout/MI_Basalt"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Steel(TEXT("/Game/Blockout/MI_Deck"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Armor(TEXT("/Game/Blockout/MI_Chalk"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Stripe(TEXT("/Game/Blockout/MI_Amber"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Ice(TEXT("/Game/Blockout/MI_Ice"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Ember(TEXT("/Game/Runner/M_Ember"));

    auto Part = [this](const FString& Id, USceneComponent* Parent, FVector Center, FVector Size,
                       UMaterialInterface* Material, bool bRound=false)
    {
        auto* Mesh = CreateDefaultSubobject<UStaticMeshComponent>(*Id);
        Mesh->SetupAttachment(Parent);
        Mesh->SetRelativeLocation(Center);
        Mesh->SetRelativeScale3D(Size/100.);
        Mesh->SetStaticMesh(bRound ? Drum.Object : Box.Object);
        Mesh->SetMaterial(0,Material);
        Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Mesh->SetGenerateOverlapEvents(false);
        Mesh->SetCanEverAffectNavigation(false);
        Mesh->SetCastShadow(Material != Ember.Object && Material != Ice.Object);
        return Mesh;
    };

    Part(TEXT("Skid"),Base,{0,0,21},{615,433,42},Dark.Object);
    Part(TEXT("Deck"),Base,{0,0,48},{583,405,26},Steel.Object);
    Part(TEXT("Pit"),Base,{-135,-25,68},{290,292,20},Dark.Object);
    for (int32 Side : {-1,1})
    {
        const FString Id = FString::FromInt(Side);
        Part(TEXT("Tower")+Id,Base,{-135,Side*151.-25,176},{123,61,239},Dark.Object);
        Part(TEXT("Guard")+Id,Base,{-135,Side*173.-25,157},{112,39,158},Stripe.Object);
        Part(TEXT("Bearing")+Id,Base,LadleAxis+FVector(0,Side*156.,0),{133,133,66},Armor.Object,true)
            ->SetRelativeRotation({0,0,90});
        Part(TEXT("Hub")+Id,Base,LadleAxis+FVector(0,Side*190.,0),{86,86,26},Steel.Object,true)
            ->SetRelativeRotation({0,0,90});
        Part(TEXT("Guide")+Id,Base,{129,Side*80.-25,103},{208,21,91},Armor.Object);
        Part(TEXT("Jaw")+Id,Base,{129+Side*91.,-25,105},{23,144,82},Stripe.Object);
        Part(TEXT("Corner")+Id,Base,{Side*275.,0,55},{32,394,19},Stripe.Object);
    }
    Part(TEXT("Die"),Base,{129,-25,93},{168,146,69},Dark.Object);

    Crucible = CreateDefaultSubobject<USceneComponent>(TEXT("Crucible"));
    Crucible->SetupAttachment(Base);
    Crucible->SetRelativeLocation(LadleAxis);
    Part(TEXT("Vessel"),Crucible,{}, {227,227,203},Dark.Object,true);
    Part(TEXT("Lining"),Crucible,{0,0,103},{242,242,22},Steel.Object,true);
    Part(TEXT("Mouth"),Crucible,{0,0,115},{189,189,6},Dark.Object,true);
    Part(TEXT("Spout"),Crucible,{126,0,93},{87,64,32},Steel.Object);
    for (int32 I=0; I<3; ++I)
        Part(TEXT("Hoop")+FString::FromInt(I),Crucible,{0,0,55.-I*63},{248,248,32},
            I==1 ? Steel.Object : Stripe.Object,true);

    Heat = CreateDefaultSubobject<USceneComponent>(TEXT("HotMetal"));
    Heat->SetupAttachment(Crucible);
    Part(TEXT("Bath"),Heat,{0,0,119},{185,185,9},Ember.Object,true);
    for (int32 I=0; I<2; ++I)
        Part(TEXT("Coil")+FString::FromInt(I),Heat,{0,0,24.-I*63},{232,232,19},Ember.Object,true);
    Glow = CreateDefaultSubobject<UPointLightComponent>(TEXT("Radiance"));
    Glow->SetupAttachment(Base);
    Glow->SetLightColor(FLinearColor(1.f,.135f,.008f));
    Glow->SetAttenuationRadius(785.f);
    Glow->SetCastShadows(false);
    Casting = Part(TEXT("Casting"),Base,MoldCenter,{150,126,10},Ember.Object);
    for (int32 I=0; I<5; ++I)
        Stream.Add(Part(TEXT("Flow")+FString::FromInt(I),Base,{}, {1,1,1},Ember.Object,true));
    for (int32 I=0; I<14; ++I)
        Sparks.Add(Part(TEXT("Spark")+FString::FromInt(I),Base,{}, {32,8,8},Ember.Object));

    // A compact press on the core side of the foundry. Six marker clips
    // show the stock in tens without spawning individual projectiles.
    auto* Press = CreateDefaultSubobject<UBoxComponent>(TEXT("Workshop"));
    Press->SetupAttachment(Base);
    Press->SetRelativeLocation({-490,48,140});
    Press->InitBoxExtent({175,165,140});
    Press->SetCollisionResponseToAllChannels(ECR_Block);
    Press->SetCollisionResponseToChannel(ECC_Camera,ECR_Ignore);
    Press->SetGenerateOverlapEvents(false);
    Part(TEXT("Plinth"),Press,{0,0,-103},{350,330,74},Dark.Object);
    Part(TEXT("Table"),Press,{0,0,-58},{332,312,30},Steel.Object);
    Part(TEXT("Anvil"),Press,{0,-50,-27},{171,145,32},Dark.Object);
    for (int32 Side : {-1,1})
    {
        const FString Id = FString::FromInt(Side);
        Part(TEXT("Upright")+Id,Press,{128.*Side,-50,45},{54,115,192},Dark.Object);
        Part(TEXT("Mark")+Id,Press,{128.*Side,-50,52},{58,120,56},Stripe.Object);
    }
    Part(TEXT("Crosshead"),Press,{0,-50,156},{320,156,56},Armor.Object);
    Part(TEXT("Motor"),Press,{0,-50,193},{146,120,33},Dark.Object);
    Ram = CreateDefaultSubobject<USceneComponent>(TEXT("Plunger"));
    Ram->SetupAttachment(Press);
    Ram->SetRelativeLocation({0,-50,86});
    Part(TEXT("Ram"),Ram,{0,0,0},{155,125,32},Stripe.Object);
    Part(TEXT("Shaft"),Ram,{0,0,54},{52,52,111},Steel.Object,true);
    Blank = Part(TEXT("Blank"),Press,{0,-50,7},{113,82,36},Ember.Object);
    Part(TEXT("AmmoTray"),Press,{0,98,-30},{307,95,28},Dark.Object);
    for (int32 I=0; I<6; ++I)
    {
        const FString Id = FString::FromInt(I);
        auto* Clip = CreateDefaultSubobject<USceneComponent>(*(TEXT("Clip")+Id));
        Clip->SetupAttachment(Press);
        Clip->SetRelativeLocation({(I-2.5)*47.,98,1});
        Part(TEXT("Box")+Id,Clip,{0,0,7},{40,76,45},Stripe.Object);
        Part(TEXT("Latch")+Id,Clip,{0,0,34},{41,36,14},Ice.Object);
        Clips.Add(Clip);
    }

    Part(TEXT("CoolingBed"),Base,{125,147,78},{258,102,38},Dark.Object);
    for (int32 I=0; I<6; ++I)
    {
        const FString Id = FString::FromInt(I);
        auto* Bar = CreateDefaultSubobject<USceneComponent>(*(TEXT("Bar")+Id));
        Bar->SetupAttachment(Base);
        Bar->SetRelativeLocation({64.+122*(I%2),147.,118.+44*(I/2)});
        Part(TEXT("Ingot")+Id,Bar,{}, {113,82,40},Armor.Object);
        Part(TEXT("Stamp")+Id,Bar,{0,0,21},{24,78,4},Ice.Object);
        Rack.Add(Bar);
    }
}

void ABaseSmelter::ResetPlant(bool bEnabled)
{
    SetActorHiddenInGame(!bEnabled);
    SetActorEnableCollision(bEnabled);
    ShownIngots = INDEX_NONE;
    LastRemaining = -1.;
    ShownRounds = INDEX_NONE;
    Present(FOreProduction{});
}

void ABaseSmelter::Present(const FOreProduction& Ore)
{
    const auto& Press = Ore.Workshop;
    const auto& Batch = Ore.Smelter;
    if (ShownIngots != Ore.FreeIngots())
    {
        ShownIngots = Ore.FreeIngots();
        for (int32 I=0; I<Rack.Num(); ++I) Rack[I]->SetVisibility(I<ShownIngots,true);
    }
    if (ShownRounds != Press.Stock)
    {
        ShownRounds = Press.Stock;
        for (int32 I=0; I<Clips.Num(); ++I) Clips[I]->SetVisibility(I*10<ShownRounds,true);
    }
    if (Press.Active() || Blank->IsVisible())
    {
        Blank->SetVisibility(Press.Active());
        const double Stroke = .5-.5*FMath::Cos(6.*UE_DOUBLE_PI*Press.Progress());
        Ram->SetRelativeLocation({0,-50,86.-45.*Stroke});
    }
    if (Batch.Remaining == LastRemaining) return;
    LastRemaining = Batch.Remaining;
    const double T = Batch.Progress();
    const double Tilt = FMath::SmoothStep(.33,Batch.PourStart,T) - FMath::SmoothStep(.81,.99,T);
    const FRotator Rotation(-58.*Tilt,0,0);
    Crucible->SetRelativeRotation(Rotation);
    Heat->SetVisibility(Batch.Active(),true);
    const bool bPouring = T>=Batch.PourStart && T<.81;
    const double Fill = FMath::SmoothStep(Batch.PourStart,.83,T);
    Casting->SetVisibility(Fill>0.);
    Casting->SetRelativeScale3D({1.5,1.26,.04+.34*Fill});
    Casting->SetRelativeLocation(MoldCenter+FVector(0,0,17.*Fill));
    Glow->SetRelativeLocation(FMath::Lerp(LadleAxis+FVector(0,0,174),MoldCenter+FVector(0,0,110),Tilt));
    Glow->SetIntensity(Batch.Active() ? (8500.+16500.*Tilt)*(1.+.08*FMath::Sin(T*87.)) : 0.);

    // Keep the stream attached to the rotating spout and the rising melt.
    const FVector Origin = LadleAxis+Rotation.RotateVector(PourLip);
    const FVector Impact = MoldCenter+FVector(0,0,34.*Fill);
    FVector Previous = Origin;
    for (int32 I=0; I<Stream.Num(); ++I)
    {
        auto* Drop = Stream[I].Get();
        Drop->SetVisibility(bPouring);
        if (!bPouring) continue;
        const double U = double(I+1)/Stream.Num();
        FVector Point = FMath::Lerp(Origin,Impact,U);
        Point.Z = FMath::Lerp(Origin.Z,Impact.Z,U*U);
        const FVector Delta = Point-Previous;
        Drop->SetRelativeLocationAndRotation((Previous+Point)*.5,FRotationMatrix::MakeFromZ(Delta).Rotator());
        Drop->SetRelativeScale3D({.29,.29,(Delta.Length()+6.)/100.});
        Previous = Point;
    }
    for (int32 I=0; I<Sparks.Num(); ++I)
    {
        const double Age = (T-Batch.PourStart)*Batch.Duration - .05*I;
        const bool bLit = Age>=0. && Age<.42;
        Sparks[I]->SetVisibility(bLit);
        if (!bLit) continue;
        const double A = I*2.4;
        const FVector Velocity(266.*FMath::Cos(A),266.*FMath::Sin(A),360.+(I%4)*67.);
        const FVector Gravity(0,0,-1950.);
        Sparks[I]->SetRelativeLocationAndRotation(Impact+Velocity*Age+.5*Gravity*Age*Age,
                                                  (Velocity+Gravity*Age).Rotation());
    }
}
