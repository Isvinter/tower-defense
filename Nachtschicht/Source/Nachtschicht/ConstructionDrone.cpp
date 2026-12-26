#include "ConstructionDrone.h"

#include "RampEncounter.h"
#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
    constexpr int32 Passes = 6;
    constexpr double LayerHeight = 240. / Passes;
    const FVector WallHoverOffset(-305, 0, 460);
}

AConstructionDrone::AConstructionDrone()
{
    SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Foundation")));
    Site = CreateDefaultSubobject<USceneComponent>(TEXT("Site"));
    Site->SetupAttachment(GetRootComponent());
    Hull = CreateDefaultSubobject<USceneComponent>(TEXT("Hull"));
    Hull->SetupAttachment(GetRootComponent());

    static ConstructorHelpers::FObjectFinder<UStaticMesh> Box(TEXT("/Engine/BasicShapes/Cube"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Drum(TEXT("/Engine/BasicShapes/Cylinder"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Dark(TEXT("/Game/Blockout/MI_Basalt"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Steel(TEXT("/Game/Blockout/MI_Deck"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Armor(TEXT("/Game/Blockout/MI_Chalk"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Stripe(TEXT("/Game/Blockout/MI_Amber"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Ice(TEXT("/Game/Blockout/MI_Ice"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Ember(TEXT("/Game/Runner/M_Ember"));
    auto Part = [this](const FString& Id, USceneComponent* Parent, FVector Center, FVector Size,
                       UMaterialInterface* Material, bool bRound = false)
    {
        auto* Mesh = CreateDefaultSubobject<UStaticMeshComponent>(*Id);
        Mesh->SetupAttachment(Parent);
        Mesh->SetStaticMesh(bRound ? Drum.Object : Box.Object);
        Mesh->SetMaterial(0, Material);
        Mesh->SetRelativeLocation(Center);
        Mesh->SetRelativeScale3D(Size/100.);
        Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Mesh->SetGenerateOverlapEvents(false);
        Mesh->SetCanEverAffectNavigation(false);
        Mesh->SetCastShadow(Material != Ice.Object && Material != Ember.Object);
        return Mesh;
    };

    Part(TEXT("Chassis"), Hull, {}, {155,105,68}, Dark.Object);
    Part(TEXT("Cowl"), Hull, {0,0,38}, {132,116,44}, Stripe.Object);
    Part(TEXT("Spine"), Hull, {0,0,60}, {38,115,10}, Armor.Object);
    Part(TEXT("Optics"), Hull, {0,54,4}, {94,15,26}, Ice.Object);
    for (int32 Side : {-1,1})
    {
        const FString Id = FString::FromInt(Side);
        Part(TEXT("Boom")+Id, Hull, {Side*115.,0,0}, {112,48,33}, Steel.Object);
        Part(TEXT("Turbine")+Id, Hull, {Side*156.,0,0}, {116,116,65}, Armor.Object, true);
        Part(TEXT("Intake")+Id, Hull, {Side*156.,0,34}, {91,91,9}, Dark.Object, true);
        Part(TEXT("Hub")+Id, Hull, {Side*156.,0,40}, {43,43,12}, Stripe.Object, true);
        Part(TEXT("Jet")+Id, Hull, {Side*156.,0,-39}, {83,83,22}, Ice.Object, true);
        auto* Arm = CreateDefaultSubobject<USceneComponent>(*(TEXT("Hinge")+Id));
        Arm->SetupAttachment(Hull);
        Arm->SetRelativeLocation({Side*49.,0,-25});
        Arms.Add(Arm);
        Part(TEXT("Arm")+Id, Arm, {0,0,-52}, {26,34,106}, Steel.Object);
        Part(TEXT("Nozzle")+Id, Arm, {0,0,-108}, {38,44,28}, Stripe.Object);
        Beams.Add(Part(TEXT("Beam")+Id, Site, {}, {1,1,1}, Ember.Object));

        Part(TEXT("Edge")+Id, Site, {0,Side*50.,10}, {700,10,16}, Ice.Object);
        Part(TEXT("End")+Id, Site, {Side*345.,0,10}, {10,100,16}, Ice.Object);
        for (int32 Corner : {-1,1})
            Part(TEXT("Guide")+Id+FString::FromInt(Corner), Site, {Side*345.,Corner*45.,130}, {8,8,260}, Ice.Object);
    }
    for (int32 I=0; I<Passes; ++I)
        PrintLayers.Add(Part(TEXT("Layer")+FString::FromInt(I), Site, {0,0,(I+.5)*LayerHeight},
                        {694,94,LayerHeight-4}, I % 2 ? Steel.Object : Armor.Object));
    Seam = Part(TEXT("Seam"), Site, {}, {700,102,9}, Ember.Object);
    Weld = CreateDefaultSubobject<UPointLightComponent>(TEXT("Weld"));
    Weld->SetupAttachment(GetRootComponent());
    Weld->SetAttenuationRadius(560.f);
    Weld->SetCastShadows(false);
}

void AConstructionDrone::Dispatch(const FTransform& Ramp, const FWallPlan& Plan)
{
    const FTransform Local(FRotator(0,Plan.bAlong ? 90 : 0,0), Plan.Center()-FVector(0,0,130));
    SetActorTransform(Local * Ramp);
    Dock = Local.InverseTransformPosition(FVector(0,2450,1750));
    Site->SetVisibility(true, true);
    Weld->SetLightColor(FLinearColor(1.f,.23f,.025f));
    SetActorHiddenInGame(false);
}

void AConstructionDrone::Fly(float Alpha, FVector Destination)
{
    const double T = FMath::SmoothStep(0.f,1.f,Alpha);
    const double Arc = 4.*T*(1.-T);
    Hull->SetRelativeLocationAndRotation(FMath::Lerp(Dock,Destination,T)+FVector(0,0,740*Arc),
                                       FRotator(0,0,-15*Arc));
    const float Angle = FMath::Lerp(85.f,31.f,FMath::SmoothStep(.55f,1.f,Alpha));
    Arms[0]->SetRelativeRotation(FRotator(-Angle,0,0));
    Arms[1]->SetRelativeRotation(FRotator(Angle,0,0));
}

void AConstructionDrone::Build(const FWallOrder& Job)
{
    const double Sweep = Job.Progress()*Passes;
    const bool bPrinting = !Job.bPaused && Job.Elapsed >= FWallOrder::Travel && Sweep < Passes;
    const double X = WallHoverOffset.X*FMath::Cos(UE_DOUBLE_PI*Sweep);
    const double Z = 16. + LayerHeight*Sweep;
    Fly(FMath::Min(1.,Job.Elapsed/FWallOrder::Travel), FVector(X,0,WallHoverOffset.Z+Z-16.));
    for (int32 I=0; I<PrintLayers.Num(); ++I)
    {
        const double Fraction = FMath::Clamp(Sweep-I,0.,1.);
        const double Length = 694.*(.5-.5*FMath::Cos(UE_DOUBLE_PI*Fraction));
        PrintLayers[I]->SetVisibility(Length > 1.);
        if (Length <= 1.) continue;
        PrintLayers[I]->SetRelativeScale3D(FVector(Length,94,LayerHeight-4)/100.);
        PrintLayers[I]->SetRelativeLocation({(I%2 ? 1 : -1)*(694.-Length)*.5,0,(I+.5)*LayerHeight});
    }
    const FVector Tip(X,0,Z);
    Seam->SetVisibility(bPrinting);
    Seam->SetRelativeLocation({0,0,Z});
    WeldAt(Tip, bPrinting, Job.Elapsed);
}

void AConstructionDrone::LaunchKit(const FTransform& Foundation, FVector Origin)
{
    SetActorTransform(Foundation);
    Dock = Foundation.InverseTransformPosition(Origin);
    Site->SetVisibility(false, true);
    Weld->SetLightColor(FLinearColor(1.f,.23f,.025f));
    SetActorHiddenInGame(false);
}

void AConstructionDrone::PrintCore(double Travel, double Fraction, double Height)
{
    const double Angle = Fraction*6.*UE_DOUBLE_PI;
    const FVector Tip = FVector(FMath::Cos(Angle), FMath::Sin(Angle), 0)*(150.-110.*Fraction)
        + FVector(0,0,Height);
    Fly(Travel, Tip + FVector(0,0,360));
    WeldAt(Tip, Travel >= 1. && Fraction < 1., Fraction*4.);
}

void AConstructionDrone::WeldAt(FVector Tip, bool bPrinting, double Time)
{
    Weld->SetRelativeLocation(Tip + FVector(0,0,55));
    Weld->SetIntensity(bPrinting ? 4800.f + 1000.f*FMath::Sin(Time*75.) : 0.f);
    for (int32 I=0; I<Beams.Num(); ++I)
    {
        Beams[I]->SetVisibility(bPrinting);
        if (!bPrinting) continue;
        const FVector Nozzle = GetActorTransform().InverseTransformPosition(
            Arms[I]->GetComponentTransform().TransformPosition({0,0,-118}));
        const FVector Ray = Tip-Nozzle;
        Beams[I]->SetRelativeLocationAndRotation((Tip+Nozzle)*.5, Ray.Rotation());
        Beams[I]->SetRelativeScale3D(FVector(Ray.Length(),9,9)/100.);
    }
}

void AConstructionDrone::Finish()
{
    Site->SetVisibility(false,true);
    Weld->SetLightColor(FLinearColor(.05f,.85f,1.f));
    Weld->SetRelativeLocation({0,0,345});
    ReturnTime = 0.f;
}

void AConstructionDrone::Return(float Seconds)
{
    ReturnTime += Seconds;
    Weld->SetIntensity(11000.f*FMath::Max(0.f,1.f-ReturnTime/.35f));
    Fly(1.f-ReturnTime/FWallOrder::Travel, WallHoverOffset+FVector(0,0,240));
    if (ReturnTime >= FWallOrder::Travel) SetActorHiddenInGame(true);
}
