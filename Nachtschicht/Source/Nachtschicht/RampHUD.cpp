#include "RampHUD.h"

#include "AlienRunner.h"
#include "FreightLine.h"
#include "Autocannon.h"
#include "NachtschichtPilot.h"
#include "OreOutpost.h"
#include "OreConveyor.h"
#include "RampEncounter.h"
#include "Components/BoxComponent.h"
#include "Components/SplineComponent.h"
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
    const TCHAR* TurretNames[] = { TEXT("Westkante"), TEXT("Ostkante"), TEXT("Tal"), TEXT("Tor") };

    FString ApproachLabel(const ARampEncounter& Trial, const FWallRoute& Route)
    {
        if (Route.Blocked())
            return FString::Printf(TEXT("%s    ·    %.1f s für Durchbruch"),
                Route.bEast ? TEXT("Ostweg") : TEXT("Direkt"),Route.BiteSeconds);
        if (Route.bEast) return FString::Printf(TEXT("Ostweg    +%.1f s bis zum Tor"), Trial.GetDetourSeconds());
        return TEXT("Direkter Weg zum Tor");
    }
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
    const bool bUseEquipment = Trial->IsRunning() && Pilot && !bTracking;
    if (bShowPlan != bPlanning || bControlling != bUseEquipment)
    {
        bPlanning = bShowPlan;
        bControlling = bUseEquipment;
        PlayerOwner->CurrentMouseCursor = bControlling ? EMouseCursor::Crosshairs : EMouseCursor::Default;
        PlayerOwner->SetShowMouseCursor(bPlanning || bControlling);
        PlayerOwner->bEnableClickEvents = bPlanning;
        if (bPlanning || bControlling) PlayerOwner->SetInputMode(FInputModeGameAndUI().SetHideCursorDuringCapture(false));
        else PlayerOwner->SetInputMode(FInputModeGameOnly());
    }
    if (!Trial->IsDrill()) DrawMission(*Trial, Scale, FontScale);
    if (bPlanning)
    {
        if (Trial->IsPlanningWall() && !Trial->GetOrder().IsSet()) DrawWallPlan(*Trial, Scale, FontScale);
        else DrawPlan(*Trial, Scale, FontScale);
    }
    else
    {
        FString Status;
        switch (Phase)
        {
        case ERampPhase::Ready:    Status = Trial->HasBreaker() ? TEXT("BRECHER   /   BEREIT") : TEXT("LÄUFER   /   BEREIT"); break;
        case ERampPhase::AwaitSample: Status = TEXT("WELLE ABGEWEHRT"); break;
        case ERampPhase::TimedOut: Status = Trial->GetMission().Gondola.bEnabled ? TEXT("LIEFERUNG VERPASST") :
            Trial->GetMission().bOutpost ? TEXT("BAUZEIT ABGELAUFEN") : TEXT("PROBE VERPASST"); break;
        case ERampPhase::Approach: Status = Trial->GetRunner()->IsBreaker() ? TEXT("BRECHER IM ANMARSCH") : TEXT("LÄUFER IM ANMARSCH"); break;
        case ERampPhase::BiteGate: Status = TEXT("TOR UNTER ANGRIFF"); break;
        case ERampPhase::Breach:   Status = TEXT("TOR DURCHBROCHEN"); break;
        case ERampPhase::BiteCore: Status = TEXT("KERN UNTER ANGRIFF"); break;
        case ERampPhase::Defeat:   Status = TEXT("STATION VERLOREN"); break;
        case ERampPhase::Victory:  Status = TEXT("ANGRIFF ABGEWEHRT"); break;
        }
        if (!Trial->IsDrill() && Phase == ERampPhase::Victory) Status = TEXT("AUFTRAG ERFÜLLT");
        const FLinearColor Accent = bReady || Phase == ERampPhase::Victory || Phase == ERampPhase::AwaitSample ? Ice : Alarm;
        const float PanelHeight = 135.f + 31.f * Count + (bReady ? 0.f : 29.f);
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
        if (Trial->IsDrill())
            Bar(Trial->HasBreaker() ? TEXT("BRECHER") : TEXT("LÄUFER"), Trial->GetRunner()->GetHealth(), Trial->GetRunner()->GetMaxHealth(), 119, Alarm);
        else
            Bar(TEXT("ÜBRIG"), Trial->GetRemaining(), Trial->Total(), 119, Alarm);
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
            case EFireControl::Empty:      Weapon = TEXT("LEER"); break;
            case EFireControl::Cooling:    Weapon = TEXT("LADEPAUSE"); break;
            }
            DrawText(FString::Printf(TEXT("TURM %c"), 'A' + Site), Text, 39*Scale, Top*Scale, Font, FontScale);
            const auto& Mission = Trial->GetMission();
            const auto& Mag = Mission.Magazines[Site];
            const int32 Rounds = bReady ? Mission.StartingRounds() : Mag.Rounds;
            const bool bLoaded = Mag.LastDelivery && Mission.Time-Mag.DeliveredAt<1.6 && Trial->IsRunning();
            const FLinearColor AmmoColor = !Rounds ? Alarm : Rounds<=Mag.Capacity/4 ? Amber : Text;
            if (bLoaded) Weapon = FString::Printf(TEXT("+%d SCHUSS"),Mag.LastDelivery);
            DrawText(Weapon, !Rounds ? Alarm : Turret->GetStatus()==EFireControl::Obstructed ? Amber : Ice,
                     122*Scale, Top*Scale, Font, FontScale);
            DrawText(FString::Printf(TEXT("%d / %d"),Rounds,Mag.Capacity),AmmoColor,244*Scale,Top*Scale,Font,FontScale);
            DrawRect(Panel,244*Scale,(Top+20)*Scale,58*Scale,3*Scale);
            DrawRect(bLoaded ? Ice : AmmoColor,244*Scale,(Top+20)*Scale,58*Scale*Rounds/Mag.Capacity,3*Scale);
        }
        if (!bReady && Pilot)
        {
            DrawText(FString::Printf(TEXT("PILOT     %d Treffer   /   %d Abschüsse"), Pilot->GetHits(), Pilot->GetKills()),
                     Muted, 39*Scale, (154+31*Count)*Scale, Font, FontScale*.94f);
        }
    }
    const int32 Attacked = Trial->GetAttackedWall();
    if (Trial->GetOrder().IsSet())
    {
        const auto& Job = Trial->GetOrder().GetValue();
        const float Top = bPlanning ? 432.f : 260.f;
        const float Progress = FMath::Min(.99, Job.Elapsed/(FWallOrder::Travel+FWallOrder::Print));
        DrawRect(Panel,22*Scale,Top*Scale,344*Scale,76*Scale);
        DrawRect(Amber,22*Scale,Top*Scale,3*Scale,76*Scale);
        const TCHAR* Stage = Job.bPaused ? TEXT("PAUSE") : Job.Elapsed < FWallOrder::Travel ? TEXT("ANFLUG") :
            Job.Progress() < 1.f ? TEXT("DRUCK") : Job.bWaitingForRunner ? TEXT("LÄUFER PASSIERT") : TEXT("PLATZ BELEGT");
        DrawText(FString::Printf(TEXT("%s    /    %s"), Job.IsRebuild() ? TEXT("WIEDERAUFBAU") : TEXT("BAUDROHNE"),Stage), Amber,
                 41*Scale,(Top+10)*Scale,Font,FontScale);
        DrawRect(Muted,41*Scale,(Top+37)*Scale,302*Scale,3*Scale);
        DrawRect(Amber,41*Scale,(Top+37)*Scale,302*Scale*Progress,3*Scale);
        DrawText(Job.IsRebuild() ? FString::Printf(TEXT("Mauer %d    ·    %s"),Job.RebuildIndex+1,
                 Job.bPaused ? TEXT("Bereich belegt") : TEXT("Bresche offen")) :
            Trial->IsPlanningWall() ? TEXT("[RMT]   Auftrag abbrechen") :
            ApproachLabel(*Trial,Trial->PredictRoute(&Job.Plan)),
            Text,41*Scale,(Top+48)*Scale,Font,FontScale);
    }
    else if (!bReady && !Trial->GetWalls().IsEmpty())
    {
        const auto& M = Trial->GetMission();
        DrawRect(Panel,22*Scale,260*Scale,305*Scale,37*Scale);
        DrawText(FString::Printf(TEXT("Gestartet     %d direkt    ·    %d Ost"), M.Direct,M.East),
                 Ice,39*Scale,270*Scale,Font,FontScale);
    }
    if (!bReady && !Trial->GetWalls().IsEmpty())
    {
        const float Top = Trial->GetOrder().IsSet() ? 344.f : 301.f;
        const auto& Walls = Trial->GetWalls();
        DrawRect(Panel,22*Scale,Top*Scale,305*Scale,58*Scale);
        DrawText(Attacked != INDEX_NONE ?
            FString::Printf(TEXT("ANGRIFF    /    Mauer %d    ·    %d / %d"),Attacked+1,
                Walls[Attacked].Target.Health,Walls[Attacked].Target.MaxHealth) :
            FString::Printf(TEXT("MAUERN    /    %d durchbrochen"),Trial->GetMission().Breaches),
            Attacked != INDEX_NONE ? Alarm : Text,39*Scale,(Top+7)*Scale,Font,FontScale);
        for (int32 I=0; I<Walls.Num(); ++I)
        {
            const auto& Segment = Walls[I];
            const float Fraction = float(Segment.Target.Health)/Segment.Target.MaxHealth;
            const auto Color = I == Attacked ? Alarm : Fraction < 1.f ? Amber : Ice;
            const float X = 39.f+69.f*I;
            DrawRect(FLinearColor(.07f,.1f,.14f),X*Scale,(Top+35)*Scale,60*Scale,8*Scale);
            DrawRect(Color,X*Scale,(Top+35)*Scale,60*Scale*Fraction,8*Scale);
            if (!Fraction || !Pilot || !Pilot->IsOverview()) continue;
            const FVector P = Project(Trial->GetActorTransform().TransformPosition(Segment.Plan.Center()+FVector(0,0,205)));
            DrawRect(Panel,P.X-26*Scale,P.Y-5*Scale,52*Scale,10*Scale);
            DrawRect(Color,P.X-24*Scale,P.Y-3*Scale,48*Scale*Fraction,6*Scale);
        }
    }
    const int32 Mark = Trial->BreakerTarget();
    if (Mark != INDEX_NONE && Pilot && Pilot->IsOverview() && (bReady || Trial->IsRunning()))
    {
        const auto& Wall = Trial->GetWalls()[Mark];
        const FVector P = Project(Trial->GetActorTransform().TransformPosition(Wall.Plan.Crossings[0].Impact));
        for (int32 X : {-1,1})
            for (int32 Y : {-1,1})
            {
                DrawLine(P.X+X*16*Scale,P.Y,P.X,P.Y+Y*16*Scale,Panel,6*Scale);
                DrawLine(P.X+X*16*Scale,P.Y,P.X,P.Y+Y*16*Scale,Amber,3*Scale);
            }
    }
    if (bPlanning || (!bReady && (Trial->HasBreaker() || Trial->AutoRebuild())))
    {
        const float Top = bPlanning ? 516.f : 410.f;
        const auto& M = Trial->GetMission();
        DrawRect(Panel,22*Scale,Top*Scale,344*Scale,70*Scale);
        FString Threat = bReady ? TEXT("Brecher zuschalten") : TEXT("Läufer");
        if (Trial->HasBreaker())
        {
            if (!Trial->GetRunners()[0].Actor->IsAlive()) Threat = TEXT("Brecher gefallen");
            else if (Mark != INDEX_NONE) Threat = FString::Printf(TEXT("Brecher    ·    Ziel Mauer %d"),Mark+1);
            else Threat = TEXT("Brecher    ·    Direktweg");
        }
        DrawText((bReady ? TEXT("[G]    ") : TEXT("")) + Threat,Trial->HasBreaker() ? Amber : Text,
            41*Scale,(Top+12)*Scale,Font,FontScale);
        FString Repair = Trial->AutoRebuild() ? FString::Printf(TEXT("Wiederaufbau    ·    Reserve %d/%d"),
            ARampEncounter::RepairBudget-M.Rebuilt,ARampEncounter::RepairBudget) : TEXT("Wiederaufbau aus");
        DrawText((bReady ? TEXT("[H]    ") : TEXT("")) + Repair,Trial->AutoRebuild() ? Ice : Muted,
            41*Scale,(Top+39)*Scale,Font,FontScale);
    }
    if (!Trial->IsDrill() && (bReady || (Trial->IsRunning() && Trial->GetMission().bLongWave)))
    {
        const auto& M = Trial->GetMission();
        const float Top = bReady ? 600.f : 592.f;
        const float X = 22*Scale;
        DrawRect(Panel,X,Top*Scale,344*Scale,67*Scale);
        DrawRect(Ice,X,Top*Scale,3*Scale,67*Scale);
        if (bReady)
        {
            DrawText(M.bLongWave ? TEXT("[U]   Lange Welle    ·    ca. 3 min") :
                TEXT("[U]   Kurze Welle    ·    ca. 50 s"),Ice,41*Scale,(Top+10)*Scale,Font,FontScale);
            DrawText(M.bLongWave ? TEXT("40 Gegner   /   3 Ersatzmagazine je Turm") :
                TEXT("Für mehr Zeit mit U wechseln"),Text,41*Scale,(Top+37)*Scale,Font,FontScale*.93f);
        }
        else
        {
            const int32 Elapsed = int32(M.Time);
            DrawText(FString::Printf(TEXT("LANGE WELLE    /    %02d:%02d"),Elapsed/60,Elapsed%60),
                Ice,41*Scale,(Top+10)*Scale,Font,FontScale);
            FString Spares = TEXT("Ersatzmagazine");
            for (int32 I=0; I<M.SiteCount; ++I)
                if (Trial->IsBuilt(I)) Spares += FString::Printf(TEXT("     %c   %d"),'A'+I,
                    FTurretMagazine::LongWaveSpares-M.Magazines[I].SparesUsed);
            DrawText(Spares,Text,41*Scale,(Top+37)*Scale,Font,FontScale);
        }
    }
    FString Prompt = Phase == ERampPhase::Ready ? TEXT("[LEERTASTE]  Angriff starten") : TEXT("[R]  Zurücksetzen");
    if (bReady)
    {
        if (Count < ARampEncounter::Budget) Prompt = TEXT("[1–4]  Plätze wählen");
        else if (bPlanning) Prompt += TEXT("      [1–4]  Umbauen");
        Prompt += Trial->IsDrill() ? TEXT("      [V]  Zur Welle") : TEXT("      [V]  Einzeltest");
        Prompt += Trial->IsDefenseEnabled() ? TEXT("      [T]  Türme aus") : TEXT("      [T]  Türme an");
        if (Trial->IsPlanningWall())
        {
            Prompt = Trial->GetOrder().IsSet() ? TEXT("[RMT]  Auftrag abbrechen      [M]  Zurück") :
                TEXT("[LMT]  Bauen      [Q]  Drehen      [RMT]  Mauer unter Maus entfernen      [M]  Zurück");
        }
        else Prompt += Trial->GetOrder().IsSet() ? TEXT("      [M]  Auftrag") : TEXT("      [M]  Mauer");
    }
    if (Trial->IsRouting())
        Prompt = TEXT("[LMT]  Mast setzen      [RMT]  Zurück      [Enter]  Anschließen      [L]  Abbrechen");
    else if (bControlling)
    {
        DrawEquipment(*Pilot, Scale, FontScale);
        if (Trial->GetRemaining() && !Pilot->IsLeaping() && !Pilot->IsPreviewingLeap()) Prompt += TEXT("      [LMT]  Feuern");
        if (Pilot->IsLeaping()) Prompt += TEXT("      Kraftsprung");
        else if (Pilot->GetLeapCooldown() > 0.f)
            Prompt += FString::Printf(TEXT("      Sprung in %.1f s"), Pilot->GetLeapCooldown());
        else Prompt += Pilot->IsPreviewingLeap() ? TEXT("      [RMT]  Loslassen") : TEXT("      [RMT]  Sprung planen");
    }
    if (!Trial->IsRouting() && Trial->GetRemaining() && Trial->GetRunner()->IsAlive())
    {
        Prompt += bTracking ? TEXT("      [F]  Zum Piloten") : TEXT("      [F]  Läufer verfolgen");
    }
    Prompt += Pilot && Pilot->IsOverview() ? TEXT("      [B]  Zum Piloten")
                                           : (bReady ? TEXT("      [B]  Bauplanung") : TEXT("      [B]  Überblick"));
    if (!Trial->IsDrill() && Trial->IsRunning()) Prompt += TEXT("      [F6]  Speichern");
    if (Trial->HasCheckpoint()) Prompt += TEXT("      [F7]  Laden");
    if (FPlatformProperties::RequiresCookedData()) Prompt += TEXT("      [ESC]  Beenden");
    GetTextSize(Prompt, Width, Height, Font, FontScale);
    const float Fit = FMath::Clamp((Canvas->SizeX - 48*Scale) / Width, .1f, 1.f);
    Width *= Fit;
    const float Left = (Canvas->SizeX - Width) * .5f;
    DrawRect(Panel, Left - 18*Scale, Canvas->SizeY - 65*Scale, Width + 36*Scale, 41*Scale);
    DrawText(Prompt, Text, Left, Canvas->SizeY - 53*Scale, Font, FontScale*Fit);

    if (!Trial->GetSaveNotice().IsEmpty())
    {
        GetTextSize(Trial->GetSaveNotice(),Width,Height,Font,FontScale);
        const float X = (Canvas->SizeX-Width)*.5f;
        DrawRect(Panel,X-16*Scale,Canvas->SizeY-115*Scale,Width+32*Scale,40*Scale);
        DrawText(Trial->GetSaveNotice(),Text,X,Canvas->SizeY-104*Scale,Font,FontScale);
    }

    // Keep an unobtrusive bearing on the runner even when the valley is off screen.
    if (!bPlanning && !bTracking && Trial->IsRunning() && Trial->GetRunner()->IsAlive() && Pilot && !Pilot->GetAim().Target.IsValid())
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
    if (!bPlanning || !Encounter.IsValid() || Encounter->IsPlanningWall()) return;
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
    const FVector Site = Trial.GetOrder().IsSet()
        ? Project(Trial.GetActorTransform().TransformPosition(Trial.GetOrder()->Plan.Center())) : FVector::ZeroVector;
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
            // Let the printed layers and moving nozzles show through the route overlay.
            if (Trial.GetOrder().IsSet() && FVector::DistSquared2D(P,Site) < FMath::Square(62.f*S))
            {
                if (!bOutline && J%6 < 3) DrawLine(Prev.X,Prev.Y,P.X,P.Y,Colors[Count],1.5f*S);
                continue;
            }
            DrawLine(Prev.X, Prev.Y, P.X, P.Y, bOutline ? Panel : (bEmpty ? Text : Colors[Count]),
                     (bOutline ? 8.f : 4.f) * S);
        }
    }
    const TCHAR* Stops[] = { TEXT("Zulauf"), Trial.UsesDetour() ? TEXT("Osten") : TEXT("Klippe"), TEXT("Tor") };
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
    if (!Trial.GetOrder().IsSet())
    {
        DrawRect(Panel, 22*S, 432*S, 344*S, 69*S);
        DrawRect(Amber, 22*S, 432*S, 3*S, 69*S);
        Label(FString::Printf(TEXT("[M]   Mauerbau    ·    %d / %d"),Trial.GetWalls().Num(),Trial.WallBudget),42,444,Amber);
        const FString Prefix = Trial.HasBreaker() && !Trial.IsDrill() ? TEXT("Läufer    ·    ") : TEXT("");
        Label(Prefix+ApproachLabel(Trial,Trial.GetWallRoute()),42,472,Text,.91f);
    }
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
        Label(TurretNames[I], 93, Y+8, Text, .92f);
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

void ARampHUD::DrawWallPlan(const ARampEncounter& Trial, float S, float FontScale)
{
    const auto& Ghost = Trial.GetPreview();
    const bool bValid = Trial.CanBuild();
    const auto Route = bValid ? Trial.PredictRoute(&Ghost.GetValue()) : Trial.GetWallRoute();
    const bool bEast = Route.bEast;
    const FLinearColor Ready(.14f,1.f,.55f);
    const FLinearColor Tint = !Ghost.IsSet() ? Ice : bValid ? Ready : Alarm;
    const FLinearColor RouteColor = Route.Blocked() ? Alarm : bEast ? Amber : Ice;
    const FTransform T = Trial.GetActorTransform();
    auto Line = [&](FVector A, FVector B, FLinearColor Color, float Thickness)
    {
        DrawLine(A.X,A.Y,B.X,B.Y,Panel,(Thickness+3)*S);
        DrawLine(A.X,A.Y,B.X,B.Y,Color,Thickness*S);
    };

    // Keep the alternative visible behind the selected route. Both are projections
    // of the physical splines used for locomotion, including the shared ramp.
    for (bool bSelected : {false,true})
    {
        const auto& Path = Trial.GetPath(bSelected ? bEast : !bEast);
        const float End = Path.GetDistanceAlongSplineAtSplinePoint(Path.GetNumberOfSplinePoints()-2);
        auto Point = [&](float D) { return Project(AAlienRunner::AimAlongRoute(Path,D)); };
        TArray<FVector,TInlineAllocator<192>> Points;
        for (float D = 0; D < End; D += 50) Points.Add(Point(D));
        Points.Add(Point(End));
        for (bool bOutline : {true,false})
        {
            const FLinearColor Color = bOutline ? Panel : (bSelected ? RouteColor : Muted);
            const float Width = ((bSelected ? 4 : 2) + (bOutline ? 3 : 0))*S;
            for (int32 I=1; I<Points.Num(); ++I)
            {
                if (!bSelected && (I-1)%5 >= 3) continue;
                const FVector& A = Points[I-1];
                const FVector& B = Points[I];
                DrawLine(A.X,A.Y,B.X,B.Y,Color,Width);
            }
        }
        if (bSelected)
        {
            for (float D = 420; D < End-120; D += 720)
            {
                const FVector Tip = Point(D);
                const FVector Dir = (Tip-Point(D-60)).GetSafeNormal2D();
                for (int32 Side : {-1,1})
                    Line(Tip,Tip-Dir*10*S+FVector(-Dir.Y,Dir.X,0)*Side*7*S,RouteColor,3);
            }
            const FVector Gate = Points.Last();
            DrawRect(Panel,Gate.X-7*S,Gate.Y-7*S,14*S,14*S);
            DrawRect(RouteColor,Gate.X-4*S,Gate.Y-4*S,8*S,8*S);
            DrawRect(Panel,Gate.X+14*S,Gate.Y-10*S,54*S,25*S);
            DrawText(TEXT("Tor"),Text,Gate.X+24*S,Gate.Y-5*S,GEngine->GetMediumFont(),FontScale*.9f);
        }
    }

    for (const FVector& Cell : Trial.GetBuildGrid())
    {
        const FVector P = Project(Cell);
        DrawRect(Panel, P.X-2*S,P.Y-2*S,4*S,4*S);
        DrawRect(Ice, P.X-S,P.Y-S,2*S,2*S);
    }
    if (Ghost.IsSet())
    {
        const FVector E = Ghost->Extent();
        const FVector Corners[] = {{-E.X,-E.Y,0},{E.X,-E.Y,0},{E.X,E.Y,0},{-E.X,E.Y,0}};
        auto Corner = [&](int32 I, double Height)
        {
            return Project(T.TransformPosition(Ghost->Center()+Corners[I%4]+FVector(0,0,Height)));
        };
        for (int32 I = 0; I < 4; ++I)
        {
            Line(Corner(I,-E.Z), Corner(I+1,-E.Z), Tint, 2);
            Line(Corner(I,-E.Z), Corner(I,E.Z), Tint, 2);
            Line(Corner(I,E.Z), Corner(I+1,E.Z), Tint, 3);
        }
    }

    if (Route.Blocked())
    {
        const FVector P = Project(T.TransformPosition(Route.Impact));
        for (int32 Side : {-1,1})
        {
            const FVector D(11*S,Side*11*S,0);
            Line(P-D,P+D,Alarm,4);
        }
    }

    DrawRect(Panel,22*S,22*S,351*S,272*S);
    DrawRect(Tint,22*S,22*S,3*S,272*S);
    auto Label = [&](const FString& Value, int32 Y, FLinearColor Color)
    {
        DrawText(Value,Color,41*S,Y*S,GEngine->GetMediumFont(),FontScale);
    };
    Label(TEXT("MAUERBAU    /    TAL"), 40, Ice);
    if (Ghost.IsSet())
        DrawText(FString::Printf(TEXT("X %d    Y %d"),Ghost->Cell.X,Ghost->Cell.Y),
            Text,242*S,40*S,GEngine->GetMediumFont(),FontScale*.92f);
    Label(FString::Printf(TEXT("Segmente    %d / %d    ·    7 × 1 m"), Trial.GetWalls().Num(),Trial.WallBudget),74,Text);
    Label(FString::Printf(TEXT("1-m-Raster    ·    Bauzeit %.1f s"), FWallOrder::Travel+FWallOrder::Print), 102, Muted);
    if (Trial.GetHoveredWall() != INDEX_NONE)
        Label(FString::Printf(TEXT("[RMT]   Segment %d entfernen"),Trial.GetHoveredWall()+1),136,Amber);
    else if (Trial.GetWalls().Num() >= Trial.WallBudget) Label(TEXT("Alle Segmente verbaut"),136,Amber);
    else Label(!Ghost.IsSet() ? TEXT("Baufläche im Tal wählen") : bValid ? TEXT("PLATZ FREI") : TEXT("BAU GESPERRT"),136,Tint);
    DrawRect(Muted,41*S,170*S,312*S,S);
    Label(Trial.HasBreaker() && !Trial.IsDrill() ? (bValid ? TEXT("LÄUFER NACH DEM BAU") : TEXT("WEG DER LÄUFER")) :
          bValid ? TEXT("WEG NACH DEM BAU") : TEXT("AKTUELLER WEG"), 188, Muted);
    Label(ApproachLabel(Trial,Route),218,RouteColor);
    Label(Route.Blocked() ? TEXT("×    Erster Angriffspunkt") : TEXT("Gestrichelt    /    Alternative"),253,Muted);
}

void ARampHUD::DrawResults(const ARampEncounter& Trial, float S, float FontScale)
{
    const auto& Previous = Trial.GetPreviousResult();
    const float Left = Canvas->SizeX - (Previous.IsSet() ? 425.f : 312.f)*S;
    const float Width = Canvas->SizeX - Left - 22*S;
    UFont* Font = GEngine->GetMediumFont();
    auto Label = [&](const FString& Value, float X, float Y, FLinearColor Tint)
    {
        DrawText(Value, Tint, Left+X*S, Y*S, Font, FontScale);
    };
    const bool bWalls = Trial.GetResult()->bWall || (Previous.IsSet() && Previous->bWall);
    const bool bStation = Trial.GetResult()->Mission.bOutpost || (Previous.IsSet() && Previous->Mission.bOutpost);
    const float StationRow = bWalls ? 350.f : 325.f;
    const bool bFreight = Trial.GetResult()->Mission.Gondola.bEnabled ||
        (Previous.IsSet() && Previous->Mission.Gondola.bEnabled);
    const float FreightRow = StationRow + (bStation ? 250.f : 0.f);
    const float Height = (FreightRow - 14.f + (bFreight ? 150.f : 0.f))*S;
    DrawRect(Panel, Left, 22*S, Width, Height);
    DrawRect(Ice, Left, 22*S, 3*S, Height);
    if (bFreight)
    {
        Label(TEXT("Kondensat geliefert"),17,FreightRow,Ice);
        Label(TEXT("In der Gondel"),17,FreightRow+25,Muted);
        Label(TEXT("Frei / in Arbeit"),17,FreightRow+50,Muted);
        Label(TEXT("Hergestellt / Tank"),17,FreightRow+75,Amber);
        Label(TEXT("Drohnenflüge"),17,FreightRow+100,Ice);
        Label(TEXT("Treffer / Abschüsse"),17,FreightRow+125,Muted);
    }
    if (bWalls) Label(TEXT("Mauer"), 17, 325, Muted);
    if (bStation)
    {
        Label(TEXT("Stationskern"), 17, StationRow, Muted);
        Label(TEXT("Lager / Anzug"), 17, StationRow+25, Muted);
        Label(TEXT("Auf dem Band"), 17, StationRow+50, Muted);
        Label(TEXT("Erz geliefert"), 17, StationRow+75, Muted);
        Label(TEXT("Frei / im Ofen"), 17, StationRow+100, Muted);
        Label(TEXT("Barren gesamt"), 17, StationRow+125, Text);
        Label(TEXT("Ohne Strom"), 17, StationRow+150, Muted);
        Label(TEXT("Start je Turm"), 17, StationRow+175, Muted);
        Label(TEXT("Nachgeladen"), 17, StationRow+200, Text);
        Label(TEXT("Reserve"), 17, StationRow+225, Muted);
    }
    DrawRect(Muted, Left+17*S, 63*S, Width-34*S, S);
    Label(TEXT("WELLE"), 17, 36, Text);
    const TCHAR* RowsText[] = { TEXT("Plätze"), TEXT("Ergebnis"), TEXT("Scan"), TEXT("Sicht am Tor"),
        TEXT("Torbruch"), TEXT("Durch Läufer"), TEXT("Am Kern"), TEXT("Pilotentreffer"), TEXT("Kernpunkte"), TEXT("Ende") };
    for (int32 I = 0; I < UE_ARRAY_COUNT(RowsText); ++I)
        Label(RowsText[I], 17, 75+I*25, I == 8 ? Text : Muted);

    auto Column = [&](const FRampResult& Wave, float X, bool bCurrent)
    {
        const auto& M = Wave.Mission;
        const FLinearColor Tint = bCurrent ? Text : Muted;
        const FLinearColor Outcome = Wave.Outcome == ERampPhase::Victory ? FLinearColor(.15f,1.f,.52f) : Alarm;
        auto Time = [](double Seconds) { return FString::Printf(TEXT("%.2f s"), Seconds).Replace(TEXT("."), TEXT(",")); };
        Label(bCurrent ? TEXT("JETZT") : TEXT("ZUVOR"), X, 36, bCurrent ? Ice : Muted);
        Label(Wave.Sites, X, 75, Tint);
        Label(Wave.Outcome == ERampPhase::Victory ? TEXT("Sieg") :
              Wave.Outcome == ERampPhase::TimedOut ? TEXT("Zeit abgel.") : TEXT("Verloren"), X, 100, Outcome);
        Label(M.HasSample() ? Time(M.SampleAt) : FString(M.Gondola.bEnabled ? TEXT("–") : TEXT("fehlt")), X, 125, Tint);
        if (bFreight && M.Gondola.bEnabled)
        {
            Label(FString::FromInt(M.Gondola.Delivered()),X,FreightRow,bCurrent ? Ice : Tint);
            Label(FString::FromInt(M.Gondola.Cargo()),X,FreightRow+25,Tint);
            Label(FString::Printf(TEXT("%d / %d"),M.Gondola.SummitStock(),M.Gondola.Refinery.InProcess()),X,FreightRow+50,Tint);
            Label(FString::Printf(TEXT("%d / %d"),M.Gondola.Refinery.Fuel,M.Gondola.TankFuel()),X,FreightRow+75,bCurrent ? Amber : Tint);
            const auto& D = M.Gondola.Reserve;
            Label(FString::FromInt(D.Flights),X,FreightRow+100,bCurrent ? Ice : Tint);
            Label(FString::Printf(TEXT("%d / %d"),D.Shots,D.Kills),X,FreightRow+125,Tint);
        }
        Label(Wave.bDefenseEnabled ? FString::Printf(TEXT("%d / %d"), Wave.GateCoverage, ARampEncounter::Budget)
                                    : FString(TEXT("Türme aus")), X, 150, Tint);
        Label(M.GateBreaker ? Time(M.GateLostAt) : FString(TEXT("gehalten")), X, 175, Tint);
        Label(M.GateBreaker ? FString::Printf(TEXT("#%d"), M.GateBreaker) : FString(TEXT("–")), X, 200, Tint);
        Label(FString::Printf(TEXT("%d Läufer"), M.AtCore), X, 225, Tint);
        Label(FString::FromInt(Wave.PilotHits), X, 250, Tint);
        Label(FString::FromInt(Wave.CoreHealth), X, 275, Wave.CoreHealth ? Ice : Alarm);
        Label(Time(M.Time), X, 300, Tint);
        if (bStation) Label(M.StationAt ? Time(M.StationAt) : FString(M.bOutpost ? TEXT("fehlt") : TEXT("–")), X, StationRow, Tint);
        if (M.StationAt)
        {
            Label(FString::Printf(TEXT("%d / %d"),M.Ore.Stored,M.Ore.Carried), X, StationRow+25, Tint);
            Label(FString::FromInt(M.Ore.Belt.Arrivals.Num()), X, StationRow+50, Tint);
            Label(FString::FromInt(M.Ore.Delivered), X, StationRow+75, Tint);
            const auto& Furnace = M.Ore.Smelter;
            Label(FString::Printf(TEXT("%d / %d"),Furnace.Stock,Furnace.InProcess()), X, StationRow+100, Tint);
            Label(FString::Printf(TEXT("%d Barren"),Furnace.Ingots), X, StationRow+125, bCurrent ? Amber : Tint);
            Label(Time(M.UnpoweredSeconds), X, StationRow+150, Tint);
        }
        if (bStation && M.bOutpost)
        {
            Label(FString::Printf(TEXT("%d Schuss"),M.StartingRounds()), X, StationRow+175, Tint);
            Label(FString::Printf(TEXT("%d Schuss"),M.Ore.Workshop.Issued()), X, StationRow+200, bCurrent ? Ice : Tint);
            Label(FString::Printf(TEXT("%d Schuss"),M.Ore.Workshop.Stock), X, StationRow+225, Tint);
        }
        if (bWalls) Label(M.Breaches ? FString::Printf(TEXT("%d zerstört"), M.Breaches) : M.East ? FString::Printf(TEXT("%d/%d Ost"), M.East, M.Direct+M.East)
                          : FString(Wave.bWall ? TEXT("Weg frei") : TEXT("Keine")), X, 325, Tint);
    };
    Column(Trial.GetResult().GetValue(), 169, true);
    if (Previous.IsSet()) Column(Previous.GetValue(), 282, false);
}

void ARampHUD::DrawProduction(const ARampEncounter& Trial, const ANachtschichtPilot* Pilot, float S, float FontScale)
{
    const auto& Ore = Trial.GetMission().Ore;
    const float Left = Canvas->SizeX - 346*S;
    const auto& Mission = Trial.GetMission();
    const bool bPowered = Mission.Powered();
    const FLinearColor Tint = !bPowered ? Alarm : Ore.Full() ? Amber : Ice;
    // Keep the drill and the outer loading bay visible in the overview.
    const bool bOverview = Pilot && Pilot->IsOverview();
    const float Shift = bOverview ? Canvas->SizeY - 389*S : 0.f;
    DrawRect(Panel, Left, Shift+22*S, 324*S, 281*S);
    DrawRect(Tint, Left, Shift+22*S, 3*S, 281*S);
    auto Label = [&](const FString& Value, float X, float Y, FLinearColor Color)
    {
        DrawText(Value,Color,Left+X*S,Shift+Y*S,GEngine->GetMediumFont(),FontScale);
    };
    Label(!Mission.Power.Installed() ? TEXT("BOHRER   /   LEITUNG FEHLT") :
        !bPowered ? TEXT("BOHRER   /   STROMAUSFALL") : Ore.Full() ? TEXT("LAGER VOLL   /   BOHRER PAUSIERT") : TEXT("AUSSENPOSTEN   /   ERZBOHRER"),16,36,Tint);
    Label(FString::Printf(TEXT("Lager   %d / %d"),Ore.Stored,Ore.Capacity),16,67,Text);
    if (!bPowered)
        Label(FString::Printf(TEXT("Halt   %.0f %%"),100.*Ore.Progress()),174,67,Alarm);
    else if (!Ore.Full())
        Label(FString::Printf(TEXT("+1 Erz in %.1f s"),Ore.Cycle-Ore.Elapsed).Replace(TEXT("."),TEXT(",")),174,67,Muted);
    constexpr float Slot = 292.f / FOreProduction::Capacity;
    for (int32 I=0; I<Ore.Capacity; ++I)
    {
        const float X = Left+(16+I*Slot)*S;
        DrawRect(FLinearColor(.08,.14,.18),X,Shift+94*S,(Slot-4)*S,10*S);
        const float Fill = I < Ore.Stored ? 1.f : I == Ore.Stored ? Ore.Progress() : 0.f;
        if (Fill > 0) DrawRect(I < Ore.Stored ? Amber : Tint,X,Shift+94*S,(Slot-4)*S*Fill,10*S);
    }
    Label(FString::Printf(TEXT("Anzug   %d / %d"),Ore.Carried,Ore.CargoLimit),16,118,Text);
    Label(FString::Printf(TEXT("Geliefert   %d"),Ore.Delivered),174,118,Text);
    const auto& Belt = Ore.Belt;
    const FLinearColor Line = Belt.bPaused ? Amber : Ice;
    Label(FString::Printf(TEXT("Band   %d / %d"),Belt.Arrivals.Num(),Belt.Slots),16,149,Line);
    if (Belt.bPaused) Label(TEXT("Pausiert"),174,149,Amber);
    else if (Belt.Arrivals.IsEmpty())
        Label(FString::Printf(TEXT("Fahrt   %.1f s"),Belt.Travel).Replace(TEXT("."),TEXT(",")),174,149,Muted);
    else
        Label(FString::Printf(TEXT("Ziel in %.1f s"),Belt.Arrivals[0]-Belt.Clock).Replace(TEXT("."),TEXT(",")),174,149,Text);
    DrawRect(Muted,Left+16*S,Shift+181*S,288*S,2*S);
    for (int32 I=0; I<Belt.Arrivals.Num(); ++I)
    {
        const float X = Left+(16+276*Belt.Progress(I))*S;
        DrawRect(Amber,X,Shift+176*S,12*S,12*S);
        DrawRect(Panel,X+5*S,Shift+176*S,2*S,12*S);
    }
    Label(Belt.bPaused ? TEXT("[C]   Förderband starten") : TEXT("[C]   Förderband anhalten"),16,201,Line);
    if (Trial.CanDeliver(Pilot))
        Label(TEXT("[E]   Erz an der Basis abliefern"),16,232,Ice);
    else if (Trial.AtStorage(Pilot) && Ore.Loadable())
        Label(FString::Printf(TEXT("[E]   %d Erz aufnehmen"),Ore.Loadable()),16,232,Ice);
    else if (Ore.Carried)
        Label(TEXT("Erz zum Startpunkt bringen"),16,232,Amber);
    else if (Belt.bPaused)
        Label(TEXT("Abholung am Messmast"),16,232,Muted);
    else
        Label(bOverview ? TEXT("[B]   Zurück zum Piloten") : TEXT("[B]   Transport im Überblick"),16,232,Muted);

    if (Trial.IsRouting()) Label(TEXT("Leitung in Planung"),16,263,Amber);
    else if (!Mission.Power.Installed()) Label(TEXT("[L]   Stromleitung verlegen"),16,263,Amber);
    else Label(bPowered ? TEXT("[P]   Strom aus     [L]   Umbau") :
        TEXT("[P]   Strom an      [L]   Umbau"),16,263,bPowered ? Ice : Amber);

    // Keep the receiver separate from the remote mine in the overview.
    const auto& Furnace = Ore.Smelter;
    const float Top = bOverview ? 22.f : 313.f;
    const FLinearColor Heat = Furnace.Active() ? Amber : Muted;
    DrawRect(Panel, Left, Top*S, 324*S, 126*S);
    DrawRect(Heat, Left, Top*S, 3*S, 126*S);
    auto LineText = [&](const FString& Value, float Y, FLinearColor Color)
    {
        DrawText(Value,Color,Left+16*S,(Top+Y)*S,GEngine->GetMediumFont(),FontScale);
    };
    LineText(FString::Printf(TEXT("SCHMELZE    /    %d Erz je Barren"),Furnace.Cost),12,Heat);
    if (Furnace.Active())
    {
        const TCHAR* Phase = Furnace.Progress() < Furnace.PourStart ? TEXT("Schmelzen") : TEXT("Gießen");
        LineText(FString::Printf(TEXT("%s    /    noch %.1f s"),Phase,Furnace.Remaining)
            .Replace(TEXT("."),TEXT(",")),41,Text);
    }
    else LineText(FString::Printf(TEXT("Wartet auf Erz    /    %d von %d"),Furnace.Stock,Furnace.Cost),41,Text);
    DrawRect(FLinearColor(.08,.14,.18),Left+16*S,(Top+69)*S,288*S,7*S);
    const double Filled = Furnace.Active() ? Furnace.Progress() : double(Furnace.Stock)/Furnace.Cost;
    DrawRect(Furnace.Active() ? Amber : Ice,Left+16*S,(Top+69)*S,288*S*Filled,7*S);
    LineText(FString::Printf(TEXT("Barren frei   %d    ·    Erz frei   %d"),Ore.FreeIngots(),Furnace.Stock),91,Text);

    const auto& Press = Ore.Workshop;
    const bool bWaiting = !Press.Stock && !Press.Active();
    const FLinearColor Color = Press.Active() ? Amber : bWaiting ? Muted : Ice;
    // Keep the drill and the outer foundation clear in the overview.
    const bool bWallPanel = !Trial.GetWalls().IsEmpty() || Trial.GetOrder().IsSet();
    const float AmmoX = bOverview ? 22*S : Left;
    const float AmmoY = bOverview ? (Trial.HasBreaker() || Trial.AutoRebuild() ? 492.f :
        bWallPanel ? 411.f : 260.f) : Top+136;
    DrawRect(Panel,AmmoX,AmmoY*S,305*S,86*S);
    DrawRect(Color,AmmoX,AmmoY*S,3*S,86*S);
    DrawText(FString::Printf(TEXT("MUNITION    /    Reserve  %d von %d"),Press.Stock,Press.CaseSize),
        Color,AmmoX+16*S,(AmmoY+11)*S,GEngine->GetMediumFont(),FontScale);
    const FString Detail = Press.Active() ?
        FString::Printf(TEXT("Presse    ·    +%d Schuss in %.1f s"),Press.CaseSize,Press.Remaining)
            .Replace(TEXT("."),TEXT(",")) :
        bWaiting && !Press.Issued() ? FString(TEXT("Wartet auf Legierung")) :
        FString::Printf(TEXT("An Türme geliefert    ·    %d Schuss"),Press.Issued());
    DrawText(Detail,Text,AmmoX+16*S,(AmmoY+39)*S,GEngine->GetMediumFont(),FontScale);
    const double Fraction = Press.Active() ? Press.Progress() : double(Press.Stock)/Press.CaseSize;
    DrawRect(FLinearColor(.08,.14,.18),AmmoX+16*S,(AmmoY+68)*S,273*S,6*S);
    DrawRect(Color,AmmoX+16*S,(AmmoY+68)*S,273*S*Fraction,6*S);
}

void ARampHUD::DrawPowerPlan(const ARampEncounter& Trial, float S, float FontScale)
{
    const auto& Draft = Trial.GetDraft();
    const auto& Cursor = Trial.GetPoleCursor();
    const bool bSnap = Cursor.IsSet() && Draft.AtSocket(*Cursor);
    auto Preview = Draft;
    const bool bValid = Cursor.IsSet() && !bSnap && Preview.AddPole(*Cursor);
    auto Screen = [&](FVector P) { return Project(Trial.GetActorTransform().TransformPosition(P)); };
    auto Stroke = [&](FVector A, FVector B, FLinearColor Color, float Thickness)
    {
        DrawLine(A.X,A.Y,B.X,B.Y,Panel,(Thickness+2)*S);
        DrawLine(A.X,A.Y,B.X,B.Y,Color,Thickness*S);
    };
    const FVector Down(0,0,Draft.Height);
    const double Z = Draft.Points[0].Z-Draft.Height;
    for (int32 Leg : {0,1})
    {
        const FBox2D Deck = Draft.Deck(Leg);
        const FVector A = Screen({Deck.Min.X,Deck.Min.Y,Z});
        const FVector B = Screen({Deck.Max.X,Deck.Min.Y,Z});
        const FVector C = Screen({Deck.Max.X,Deck.Max.Y,Z});
        const FVector D = Screen({Deck.Min.X,Deck.Max.Y,Z});
        Stroke(A,B,Ice,1);
        Stroke(B,C,Ice,1);
        Stroke(C,D,Ice,1);
        Stroke(D,A,Ice,1);
    }
    const auto& Points = Preview.Points;
    for (int32 I=0; I<Points.Num(); ++I)
    {
        const FVector Head = Screen(Points[I]);
        const bool bTarget = I==Points.Num()-1;
        if (I) Stroke(Screen(Points[I-1]),Head,Ice,3);
        if (I && !bTarget) Stroke(Head,Screen(Points[I]-Down),Amber,3);
        const float Radius = (bTarget ? 12.f : 6.f)*S;
        DrawRect(Panel,Head.X-Radius,Head.Y-Radius,2*Radius,2*Radius);
        DrawRect(bTarget && !bSnap ? Amber : Ice,Head.X-Radius+2*S,Head.Y-Radius+2*S,2*Radius-4*S,2*Radius-4*S);
    }
    if (Cursor.IsSet() && !bValid && !bSnap)
    {
        const FVector P = Screen(*Cursor);
        for (float Sign : {-1.f,1.f})
            Stroke(P-FVector(7,Sign*7,0)*S,P+FVector(7,Sign*7,0)*S,Alarm,2);
    }
    const float Left = Canvas->SizeX*.5f-222*S;
    DrawRect(Panel,Left,22*S,444*S,74*S);
    const FString Title = FString::Printf(TEXT("STROM   /   %.1f von %.0f m    ·    Masten  %d / %d"),
        Draft.Length()/100.,Draft.Budget/100.,Draft.Points.Num()-2,Draft.MaxPoles);
    DrawText(Title.Replace(TEXT("."),TEXT(",")),Ice,Left+16*S,34*S,GEngine->GetMediumFont(),FontScale);
    const FString Hint = bSnap ? TEXT("[LMT]   Am Außenposten anschließen") :
        bValid ? FString::Printf(TEXT("[LMT]   Mast setzen    ·    danach %.1f m"),Preview.Length()/100.).Replace(TEXT("."),TEXT(",")) :
        Draft.Points.Num()==Draft.MaxPoles+2 ? TEXT("[Enter]   Anschließen oder [RMT]   Zurück") :
        TEXT("Mast auf Steg setzen oder direkt per Enter");
    DrawText(Hint,Text,Left+16*S,63*S,GEngine->GetMediumFont(),FontScale);
}

void ARampHUD::DrawMission(const ARampEncounter& Trial, float S, float FontScale)
{
    const auto& Mission = Trial.GetMission();
    const auto Phase = Trial.GetPhase();
    const bool bReady = Phase == ERampPhase::Ready;
    const bool bDone = Mission.ObjectiveDone();
    const auto* Pilot = Cast<ANachtschichtPilot>(PlayerOwner->GetPawn());
    const bool bChoose = Mission.ChoosingSite() && Trial.AtScanner(Pilot);
    const double Seconds = FMath::Max(0., Mission.Deadline() - Mission.Time);
    const FLinearColor Green(.15f, 1.f, .52f);
    const FLinearColor Color = bDone ? Green : (Seconds <= 10. ? Alarm : Ice);
    UFont* Font = GEngine->GetMediumFont();

    for (int32 I = 0; I < Trial.GetLaunched(); ++I)
    {
        const auto* Enemy = Trial.GetRunners()[I].Actor.Get();
        if (!Enemy->IsAlive()) continue;
        const FVector P = Project(Enemy->GetAimPoint() + FVector(0,0,180));
        if (P.Z <= 0.) continue;
        const float HalfWidth = Enemy->IsBreaker() ? 32.f : 20.f;
        DrawRect(Panel, P.X-(HalfWidth+1)*S, P.Y-6*S, (2*HalfWidth+2)*S, 6*S);
        DrawRect(Enemy->IsBreaker() ? Amber : Alarm, P.X-HalfWidth*S, P.Y-5*S,
                 2*HalfWidth*S*Enemy->GetHealth()/Enemy->GetMaxHealth(), 4*S);
    }

    if (Trial.GetResult().IsSet())
    {
        DrawResults(Trial, S, FontScale);
        return;
    }
    if (Mission.Gondola.bEnabled)
    {
        const auto& Ride = Mission.Gondola;
        const float X = Canvas->SizeX - 346*S;
        const FLinearColor Tint = Ride.bPaused ? Amber : Ice;
        const float H = bReady ? 177 : 321;
        DrawRect(Panel,X,22*S,324*S,H*S);
        DrawRect(Tint,X,22*S,3*S,H*S);
        auto Row = [&](const FString& Value, float Y, FLinearColor Ink)
        {
            DrawText(Value,Ink,X+16*S,Y*S,Font,FontScale);
        };
        Row(TEXT("KONDENSAT    /    SEILBAHN"),36,Tint);
        if (bReady)
        {
            Row(TEXT("Sattel    ·    2 Kondensat → 1 Treibstoff"),66,Text);
            Row(FString::Printf(TEXT("1 Ladung in %d s und Kern halten"),int32(Mission.Deadline())),95,Text);
            Row(TEXT("[X]   Drohne im Kampf    ·    30 s"),125,Ice);
            Row(TEXT("[K]   Zurück zum Probenauftrag"),155,Amber);
            return;
        }
        if (Pilot && Pilot->IsOverview())
        {
            for (bool bSummit : {true,false})
            {
                const FVector Dock = Project(Trial.GetFreightLine()->DockLocation(bSummit));
                if (Dock.Z<=0.) continue;
                const FString Name = bSummit ? TEXT("SATTEL") : TEXT("PUMPGRUND");
                float Width, Height;
                GetTextSize(Name,Width,Height,Font,FontScale*.85f);
                const float Left = Dock.X-Width*.5f;
                const float Top = Dock.Y+96*S;
                if (Top+Height>Canvas->SizeY-120*S || Left<10*S || Left+Width>Canvas->SizeX-10*S) continue;
                DrawRect(Panel,Left-9*S,Top-5*S,Width+18*S,Height+10*S);
                DrawText(Name,Ice,Left,Top,Font,FontScale*.85f);
            }
        }
        const double T = Ride.LegTime();
        const TCHAR* State = Ride.Waiting() ? TEXT("Wartet auf Ladung") : T<Ride.Depart ? TEXT("Beladen") :
            T<Ride.Arrive ? TEXT("Bergfahrt") : T<Ride.Return ? TEXT("Am Sattel") : TEXT("Leerfahrt");
        const double Next = T<Ride.Depart ? Ride.Depart : T<Ride.Arrive ? Ride.Arrive :
            T<Ride.Return ? Ride.Return : Ride.Cycle;
        if (Ride.bPaused) Row(TEXT("Seilbahn angehalten"),65,Tint);
        else if (Ride.Waiting()) Row(State,65,Tint);
        else Row(FString::Printf(TEXT("%s    ·    noch %.1f s"),State,Next-T).Replace(TEXT("."),TEXT(",")),65,Tint);
        DrawRect(Muted,X+19*S,99*S,282*S,2*S);
        DrawRect(Tint,X+(14+280*(1.-Ride.Position()))*S,94*S,12*S,12*S);
        Row(FString::Printf(TEXT("Sattel   %d       Gondel   %d       Tal   %d"),
            Ride.SummitStock(),Ride.Cargo(),Ride.Valley()),119,Text);
        Row(bDone ? TEXT("Geliefert   ·   Kern verteidigen") :
            FString::Printf(TEXT("Lieferfrist    ·    noch %d s"),int32(FMath::CeilToInt(Seconds))),151,bDone ? Green : Color);
        Row(Ride.bPaused ? TEXT("[K]   Seilbahn starten") : TEXT("[K]   Seilbahn anhalten"),179,Amber);
        DrawRect(Muted,X+16*S,207*S,290*S,S);
        const FLinearColor PumpTint = Ride.bPumpOff || Ride.Full() ? Amber : Ice;
        const TCHAR* Pump = Ride.Full() ? TEXT("Puffer voll") : Ride.InPipe() ? TEXT("Im Rohr") :
            Ride.bPumpOff ? TEXT("Aus") : TEXT("Fördert");
        Row(FString::Printf(TEXT("PUMPE    /    %s"),Pump),220,PumpTint);
        Row(FString::Printf(TEXT("Talstation    %d / %d"),Ride.Valley(),Ride.Capacity),247,Text);
        if (!Ride.Full() && (!Ride.bPumpOff || Ride.InPipe()))
            DrawText(FString::Printf(TEXT("+1 in %.1f s"),Ride.Fill-Ride.FillTime).Replace(TEXT("."),TEXT(",")),
                Text,X+198*S,247*S,Font,FontScale);
        for (int32 I=0; I<Ride.Capacity; ++I)
        {
            const float Start = X+(16+I*36)*S;
            DrawRect(FLinearColor(.08,.14,.18),Start,276*S,32*S,9*S);
            const float Fraction = I<Ride.Valley() ? 1.f : I==Ride.Valley() ? Ride.FillTime/Ride.Fill : 0.;
            if (Fraction>0) DrawRect(I<Ride.Valley() ? Ice : Amber,Start,276*S,Fraction*32*S,9*S);
        }
        Row(Ride.bPumpOff ? TEXT("[P]   Pumpe einschalten") : TEXT("[P]   Pumpe ausschalten"),302,PumpTint);

        const auto& R = Ride.Refinery;
        const float Left = Canvas->SizeX*.5f-336*S;
        auto PlantRow = [&](const FString& Value, float Y, FLinearColor Ink)
        {
            DrawText(Value,Ink,Left+18*S,Y*S,Font,FontScale);
        };
        DrawRect(Panel,Left,566*S,420*S,122*S);
        DrawRect(Amber,Left,566*S,3*S,122*S);
        PlantRow(TEXT("RAFFINERIE    /    SATTEL"),577,Amber);
        DrawText(FString::Printf(TEXT("Treibstoff   %d"),Ride.TankFuel()),Amber,Left+282*S,577*S,Font,FontScale);
        PlantRow(FString::Printf(TEXT("Lager   %d       In Arbeit   %d       Vorrat für %.1f s"),
            Ride.SummitStock(),R.InProcess(),Ride.SupplySeconds()).Replace(TEXT("."),TEXT(",")),603,Text);
        DrawRect(FLinearColor(.08,.14,.18),Left+18*S,631*S,384*S,8*S);
        if (R.Progress()>0.) DrawRect(Amber,Left+18*S,631*S,384*S*R.Progress(),8*S);
        const FString Status = R.bPaused ? TEXT("Angehalten") : R.Remaining>0. ?
            FString::Printf(TEXT("+1 Treibstoff in %.1f s"),R.Remaining).Replace(TEXT("."),TEXT(",")) :
            TEXT("Wartet auf Kondensat");
        PlantRow(Status,651,R.bPaused ? Muted : Text);
        DrawText(R.bPaused ? TEXT("[J]   Einschalten") : TEXT("[J]   Anhalten"),
            Amber,Left+267*S,651*S,Font,FontScale);
        const auto& D = Ride.Reserve;
        const int32 Flights = Ride.TankFuel()/D.Cost;
        const float Hangar = Left+430*S;
        const FLinearColor Light = D.Flying() || Flights ? Ice : Muted;
        DrawRect(Panel,Hangar,566*S,242*S,122*S);
        DrawRect(Light,Hangar,566*S,3*S,122*S);
        auto DroneRow = [&](const FString& Value, float Y, FLinearColor Ink)
        {
            DrawText(Value,Ink,Hangar+16*S,Y*S,Font,FontScale);
        };
        DroneRow(TEXT("DROHNENRESERVE"),577,Light);
        DroneRow(FString::Printf(TEXT("Starts   %d    ·    je %d Treibstoff"),Flights,D.Cost),603,Text);
        DrawRect(FLinearColor(.08,.14,.18),Hangar+16*S,631*S,210*S,8*S);
        const double Level = D.Flying() ? D.Remaining/D.Duration : FMath::Min(1.,double(Ride.TankFuel())/D.Cost);
        if (Level>0.) DrawRect(D.Flying() ? Ice : Amber,Hangar+16*S,631*S,210*S*Level,8*S);
        if (D.Flying())
        {
            const TCHAR* PhaseName = D.Defending() ? TEXT("Verteidigt") : D.Remaining<=D.Travel ?
                TEXT("Rückflug") : TEXT("Anflug");
            DroneRow(FString::Printf(TEXT("%s    ·    %.1f s"),PhaseName,D.Remaining).Replace(TEXT("."),TEXT(",")),651,Ice);
        }
        else DroneRow(Flights ? TEXT("[X]   Starten    ·    30 s") :
            FString::Printf(TEXT("Noch %d Treibstoff nötig"),D.Cost-Ride.TankFuel()),651,Light);
        return;
    }
    if (Mission.StationAt)
    {
        DrawProduction(Trial, Pilot, S, FontScale);
        if (Trial.IsRouting()) DrawPowerPlan(Trial,S,FontScale);
        return;
    }

    if (bChoose)
    {
        for (int32 I=0; I<2; ++I)
        {
            const FVector Site = Trial.GetOutpost()->Site(I);
            const bool bSelected = I == Mission.OutpostSite;
            const FLinearColor Tint = !bSelected ? Muted : Trial.GetOutpost()->Clear(I) ? Amber : Alarm;
            const FVector P = Project(Site+FVector(0,0,10));
            if (P.Z <= 0.) continue;
            for (int32 X : {-1,1})
                for (int32 Y : {-1,1})
                {
                    FVector Corner = Site+FVector(X*180.,Y*180.,10);
                    FVector A = Project(Corner);
                    for (FVector Edge : {FVector(-X*135.,0,0), FVector(0,-Y*135.,0)})
                    {
                        FVector B = Project(Corner+Edge);
                        DrawLine(A.X,A.Y,B.X,B.Y,Panel,6*S);
                        DrawLine(A.X,A.Y,B.X,B.Y,Tint,(bSelected ? 4 : 2)*S);
                    }
                }
            DrawRect(Panel,P.X-14*S,P.Y-14*S,28*S,28*S);
            DrawText(I ? TEXT("2") : TEXT("1"), Tint, P.X-5*S, P.Y-9*S, Font, FontScale);
        }
    }
    else if (!bDone && !Mission.BuildStartedAt)
    {
        // Use the same circle as the ground check.
        const FVector Center = Trial.GetScanCenter() + FVector(0,0,8);
        const FVector Mark = Project(Center);
        const float X = FMath::Clamp(float(Mark.X), 100*S, Canvas->SizeX - 100*S);
        const FVector Top = Project(Center + FVector(0,0,550));
        const float Y = FMath::Clamp(float(Top.Y) - 28*S, 213*S, Canvas->SizeY - 122*S);
        if (Mark.Z > 0. && Mark.X > 0 && Mark.X < Canvas->SizeX && Mark.Y > 0 && Mark.Y < Canvas->SizeY)
        {
            constexpr int32 Steps = 72;
            FVector Prev = Project(Center + FVector(Trial.GetScanRadius(),0,0));
            for (int32 I = 1; I <= Steps; ++I)
            {
                const float Angle = I * 2.f * UE_PI / Steps;
                const FVector P = Project(Center + FVector(FMath::Cos(Angle), FMath::Sin(Angle), 0) * Trial.GetScanRadius());
                const bool bFilled = I <= Mission.Scan * Steps / FRampMission::Duration;
                if (bFilled || I % 3)
                {
                    DrawLine(Prev.X, Prev.Y, P.X, P.Y, Panel, 5*S);
                    DrawLine(Prev.X, Prev.Y, P.X, P.Y, bFilled ? Green : Color, 3*S);
                }
                Prev = P;
            }
        }
        else
        {
            const FVector2D Direction = FVector2D(Mark.X - X, Mark.Y - Y).GetSafeNormal();
            const FVector2D Tip = FVector2D(X,Y) + Direction * (FMath::Abs(Direction.X)*55+27)*S;
            const FVector2D Wing(-Direction.Y, Direction.X);
            for (int32 Side : {-1,1})
            {
                const FVector2D End = Tip + (Wing*Side - Direction)*10*S;
                DrawLine(Tip.X, Tip.Y, End.X, End.Y, Color, 4*S);
            }
        }
        DrawRect(Panel, X-64*S, Y-14*S, 128*S, 28*S);
        DrawText(Mission.bOutpost ? TEXT("ERZQUELLE") : TEXT("MESSPUNKT"), Color, X-47*S, Y-8*S, Font, FontScale);
    }

    const float Left = Canvas->SizeX - 346*S;
    const float PanelHeight = bReady ? 168.f : bChoose ? 138.f : 109.f;
    DrawRect(Panel, Left, 22*S, 324*S, PanelHeight*S);
    DrawRect(Color, Left, 22*S, 3*S, PanelHeight*S);
    auto Label = [&](const FString& Value, float Y, FLinearColor Tint)
    {
        DrawText(Value, Tint, Left+16*S, Y*S, Font, FontScale);
    };
    if (bReady)
    {
        Label(Trial.HasBreaker() ? FString::Printf(TEXT("BRECHER   +   %d LÄUFER"),Trial.Total()-1) :
            FString::Printf(TEXT("WELLE   /   %d LÄUFER"), Trial.Total()), 36, Ice);
        if (Mission.bOutpost)
            Label(FString::Printf(TEXT("[N]   Startmunition    ·    %d je Turm"),Mission.StartingRounds()),152,
                Mission.bShortLoad ? Amber : Ice);
        else Label(TEXT("[K]   Gondelauftrag am Pumpgrund"),152,Ice);
        Label(Mission.bOutpost ? TEXT("Außenposten am Gegenhang") : TEXT("Zum Messpunkt am Gegenhang"), 65, Text);
        Label(FString::Printf(TEXT("%s   /   %d s Zeit"), Mission.bOutpost ?
            TEXT("3 s Scan + 5 s Bau") : TEXT("3 s im Kreis bleiben"),int32(Mission.Deadline())),94,Muted);
        Label(Pilot && Pilot->AtDepot() ? (Mission.bOutpost ? TEXT("[E]   Baupaket zurücklegen") :
            TEXT("[E]   Baupaket für Außenposten")) : TEXT("Baupaket an der Basis wechseln"), 123, Amber);
        return;
    }
    const TCHAR* Title = bDone ? TEXT("PROBE GESICHERT") : TEXT("PROBE BERGEN");
    if (Mission.bOutpost)
        Title = Mission.BuildStartedAt ? TEXT("STATION IM BAU") :
            Mission.HasSample() ? TEXT("ERZ VERMESSEN") : TEXT("ERZSCAN   /   3 s");
    Label(Title, 36, Color);
    if (!bDone) DrawText(FString::Printf(TEXT("%02d s"), int32(FMath::CeilToInt(Seconds))), Color,
                         Left+258*S, 36*S, Font, FontScale);
    DrawRect(FLinearColor(.08,.14,.18), Left+16*S, 66*S, 289*S, 8*S);
    const double Progress = Mission.BuildStartedAt ? Mission.BuildProgress() : Mission.Scan/FRampMission::Duration;
    DrawRect(Green, Left+16*S, 66*S, 289*S*Progress, 8*S);
    if (bDone)
    {
        Label(FString::Printf(TEXT("Läufer abgewehrt    /    %d von %d"),
            Trial.Total()-Trial.GetRemaining(), Trial.Total()), 91, Text);
    }
    else if (Mission.AwaitingActivation())
    {
        // The belt itself stays hidden until the whole route is clear.
        if (const auto* Section = Trial.GetConveyor()->OccupiedSection())
        {
            const FVector Size = Section->GetUnscaledBoxExtent();
            auto Corner = [&](int32 X, int32 Y)
            {
                return Project(Section->GetComponentTransform().TransformPosition({X*Size.X,Y*Size.Y,8.-Size.Z}));
            };
            for (int32 Sign : {-1,1})
            {
                const FVector A = Corner(Sign,Sign);
                for (FVector B : {Corner(Sign,-Sign),Corner(-Sign,Sign)})
                {
                    if (A.Z<=0. || B.Z<=0.) continue;
                    DrawLine(A.X,A.Y,B.X,B.Y,Panel,6*S);
                    DrawLine(A.X,A.Y,B.X,B.Y,Alarm,3*S);
                }
            }
            Label(TEXT("Rote Fläche am Band räumen!"),91,Alarm);
        }
        else Label(TEXT("Fundament und Erzfeld räumen!"),91,Alarm);
    }
    else if (Mission.BuildStartedAt)
        Label(FString::Printf(TEXT("Baudrohne    /    %d %%"), int32(Progress*100)),91,Text);
    else if (bChoose)
    {
        const FVector Site = Trial.GetActorTransform().InverseTransformPosition(Trial.GetOutpost()->Site(Mission.OutpostSite));
        const double Travel = AOreConveyor::PredictTravel(Mission.OutpostSite, Site);
        Label(FString::Printf(TEXT("[Q]   %s    /    Band %.1f s"),
            Mission.OutpostSite ? TEXT("2 Felsnische") : TEXT("1 Erzfeld"),Travel).Replace(TEXT("."),TEXT(",")),91,Amber);
        const bool bClear = Trial.GetOutpost()->Clear(Mission.OutpostSite);
        Label(bClear ? TEXT("[E]   Kern, Bohrer und Band bauen") : TEXT("Fundament räumen!"), 120, bClear ? Text : Alarm);
    }
    else if (Mission.HasSample()) Label(TEXT("Zum Bau zurück in den Kreis"), 91, Amber);
    else if (Mission.Scan > 0.) Label(FString::Printf(TEXT("Scan läuft    /    %.1f von 3 s"), Mission.Scan), 91, Text);
    else Label(TEXT("Am Messpunkt 3 s im Kreis bleiben"), 91, Text);
}

void ARampHUD::DrawEquipment(const ANachtschichtPilot& Pilot, float S, float FontScale)
{
    if (Pilot.IsLeaping()) return;
    const auto& Plan = Pilot.GetLeapPlan();
    const auto& Aim = Pilot.GetAim();
    const bool bJump = Pilot.IsPreviewingLeap();
    if (bJump ? !Plan.bHasSurface : !Aim.bValid) return;
    const FVector Point = bJump ? Plan.Landing : Aim.Point;
    const FVector P = Project(Point);
    const float Distance = (bJump ? FVector::Dist2D(Pilot.GetActorLocation(), Point) : Aim.Distance) / 100.f;
    const float Height = (Point.Z - Pilot.GetActorLocation().Z + Pilot.GetSimpleCollisionHalfHeight()) / 100.f;
    const FLinearColor Ready(.14f,1.f,.55f);
    FLinearColor Color = Ice;
    FString Status;
    if (bJump)
    {
        Color = Plan.Check == ELeapCheck::Valid ? Ready : Alarm;
        switch (Plan.Check)
        {
        case ELeapCheck::Valid:    Status = TEXT("LANDUNG FREI"); break;
        case ELeapCheck::NoFloor:  Status = TEXT("KEIN HALT"); break;
        case ELeapCheck::TooNear:  Status = TEXT("ZU NAH"); break;
        case ELeapCheck::TooFar:   Status = TEXT("ZU WEIT"); break;
        case ELeapCheck::TooHigh:  Status = TEXT("HÖHENLIMIT"); break;
        case ELeapCheck::Blocked:  Status = TEXT("WEG BLOCKIERT"); break;
        case ELeapCheck::Cooling:  Status = TEXT("LÄDT"); break;
        case ELeapCheck::Airborne: Status = TEXT("IN DER LUFT"); break;
        }
        for (int32 I = 1; I < Plan.Arc.Num(); ++I)
        {
            const FVector A = Project(Plan.Arc[I-1]), B = Project(Plan.Arc[I]);
            DrawLine(A.X,A.Y,B.X,B.Y,Panel,5*S);
            DrawLine(A.X,A.Y,B.X,B.Y,Color,2*S);
        }
        FVector Prev = Project(Point + FVector(100,0,0));
        for (int32 I = 1; I <= 32; ++I)
        {
            const double T = I * UE_PI / 16.;
            const FVector Next = Project(Point + FVector(100*FMath::Cos(T),100*FMath::Sin(T),0));
            DrawLine(Prev.X, Prev.Y, Next.X, Next.Y, Color, 3*S);
            Prev = Next;
        }
    }
    else
    {
        if (Aim.bFar) { Color = Amber; Status = TEXT("ZU WEIT"); }
        else if (Aim.bBlocked) { Color = Alarm; Status = TEXT("BLOCKIERT"); }
        else if (Aim.Target.IsValid()) { Color = Ready; Status = TEXT("LÄUFER"); }
        if (Aim.Target.IsValid() || !Status.IsEmpty())
        {
            for (float Sign : {-1.f,1.f})
            {
                DrawLine(P.X+Sign*10*S, P.Y, P.X+Sign*22*S, P.Y, Color, 3*S);
                DrawLine(P.X, P.Y+Sign*10*S, P.X, P.Y+Sign*22*S, Color, 3*S);
            }
        }
        if (Status.IsEmpty()) return;
    }
    const FString Info = FString::Printf(TEXT("%s    %.1f m    H %+.1f m"), *Status, Distance, Height);
    UFont* Font = GEngine->GetMediumFont();
    float Width, TextHeight;
    GetTextSize(Info, Width, TextHeight, Font, FontScale*.92f);
    // Keep the range label clear of the combat and construction readouts.
    const float Margin = P.Y < 405*S ? 383*S : 16*S;
    const float Left = FMath::Clamp(float(P.X)-Width*.5f, Margin, Canvas->SizeX - Width - 16*S);
    const float Top = FMath::Clamp(float(P.Y)+35*S, 12*S, Canvas->SizeY - 103*S);
    DrawRect(Panel, Left-9*S, Top-6*S, Width+18*S, 28*S);
    DrawText(Info, Color, Left, Top, Font, FontScale*.92f);
}
