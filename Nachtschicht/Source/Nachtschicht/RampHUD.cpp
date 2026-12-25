#include "RampHUD.h"

#include "AlienRunner.h"
#include "Autocannon.h"
#include "NachtschichtPilot.h"
#include "RampEncounter.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"

void ARampHUD::BeginPlay()
{
    Super::BeginPlay();
    Encounter = Cast<ARampEncounter>(UGameplayStatics::GetActorOfClass(this, ARampEncounter::StaticClass()));
}

void ARampHUD::DrawHUD()
{
    Super::DrawHUD();
    const ARampEncounter* Trial = Encounter.Get();
    if (!Canvas || !Trial || !Trial->GetRunner()) return;

    const FLinearColor Panel(.008f, .016f, .028f, .91f);
    const FLinearColor Ice(.1f, .86f, .98f);
    const FLinearColor Amber(1.f, .51f, .07f);
    const FLinearColor Alarm(1.f, .16f, .09f);
    const FLinearColor Text(.91f, .95f, .99f);
    const float Scale = FMath::Clamp(FMath::Min(Canvas->SizeX / 1500.f, Canvas->SizeY / 900.f), .72f, 3.f);
    UFont* Font = GEngine->GetMediumFont();
    float Width, Height;
    GetTextSize(TEXT("KERN"), Width, Height, Font);
    const float FontScale = 17.f * Scale / FMath::Max(Height, 1.f);
    const ERampPhase Phase = Trial->GetPhase();
    const AAutocannon* Turret = Trial->GetTurret();
    FString Status;
    switch (Phase)
    {
    case ERampPhase::Ready:    Status = TEXT("LÄUFER   /   BEREIT"); break;
    case ERampPhase::Approach: Status = TEXT("LÄUFER IM ANMARSCH"); break;
    case ERampPhase::BiteGate: Status = TEXT("TOR UNTER ANGRIFF"); break;
    case ERampPhase::Breach:   Status = TEXT("TOR DURCHBROCHEN"); break;
    case ERampPhase::BiteCore: Status = TEXT("KERN UNTER ANGRIFF"); break;
    case ERampPhase::Defeat:   Status = TEXT("STATION VERLOREN"); break;
    case ERampPhase::Victory:  Status = TEXT("ANGRIFF ABGEWEHRT"); break;
    }
    const FLinearColor Accent = Phase == ERampPhase::Ready || Phase == ERampPhase::Victory ? Ice : Alarm;
    const float PanelHeight = Turret ? 170.f : 135.f;
    DrawRect(Panel, 22*Scale, 22*Scale, 305*Scale, PanelHeight*Scale);
    DrawRect(Accent, 22*Scale, 22*Scale, 3*Scale, PanelHeight*Scale);
    DrawText(Status, Accent, 39*Scale, 34*Scale, Font, FontScale);
    auto Bar = [&](const TCHAR* Name, int32 Health, int32 MaxHealth, float Y, FLinearColor Color)
    {
        DrawText(Name, Text, 39*Scale, Y*Scale, Font, FontScale);
        DrawRect(FLinearColor(.07f,.1f,.14f), 135*Scale, (Y+5)*Scale, 126*Scale, 8*Scale);
        DrawRect(Color, 135*Scale, (Y+5)*Scale, 126*Scale*Health/MaxHealth, 8*Scale);
        DrawText(FString::FromInt(Health), Text, 275*Scale, Y*Scale, Font, FontScale);
    };
    Bar(TEXT("TOR"), Trial->GetGate().Health, Trial->GetGate().MaxHealth, 65, Amber);
    Bar(TEXT("KERN"), Trial->GetCore().Health, Trial->GetCore().MaxHealth, 92, Ice);
    Bar(TEXT("LÄUFER"), Trial->GetRunner()->GetHealth(), Trial->GetRunner()->GetMaxHealth(), 119, Alarm);
    if (Turret)
    {
        FString Weapon;
        switch (Turret->GetStatus())
        {
        case EFireControl::Offline:    Weapon = TEXT("AUS"); break;
        case EFireControl::Standby:    Weapon = TEXT("BEREIT"); break;
        case EFireControl::OutOfRange: Weapon = TEXT("ZU WEIT"); break;
        case EFireControl::Obstructed: Weapon = TEXT("VERDECKT"); break;
        case EFireControl::Turning:    Weapon = TEXT("ZIELT"); break;
        case EFireControl::Firing:     Weapon = TEXT("FEUERT"); break;
        case EFireControl::Cooling:    Weapon = TEXT("LADEPAUSE"); break;
        }
        DrawRect(FLinearColor(.07f,.1f,.14f), 39*Scale, 147*Scale, 265*Scale, Scale);
        DrawText(TEXT("TURM B"), Text, 39*Scale, 158*Scale, Font, FontScale);
        DrawText(Weapon, Turret->GetStatus() == EFireControl::Obstructed ? Amber : Ice,
                 135*Scale, 158*Scale, Font, FontScale);
    }

    const auto* Pilot = Cast<ANachtschichtPilot>(PlayerOwner->GetPawn());
    const bool bTracking = Pilot && Pilot->IsTracking();
    FString Prompt = Phase == ERampPhase::Ready ? TEXT("[LEERTASTE]  Angriff starten") : TEXT("[R]  Zurücksetzen");
    if (Phase == ERampPhase::Ready && Turret)
    {
        Prompt += Turret->IsEnabled() ? TEXT("      [T]  Turm aus") : TEXT("      [T]  Turm an");
    }
    Prompt += bTracking ? TEXT("      [F]  Zum Piloten") : TEXT("      [F]  Läufer verfolgen");
    Prompt += Pilot && Pilot->IsOverview() ? TEXT("      [B]  Zum Piloten") : TEXT("      [B]  Überblick");
    GetTextSize(Prompt, Width, Height, Font, FontScale);
    const float Fit = FMath::Clamp((Canvas->SizeX - 48*Scale) / Width, .1f, 1.f);
    Width *= Fit;
    const float Left = (Canvas->SizeX - Width) * .5f;
    DrawRect(Panel, Left - 18*Scale, Canvas->SizeY - 65*Scale, Width + 36*Scale, 41*Scale);
    DrawText(Prompt, Text, Left, Canvas->SizeY - 53*Scale, Font, FontScale*Fit);

    // Keep an unobtrusive bearing on the runner even when the valley is off screen.
    if (!bTracking && Phase != ERampPhase::Defeat && Phase != ERampPhase::Victory)
    {
        const FVector Screen = Project(Trial->GetRunner()->GetAimPoint() + FVector(0, 0, 150));
        const float X = FMath::Clamp(float(Screen.X), 16*Scale, Canvas->SizeX - 16*Scale);
        const float Y = FMath::Clamp(float(Screen.Y) - 8*Scale, 20*Scale, Canvas->SizeY - 16*Scale);
        DrawLine(X - 7*Scale, Y - 5*Scale, X, Y, Alarm, 3*Scale);
        DrawLine(X + 7*Scale, Y - 5*Scale, X, Y, Alarm, 3*Scale);
    }
}
