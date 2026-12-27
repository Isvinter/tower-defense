#include "OutpostCable.h"

#include "PowerRoute.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
    FVector CablePoint(FVector A, FVector B, double T)
    {
        const double Sag = FMath::Min(105.,FVector::Distance(A,B)*.045);
        return FMath::Lerp(A,B,T)-FVector(0,0,4.*Sag*T*(1.-T));
    }
}

AOutpostCable::AOutpostCable()
{
    SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Supply")));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Box(TEXT("/Engine/BasicShapes/Cube"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Dark(TEXT("/Game/Blockout/MI_Basalt"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Ice(TEXT("/Game/Blockout/MI_Ice"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Amber(TEXT("/Game/Blockout/MI_Amber"));
    Online = Ice.Object;
    Offline = Amber.Object;
    Frame = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("Supports"));
    Wire = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("Conductor"));
    Indicator = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("Insulators"));
    Flow = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("PowerFlow"));
    for (auto* Mesh : {Frame.Get(),Wire.Get(),Indicator.Get(),Flow.Get()})
    {
        Mesh->SetupAttachment(GetRootComponent());
        Mesh->SetStaticMesh(Box.Object);
        Mesh->SetMaterial(0,Dark.Object);
        Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Mesh->SetGenerateOverlapEvents(false);
        Mesh->SetCanEverAffectNavigation(false);
    }
    Flow->SetCastShadow(false);
    Flow->SetMaterial(0,Ice.Object);
    Wire->SetCastShadow(false);
    Indicator->SetCastShadow(false);
}

void AOutpostCable::SetLive(bool bPowered)
{
    Flow->SetVisibility(bPowered);
    Wire->SetMaterial(0,bPowered ? Online.Get() : Frame->GetMaterial(0));
    Indicator->SetMaterial(0,bPowered ? Online.Get() : Offline.Get());
}

void AOutpostCable::Install(const FPowerRoute& Route)
{
    Frame->ClearInstances();
    Indicator->ClearInstances();
    Wire->ClearInstances();
    const auto& Points = Route.Points;
    for (int32 I=0; I<Points.Num(); ++I)
    {
        const FVector Head = Points[I];
        // Seat the two terminals on the receiver roof and station relay.
        const double H = I==0 ? Route.Height-280. : I==Points.Num()-1 ? Route.Height-450. : Route.Height;
        auto Part = [&](UInstancedStaticMeshComponent* Mesh, double Down, FVector Size)
        {
            Mesh->AddInstance(FTransform(FQuat::Identity,Head-FVector(0,0,Down),Size/100.));
        };
        Part(Frame,H*.5,{38,38,H});
        Part(Frame,H-30.,{104,104,60});
        Part(Frame,36.,{105,105,34});
        Part(Indicator,2.,{74,74,40});
        Part(Indicator,75.,{50,50,21});
        if (!I) continue;
        const FVector Start = Points[I-1];
        FVector A = Start;
        for (int32 J=1; J<=12; ++J)
        {
            const double T = J/12.;
            const FVector B = CablePoint(Start,Head,T);
            const FTransform Along((B-A).Rotation(),(A+B)*.5);
            const double Span = (B-A).Size()+2.;
            Frame->AddInstance(FTransform(FQuat::Identity,{0,0,-12},FVector(Span,33,24)/100.)*Along);
            Wire->AddInstance(FTransform(FQuat::Identity,{0,0,5},FVector(Span,19,14)/100.)*Along);
            A = B;
        }
    }
    Flow->ClearInstances();
    const int32 Count = FMath::CeilToInt(Route.Length()/1250.);
    for (int32 I=0; I<Count; ++I) Flow->AddInstance(FTransform::Identity);
    SetActorHiddenInGame(false);
    SetLive(true);
}

// Follow the suspended conductor from the base to the remote drill.
// The direction is opposite to the returning freight.
void AOutpostCable::UpdateFlow(const FPowerRoute& Route, double Seconds)
{
    const double Total = Route.Length();
    const int32 Count = Flow->GetInstanceCount();
    const auto& Points = Route.Points;
    for (int32 I=0; I<Count; ++I)
    {
        double Distance = FMath::Fmod(Seconds*1900.+I*Total/Count,Total);
        for (int32 J=1; J<Points.Num(); ++J)
        {
            const FVector A = Points[J-1], B = Points[J];
            const double Span = FVector::Distance(A,B);
            if (Distance <= Span)
            {
                const FVector Center = CablePoint(A,B,Distance/Span);
                const FTransform Pulse((B-A).Rotation(),Center,{1.45,.52,.52});
                Flow->UpdateInstanceTransform(I,Pulse,false,I==Count-1);
                break;
            }
            Distance -= Span;
        }
    }
}
