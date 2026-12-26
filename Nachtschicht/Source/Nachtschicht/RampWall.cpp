#include "RampEncounter.h"

#include "NachtschichtPilot.h"
#include "Components/BoxComponent.h"
#include "Components/SplineComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
    // Both approaches are linear between the designer's waypoints. Expand the
    // footprint by the runner's half-width so a grazing route is not traversable.
    bool IntersectsPath(const USplineComponent& Path, const FWallPlan& Plan)
    {
        const FVector Margin = Plan.Extent() + FVector(120,120,0);
        const FBox Bounds(Plan.Center()-Margin, Plan.Center()+Margin);
        FVector A = Path.GetLocationAtSplinePoint(0, ESplineCoordinateSpace::Local);
        for (int32 I = 1; I < Path.GetNumberOfSplinePoints(); ++I)
        {
            const FVector B = Path.GetLocationAtSplinePoint(I, ESplineCoordinateSpace::Local);
            if (FMath::LineBoxIntersection(Bounds, A, B, B-A)) return true;
            A = B;
        }
        return false;
    }
}

void ARampEncounter::CreateWall()
{
    Wall = CreateDefaultSubobject<UBoxComponent>(TEXT("ValleyWall"));
    Wall->SetupAttachment(Route);
    Wall->InitBoxExtent(FWallPlan().Extent());
    Wall->SetCollisionProfileName(TEXT("BlockAllDynamic"));
    Wall->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
    Wall->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Wall->SetGenerateOverlapEvents(false);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> Box(TEXT("/Engine/BasicShapes/Cube"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Steel(TEXT("/Game/Blockout/MI_Slate"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Armor(TEXT("/Game/Blockout/MI_Chalk"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Stripe(TEXT("/Game/Blockout/MI_Amber"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Lamp(TEXT("/Game/Blockout/MI_Ice"));
    auto Plate = [&](FString Id, FVector Center, FVector Size, UMaterialInterface* Material)
    {
        auto* Mesh = CreateDefaultSubobject<UStaticMeshComponent>(*Id);
        Mesh->SetupAttachment(Wall);
        Mesh->SetStaticMesh(Box.Object);
        Mesh->SetMaterial(0, Material);
        Mesh->SetRelativeLocation(Center);
        Mesh->SetRelativeScale3D(Size/100.);
        Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Mesh->SetGenerateOverlapEvents(false);
        Mesh->SetCanEverAffectNavigation(false);
        Mesh->SetVisibility(false);
    };
    Plate(TEXT("WallBase"), {0,0,-106}, {700,100,48}, Steel.Object);
    Plate(TEXT("WallFrame"), {0,0,0}, {680,60,224}, Steel.Object);
    for (int32 I = 0; I < 5; ++I)
    {
        const double X = (I-2)*128.;
        const FString Id = FString::FromInt(I);
        Plate(TEXT("WallPanel")+Id, {X,0,10}, {118,82,179}, Armor.Object);
        Plate(TEXT("WallBand")+Id, {X,0,64}, {119,86,24}, Stripe.Object);
    }
    Plate(TEXT("WallCap"), {0,0,114}, {700,90,32}, Steel.Object);
    for (int32 Side : {-1,1})
    {
        const FString Id = FString::FromInt(Side);
        Plate(TEXT("WallPost")+Id, {Side*324.,0,0}, {52,100,260}, Steel.Object);
        Plate(TEXT("WallLamp")+Id, {Side*324.,0,110}, {44,98,40}, Lamp.Object);
    }
}

const USplineComponent& ARampEncounter::GetPath(bool bDetour) const
{
    return bDetour ? *Bypass : *Route;
}

float ARampEncounter::GetDetourSeconds() const
{
    return (Bypass->GetSplineLength()-Route->GetSplineLength()) / Speed;
}

bool ARampEncounter::FreeCell(const FWallPlan& Plan) const
{
    const FVector P = Plan.Center(), E = Plan.Extent();
    // The full footprint must fit on the flat valley floor, away from C and the spawn.
    if (Plan.Cell.Z != 0 || P.X-E.X < -1250 || P.X+E.X > 1850 ||
        P.Y-E.Y < -3450 || P.Y+E.Y > -1850 || (P.X-E.X < -750 && P.Y+E.Y > -1950)) return false;
    FCollisionQueryParams Query(SCENE_QUERY_STAT(ValleyWall), false);
    Query.AddIgnoredComponent(Wall.Get());
    const FTransform T = GetActorTransform();
    // Leave room for flush floor markings. Rock, other structures and the pilot block placement.
    return !GetWorld()->OverlapBlockingTestByChannel(T.TransformPosition(P+FVector(0,0,4)),
        T.GetRotation(), ECC_Pawn, FCollisionShape::MakeBox(E-FVector(0,0,4)), Query);
}

void ARampEncounter::RebuildGrid()
{
    Grid.Reset();
    for (int32 X = -12; X <= 18; ++X)
    {
        for (int32 Y = -34; Y <= -19; ++Y)
        {
            const FWallPlan Plan{FIntVector(X,Y,0), bAlong};
            if (FreeCell(Plan)) Grid.Add(GetActorTransform().TransformPosition(FVector(X*100,Y*100,8)));
        }
    }
}

void ARampEncounter::ToggleWallMode()
{
    if (Phase != ERampPhase::Ready) return;
    if (bWallMode) { CloseWallMode(); return; }
    OpenPlan();
    PlanHint.Reset();
    bWallMode = true;
    bAlong = BuiltWall.IsSet() && BuiltWall->bAlong;
    RebuildGrid();
    UpdatePreview();
}

void ARampEncounter::CloseWallMode()
{
    bWallMode = bValidCell = false;
    Preview.Reset();
    Grid.Reset();
}

void ARampEncounter::RotateWall()
{
    if (!bWallMode) return;
    bAlong = !bAlong;
    RebuildGrid();
    UpdatePreview();
}

void ARampEncounter::UpdatePreview()
{
    Preview.Reset();
    bValidCell = false;
    auto* PC = GetWorld()->GetFirstPlayerController();
    auto* Pilot = PC ? Cast<ANachtschichtPilot>(PC->GetPawn()) : nullptr;
    if (!Pilot || !Pilot->IsOverview()) { CloseWallMode(); return; }

    FVector Origin, Ray;
#if WITH_DEV_AUTOMATION_TESTS
    if (Pilot->TestAimPoint.IsSet())
    {
        Origin = Pilot->TestAimPoint.GetValue() + FVector(0,0,1000);
        Ray = FVector::DownVector;
    }
    else
#endif
    if (!PC->DeprojectMousePositionToWorld(Origin,Ray)) return;

    // Project onto the terrace, not the top of the old wall when replacing it.
    if (Ray.Z >= -UE_SMALL_NUMBER) return;
    const FVector Hit = Origin + Ray*((GetActorLocation().Z-Origin.Z)/Ray.Z);
    const FVector Local = GetActorTransform().InverseTransformPosition(Hit);
    if (Local.X < -1400 || Local.X > 2000 || Local.Y < -3600 || Local.Y > -1700) return;
    FWallPlan& Plan = Preview.Emplace();
    Plan.Cell = FIntVector(FMath::RoundToInt(Local.X/100.), FMath::RoundToInt(Local.Y/100.), 0);
    Plan.bAlong = bAlong;
    Plan.bDetour = IntersectsPath(*Route, Plan);
    bValidCell = FreeCell(Plan) && (!Plan.bDetour || !IntersectsPath(*Bypass, Plan));
}

void ARampEncounter::PlaceWall()
{
    if (!bWallMode || Phase != ERampPhase::Ready) return;
    UpdatePreview();
    if (!CanBuild()) return;
    BuiltWall = Preview;
    Wall->SetRelativeLocationAndRotation(BuiltWall->Center(), FRotator(0,bAlong ? 90 : 0,0));
    Wall->SetVisibility(true, true);
    Wall->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    CloseWallMode();
    RefreshPlan();
}

void ARampEncounter::RemoveWall()
{
    if (!bWallMode || Phase != ERampPhase::Ready) return;
    BuiltWall.Reset();
    Wall->SetVisibility(false, true);
    Wall->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    CloseWallMode();
    RefreshPlan();
}
