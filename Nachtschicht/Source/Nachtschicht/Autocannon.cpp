#include "Autocannon.h"
#include "RampCheckpoint.h"
#include "StandardAmmo.h"

#include "AlienRunner.h"
#include "Components/CapsuleComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInterface.h"
#include "Sound/SoundWave.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
    constexpr float BarrelLength = 275.f;
    constexpr float EffectDuration = .12f;
}

AAutocannon::AAutocannon()
{
    auto* Base = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Foundation"));
    Base->InitCapsuleSize(148.f, 210.f);
    Base->SetCollisionProfileName(TEXT("BlockAllDynamic"));
    Base->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
    SetRootComponent(Base);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> Box(TEXT("/Engine/BasicShapes/Cube"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Drum(TEXT("/Engine/BasicShapes/Cylinder"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Dark(TEXT("/Game/Blockout/MI_Basalt"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Steel(TEXT("/Game/Blockout/MI_Deck"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Armor(TEXT("/Game/Blockout/MI_Chalk"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Stripe(TEXT("/Game/Blockout/MI_Amber"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Lens(TEXT("/Game/Blockout/MI_Ice"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Ember(TEXT("/Game/Runner/M_Ember"));
    static ConstructorHelpers::FObjectFinder<USoundWave> Shot(TEXT("/Game/Turret/S_Autocannon"));
    Report = Shot.Object;

    auto Part = [this](const FString& Id, USceneComponent* Parent, FVector Center, FVector Size,
                       UMaterialInterface* Material, bool bRound = false, FRotator Rotation = FRotator::ZeroRotator)
    {
        auto* Mesh = CreateDefaultSubobject<UStaticMeshComponent>(*Id);
        Mesh->SetupAttachment(Parent);
        Mesh->SetStaticMesh(bRound ? Drum.Object : Box.Object);
        Mesh->SetMaterial(0, Material);
        Mesh->SetRelativeLocationAndRotation(Center, Rotation);
        Mesh->SetRelativeScale3D(Size / 100.);
        Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Mesh->SetGenerateOverlapEvents(false);
        Mesh->SetCanEverAffectNavigation(false);
        return Mesh;
    };

    Part(TEXT("Plinth"), Base, {0,0,-184}, {382,382,52}, Dark.Object, true);
    Part(TEXT("FootRing"), Base, {0,0,-148}, {328,328,20}, Stripe.Object, true);
    Part(TEXT("Magazine"), Base, {0,0,-45}, {246,246,190}, Steel.Object, true);
    for (int32 I = 0; I < 6; ++I)
    {
        const FRotator R(0, I * 60, 0);
        Part(FString::Printf(TEXT("Buttress%d"), I), Base, R.RotateVector({134,0,-62}),
            {56,68,192}, Dark.Object, false, R);
    }
    Part(TEXT("Bearing"), Base, {0,0,66}, {312,312,54}, Dark.Object, true);
    Part(TEXT("Collar"), Base, {0,0,100}, {288,288,18}, Stripe.Object, true);
    Turntable = CreateDefaultSubobject<USceneComponent>(TEXT("Turntable"));
    Turntable->SetupAttachment(Base);
    Turntable->SetRelativeLocation({0,0,210});
    Elevation = CreateDefaultSubobject<USceneComponent>(TEXT("Trunnion"));
    Elevation->SetupAttachment(Turntable);
    Slide = CreateDefaultSubobject<USceneComponent>(TEXT("Recoil"));
    Slide->SetupAttachment(Elevation);
    Part(TEXT("TurretDeck"), Turntable, {0,0,-84}, {276,276,40}, Steel.Object, true);
    for (int32 S : {-1, 1})
    {
        const FString Id = S < 0 ? TEXT("Left") : TEXT("Right");
        Part(Id + TEXT("Pod"), Turntable, {-20,S*94,-2}, {189,63,148}, Dark.Object);
        Part(Id + TEXT("Plate"), Turntable, {-10,S*103,38}, {188,65,84}, Armor.Object, false, {-9,0,0});
        Part(Id + TEXT("Band"), Turntable, {20,S*103,34}, {24,68,88}, Stripe.Object, false, {-9,0,0});
        Part(Id + TEXT("Pivot"), Turntable, {0,S*132,0}, {88,88,22}, Steel.Object, true, {0,0,90});
    }
    Part(TEXT("Breech"), Elevation, {-43,0,0}, {186,98,94}, Dark.Object);
    Part(TEXT("Jacket"), Slide, {89,0,0}, {172,68,68}, Steel.Object);
    Part(TEXT("Barrel"), Slide, {204,0,0}, {36,36,141}, Dark.Object, true, {90,0,0});
    Part(TEXT("Brake"), Slide, {251,0,0}, {59,59,48}, Steel.Object, true, {90,0,0});
    Part(TEXT("BrakeBand"), Slide, {235,0,0}, {61,61,11}, Stripe.Object, true, {90,0,0});
    Part(TEXT("Bore"), Slide, {275,0,0}, {38,38,2}, Dark.Object, true, {90,0,0});
    Part(TEXT("Optics"), Turntable, {-70,99,102}, {78,68,49}, Dark.Object);
    Lamp = Part(TEXT("Sensor"), Turntable, {-30,99,102}, {8,55,30}, Lens.Object);

    Tracer = Part(TEXT("Tracer"), Base, {}, {1,1,1}, Ember.Object);
    Flash = Part(TEXT("Flash"), Base, {}, {1,1,1}, Ember.Object, true);
    Tracer->SetCastShadow(false);
    Flash->SetCastShadow(false);
    MuzzleLight = CreateDefaultSubobject<UPointLightComponent>(TEXT("MuzzleLight"));
    HitLight = CreateDefaultSubobject<UPointLightComponent>(TEXT("HitLight"));
    for (auto* Light : {MuzzleLight.Get(), HitLight.Get()})
    {
        Light->SetupAttachment(Base);
        Light->SetLightColor(FLinearColor(1.f,.32f,.06f));
        Light->SetCastShadows(false);
        Light->SetAttenuationRadius(600.f);
        Light->SetIntensity(0.f);
    }
    Tracer->SetVisibility(false);
    Flash->SetVisibility(false);
}

void AAutocannon::ResetWeapon()
{
    Turntable->SetRelativeRotation(FRotator::ZeroRotator);
    Elevation->SetRelativeRotation(FRotator::ZeroRotator);
    ShotsFired = BurstCount = 0;
    Cooldown = 0.f;
    ShotAge = EffectDuration;
    UpdateEffects(0.f);
    Lamp->SetVisibility(bEnabled);
    Status = bEnabled ? EFireControl::Standby : EFireControl::Offline;
}

void AAutocannon::CaptureGun(FGunCheckpoint& State) const
{
    State = {Turntable->GetRelativeRotation(),Elevation->GetRelativeRotation(),ShotsFired,BurstCount,Cooldown};
}

void AAutocannon::RestoreGun(const FGunCheckpoint& State)
{
    Turntable->SetRelativeRotation(State.Yaw);
    Elevation->SetRelativeRotation(State.Pitch);
    ShotsFired = State.Shots;
    BurstCount = State.Burst;
    Cooldown = State.Cooldown;
}

void AAutocannon::SetEnabled(bool bNewEnabled)
{
    bEnabled = bNewEnabled;
    ResetWeapon();
}

FVector AAutocannon::GetMuzzleLocation() const
{
    return Elevation->GetComponentLocation() + Elevation->GetForwardVector() * BarrelLength;
}

EFireControl AAutocannon::CheckShot(const FVector& AimPoint) const
{
    // Use the aligned barrel for this query so a future build preview can use it too.
    const FVector Pivot = Elevation->GetComponentLocation();
    const FVector Muzzle = Pivot + (AimPoint - Pivot).GetSafeNormal() * BarrelLength;
    if (FVector::DistSquared(Muzzle, AimPoint) > FMath::Square(Range)) return EFireControl::OutOfRange;

    FCollisionQueryParams Query(SCENE_QUERY_STAT(AutocannonSight), false, this);
    Query.AddIgnoredActor(UGameplayStatics::GetPlayerPawn(this, 0));
    if (GetWorld()->LineTraceTestByChannel(Muzzle, AimPoint, ECC_Visibility, Query) ||
        GetWorld()->LineTraceTestByChannel(Pivot, Muzzle, ECC_Visibility, Query))
    {
        return EFireControl::Obstructed;
    }
    return EFireControl::Firing;
}

void AAutocannon::UpdateWeapon(float DeltaSeconds, AAlienRunner* Target, FTurretMagazine& Magazine)
{
    if (ShotAge < EffectDuration) UpdateEffects(DeltaSeconds);
    Cooldown = FMath::Max(0.f, Cooldown) - DeltaSeconds;
    if (bEnabled && !Magazine.Rounds)
    {
        Status = EFireControl::Empty;
        return;
    }
    if (!bEnabled || !Target)
    {
        Status = bEnabled ? EFireControl::Standby : EFireControl::Offline;
        return;
    }

    const FVector Aim = Target->GetAimPoint();
    Status = CheckShot(Aim);
    if (Status != EFireControl::Firing)
    {
        BurstCount = 0;
        Cooldown = FMath::Max(0.f, Cooldown);
        return;
    }

    const FRotator Desired = (Aim - Elevation->GetComponentLocation()).Rotation();
    const FRotator Current = Elevation->GetComponentRotation();
    const FRotator Next = FMath::RInterpConstantTo(Current, Desired, DeltaSeconds, DegreesPerSecond);
    Turntable->SetWorldRotation(FRotator(0, Next.Yaw, 0));
    Elevation->SetRelativeRotation(FRotator(Next.Pitch, 0, 0));
    if (!Next.Equals(Desired, .01f))
    {
        Status = EFireControl::Turning;
        Cooldown = FMath::Max(0.f, Cooldown);
        return;
    }
    if (Cooldown <= 0.f && Magazine.Spend())
    {
        Fire(*Target);
        ++ShotsFired;
        ++BurstCount;
        if (BurstCount == BurstSize)
        {
            BurstCount = 0;
            Cooldown += BurstPause;
        }
        else
        {
            Cooldown += ShotInterval;
        }
    }
    if (BurstCount == 0 && ShotAge >= EffectDuration) Status = EFireControl::Cooling;
}

void AAutocannon::Fire(AAlienRunner& Target)
{
    const FVector Muzzle = GetMuzzleLocation();
    const FVector Hit = Target.GetAimPoint();
    const FVector Beam = Hit - Muzzle;
    Tracer->SetWorldLocationAndRotation((Hit + Muzzle) * .5, Beam.Rotation());
    Tracer->SetWorldScale3D(FVector(Beam.Size(), 7, 7) / 100.);
    Flash->SetWorldLocationAndRotation(Muzzle + Beam.GetSafeNormal() * 48, FRotationMatrix::MakeFromZ(Beam).Rotator());
    MuzzleLight->SetWorldLocation(Muzzle);
    HitLight->SetWorldLocation(Hit);
    ShotAge = 0.f;
    UpdateEffects(0.f);
    UGameplayStatics::PlaySoundAtLocation(this, Report, Muzzle, .45f, 1.f + .035f * (BurstCount - 1));
    Target.ApplyHit(Damage);
}

void AAutocannon::UpdateEffects(float DeltaSeconds)
{
    ShotAge = FMath::Min(EffectDuration, ShotAge + DeltaSeconds);
    const float Kick = 1.f - ShotAge / EffectDuration;
    Slide->SetRelativeLocation(FVector(-26.f * Kick, 0, 0));
    Tracer->SetVisibility(ShotAge < .065f);
    Flash->SetVisibility(ShotAge < .075f);
    Flash->SetWorldScale3D(FVector(.86, .86, 1.7) * Kick);
    MuzzleLight->SetIntensity(140000.f * Kick * Kick);
    HitLight->SetIntensity(86000.f * Kick * Kick);
}
