#include "ValleyWall.h"

#include "RampEncounter.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"

AValleyWall::AValleyWall()
{
    auto* Wall = CreateDefaultSubobject<UBoxComponent>(TEXT("ValleyWall"));
    SetRootComponent(Wall);
    Wall->InitBoxExtent(FWallPlan().Extent());
    Wall->SetCollisionProfileName(TEXT("BlockAllDynamic"));
    Wall->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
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
