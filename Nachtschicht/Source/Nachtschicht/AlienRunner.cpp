#include "AlienRunner.h"

#include "Components/SplineComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
    constexpr float ThoraxHeight = 96.f;

    // Both meshes are 100 cm long on their local Z axis.
    void FitLink(UStaticMeshComponent* Link, const FVector& Start, const FVector& End, float Thickness)
    {
        const FVector Axis = End - Start;
        Link->SetRelativeLocationAndRotation((Start + End) * 0.5, FRotationMatrix::MakeFromZ(Axis).Rotator());
        Link->SetRelativeScale3D(FVector(Thickness, Thickness, Axis.Size()) / 100.);
    }
}

AAlienRunner::AAlienRunner()
{
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Oval(TEXT("/Engine/BasicShapes/Sphere"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Spike(TEXT("/Engine/BasicShapes/Cone"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Shell(TEXT("/Game/Runner/MI_Chitin"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Muscle(TEXT("/Game/Runner/MI_Blood"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Ivory(TEXT("/Game/Runner/MI_Bone"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Ember(TEXT("/Game/Runner/M_Ember"));

    SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Ground")));
    Thorax = CreateDefaultSubobject<USceneComponent>(TEXT("Thorax"));
    Thorax->SetupAttachment(GetRootComponent());

    auto Part = [this](const FString& Name, USceneComponent* Parent, UMaterialInterface* Material,
                       FVector Location, FVector Size, FRotator Rotation = FRotator::ZeroRotator, bool bSpike = false)
    {
        auto* Mesh = CreateDefaultSubobject<UStaticMeshComponent>(*Name);
        Mesh->SetupAttachment(Parent);
        Mesh->SetStaticMesh(bSpike ? Spike.Object : Oval.Object);
        Mesh->SetMaterial(0, Material);
        Mesh->SetRelativeLocationAndRotation(Location, Rotation);
        Mesh->SetRelativeScale3D(Size / 100.);
        Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Mesh->SetGenerateOverlapEvents(false);
        Mesh->SetCanEverAffectNavigation(false);
        return Mesh;
    };

    Part(TEXT("Abdomen"), Thorax, Muscle.Object, {-63, 0, 7}, {182, 113, 104}, {-12, 0, 0});
    Part(TEXT("Neck"), Thorax, Shell.Object, {46, 0, 0}, {155, 125, 94});
    Part(TEXT("Skull"), Thorax, Shell.Object, {112, 0, -6}, {107, 100, 79}, {-15, 0, 0});
    Part(TEXT("Crest"), Thorax, Muscle.Object, {101, 0, 21}, {98, 56, 38}, {-22, 0, 0});
    for (int32 I = 0; I < 4; ++I)
    {
        const FString Id = FString::FromInt(I);
        Part(TEXT("Carapace") + Id, Thorax, Shell.Object, {46 - I * 52, 0, 30 + I * 5},
            {86, 132 - I * 12, 58}, {-22, 0, 0});
        Part(TEXT("Spur") + Id, Thorax, Muscle.Object, {17 - I * 52, 0, 64 + I * 4},
            {28, 25, 82 - I * 7}, {54, 0, 0}, true);
    }
    for (int32 Side = 0; Side < 2; ++Side)
    {
        const int32 S = Side == 0 ? -1 : 1;
        const FString Id = Side == 0 ? TEXT("Left") : TEXT("Right");
        Part(Id + TEXT("Eye"), Thorax, Ember.Object, {137, S * 36, 10}, {35, 18, 19}, {-21, 0, 0});
        Part(Id + TEXT("Gill"), Thorax, Ember.Object, {-32, S * 54, 20}, {110, 13, 16}, {-7, 0, 0});
        Jaws[Side] = CreateDefaultSubobject<USceneComponent>(*(Id + TEXT("Jaw")));
        Jaws[Side]->SetupAttachment(Thorax);
        Jaws[Side]->SetRelativeLocation({118, S * 37, -22});
        Part(Id + TEXT("Pincer"), Jaws[Side], Muscle.Object, {37, S * 16, -2}, {100, 31, 34}, {0, S * 21, 0});
        Part(Id + TEXT("Fang"), Jaws[Side], Ivory.Object, {90, S * 10, 4}, {31, 31, 73}, {-77, -S * 36, 0}, true);
    }
    for (int32 I = 0; I < 6; ++I)
    {
        const FString Id = FString::FromInt(I);
        Femurs[I] = Part(TEXT("Femur") + Id, GetRootComponent(), Muscle.Object, {}, {1, 1, 1});
        Talons[I] = Part(TEXT("Talon") + Id, GetRootComponent(), Shell.Object, {}, {1, 1, 1}, {}, true);
    }
}

AAlienBreaker::AAlienBreaker()
{
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Oval(TEXT("/Engine/BasicShapes/Sphere"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Horn(TEXT("/Engine/BasicShapes/Cone"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Shell(TEXT("/Game/Runner/MI_Chitin"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Bone(TEXT("/Game/Runner/MI_Bone"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Ember(TEXT("/Game/Runner/M_Ember"));
    auto Plate = [this](const FString& Id, FVector Center, FVector Size, FRotator Rotation,
                        UMaterialInterface* Material, bool bHorn = false)
    {
        auto* Mesh = CreateDefaultSubobject<UStaticMeshComponent>(*Id);
        Mesh->SetupAttachment(Thorax);
        Mesh->SetStaticMesh(bHorn ? Horn.Object : Oval.Object);
        Mesh->SetMaterial(0,Material);
        Mesh->SetRelativeLocationAndRotation(Center,Rotation);
        Mesh->SetRelativeScale3D(Size/100.);
        Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Mesh->SetGenerateOverlapEvents(false);
        Mesh->SetCanEverAffectNavigation(false);
    };
    Plate(TEXT("BatteringRam"),{112,0,20},{158,195,120},{-26,0,0},Bone.Object);
    Plate(TEXT("Brow"),{140,0,54},{102,150,56},{-26,0,0},Shell.Object);
    for (int32 Side : {-1,1})
    {
        const FString Id = FString::FromInt(Side);
        Plate(TEXT("Tusk")+Id,{160,Side*76.,-13},{52,52,136},{-76,Side*16,0},Bone.Object,true);
        Plate(TEXT("Slit")+Id,{162,Side*64.,24},{71,24,18},{-22,Side*14,0},Ember.Object);
        for (int32 I=0; I<3; ++I)
        {
            const FString Rib = Id+TEXT("_")+FString::FromInt(I);
            Plate(TEXT("Shield")+Rib,{35-61*I,Side*68.,59-I*5},{134,133-I*14,106},
                {-32,-Side*24,Side*28},Shell.Object);
            Plate(TEXT("Ridge")+Rib,{16-61*I,Side*110.,108-I*5},{65,74,164-I*18},
                {58,-Side*54,0},Bone.Object,true);
            Plate(TEXT("Vein")+Rib,{46-61*I,Side*86.,105-I*5},{21,68,22},
                {-22,-Side*24,Side*28},Ember.Object);
        }
    }
}

static FTransform RunnerContact(const USplineComponent& Route, float Distance)
{
    const auto World = ESplineCoordinateSpace::World;
    const FVector Position = Route.GetLocationAtDistanceAlongSpline(Distance, World);
    // Look across corners to ease onto the incline without snapping the body.
    const FVector Heading = Route.GetLocationAtDistanceAlongSpline(Distance + 100, World)
                          - Route.GetLocationAtDistanceAlongSpline(Distance - 100, World);
    return FTransform(Heading.Rotation(), Position);
}

FVector AAlienRunner::AimAlongRoute(const USplineComponent& Route, float Distance)
{
    return RunnerContact(Route, Distance).TransformPosition(FVector(0, 0, ThoraxHeight));
}

FVector AAlienRunner::GetAimPoint() const
{
    // Breathing, footsteps and flinching must not toggle cover at a ridge.
    return GetActorLocation() + GetActorUpVector() * ThoraxHeight;
}

void AAlienRunner::Restore(int32 NewMaxHealth)
{
    MaxHealth = NewMaxHealth;
    Health = MaxHealth;
    HitTime = -1.f;
}

void AAlienRunner::ResumeHealth(int32 SavedHealth, float DeadTime)
{
    Health = SavedHealth;
    HitTime = IsAlive() ? -1.f : GetWorld()->GetTimeSeconds()-DeadTime;
}

void AAlienRunner::ApplyHit(int32 Damage)
{
    if (!IsAlive() || Damage <= 0) return;
    Health = FMath::Max(0, Health - Damage);
    HitTime = GetWorld()->GetTimeSeconds();
}

void AAlienRunner::Pose(const USplineComponent& Route, float Distance, float Time, float BitePhase, float Recoil, float WalkBlend, float Lateral)
{
    const FTransform Contact = RunnerContact(Route, Distance);
    SetActorLocationAndRotation(Contact.TransformPosition({0,Lateral,0}), Contact.GetRotation());

    const float SinceHit = GetWorld()->GetTimeSeconds() - HitTime;
    const float Collapse = IsAlive() ? 0.f : FMath::SmoothStep(0.f, .42f, SinceHit);
    const float Flinch = FMath::Max(0.f, 1.f - SinceHit * 8.f);
    const bool bHeavy = IsBreaker();
    const float Stride = Distance / (bHeavy ? 265.f : 215.f);
    // Lower the shield, brace, then thrust just before impact.
    const float Windup = bHeavy ? FMath::SmoothStep(0.f,.67f,BitePhase)*(1.f-FMath::SmoothStep(.78f,1.f,BitePhase))
                                : FMath::Sin(UE_PI * BitePhase);
    const float Heave = 4.f * FMath::Sin(Time * 5.f) + WalkBlend * 5.f * FMath::Sin(4.f * UE_PI * Stride);
    const FVector Center((bHeavy ? 46.f : 34.f) * Recoil - (bHeavy ? 55.f : 27.f) * Windup - 12.f * Flinch, 0,
                         ThoraxHeight + (Heave + (bHeavy ? -16.f : 18.f) * Windup) * (1.f - Collapse) - 48.f * Collapse);
    Thorax->SetRelativeLocationAndRotation(Center, FRotator(bHeavy ? 12.f*Recoil-13.f*Windup : 10.f*Windup-5.f*Recoil,
                                                          0, 12.f * Flinch + 68.f * Collapse));
    const float Opening = 2.f + 29.f * Windup;
    Jaws[0]->SetRelativeRotation(FRotator(0, -Opening, 0));
    Jaws[1]->SetRelativeRotation(FRotator(0, Opening, 0));

    // Opposite front/rear legs alternate with the middle leg in two tripods.
    for (int32 I = 0; I < 6; ++I)
    {
        const float Side = I < 3 ? -1.f : 1.f;
        const float Row = 1.f - (I % 3);
        const float Phase = FMath::Frac(Stride + (I % 2) * 0.5f);
        const float Swing = FMath::Max(0.f, 2.f * Phase - 1.f);
        const float Sweep = WalkBlend * (Phase < .5f ? 1.f - 4.f * Phase : -FMath::Cos(UE_PI * Swing));
        const float Lift = WalkBlend * 42.f * FMath::Square(FMath::Sin(UE_PI * Swing));
        const FVector Base = Center + FVector(67 * Row, 38 * Side, -9);
        const FVector Knee(112 * Row + 26 * Sweep, (109 + 35 * Collapse) * Side,
                           142 - 122 * Collapse + Lift * .42f + Heave * (1.f - Collapse));
        const FVector Foot(149 * Row + 54 * Sweep, (188 - 38 * FMath::Abs(Row) - 84 * Collapse) * Side, Lift + 46 * Collapse);
        FitLink(Femurs[I], Base, Knee, bHeavy ? 52 : 33);
        FitLink(Talons[I], Knee, Foot, bHeavy ? 48 : 31);
    }
}
