#include "OreConveyor.h"

#include "OreProduction.h"
#include "Components/BoxComponent.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"

AOreConveyor::AOreConveyor()
{
    SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("BridgeRoute")));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Box(TEXT("/Engine/BasicShapes/Cube"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Dark(TEXT("/Game/Blockout/MI_Basalt"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Deck(TEXT("/Game/Blockout/MI_Deck"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Amber(TEXT("/Game/Blockout/MI_Amber"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Ice(TEXT("/Game/Blockout/MI_Ice"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Ember(TEXT("/Game/Runner/M_Ember"));

    auto Setup = [](UStaticMeshComponent* Mesh, USceneComponent* Parent, UMaterialInterface* Material)
    {
        Mesh->SetupAttachment(Parent);
        Mesh->SetStaticMesh(Box.Object);
        Mesh->SetMaterial(0,Material);
        Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Mesh->SetGenerateOverlapEvents(false);
        Mesh->SetCanEverAffectNavigation(false);
    };
    Tread = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("Belt"));
    Steel = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("Rail"));
    Trim = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("Markings"));
    Flow = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("RunningLights"));
    Setup(Tread,GetRootComponent(),Dark.Object);
    Setup(Steel,GetRootComponent(),Deck.Object);
    Setup(Trim,GetRootComponent(),Amber.Object);
    Setup(Flow,GetRootComponent(),Ice.Object);
    Flow->SetCastShadow(false);
    for (int32 I=0; I<RoutePoints; ++I)
    {
        auto* BoxBody = CreateDefaultSubobject<UBoxComponent>(*FString::Printf(TEXT("Barrier%d"),I));
        BoxBody->SetupAttachment(GetRootComponent());
        BoxBody->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        BoxBody->SetCollisionResponseToAllChannels(ECR_Ignore);
        BoxBody->SetCollisionResponseToChannel(ECC_Pawn,ECR_Block);
        BoxBody->SetGenerateOverlapEvents(false);
        BoxBody->SetCanEverAffectNavigation(false);
        BoxBody->CanCharacterStepUpOn = ECB_No;
        Barriers.Add(BoxBody);
    }
    for (int32 I=0; I<FOreBelt::Slots; ++I)
    {
        const FString Id = FString::FromInt(I);
        auto* Crate = CreateDefaultSubobject<USceneComponent>(*(TEXT("Freight")+Id));
        Crate->SetupAttachment(GetRootComponent());
        Crates.Add(Crate);
        auto Part = [&](const FString& Name, FVector Center, FVector Size, UMaterialInterface* Material)
        {
            auto* Mesh = CreateDefaultSubobject<UStaticMeshComponent>(*(Name+Id));
            Setup(Mesh,Crate,Material);
            Mesh->SetRelativeLocation(Center);
            Mesh->SetRelativeScale3D(Size/100.);
        };
        Part(TEXT("Case"),{0,0,50},{126,109,96},Dark.Object);
        Part(TEXT("Foot"),{0,0,13},{138,114,19},Deck.Object);
        Part(TEXT("Lip"),{0,0,89},{136,116,29},Amber.Object);
        Part(TEXT("Ore"),{0,0,112},{104,85,33},Ember.Object);
        Part(TEXT("Brace"),{0,0,69},{21,120,125},Deck.Object);
    }
}

double AOreConveyor::Layout(int32 Site, FVector Station, FBridgePath& Points)
{
    // One lane on each side of the walkway. The outer bend gives the
    // sheltered foundation a longer trip at the same belt speed.
    const double Z = Station.Z+90.;
    Points.Reset();
    Points.Add(Station+FVector(0,170,90));
    if (Site == 0)
    {
        Points.Add({2660,-1520,Z});
        Points.Add({2850,-1330,Z});
        Points.Add({2850,1660,Z});
        Points.Add({2630,1880,Z});
        Points.Add({780,1880,Z});
    }
    else
    {
        Points.Add({3600,2270,Z});
        Points.Add({3330,2540,Z});
        Points.Add({2420,2540,Z});
        Points.Add({2090,2405,Z});
        Points.Add({780,2405,Z});
    }
    double Total = 0.;
    for (int32 I=1; I<Points.Num(); ++I) Total += FVector::Distance(Points[I-1],Points[I]);
    return Total;
}

double AOreConveyor::PredictTravel(int32 Site, FVector Station)
{
    FBridgePath Preview;
    return Layout(Site,Station,Preview)/FOreBelt::Speed;
}

void AOreConveyor::Prepare(int32 Site, FVector Station)
{
    SetOnline(false);
    Tread->ClearInstances();
    Steel->ClearInstances();
    Trim->ClearInstances();
    Flow->ClearInstances();
    Length = Layout(Site,Station,Path);
    check(Path.Num()==Barriers.Num());
    for (int32 I=1; I<Path.Num(); ++I)
    {
        const FVector Delta = Path[I]-Path[I-1];
        const double Span = Delta.Size();
        const FTransform Frame(Delta.Rotation(), Path[I-1]);
        // From the bridge deck up to the trim. Overlap the ends like the tread.
        auto* Barrier = Barriers[I-1].Get();
        Barrier->SetBoxExtent({Span*.5+31.,84.5,58.});
        Barrier->SetRelativeLocationAndRotation(Frame.TransformPosition({Span*.5,0,-32}),Frame.GetRotation());
        auto Section = [&](UInstancedStaticMeshComponent* Batch, FVector Center, FVector Size)
        {
            Batch->AddInstance(FTransform(FQuat::Identity,Center,Size/100.)*Frame);
        };
        Section(Tread,{Span*.5,0,-15},{Span+62,152,30});
        // Meet the adjacent rail at the angle bisector, leaving the inside
        // of each bend clear for the crate.
        auto Inset = [this](int32 Joint)
        {
            if (Joint == 0 || Joint == Path.Num()-1) return 0.;
            const FVector A = (Path[Joint]-Path[Joint-1]).GetSafeNormal();
            const FVector B = (Path[Joint+1]-Path[Joint]).GetSafeNormal();
            return 76.*FVector::CrossProduct(A,B).Z / (1.+FVector::DotProduct(A,B));
        };
        for (int32 Side : {-1,1})
        {
            const double From = Side*Inset(I-1);
            const double To = Span-Side*Inset(I);
            Section(Steel,{(From+To)*.5,Side*76.,-4},{To-From+8,17,50});
            Section(Trim,{(From+To)*.5,Side*76.,23},{To-From+6,12,6});
        }
        // Short cross ties reach under the adjoining bridge deck.
        const int32 Supports = FMath::CeilToInt(Span/430.);
        for (int32 J=0; J<Supports; ++J)
        {
            const double X = Span*(J+.5)/Supports;
            Section(Steel,{X,0,-79},{48,108,109});
            Section(Tread,{X,Site ? 94. : -94.,-119},{54,292,34});
            Section(Trim,{X,0,-45},{62,133,18});
        }
        for (double X=49.; X<Span-20.; X+=95.)
            Section(Steel,{X,0,1},{11,133,4});
    }

    // Receiving gate on the base deck, facing the last straight.
    Barriers.Last()->SetBoxExtent({120,120,141.25});
    Barriers.Last()->SetRelativeLocation(Path.Last()+FVector(-10,0,51.25));
    auto Dock = [&](UInstancedStaticMeshComponent* Batch, FVector Offset, FVector Size)
    {
        Batch->AddInstance(FTransform(FQuat::Identity,Path.Last()+Offset,Size/100.));
    };
    Dock(Tread,{-70,0,23},{120,212,226});
    Dock(Steel,{0,0,-47},{220,207,86});
    for (int32 Side : {-1,1})
    {
        Dock(Steel,{14,Side*94.,79},{148,35,176});
        Dock(Trim,{87,Side*94.,116},{20,38,53});
    }
    Dock(Trim,{-10,0,167},{209,239,36});
    Dock(Tread,{-10,0,188},{79,240,9});

    for (int32 I=0; I<FMath::CeilToInt(Length/460.); ++I)
        Flow->AddInstance(FTransform::Identity);
    LastClock = -1.;
}

// Check the same volumes that will block movement, while they are still disabled.
const UBoxComponent* AOreConveyor::OccupiedSection() const
{
    for (const UBoxComponent* Barrier : Barriers)
        if (GetWorld()->OverlapAnyTestByObjectType(Barrier->GetComponentLocation(),Barrier->GetComponentQuat(),
            FCollisionObjectQueryParams(ECC_Pawn),FCollisionShape::MakeBox(Barrier->GetScaledBoxExtent())))
            return Barrier;
    return nullptr;
}

void AOreConveyor::SetOnline(bool bOnline)
{
    SetActorHiddenInGame(!bOnline);
    for (UBoxComponent* Barrier : Barriers)
        Barrier->SetCollisionEnabled(bOnline ? ECollisionEnabled::QueryOnly : ECollisionEnabled::NoCollision);
}

double AOreConveyor::TravelTime() const
{
    return Length/FOreBelt::Speed;
}

FTransform AOreConveyor::Along(double Distance) const
{
    for (int32 I=1; I<Path.Num(); ++I)
    {
        const FVector Delta = Path[I]-Path[I-1];
        const double Span = Delta.Size();
        if (Distance <= Span || I == Path.Num()-1)
            return FTransform(Delta.Rotation(),Path[I-1]+Delta*(Distance/Span));
        Distance -= Span;
    }
    return FTransform::Identity;
}

void AOreConveyor::Present(const FOreBelt& Belt)
{
    if (Belt.Clock == LastClock) return;
    LastClock = Belt.Clock;
    for (int32 I=0; I<Crates.Num(); ++I)
    {
        const bool bLoaded = Belt.Arrivals.IsValidIndex(I);
        if (Crates[I]->IsVisible() != bLoaded) Crates[I]->SetVisibility(bLoaded,true);
        if (bLoaded) Crates[I]->SetRelativeTransform(Along(Length*Belt.Progress(I)));
    }
    const int32 Count = Flow->GetInstanceCount();
    for (int32 I=0; I<Count; ++I)
    {
        const double Distance = FMath::Fmod(Belt.Clock*Belt.Speed + I*Length/Count,Length);
        const FTransform Strip(FQuat::Identity,{0,0,5},{.38,.95,.05});
        Flow->UpdateInstanceTransform(I,Strip*Along(Distance),false,I==Count-1);
    }
}
