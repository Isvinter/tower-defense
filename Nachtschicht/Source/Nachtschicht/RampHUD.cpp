#include "RampHUD.h"

#include "AlienRunner.h"
#include "Autocannon.h"
#include "NachtschichtPilot.h"
#include "RampEncounter.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"

namespace
{
    const FLinearColor Panel(.008f, .016f, .028f, .91f);
    const FLinearColor Ice(.1f, .86f, .98f);
    const FLinearColor Amber(1.f, .51f, .07f);
    const FLinearColor Alarm(1.f, .16f, .09f);
    const FLinearColor Text(.91f, .95f, .99f);
    const FLinearColor Muted(.48f, .59f, .70f);
    const FName Rows[] = { TEXT("RowA"), TEXT("RowB"), TEXT("RowC"), TEXT("RowD") };
    const FName Pads[] = { TEXT("PadA"), TEXT("PadB"), TEXT("PadC"), TEXT("PadD") };
    const TCHAR* Sites[] = { TEXT("Westkante"), TEXT("Ostkante"), TEXT("Tal"), TEXT("Tor") };
}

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

    const float Scale = FMath::Clamp(FMath::Min(Canvas->SizeX / 1440.f, Canvas->SizeY / 810.f), .45f, 3.f);
    UFont* Font = GEngine->GetMediumFont();
    float Width, Height;
    GetTextSize(TEXT("KERN"), Width, Height, Font);
    const float FontScale = 17.f * Scale / FMath::Max(Height, 1.f);
    const ERampPhase Phase = Trial->GetPhase();
    const int32 Count = Trial->GetBuiltCount();
    const auto* Pilot = Cast<ANachtschichtPilot>(PlayerOwner->GetPawn());
    const bool bTracking = Pilot && Pilot->IsTracking();
    const bool bReady = Phase == ERampPhase::Ready;
    const bool bShowPlan = bReady && Pilot && Pilot->IsOverview();
    if (bShowPlan != bPlanning)
    {
        bPlanning = bShowPlan;
        PlayerOwner->SetShowMouseCursor(bPlanning);
        PlayerOwner->bEnableClickEvents = bPlanning;
        if (bPlanning) PlayerOwner->SetInputMode(FInputModeGameAndUI().SetHideCursorDuringCapture(false));
        else PlayerOwner->SetInputMode(FInputModeGameOnly());
    }
    if (bPlanning)
    {
        DrawPlan(*Trial, Scale, FontScale);
    }
    else
    {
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
        const float PanelHeight = 135.f + 31.f * Count;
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
        if (Count) DrawRect(FLinearColor(.07f,.1f,.14f), 39*Scale, 147*Scale, 265*Scale, Scale);
        int32 Row = 0;
        for (int32 Site = 0; Site < ARampEncounter::SiteCount; ++Site)
        {
            if (!Trial->IsBuilt(Site)) continue;
            const AAutocannon* Turret = Trial->GetTurret(Site);
            const float Top = 154.f + 31.f * Row++;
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
            DrawText(FString::Printf(TEXT("TURM %c"), 'A' + Site), Text, 39*Scale, Top*Scale, Font, FontScale);
            DrawText(Weapon, Turret->GetStatus() == EFireControl::Obstructed ? Amber : Ice,
                     135*Scale, Top*Scale, Font, FontScale);
        }
    }
    FString Prompt = Phase == ERampPhase::Ready ? TEXT("[LEERTASTE]  Angriff starten") : TEXT("[R]  Zurücksetzen");
    if (bReady)
    {
        if (Count < ARampEncounter::Budget) Prompt = TEXT("[1–4]  Plätze wählen");
        else if (bPlanning) Prompt += TEXT("      [1–4]  Umbauen");
        Prompt += Trial->IsDefenseEnabled() ? TEXT("      [T]  Türme aus") : TEXT("      [T]  Türme an");
    }
    Prompt += bTracking ? TEXT("      [F]  Zum Piloten") : TEXT("      [F]  Läufer verfolgen");
    Prompt += Pilot && Pilot->IsOverview() ? TEXT("      [B]  Zum Piloten")
                                           : (bReady ? TEXT("      [B]  Bauplanung") : TEXT("      [B]  Überblick"));
    GetTextSize(Prompt, Width, Height, Font, FontScale);
    const float Fit = FMath::Clamp((Canvas->SizeX - 48*Scale) / Width, .1f, 1.f);
    Width *= Fit;
    const float Left = (Canvas->SizeX - Width) * .5f;
    DrawRect(Panel, Left - 18*Scale, Canvas->SizeY - 65*Scale, Width + 36*Scale, 41*Scale);
    DrawText(Prompt, Text, Left, Canvas->SizeY - 53*Scale, Font, FontScale*Fit);

    // Keep an unobtrusive bearing on the runner even when the valley is off screen.
    if (!bPlanning && !bTracking && Phase != ERampPhase::Defeat && Phase != ERampPhase::Victory)
    {
        const FVector Screen = Project(Trial->GetRunner()->GetAimPoint() + FVector(0, 0, 150));
        const float X = FMath::Clamp(float(Screen.X), 16*Scale, Canvas->SizeX - 16*Scale);
        const float Y = FMath::Clamp(float(Screen.Y) - 8*Scale, 20*Scale, Canvas->SizeY - 16*Scale);
        DrawLine(X - 7*Scale, Y - 5*Scale, X, Y, Alarm, 3*Scale);
        DrawLine(X + 7*Scale, Y - 5*Scale, X, Y, Alarm, 3*Scale);
    }
}

void ARampHUD::NotifyHitBoxClick(FName BoxName)
{
    Super::NotifyHitBoxClick(BoxName);
    if (!bPlanning || !Encounter.IsValid()) return;
    for (int32 I = 0; I < ARampEncounter::SiteCount; ++I)
    {
        if (BoxName == Rows[I] || BoxName == Pads[I]) Encounter->ToggleSite(I);
    }
}

void ARampHUD::DrawPlan(const ARampEncounter& Trial, float S, float FontScale)
{
    UFont* Font = GEngine->GetMediumFont();
    const auto& Samples = Trial.GetCoverage();
    int32 Hover = INDEX_NONE;
    for (int32 I = 0; I < ARampEncounter::SiteCount; ++I)
    {
        if (HitBoxesOver.Contains(Rows[I]) || (!Trial.IsBuilt(I) && HitBoxesOver.Contains(Pads[I]))) Hover = I;
    }

    // Follow the ground track in screen space, even where a ridge hides the road.
    auto Reach = [&](const FRampSample& Sample)
    {
        if (Hover != INDEX_NONE) return int32(Sample.InSight(Hover));
        int32 Count = 0;
        for (int32 I = 0; I < ARampEncounter::SiteCount; ++I)
        {
            if (Trial.IsBuilt(I) && Sample.InSight(I)) ++Count;
        }
        return Count;
    };
    const FLinearColor Gap(1.f, .22f, .12f);
    const FLinearColor Colors[] = { Gap, Ice, Amber };
    const bool bEmpty = !Trial.GetBuiltCount() && Hover == INDEX_NONE;
    TArray<FVector, TInlineAllocator<256>> Screen;
    for (const FRampSample& Sample : Samples) Screen.Add(Project(Sample.Aim));
    // Draw the entire outline first. Neighbouring strokes are wider than
    // the distance between samples and would otherwise cover each other.
    for (bool bOutline : {true, false})
    {
        for (int32 J = 1; J < Samples.Num(); ++J)
        {
            const int32 Count = Reach(Samples[J]);
            if (!Count && J % 10 >= 5) continue;
            const auto& Prev = Screen[J-1];
            const auto& P = Screen[J];
            DrawLine(Prev.X, Prev.Y, P.X, P.Y, bOutline ? Panel : (bEmpty ? Text : Colors[Count]),
                     (bOutline ? 8.f : 4.f) * S);
        }
    }
    const TCHAR* Stops[] = { TEXT("Zulauf"), TEXT("Klippe"), TEXT("Tor") };
    for (int32 K = 0; K < 3; ++K)
    {
        const FRampSample& Point = Trial.GetCheckpoint(K);
        const FVector P = Project(Point.Aim);
        const FLinearColor Color = bEmpty ? Text : Colors[Reach(Point)];
        DrawRect(Panel, P.X-7*S, P.Y-7*S, 14*S, 14*S);
        DrawRect(Color, P.X-4*S, P.Y-4*S, 8*S, 8*S);
        const float X = P.X + 14*S;
        const float Y = P.Y + (K ? -10 : -44)*S;
        DrawRect(Panel, X, Y, 66*S, 25*S);
        DrawText(Stops[K], Text, X+9*S, Y+5*S, Font, FontScale*.88f);
    }
    for (int32 I = 0; I < ARampEncounter::SiteCount; ++I)
    {
        const FVector P = Project(Trial.GetTurret(I)->GetActorLocation());
        const FLinearColor Color = Trial.IsBuilt(I) ? Ice : Text;
        const float TagY = P.Y - 76*S;
        DrawLine(P.X, TagY+22*S, P.X, P.Y-18*S, Panel, 4*S);
        DrawRect(I == Hover ? Ice : Panel, P.X-25*S, TagY, 50*S, 25*S);
        DrawText(FString::Printf(TEXT("%d   %c"), I+1, 'A'+I), I == Hover ? Panel : Color,
            P.X-15*S, TagY+4*S, Font, FontScale);
        AddHitBox({P.X-39*S, TagY}, {78*S, 123*S}, Pads[I], true);
    }

    auto Label = [&](const FString& Value, float X, float Y, FLinearColor Color, float Size = 1.f)
    {
        DrawText(Value, Color, X*S, Y*S, Font, FontScale*Size);
    };
    DrawRect(Panel, 22*S, 22*S, 344*S, 402*S);
    DrawRect(Ice, 22*S, 22*S, 3*S, 402*S);
    Label(TEXT("FEUERSTELLUNGEN"), 42, 40, Ice, 1.14f);
    Label(FString::Printf(TEXT("%d / %d"), Trial.GetBuiltCount(), ARampEncounter::Budget), 297, 40, Text, 1.14f);
    Label(TEXT("BAUPLATZ"), 45, 80, Muted, .8f);
    for (int32 K = 0; K < 3; ++K) Label(Stops[K], 185+59*K, 79, Muted, .86f);
    for (int32 I = 0; I < ARampEncounter::SiteCount; ++I)
    {
        const float Y = 104 + 56*I;
        const bool bBuilt = Trial.IsBuilt(I);
        const FLinearColor Accent = bBuilt ? Ice : Muted;
        DrawRect(I == Hover ? FLinearColor(.07,.17,.22) : FLinearColor(.026,.05,.077), 39*S, Y*S, 310*S, 50*S);
        if (bBuilt) DrawRect(Ice, 39*S, Y*S, 3*S, 50*S);
        Label(FString::Printf(TEXT("%d   %c"), I+1, 'A'+I), 50, Y+8, Accent);
        Label(Sites[I], 93, Y+8, Text, .92f);
        for (int32 K = 0; K < 3; ++K)
        {
            const float X = (205 + 55*K)*S;
            if (Trial.GetCheckpoint(K).InSight(I))
            {
                DrawLine(X-6*S,(Y+16)*S, X-2*S,(Y+20)*S, Ice, 2*S);
                DrawLine(X-2*S,(Y+20)*S, X+6*S,(Y+11)*S, Ice, 2*S);
            }
            else DrawRect(Gap, X-5*S, (Y+15)*S, 10*S, 2*S);
        }
        // Each bar runs left to right from the valley entrance to the gate.
        const float Step = 284.f / Samples.Num();
        for (int32 J = 0; J < Samples.Num();)
        {
            const bool bFree = Samples[J].InSight(I);
            const int32 First = J++;
            while (J < Samples.Num() && Samples[J].InSight(I) == bFree) ++J;
            DrawRect(bFree ? Accent : FLinearColor(.012,.017,.024),
                     (52+First*Step)*S, (Y+34)*S, (J-First)*Step*S, 5*S);
        }
        AddHitBox({39*S,Y*S}, {310*S,50*S}, Rows[I], true, 1);
    }
    FString Hint = Trial.GetBuiltCount() == ARampEncounter::Budget
        ? TEXT("Zum Umbauen belegten Platz anklicken") : TEXT("Platz anklicken oder 1–4 drücken");
    if (!Trial.GetPlanHint().IsEmpty()) Hint = Trial.GetPlanHint();
    Label(Hint, 43, 339, Trial.GetPlanHint().IsEmpty() ? Text : Amber, .93f);
    DrawRect(Muted, 43*S, 370*S, 301*S, S);
    if (!Trial.IsDefenseEnabled()) Label(TEXT("GESCHÜTZE AUS    [T]  Einschalten"), 43, 386, Amber);
    else if (Hover != INDEX_NONE)
    {
        Label(FString::Printf(TEXT("Sicht von %c"), 'A'+Hover), 43, 386, Text, .93f);
        Label(TEXT("Frei"), 177, 386, Ice, .93f);
        Label(TEXT("Lücke"), 260, 386, Gap, .93f);
    }
    else if (bEmpty) Label(TEXT("Maus über Platz für Schussfeld"), 43, 386, Muted, .94f);
    else
    {
        Label(TEXT("Lücke"), 43, 386, Gap, .93f);
        Label(TEXT("1 Turm"), 134, 386, Ice, .93f);
        Label(TEXT("2 Türme"), 241, 386, Amber, .93f);
    }
}
