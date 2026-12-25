#include "RampHUD.h"

#include "AlienRunner.h"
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
    FString Status;
    switch (Phase)
    {
    case ERampPhase::Ready:    Status = TEXT("LÄUFER   /   BEREIT"); break;
    case ERampPhase::Approach: Status = TEXT("LÄUFER IM ANMARSCH"); break;
    case ERampPhase::BiteGate: Status = TEXT("TOR UNTER ANGRIFF"); break;
    case ERampPhase::Breach:   Status = TEXT("TOR DURCHBROCHEN"); break;
    case ERampPhase::BiteCore: Status = TEXT("KERN UNTER ANGRIFF"); break;
    case ERampPhase::Defeat:   Status = TEXT("STATION VERLOREN"); break;
    }
    const FLinearColor Accent = Phase == ERampPhase::Ready ? Ice : Alarm;
    DrawRect(Panel, 22*Scale, 22*Scale, 282*Scale, 105*Scale);
    DrawRect(Accent, 22*Scale, 22*Scale, 3*Scale, 105*Scale);
    DrawText(Status, Accent, 39*Scale, 34*Scale, Font, FontScale);
    auto Bar = [&](const TCHAR* Name, const FRampTarget& Target, float Y, FLinearColor Color)
    {
        DrawText(Name, Text, 39*Scale, Y*Scale, Font, FontScale);
        DrawRect(FLinearColor(.07f,.1f,.14f), 105*Scale, (Y+5)*Scale, 126*Scale, 8*Scale);
        DrawRect(Color, 105*Scale, (Y+5)*Scale, 126*Scale*Target.Health/Target.MaxHealth, 8*Scale);
        DrawText(FString::FromInt(Target.Health), Text, 248*Scale, Y*Scale, Font, FontScale);
    };
    Bar(TEXT("TOR"), Trial->GetGate(), 65, Amber);
    Bar(TEXT("KERN"), Trial->GetCore(), 92, Ice);

    const auto* Pilot = Cast<ANachtschichtPilot>(PlayerOwner->GetPawn());
    const bool bTracking = Pilot && Pilot->IsTracking();
    FString Prompt = Phase == ERampPhase::Ready ? TEXT("[LEERTASTE]  Angriff starten") : TEXT("[R]  Zurücksetzen");
    Prompt += bTracking ? TEXT("      [F]  Zum Piloten") : TEXT("      [F]  Läufer verfolgen");
    GetTextSize(Prompt, Width, Height, Font, FontScale);
    const float Left = (Canvas->SizeX - Width) * .5f;
    DrawRect(Panel, Left - 18*Scale, Canvas->SizeY - 65*Scale, Width + 36*Scale, 41*Scale);
    DrawText(Prompt, Text, Left, Canvas->SizeY - 53*Scale, Font, FontScale);

    // Keep an unobtrusive bearing on the runner even when the valley is off screen.
    if (!bTracking && Phase != ERampPhase::Defeat)
    {
        const FVector Screen = Project(Trial->GetRunner()->GetAimPoint() + FVector(0, 0, 150));
        const float X = FMath::Clamp(float(Screen.X), 16*Scale, Canvas->SizeX - 16*Scale);
        const float Y = FMath::Clamp(float(Screen.Y) - 8*Scale, 20*Scale, Canvas->SizeY - 16*Scale);
        DrawLine(X - 7*Scale, Y - 5*Scale, X, Y, Alarm, 3*Scale);
        DrawLine(X + 7*Scale, Y - 5*Scale, X, Y, Alarm, 3*Scale);
    }
}
