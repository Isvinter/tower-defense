#include "NachtschichtPilot.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
    constexpr float LegSegment = 80.f;
    constexpr float HipHeight = 163.f;
    constexpr float AnkleHeight = 24.f;
    constexpr float StepLength = 140.f;
}

void ANachtschichtPilot::BuildExosuit()
{
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Box(TEXT("/Engine/BasicShapes/Cube"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Drum(TEXT("/Engine/BasicShapes/Cylinder"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Frame(TEXT("/Game/Blockout/MI_Basalt"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Steel(TEXT("/Game/Blockout/MI_Slate"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Armor(TEXT("/Game/Blockout/MI_Amber"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Mark(TEXT("/Game/Blockout/MI_Chalk"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Glass(TEXT("/Game/Blockout/MI_Ice"));

    // Only the capsule interacts with the world. The unscaled joints carry the armor.
    auto Joint = [this](const FString& Name, USceneComponent* Parent, FVector Location)
    {
        auto* Pivot = CreateDefaultSubobject<USceneComponent>(*Name);
        Pivot->SetupAttachment(Parent);
        Pivot->SetRelativeLocation(Location);
        return Pivot;
    };
    auto Part = [this](const FString& Name, USceneComponent* Parent, FVector Location, FVector Size,
                       UMaterialInterface* Material, FRotator Rotation = FRotator::ZeroRotator, bool bRound = false)
    {
        auto* Plate = CreateDefaultSubobject<UStaticMeshComponent>(*Name);
        Plate->SetupAttachment(Parent);
        Plate->SetStaticMesh(bRound ? Drum.Object : Box.Object);
        Plate->SetMaterial(0, Material);
        Plate->SetRelativeLocationAndRotation(Location, Rotation);
        Plate->SetRelativeScale3D(Size / 100.0);
        Plate->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Plate->SetGenerateOverlapEvents(false);
        Plate->SetCanEverAffectNavigation(false);
    };

    // Local +X is forward. The cockpit sits between the two shoulder drives.
    Torso = Joint(TEXT("Cabin"), GetRootComponent(), {0, 0, 0});
    Part(TEXT("Pelvis"), Torso, {0, 0, -6}, {76, 122, 48}, Frame.Object);
    Part(TEXT("PowerJoint"), Torso, {0, 0, 26}, {78, 78, 34}, Steel.Object, {}, true);
    Part(TEXT("Chassis"), Torso, {0, 0, 88}, {99, 132, 108}, Frame.Object);
    Part(TEXT("PilotCell"), Torso, {25, 0, 95}, {98, 102, 120}, Armor.Object, {12, 0, 0});
    Part(TEXT("CanopySeal"), Torso, {64, 0, 108}, {37, 93, 82}, Frame.Object, {21, 0, 0});
    Part(TEXT("Canopy"), Torso, {77, 0, 114}, {17, 74, 56}, Glass.Object, {21, 0, 0});
    Part(TEXT("Brow"), Torso, {37, 0, 153}, {81, 114, 22}, Armor.Object, {9, 0, 0});
    Part(TEXT("RoofStripe"), Torso, {35, 0, 165}, {67, 19, 4}, Mark.Object, {9, 0, 0});
    Part(TEXT("Battery"), Torso, {-58, 0, 72}, {42, 114, 111}, Steel.Object);
    Part(TEXT("HeatSink"), Torso, {-57, 0, 121}, {52, 74, 37}, Frame.Object);
    for (int32 Index = 0; Index < 3; ++Index)
    {
        Part(FString::Printf(TEXT("CoolingSlot%d"), Index), Torso, {-81, 0, 83 + 17 * Index},
             {6, 70, 7}, Glass.Object);
    }

    for (int32 Side = 0; Side < 2; ++Side)
    {
        const FString Id = Side == 0 ? TEXT("Left") : TEXT("Right");
        const int32 Sign = Side == 0 ? -1 : 1;
        Hips[Side] = Joint(Id + TEXT("Hip"), GetRootComponent(), {0, Sign * 43, HipHeight - 175});
        Knees[Side] = Joint(Id + TEXT("Knee"), Hips[Side], {0, 0, -LegSegment});
        Ankles[Side] = Joint(Id + TEXT("Ankle"), Knees[Side], {0, 0, -LegSegment});
        Part(Id + TEXT("Thigh"), Hips[Side], {0, 0, -39}, {45, 50, 80}, Steel.Object);
        Part(Id + TEXT("HipGuard"), Hips[Side], {3, Sign * 26, -28}, {55, 17, 61}, Armor.Object);
        Part(Id + TEXT("KneeHub"), Knees[Side], {0, 0, 0}, {45, 45, 65}, Frame.Object, {0, 0, 90}, true);
        Part(Id + TEXT("Shin"), Knees[Side], {0, 0, -43}, {39, 43, 74}, Frame.Object);
        Part(Id + TEXT("ShinGuard"), Knees[Side], {19, 0, -30}, {23, 55, 62}, Armor.Object);
        Part(Id + TEXT("Piston"), Knees[Side], {-11, Sign * 23, -42}, {11, 11, 62}, Mark.Object, {}, true);
        Part(Id + TEXT("Sole"), Ankles[Side], {10, 0, -16}, {92, 63, 16}, Frame.Object);
        Part(Id + TEXT("Boot"), Ankles[Side], {13, 0, 0}, {75, 58, 25}, Steel.Object, {-8, 0, 0});
        Part(Id + TEXT("Toe"), Ankles[Side], {43, 0, -2}, {29, 61, 20}, Armor.Object, {-8, 0, 0});

        Shoulders[Side] = Joint(Id + TEXT("Shoulder"), Torso, {0, Sign * 96, 101});
        auto* Arm = Shoulders[Side].Get();
        Part(Id + TEXT("Drive"), Arm, {0, 0, 0}, {77, 77, 66}, Frame.Object, {0, 0, 90}, true);
        Part(Id + TEXT("Pauldron"), Arm, {0, Sign * 4, 25}, {112, 62, 57}, Armor.Object, {0, 0, Sign * 9});
        Part(Id + TEXT("Band"), Arm, {-16, Sign * 4, 26}, {17, 64, 59}, Mark.Object, {0, 0, Sign * 9});
        Part(Id + TEXT("UpperArm"), Arm, {-8, 0, -48}, {47, 42, 84}, Steel.Object, { -12, 0, 0});
    }

    // A three-jaw utility claw and a visually distinct, inert cannon prototype.
    Part(TEXT("Forearm"), Shoulders[0], {9, 0, -103}, {61, 53, 56}, Armor.Object, {28, 0, 0});
    Part(TEXT("Wrist"), Shoulders[0], {38, 0, -122}, {41, 46, 34}, Frame.Object);
    for (int32 Finger = -1; Finger <= 1; ++Finger)
    {
        Part(FString::Printf(TEXT("Claw%d"), Finger + 1), Shoulders[0],
             {61, Finger * 16, -131 + 9 * FMath::Abs(Finger)}, {36, 12, 16}, Mark.Object, {-25, Finger * 12, 0});
    }
    Part(TEXT("Receiver"), Shoulders[1], {27, 0, -82}, {117, 61, 62}, Frame.Object);
    Part(TEXT("Shroud"), Shoulders[1], {36, 0, -68}, {79, 64, 46}, Armor.Object);
    Part(TEXT("Barrel"), Shoulders[1], {115, 0, -82}, {32, 32, 111}, Steel.Object, {90, 0, 0}, true);
    Part(TEXT("Muzzle"), Shoulders[1], {166, 0, -82}, {45, 45, 34}, Frame.Object, {90, 0, 0}, true);
    Part(TEXT("MuzzleBand"), Shoulders[1], {158, 0, -82}, {46, 46, 9}, Mark.Object, {90, 0, 0}, true);
    AnimateExosuit(0.f);
}

void ANachtschichtPilot::AnimateExosuit(float DeltaSeconds)
{
    const float Speed = GetVelocity().Size2D();
    const float GroundSpeed = GetCharacterMovement()->IsMovingOnGround() ? Speed : 0.f;
    WalkBlend = FMath::FInterpTo(WalkBlend, FMath::Min(GroundSpeed / 150.f, 1.f), DeltaSeconds, 14.f);
    StridePhase = FMath::Fmod(StridePhase + GroundSpeed * DeltaSeconds / (2.f * StepLength), 1.f);

    const float Bob = -4.f * WalkBlend * FMath::Cos(4.f * UE_PI * StridePhase);
    Torso->SetRelativeLocationAndRotation({0, 0, Bob}, {-4.f * WalkBlend, 0, 0});
    for (int32 Side = 0; Side < 2; ++Side)
    {
        // Plant the foot for half a cycle, then swing it forward with toe clearance.
        const float Phase = FMath::Frac(StridePhase + 0.5f * Side);
        const float Swing = FMath::Max(0.f, 2.f * Phase - 1.f);
        const float Along = Phase < 0.5f ? 1.f - 4.f * Phase : -FMath::Cos(UE_PI * Swing);
        const float Reach = WalkBlend * Along * StepLength * 0.5f;
        const float Lift = WalkBlend * 35.f * FMath::Square(FMath::Sin(UE_PI * Swing));
        const float Drop = HipHeight - AnkleHeight - Lift;

        // Two equal links form an isosceles triangle between hip and ankle.
        const float Extension = FMath::Sqrt(Reach * Reach + Drop * Drop) / (2.f * LegSegment);
        const float Bend = FMath::RadiansToDegrees(FMath::Acos(FMath::Clamp(Extension, 0.f, 1.f)));
        const float Aim = FMath::RadiansToDegrees(FMath::Atan2(Reach, Drop));
        Hips[Side]->SetRelativeRotation(FRotator(Aim + Bend, 0, 0));
        Knees[Side]->SetRelativeRotation(FRotator(-2.f * Bend, 0, 0));
        Ankles[Side]->SetRelativeRotation(FRotator(Bend - Aim, 0, 0));
        Shoulders[Side]->SetRelativeRotation(FRotator(-Along * WalkBlend * (Side == 0 ? 17.f : 6.f), 0, 0));
    }
}
