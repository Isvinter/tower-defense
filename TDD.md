# NACHTSCHICHT · Technischer Entwurf

**Arbeitsstand 0.12 · 26. Dezember 2026**

[Spielidee und Regeln](GDD.md) · [Aufgaben und Wiedereinstieg](ROADMAP.md)

## Erste spielbare Fassung

**Kann ich mich auf meine Feuerstellungen verlassen, während ich am Gegenhang eine Probe nehme?** Die erste Karte `L_Rampe` bildet das Gelände für diesen Versuch ab. Kern, Messpunkt und vier orange Bauplätze sind Platzhalter. Die Spielregeln und Werte im Entwurf sind noch zu erproben.

### Die Karte aus einfachen Körpern

Ein Tal führt hinter einer Felsrippe zu einer Rampe. Am oberen Ende steht der Kern hinter einem vorplatzierten, zerstörbaren Mauerstück. Dieser Engpass heißt auf der Testkarte „Tor“. Vom Kern führt ein separater Fußweg zum Messpunkt. Die Kamera blickt von schräg oben auf die Rampe. Vom Messpunkt aus bleibt die Stellung sichtbar. Erst die Höhe und die Felsrippe testen, dann die Kamera drehbar machen.

| Platz | Soll sehen | Soll verdeckt sein |
|---|---|---|
| A · Oberkante | Fernen Zulauf | Fuß der eigenen Klippe |
| B · Oberkante gegenüber | Rampenmitte und Klippenfuß | Teil des Zulaufs hinter der Felsrippe |
| C · Tal | Nahbereich hinter der Felsrippe | Kuppe der Rampe |
| D · Tor | Letzten Abschnitt vor der Mauer | Fernen Zulauf |

Die drei Schlüsselpunkte für den ersten Test sind der ferne Zulauf, der Klippenfuß und das Tor. Die Vorschau zeigt auch bei leerer Karte, welche dieser Stellen eine Kanone erreichen würde. Der Pilot soll vom Kern aus in ungefähr 10–15 Sekunden am Messpunkt sein. Eine Rettung nach dem Scan braucht einen entsprechend langen Anmarsch der letzten Gegner.

### Wer entscheidet was?

| Baustein | Verantwortung im ersten Versuch |
|---|---|
| Rundensteuerung | Hält die aktuelle Phase, die zwei gewählten Plätze, die Uhr und das Ergebnis. Startet die Läufer nach einer festen Liste. |
| Pilot | Bewegt sich relativ zur Kamera, zielt, schießt, springt und scannt. Eine einfache Figur mit erkennbarem Waffenarm genügt. |
| Route und Läufer | Die Route enthält Wegpunkte und Streckenlängen. Ein Läufer folgt ihnen, hält an der intakten Mauer und greift danach den Kern an. |
| Turm und Bauplatz | Ein Platz liefert die Position des Geschützrohrs. Der Turm wählt das am weitesten vorgerückte erreichbare Ziel. Bei Gleichstand entscheidet die Reihenfolge der Läufer. |
| Mauer und Kern | Verwalten Trefferpunkte und melden ihre Zerstörung genau einmal. Eine zerstörte Mauer sperrt weder Weg noch Beschuss. |
| Anzeige | Liest Kernzustand, verbliebene Läufer, Scanfortschritt und Ergebnis. Sie ändert keine Spielregeln. |

**Gemeinsame Sichtprüfung.** Von der Rohrmündung aus Entfernung zum Zielpunkt prüfen. Dann einen geraden Strahl zur Körpermitte schicken. Fels und feste Bauteile blockieren ihn. Die Vorschau verwendet dieselbe Prüfung an Punkten entlang der Route in Höhe der Läufermitte. Der erste Versuch ignoriert gegenseitige Deckung zwischen Läufern. Die spätere Elite mit Schild benötigt eine eigene Deckungsregel.

**Grenze des ersten Versuchs.** Zwei identische Maschinenkanonentürme sofort auf vier vorgegebenen Plätzen aufstellen. Strom, Magazine und Material stehen für diesen Versuch ausreichend bereit. Die Mauer steht vor Beginn. Die Läufer greifen den Piloten auf dem Seitenpfad noch nicht an. Treffer wirken sofort. Für die ersten Versuche genügen Blueprints, wenige Werte an einer Stelle und ein Neuladen der Testkarte für den Neustart.

### Rundenablauf

1. **Planung.** Zwei verschiedene Plätze auswählen. Bis zum Start bleiben die Läufer und beide Uhren angehalten.
2. **Angriff.** Ein Startsignal aktiviert die vorgegebene Welle und das 60-Sekunden-Fenster für die Probe. Für die erste Abstimmung zwölf Läufer mit je drei Sekunden Abstand testen. Der erste erscheint sofort, der letzte nach 33 Sekunden. Der Messpunkt verlangt drei zusammenhängende Sekunden im Radius. Ein Verlassen vor Abschluss setzt nur den laufenden Scan zurück.
3. **Auswertung.** Zuerst Kernschaden und Scanabschluss des aktuellen Schritts verbuchen. Ein zerstörter Kern hat Vorrang. Ein bei Sekunde 60 abgeschlossener Scan zählt. Ohne Probe nach Ablauf des Fensters endet der Versuch erfolglos. Mit Probe läuft der Kampf weiter, bis auch der letzte angekündigte Läufer erschienen und besiegt ist. Ist die Welle früher besiegt, bleibt der Messpunkt bis zum Ablauf aktiv.
4. **Neustart.** Wieder zur Platzwahl mit voller Mauer, intaktem Kern, leerer Gegnerliste und zurückgesetztem Scanner. Keine alten Schüsse oder zeitversetzten Gegnerstarts übernehmen.

### Vergleich mit sechs Aufstellungen

**Schritt 1h · 25. Dezember 2026.** Bei zwölf Läufern mit jeweils 70 Trefferpunkten halten drei Aufstellungen den Kern ohne Hilfe. Der Pilot läuft bei jedem Versuch mit denselben Tasteneingaben über beide Stegabschnitte. Nach dem Scan beobachtet er den Kampf vom Messpunkt aus. Nur in der letzten Zeile kehrt er mit zwei Sprüngen zurück und feuert auf den letzten Läufer.

Alle Zeiten zählen ab Angriffsbeginn bei 60 simulierten Bildern pro Sekunde. Die Nummer hinter dem Torbruch bezeichnet den Läufer in Startreihenfolge, der den letzten Biss am Tor setzt. „Am Kern“ zählt jeden Läufer beim ersten Erreichen der Angriffsposition, auch wenn er vor seinem ersten Biss fällt.

| Plätze | Probe | Sicht am Tor | Torbruch | Erster am Kern | Am Kern | Ende | Kern von 100 |
|---|---|---|---|---|---|---|---|
| A+B | 15,23 s | 2/2 | 44,23 s · #11 | 47,65 s | 1 | 49,87 s | 60 |
| A+C | 15,23 s | 1/2 | 42,79 s · #10 | 44,98 s | 3 | 53,17 s | 0 |
| A+D | 15,23 s | 2/2 | 44,20 s · #11 | 46,38 s | 2 | 49,76 s | 80 |
| B+C | 15,23 s | 1/2 | 38,93 s · #9 | 42,03 s | 2 | 49,45 s | 0 |
| B+D | 15,23 s | 2/2 | 43,87 s · #11 | 46,05 s | 2 | 50,35 s | 60 |
| C+D | 15,23 s | 1/2 | 39,77 s · #9 | 41,95 s | 3 | 50,80 s | 0 |
| A+C mit Pilot | 15,23 s | 1/2 | 42,79 s · #10 | 44,98 s | 3 | 51,13 s | 40 |

**Was bewirkt ein einzelner Umbau?** Von A+C zu A+D bleibt die Westkante besetzt. Der Talplatz C erreicht die Kuppe nicht. Mit D haben beide Kanonen freie Sicht auf den Prüfpunkt am Tor. Das Tor fällt 1,41 s später und der Kern kassiert nur einen Biss. Die Zahl der Ankünfte allein erklärt den Schaden nur teilweise. Bei A+B kommt ein einziger Läufer durch, der zweimal zubeißt.

**Zeit zum Eingreifen.** Bei A+C vergehen zwischen Probe und Torbruch 27,56 s, danach bleiben 10,38 s bis zur Zerstörung des Kerns. Zwei Treffer aus einer Salve retten den Kern 2,04 s vor diesem Zeitpunkt. Das ist der gemessene Vorsprung des [Rettungsversuchs](Nachtschicht/Source/Nachtschicht/Tests/InterventionTest.cpp). Der spätestmögliche Schuss wurde nicht ermittelt.

**Abstimmung.** Die Werte bleiben für die erste Rampe erhalten. Die drei Paare mit C verlieren ohne Hilfe, obwohl C im Einzeltest früh zum Abschuss beiträgt. Für die nächste Karte sollte der Talplatz einen eigenen Vorteil bekommen, etwa freie Sicht auf einen zweiten Anmarschweg. Bei einer einzigen festen Welle ist die Wahl sonst nach wenigen Versuchen gelöst.

**Auswertung im Spiel.** Die [Rundensteuerung](Nachtschicht/Source/Nachtschicht/RampEncounter.cpp) hält das Ergebnis der abgeschlossenen Welle und das der vorherigen Welle in dieser Spielsitzung fest. **R** behält den letzten Abschluss auch bei einem späteren Abbruch. Ein verpasstes Scanfenster zählt als Abschluss, der Einzeltest bleibt außen vor. Die [Anzeige](Nachtschicht/Source/Nachtschicht/RampHUD.cpp) übernimmt „Sicht am Tor“ aus der Bauvorschau. Der Wert beschreibt die freie Schusslinie zum Prüfpunkt bei ausgerichtetem Rohr. Ladepausen und Drehzeit können den tatsächlichen Beschuss verzögern.

**Wiederholung.** Bei 30, 60 und 120 simulierten Bildern pro Sekunde ergab [Nachtschicht.Wave.Pairs](Nachtschicht/Source/Nachtschicht/Tests/WaveTest.cpp) identische Kampfwerte. Die Probe war je nach Eingabeschritt nach 15,20 s, 15,23 s oder 15,25 s gesichert. Der Vulkan-Lauf bestätigte alle sechs Zeilen ohne Pilotenfeuer. Mit folgendem Aufruf entsteht beim Wechsel von A+C auf A+D die Aufnahme `Nachtschicht/Saved/Screenshots/LinuxEditor/RampComparison.png`.

```bash
~/UnrealEngine/Engine/Binaries/Linux/UnrealEditor ~/Coding/tower-defense/Nachtschicht/Nachtschicht.uproject \
  -game -RenderOffScreen -ResX=1440 -ResY=810 -unattended -nosound -noanalytics -NoLiveCoding \
  -UseFixedTimeStep -fps=60 -ComparisonScreenshots -ExecCmds="Automation RunTests Nachtschicht.Wave.Pairs;Quit"
```

Wenn alle sechs Aufstellungen gewinnen, zuerst die tatsächlich beschossenen Abschnitte vergleichen. Bei identischen Feuerbereichen Felsen und Plätze verschieben. Bei klar unterschiedlichen Bereichen die Welle schrittweise verdichten. Bei sechs Niederlagen prüfen, ob der Turm freie Ziele erkennt und die Mauer lange genug hält. Pro Vergleich nur eine Variable ändern.

## Ausbau nach dem ersten Spieltest

| Ab Meilenstein | Technische Entscheidung | Prüffall |
|---|---|---|
| 2 · Befestigung | Pro Terrasse Rasterkoordinaten plus Ebenenkennung speichern. Bauplatz reservieren und Route blockieren sind zwei getrennte Zustände. | Ein Hologramm lässt Läufer durch. Erst mit dem fertigen Segment ändern sich Vorschau und Weg. |
| 2 · Wege | Zunächst zwei bekannte Wege anhand von Laufzeit und erwarteter Durchbruchsdauer vergleichen. Nach Fertigstellung oder Zerstörung betroffene Wegabschnitte neu bewerten. | Bei geschlossener Mauer greift der Läufer eine erreichbare Blockade an. Er bleibt nicht am letzten Wegpunkt stehen. |
| 3 · Außenposten | Lager, Leitungen und Fracht über beständige Kennungen verbinden. Mengen bei Abfahrt aus dem Lager in die Fahrt übertragen und bei Ankunft genau einmal gutschreiben. | Eine Fahrt mit acht Erz speichern und laden. Zielbestand, Ursprung und Fracht ergeben zusammen weiterhin acht Erz, solange keine Produktion läuft. |
| 4 · Versorgung | Nach Leitungsbruch zusammenhängende Netzteile ermitteln. Je Teil Erzeugung, priorisierte Verbraucher und lokale Reserve berechnen. | Der Akku am Pumpgrund liefert bei 3 kWh und 120 kW rechnerisch 90 Sekunden Strom. Ein abgetrenntes Netz kann keine entfernte Reserve nutzen. |
| 5 · Demo | Kalender, Freischaltungen und Forschungsaufträge unabhängig von der Benutzeroberfläche speichern. | Stufe II bleibt nach Unterbrechung der ersten Erzlieferstrecke verfügbar. |

<a id="linux-check"></a>

## Linux-Prüfung vom 25. Dezember 2026

| Bereich | Ergebnis |
|---|---|
| Installation | Unreal Engine 5.9.0, Build 61469031, vorkompiliertes Paket unter `~/UnrealEngine`, in `Install.ini` als `UE_5.9` registriert. Ubuntu 26.04.1 LTS, x86-64. |
| Grafik | Erster grafischer Spieltest auf `L_Rampe` im Editor mit RTX 5090, Treiber 615.71.09 und Vulkan SM6. Raytracing war im Projekt deaktiviert (`r.RayTracing=0`). Der Test mit freier Kamera lief subjektiv sehr flüssig. Bildzeiten und Leistung unter Gegnerlast wurden noch nicht gemessen. |
| Werkzeuge | Linux-SDK v26 mit Clang 20.1.8 und .NET SDK 10.0.203 aus dem Engine-Paket. Git 2.53.0 und Git LFS 3.7.1 sind vorhanden. |
| C++ und Blueprint | `NachtschichtEditor Linux Development` kompiliert. Der Editor lädt das Modul und die Karte. Der Spielmodus mit `-game` startet auf `L_Rampe` und verwendet `BP_NachtschichtGameMode`, abgeleitet von `ANachtschichtGameMode`. |
| Karte | Unreal meldet beim Map Check 0 Fehler und 0 Warnungen. Geprüft wurden die Höhen der Rampe und des Stegs sowie zwei Sichtlinien. Die Felsrippe blockiert einen Schuss quer durchs Tal. Ein Strahl vom Rand des Messpunkts erreicht den Kern. |
| Linux-Spielziel | Das [Linux-Paket aus Schritt 1i](#linux-paket) startet direkt auf der Rampe. Alle acht Projekttests liefen im verpackten Spiel erfolgreich. |

**Editor auf Englisch umstellen.** Bei geschlossenem Editor einmal `python3 ~/Coding/tower-defense/tools/ue-english.py` ausführen. Das [Hilfsskript](tools/ue-english.py) sichert die vorhandene `EditorSettings.ini` und setzt Sprache und Gebietsschema für Unreal Editor 5.9 auf `en-US`. Ubuntu bleibt unverändert. Im isolierten Test hat der Editor die Einstellungen beim nächsten Start aus der Datei übernommen. Alle 434 Starttests bestanden. Für einen einzelnen Start genügt der Parameter `-culture=en-US`.

**C++ unter Linux.** G++ 15.2 und Ubuntu Clang 21.1.8 haben jeweils ein kleines C++20-Programm übersetzt und ausgeführt. In dieser Shell verweist `clang++` zunächst auf die Swift-Toolchain. Unreal verwendet beim Build sein eigenes Clang 20.1.8. Die Systemvorgabe kann bleiben.

**Kompilieren und starten.** Nach einem frischen Klon oder Änderungen am C++-Code bei geschlossenem Editor ausführen. Für einen normalen Start genügt der [Startbefehl in der Roadmap](ROADMAP.md).

```bash
project="$HOME/Coding/tower-defense/Nachtschicht/Nachtschicht.uproject"
"$HOME/UnrealEngine/Engine/Build/BatchFiles/Linux/Build.sh" NachtschichtEditor Linux Development -Project="$project" &&
"$HOME/UnrealEngine/Engine/Binaries/Linux/UnrealEditor" "$project" -culture=en-US
```

**Geländetest wiederholen.** Der [Prüflauf](tools/check-ramp.py) startet im Editor auf der Standardkarte und beendet den Editor anschließend. Die Messpunkte sind in Zentimetern angegeben. Bei einer beabsichtigten Änderung des Streckenverlaufs die Koordinaten im Test mit anpassen.

```bash
cd ~/Coding/tower-defense &&
~/UnrealEngine/Engine/Binaries/Linux/UnrealEditor "$PWD/Nachtschicht/Nachtschicht.uproject" \
  -nullrhi -unattended -nosound -EnablePlugins=PythonScriptPlugin,EditorScriptingUtilities \
  -ExecutePythonScript="$PWD/tools/check-ramp.py" -stdout
```

In der Prüfumgebung liefen die Builds mit `-NoUBA` und der Editor mit einem temporären lokalen Cache. Die Sandbox sperrt Netzwerkdienste und den GPU-Zugriff. Auf dem Entwicklungsrechner lief auch der anschließende grafische Test mit Pilot und Verfolgerkamera sehr flüssig. Steuerung und Erscheinungsbild des Exoskeletts überzeugten im ersten Spieltest. Die Zoomgrenzen bleiben bis zum Test im Kampf vorläufig.

### Pilot und Kamera · Schritt 1b

[ANachtschichtPilot](Nachtschicht/Source/Nachtschicht/NachtschichtPilot.cpp) ist der Standardcharakter von `BP_NachtschichtGameMode`. Die Eingaben liegen im [Mapping-Kontext IMC_Pilot](Nachtschicht/Content/Input). WASD bewegt den Piloten entlang der Kameraachsen. Beim Laufen dreht sich der Anzug in Bewegungsrichtung. Die Perspektivkamera blickt 50° nach unten, hat 36° horizontalen Bildwinkel und folgt leicht verzögert. Das Mausrad ändert den Abstand zwischen 18 und 220 Metern. Startabstand sind 61 Meter.

Das [Exoskelett](Nachtschicht/Source/Nachtschicht/Exosuit.cpp) besteht aus beweglichen Grundkörpern. Der Schritt folgt der Laufgeschwindigkeit. Greifer und Kanone zeigen die Ausrichtung an. Die Kollision übernimmt eine 3,50 m hohe Kapsel mit 92 cm Radius. Der Pilot läuft bis zu 5,6 m/s und kann 65 cm hohe Stufen überwinden. Die Karte setzt `Kill Z` auf −600 cm. Darunter kehrt der Pilot zum Startpunkt zurück.

**Automatischer Laufversuch.** [Nachtschicht.Pilot.Route](Nachtschicht/Source/Nachtschicht/Tests/PilotTest.cpp) simuliert WASD und Mausrad in einer eigenen Spielsitzung. Der Test prüft den Weg über beide Stegabschnitte und zurück, Kameradämpfung, Zoom, Sturz, Rampenaufstieg und seit Schritt 1c die Kollision am geschlossenen Tor. Beim maximalen Herauszoomen liegen Kern und Rampenkuppe vom Messpunkt aus im berechneten 16:9-Bildausschnitt. Beide Sichtstrahlen sind frei.

| Simulationsschritte pro Sekunde | Hinweg | Hin- und Rückweg |
|---|---|---|
| 30 | 11,97 s | 23,93 s |
| 60 | 11,98 s | 23,97 s |
| 120 | 11,99 s | 24,01 s |

Alle drei Durchläufe bestanden ohne Grafikausgabe. Die Zeiten beziehen sich auf die simulierte Spielzeit. Zum Wiederholen nach dem Editor-Build im Terminal ausführen.

```bash
~/UnrealEngine/Engine/Binaries/Linux/UnrealEditor ~/Coding/tower-defense/Nachtschicht/Nachtschicht.uproject \
  -game -nullrhi -unattended -nosound -UseFixedTimeStep -fps=60 -stdout \
  -ExecCmds="Automation RunTests Nachtschicht.Pilot.Route;Quit"
```

### Erster Läufer · Schritt 1c

Auf `L_Rampe` enthält der Actor `NS_Ansturm` die Route und die beiden Angriffsziele. Die acht Punkte des Splines beschreiben einen 64,43 m langen Weg. Die letzten beiden Punkte sind die Bisspositionen am Tor und am Kern. Nach einem Umbau der Karte diese Punkte an die neuen Bauwerke anpassen.

Die [Angriffssteuerung](Nachtschicht/Source/Nachtschicht/RampEncounter.cpp) führt den [Läufer](Nachtschicht/Source/Nachtschicht/AlienRunner.cpp) mit 4,4 m/s über den vorgegebenen Weg. Jeder Biss kostet 1,1 Sekunden und verursacht 20 Schaden. Das Tor hält vier Treffer aus, der Kern fünf. Beim Durchbruch verschwinden die mittleren Mauersegmente samt Kollision. Die beiden Pfosten bleiben stehen. Der Pilot kann den Läufer in dieser Runde weder aufhalten noch verletzen.

Die [Anzeige](Nachtschicht/Source/Nachtschicht/RampHUD.cpp) zeigt Angriffsphase und Trefferpunkte an. Die Leertaste startet einen bereitstehenden Läufer. **F** wechselt die Kamera, **R** stellt Pilot, Läufer, Tor und Kern ohne Kartenwechsel an ihre Ausgangspositionen zurück. Der Mausradzoom bleibt erhalten.

Der [automatisierte Angriffstest](Nachtschicht/Source/Nachtschicht/Tests/RunnerTest.cpp) schaltet seit Schritt 1d den Turm vor dem Start ab. Er prüft unter anderem einen Abbruch nach dem ersten Biss, die Kollision vor und nach dem Durchbruch sowie einen Neustart nach der Niederlage. Bei 30, 60 und 120 Simulationsschritten pro Sekunde fiel das Tor jeweils nach 16,87 Sekunden. Der Kern fiel nach 24,55 bis 24,57 Sekunden.

```bash
~/UnrealEngine/Engine/Binaries/Linux/UnrealEditor ~/Coding/tower-defense/Nachtschicht/Nachtschicht.uproject \
  -game -nullrhi -unattended -nosound -UseFixedTimeStep -fps=60 -stdout \
  -ExecCmds="Automation RunTests Nachtschicht.Runner.Breach;Quit"
```

### Erster Maschinenkanonenturm · Schritt 1d

Auf Platz B steht der [Turm](Nachtschicht/Source/Nachtschicht/Autocannon.cpp) `NS_Turm_B`. Die Felsrippe wurde um 1,15 m in negativer X-Richtung versetzt und von −22° auf 15° gedreht. Zuvor ließ sie von allen vier Bauplätzen die Sicht auf den Läufer frei.

Der Turm dreht sich mit bis zu 135° pro Sekunde. Die Reichweite beträgt 45 m ab der ausgerichteten Mündung. Eine Salve besteht aus drei Schüssen im Abstand von 0,14 Sekunden. Nach dem dritten Schuss folgen 1,45 Sekunden Ladepause. Jeder Treffer zieht sofort 5 der 100 Trefferpunkte ab. Die Werte lassen sich am Turm unter `Weapon` ändern.

`CheckShot` prüft die Strecke vom Drehpunkt bis zur ausgerichteten Mündung und von dort zur Körpermitte des Läufers über `Visibility`. Der Zielpunkt liegt fest 96 cm über der Route, gemessen entlang der Hochachse des Läufers. So kann die Laufanimation an einer Felskante keine kurzen Schussfenster erzeugen. Der Pilot blockiert die Schusslinie in diesem Versuch nicht.

**B** zeigt die Route, **F** folgt dem Läufer. WASD kehrt zum Piloten zurück. **T** schaltet den Turm nur vor dem Start um. **R** stellt die Trefferpunkte wieder her, setzt das Geschütz zurück und behält die Wahl für den nächsten Versuch bei.

Der [automatisierte Turmtest](Nachtschicht/Source/Nachtschicht/Tests/TurretTest.cpp) prüft die Sicht von der Mündung bei jedem Schuss, den blockierenden Felsen, die Trefferpunkte während der Deckung, den Sieg und den Neustart. Alle Zeiten sind Sekunden ab Angriffsbeginn.

| Simulationsschritte/s | Erster Treffer | Deckung | Vierter Treffer | Sieg mit 20 Treffern |
|---|---|---|---|---|
| 30 | 0,27 | 1,23–3,13 | 3,17 | 11,93 |
| 60 | 0,27 | 1,22–3,13 | 3,17 | 11,95 |
| 120 | 0,26 | 1,21–3,12 | 3,16 | 11,94 |

Der Läufer behielt in Deckung 85 Trefferpunkte. Tor und Kern blieben unbeschädigt. Ohne Turm fiel der Kern im Kontrolllauf bei 60 Schritten/s nach 24,55 Sekunden. Der Grafiktest mit Vulkan auf der RTX 5090 bei 1440 × 810 ergab dieselben Kampfzeiten wie der Durchlauf bei 60 Schritten/s ohne Grafik. Die feste Schrittweite erlaubt keine Aussage zur Bildrate. Der Schusston ist noch im Spiel zu beurteilen.

```bash
~/UnrealEngine/Engine/Binaries/Linux/UnrealEditor ~/Coding/tower-defense/Nachtschicht/Nachtschicht.uproject \
  -game -RenderOffScreen -ResX=1440 -ResY=810 -unattended -nosound -noanalytics \
  -NoLiveCoding -UseFixedTimeStep -fps=60 -RampScreenshots \
  -ExecCmds="Automation RunTests Nachtschicht.Turret.Cover;Quit"
```

### Platzwahl und Schussfelder · Schritt 1e

Die [Bauplanung](Nachtschicht/Source/Nachtschicht/RampEncounter.cpp) startet mit vier leeren Bauplätzen. Auf `NS_Ansturm` verweist `Turrets` in der Reihenfolge A bis D auf vier vorbereitete Geschütze. Nur ausgewählte Türme sind sichtbar, haben Kollision und können feuern. Beim Verschieben eines Bauplatzes im Editor die Markierungen und das zugehörige Geschütz gemeinsam versetzen.

Mit **1–4** oder einem Klick auf den Bauplatz oder die entsprechende Zeile einen Turm setzen oder entfernen. Die Leertaste startet erst bei genau zwei belegten Plätzen. Im Angriff ist die Aufstellung gesperrt. **R** öffnet die Planung mit derselben Auswahl und zurückgesetzten Geschützen. **T** schaltet vor dem Start beide Geschütze gemeinsam um. Der Einzeltest aus Schritt 1d deaktiviert gezielt A und lässt B allein feuern.

Die [Vorschau](Nachtschicht/Source/Nachtschicht/RampHUD.cpp) zeigt beim Überfahren einer Zeile die Sicht des einzelnen Turms. Außerhalb der Bedienelemente zeigt die Linie die gemeinsame Abdeckung. Türkis steht für ein Geschütz, Orange für zwei, Rot gestrichelt für eine Lücke. Die Balken unter den Plätzen zeigen die Reichweite entlang des Weges vom Zulauf bis zum Tor. Die Vorschau beschreibt die Schusslinie bei ausgerichtetem Rohr. Drehzeit und Ladepausen können einen Treffer verzögern.

`RefreshPlan` ermittelt die Körpermitte entlang der Route alle 25 cm oder feiner mit derselben Ausrichtung wie beim laufenden Gegner. Für jeden Punkt fragt es `CheckShot` an allen vier Geschützen ab und speichert das Ergebnis. Die drei Prüfpunkte liegen exakt auf den Splinepunkten 0, 3 und 6. Die Anzeige liest nur die gespeicherten Werte. Nach einem Umbau oder Neustart berechnet die Rundensteuerung sie neu.

| Platz | Zulauf | Klippenfuß | Tor | Grund für die Position |
|---|---|---|---|---|
| A · Westkante | frei | verdeckt | frei | Weiter westlich vergrößert sich der tote Winkel unter der Kante. |
| B · Ostkante | frei | frei | frei | Die Felsrippe verdeckt einen Abschnitt zwischen Zulauf und Klippenfuß. |
| C · Tal | frei | frei | verdeckt | Näher an der Westkante verliert der Turm die Sicht auf die Kuppe. |
| D · Tor | außer Reichweite | verdeckt | frei | Die vorgezogene Stellung lässt den Blick vom Messpunkt zum Kern und die Schusslinie am Torpfosten vorbei frei. |

Der [Platzierungstest](Nachtschicht/Source/Nachtschicht/Tests/PlacementTest.cpp) überprüft pro Aufstellung beide Kanonen an allen drei Punkten mit einem separat platzierten Läufer. So lässt sich auch der Schuss am Tor testen, wenn der bewegliche Läufer schon vorher fällt. In allen 36 Fällen stimmten Vorschau und tatsächlicher Treffer oder ausbleibender Schuss überein. Der Test prüft außerdem das Platzlimit, einen vom Piloten besetzten Bauplatz, die Sperre während des Angriffs und den Neustart.

| Plätze | Sieg bei 60 Schritten/s | Treffer je Turm in Platzreihenfolge |
|---|---|---|
| AB | 6,77 s | 9 + 11 |
| AC | 5,47 s | 9 + 11 |
| AD | 8,58 s | 11 + 9 |
| BC | 5,47 s | 9 + 11 |
| BD | 7,52 s | 12 + 8 |
| CD | 7,20 s | 14 + 6 |

Alle sechs Paare stoppten den einzelnen Läufer bei 30, 60 und 120 Simulationsschritten pro Sekunde. Bei AD verlieren beide Geschütze am Klippenfuß die Sicht. Ein Wechsel von D nach C schließt die Lücke und verkürzt den Kampf bei 60 Schritten/s um 3,11 Sekunden. Im Wellentest aus Schritt 1f kehrt sich der Vorteil um. Dort wird die Deckung vor dem Kern wichtiger.

Der Grafiktest auf der RTX 5090 prüft zusätzlich simulierte Klicks in der Liste und auf der Karte. `-PlanScreenshots` legt die Spielbilder in `Nachtschicht/Saved/Screenshots/LinuxEditor` ab.

```bash
~/UnrealEngine/Engine/Binaries/Linux/UnrealEditor ~/Coding/tower-defense/Nachtschicht/Nachtschicht.uproject \
  -game -RenderOffScreen -ResX=1440 -ResY=810 -unattended -nosound -noanalytics \
  -NoLiveCoding -UseFixedTimeStep -fps=60 -PlanScreenshots \
  -ExecCmds="Automation RunTests Nachtschicht.Placement.AllPairs;Quit"
```

### Welle und Probe · Schritt 1f

Die [Rundensteuerung](Nachtschicht/Source/Nachtschicht/RampEncounter.cpp) startet mit **Leertaste** den ersten Läufer und das Scanfenster. Die Welle ist der Standard. **V** wechselt in der Planung zum Einzeltest aus Schritt 1e mit 100 Trefferpunkten und ohne Scanauftrag. **R** behält Modus, Bauplätze und Schalterstellung der Türme bei. Es setzt alle Gegner, Schüsse, Strukturen und Uhren zurück. Der Läufer am Start ist während der Planung eine Vorschau.

**Angriff.** Zwölf Läufer starten im Abstand von drei Sekunden. Der letzte erscheint bei Sekunde 33. Die Figuren werden vor dem ersten Angriff erzeugt und bei einem Neustart wiederverwendet. Auf dem festen Weg halten die Läufer hintereinander mindestens 4,05 m Abstand. Nur der vorderste beißt. Jede Kanone prüft die lebenden Gegner in Startreihenfolge und wählt den vordersten mit freier Schusslinie. **F** folgt dem führenden Läufer und wechselt bei dessen Tod zum nächsten. Die normale Welle verarbeitet Bewegung, Bisse und Schüsse in festen Schritten von 1/120 s. Der Einzeltest behält seine bisherige Zeitsteuerung.

**Probenentnahme.** Der Messpunkt liegt bei `(3210, -2010, 800)` relativ zu `NS_Ansturm`. Beim Versetzen des Masts auch `ScanCenter` im Actor anpassen. Im Umkreis von 4,50 m muss der Pilot drei Sekunden am Boden auf Höhe des Plateaus bleiben. Die Markierung und die Abfrage verwenden denselben Mittelpunkt und Radius. Bei einer Unterbrechung verfällt der angefangene Scan. Die geborgene Probe bleibt erhalten.

**Ergebnis.** Die Probe muss spätestens bei Sekunde 60 gesichert sein. Ein zerstörter Kern entscheidet auch bei gleichzeitigem Scanabschluss gegen den Spieler. Eine früh abgewehrte Welle lässt das Scanfenster offen. Ist die Probe geborgen, darf der Kampf länger dauern. Erst nach dem letzten angekündigten Gegner und mit intaktem Kern ist der Auftrag erfüllt.

**Abstimmung.** Bei 100 Trefferpunkten pro Läufer fiel in allen sechs Aufstellungen der Kern. Bei 60 blieb jedes Tor unbeschädigt. Für die Welle sind deshalb vorerst 70 Trefferpunkte eingestellt. Reichweite, Salven und Schaden der Kanonen blieben gleich. Am Actor sind `WaveSize`, `SpawnInterval` und `WaveHealth` einstellbar.

**Welle ohne Eingreifen des Piloten.** Alle Zeiten ab Angriffsbeginn. Der [Vergleich in Schritt 1h](#vergleich-mit-sechs-aufstellungen) ergänzt die Ankünfte am Kern und die Rettung mit der Pilotenwaffe.

| Plätze | Tor fällt | Ende | Kern von 100 | Übrige Läufer |
|---|---|---|---|---|
| AB | 44,23 s | 49,87 s | 60 | 0 |
| AC | 42,79 s | 53,17 s | 0 | 1 |
| AD | 44,20 s | 49,76 s | 80 | 0 |
| BC | 38,93 s | 49,45 s | 0 | 2 |
| BD | 43,87 s | 50,35 s | 60 | 0 |
| CD | 39,77 s | 50,80 s | 0 | 2 |

A+C erledigt den einzelnen Läufer schneller als A+D. In der Welle fehlt C die Sicht auf die Kuppe. Bei A+C schafften die Türme 165 der 168 nötigen Treffer. Der letzte Läufer zerstörte den Kern mit 15 verbleibenden Trefferpunkten. Das ist der erste Kandidat für den Rettungsversuch in Schritt 1g.

Bei 30, 60 und 120 Bildern pro simulierter Sekunde ergaben sich für jede Aufstellung dieselben Zeiten, Trefferzahlen und Kernwerte. Das ist ein Vergleich der Spielregeln bei festen Zeitschritten. Die tatsächliche Bildrate wurde nicht gemessen. Der Vulkan-Test auf der RTX 5090 mit A+D sicherte die Probe nach 15,23 s.

**Prüfung.** Die [Wellentests](Nachtschicht/Source/Nachtschicht/Tests/WaveTest.cpp) decken die Zeitgrenze, gleichzeitigen Kernverlust, alle sechs Aufstellungen, den Weg mit simulierten WASD-Eingaben, Scanabbruch, eine späte Probenentnahme nach einer frühen Abwehr, Zeitablauf ohne Probe und Neustart während des Angriffs ab. In 1f wurde der Pilot für den isolierten Vergleich zum Messpunkt versetzt. Seit 1h läuft er bei allen sechs Paaren. Der Test `Field` läuft mit A+D über beide Stegabschnitte. Mit `-WaveScreenshots` beendet er den Versuch nach dem ersten Durchlauf und legt fünf Bilder in `Nachtschicht/Saved/Screenshots/LinuxEditor` ab.

```bash
~/UnrealEngine/Engine/Binaries/Linux/UnrealEditor ~/Coding/tower-defense/Nachtschicht/Nachtschicht.uproject \
  -game -nullrhi -unattended -nosound -UseFixedTimeStep -fps=60 -stdout \
  -ExecCmds="Automation RunTests Nachtschicht.Wave;Quit"
```

### Eingreifen · Schritt 1g

Der [Pilot](Nachtschicht/Source/Nachtschicht/PilotCombat.cpp) kann während der Welle und im Einzeltest in der Pilotenansicht und im Überblick eingreifen. Die Verfolgerkamera sperrt die Waffensteuerung und den Sprung. **R** bricht auch einen laufenden Sprung ab, stellt die normale Schwerkraft wieder her und löscht Ladezeiten und Trefferzähler.

**Maschinenkanone.** Ein Linksklick startet eine Salve mit bis zu drei Schüssen. Gedrückthalten wiederholt sie. Jeder Treffer verursacht 15 Schaden. Zwischen den Schüssen liegen 0,125 s, nach der Salve 0,65 s. Die Munition reicht im Prototyp unbegrenzt. Der Waffenarm erfasst den sichtbaren Läufer, dessen Körpermitte dem Mausstrahl am nächsten liegt, bis zu einem Abstand von 1,25 m zum Strahl. Die Reichweite von 22 m zählt ab dem Waffengelenk. Eine zweite Sichtprüfung vom Anzug über das Gelenk bis zum Ziel verhindert Schüsse durch die Mauer. Die [Anzeige](Nachtschicht/Source/Nachtschicht/RampHUD.cpp) markiert erreichbare Läufer grün und zeigt Entfernung und Höhenunterschied.

**Kraftsprung.** Rechts halten zeigt die Flugbahn, Loslassen startet einen gültigen Sprung. Die horizontale Distanz muss zwischen 2,6 und 27 m liegen, die Höhendifferenz darf höchstens 8,5 m betragen. Acht Bodenproben am Kapselrand prüfen den Halt. Die Vorschau bewegt die Kollisionskapsel in 24 Abschnitten entlang der berechneten Flugbahn. Der Scheitel liegt 4,75 m über dem höheren Endpunkt. Die Bewegung läuft mit 2,8-facher Schwerkraft ohne Luftsteuerung. Die fünf Sekunden Ladezeit beginnen beim Absprung.

**Rettungsversuch A+C.** Ohne Eingreifen fällt das Tor nach 42,79 s und der Kern nach 53,17 s. Im [Rettungstest](Nachtschicht/Source/Nachtschicht/Tests/InterventionTest.cpp) läuft der Pilot über den Steg, sichert die Probe und springt über die Ostkante zurück zur Station. Er wartet, bis der letzte Läufer den Kern angreift. Zwei Treffer aus einer Salve beenden den Angriff bei 51,13 s mit 40 von 100 Kernpunkten im Vulkan-Lauf. Wer früher eingreift, hat mehr Spielraum.

**Prüfung.** Bei 30, 60 und 120 simulierten Bildern pro Sekunde blieben jeweils 40 Kernpunkte. Der Test prüft auch einen zu weiten Sprung, fehlenden Halt an der Kante, die Ladezeit, Deckung am Tor und den Neustart im Flug. Ohne Grafik gibt der Test den Zielpunkt für den Kamerastrahl vor. Mit `-RenderOffScreen` nutzt er die Mausposition im gerenderten Spielfeld. Der folgende Aufruf legt fünf Aufnahmen unter `Nachtschicht/Saved/Screenshots/LinuxEditor` ab. Der Ton blieb im Test ausgeschaltet.

```bash
~/UnrealEngine/Engine/Binaries/Linux/UnrealEditor ~/Coding/tower-defense/Nachtschicht/Nachtschicht.uproject \
  -game -RenderOffScreen -ResX=1440 -ResY=810 -unattended -nosound -noanalytics -NoLiveCoding \
  -UseFixedTimeStep -fps=60 -RescueScreenshots -ExecCmds="Automation RunTests Nachtschicht.Intervention.Rescue;Quit"
```

<a id="linux-paket"></a>

### Eigenständiges Linux-Spiel · Schritt 1i

**Start.** Das Development-Paket für Linux x86-64 liegt auf der Daten-SSD. Der gesamte Ordner `Linux` gehört zusammen. Er enthält das Startskript, die ausführbare Datei, die benötigten Engine-Bibliotheken und die Spieldaten. Der erste Build belegt vor dem Spielen rund 847 MiB.

```bash
/mnt/data_ssd/Unreal/Builds/Nachtschicht-1i/Linux/Nachtschicht.sh
```

Die Standardkarte `/Game/Maps/L_Rampe` öffnet sich mit `BP_NachtschichtGameMode`. **R** führt zur Planung zurück. **Esc** beendet das Spiel. Im Editor bleibt die bisherige Belegung erhalten. Für einen direkten Vergleich mit unverändertem Budget zuerst A+C und dann A+D wie in der [Spielanleitung](ROADMAP.md) spielen.

**Neu bauen.** Das [Build-Skript](tools/package-linux.sh) aus dem Repository aufrufen. Es nutzt die installierte Engine unter `~/UnrealEngine`. Für einen anderen Installationsort `UE_ROOT` auf das Verzeichnis setzen, das den Ordner `Engine` enthält.

```bash
cd ~/Coding/tower-defense
./tools/package-linux.sh
```

Ohne Argument prüft das Skript den Einhängepunkt und legt unter `/mnt/data_ssd/Unreal/Builds` einen neuen Ordner mit Zeitstempel an. Alternativ einen neuen Zielordner als erstes Argument angeben. Bestehende Ordner bleiben unangetastet. Am Ende erscheint der Startbefehl für das neue Paket. Ein neuer Build aktualisiert die frühere Version im Ordner `Nachtschicht-1i` nicht.

Unreals `BuildCookRun` kompiliert Editor und Spiel, bereitet die Rampe samt Abhängigkeiten für Linux auf und erzeugt Pak- und IoStore-Dateien. Die Zwischenausgabe liegt unter `Nachtschicht/Saved/StagedBuilds/Linux`. Im [Spielmodul](Nachtschicht/Source/Nachtschicht/Nachtschicht.Build.cs) aktiviert `bForceIncludeTestsFolder` die Tests auch für das Spielziel in der Konfiguration Development. Das Shipping-Ziel bleibt unverändert.

**Prüflauf aus dem Paket.** Der folgende Aufruf startet die acht Projekttests über Vulkan im Hintergrund. Nach dem letzten Test schließt das Spiel. Für Aufnahmen von Rettung und Vergleich `-RescueScreenshots -ComparisonScreenshots` ergänzen. Die Bilder liegen im Paket unter `Linux/Nachtschicht/Saved/Screenshots/Linux`.

```bash
/mnt/data_ssd/Unreal/Builds/Nachtschicht-1i/Linux/Nachtschicht.sh \
  -RenderOffScreen -ResX=1440 -ResY=810 -unattended -nosound -noanalytics \
  -UseFixedTimeStep -fps=60 -ExecCmds="Automation RunTests Nachtschicht.;Quit"
```

**Ergebnis.** Auf der RTX 5090 lief der Wechsel durch alle sechs Aufstellungen in einer Spielsitzung. Nach A+C mit zerstörtem Kern erzielte A+D 80 Kernpunkte. Die Auswertung zeigte beide Runden nebeneinander. Der Rettungsversuch A+C endete mit 40 Kernpunkten. Alle sechs Ergebnisse ohne Eingreifen entsprachen dem [Vergleich aus 1h](#vergleich-mit-sechs-aufstellungen). Ein separater Start mit `-nullrhi -ExecCmds="Input.+key Escape"` bestätigte das reguläre Beenden. Ton, Fensterbetrieb und die Leistung bei freier Bildrate wurden dabei nicht bewertet.

<a id="mauerbau"></a>

### Mauer und Ostweg · Schritt 2a

**Versuch.** Verändert eine einzige Mauer, welche Turmaufstellung den Kern schützt? Auf `L_Rampe` gibt es jetzt zwei handgebaute Anmarschwege. Der Direktweg führt westlich der Felsrippe entlang. Für den Ostweg wurde `NS_Pfeiler_02` um 4,90 m nach Osten verschoben. Die Läufer biegen um die Felsrippe und steigen seitlich auf die Rampe. Beide Wege enden am selben Tor und Kern.

**Bauplanung.** Mit **M** öffnet sich die [Vorschau](Nachtschicht/Source/Nachtschicht/RampHUD.cpp). Türkise Punkte markieren die möglichen Mittelpunkte. Die durchgezogene Linie zeigt den erwarteten Weg, die gestrichelte die Alternative. **Q** dreht um 90°. Linksklick setzt das Segment oder versetzt es. Ein ungültiger Klick lässt den bisherigen Bauplan intakt. **M** bricht die Vorschau ab. Rechtsklick im Baumodus entfernt die Mauer. **R** behält sie beim Neustart. Die Wellenübersicht unterscheidet zwischen freiem Tal, einer Mauer neben dem direkten Weg und einer erzwungenen Umleitung.

**Regeln.** Der [Mauerbau](Nachtschicht/Source/Nachtschicht/RampWall.cpp) speichert den Mittelpunkt in lokalen Meterzellen der Talebene 0 und die Ausrichtung. Das Segment misst 7 × 1 × 2,6 m. Die Grundfläche muss auf die vorgesehene Talfläche passen. Felsen, andere feste Körper und die Pilotenkapsel sperren die Platzierung. Die Vorschau hat keine Kollision. Erst die bestätigte Mauer sperrt Bewegung und Sicht. Für 2a ist in der Planung ein sofort fertiges Segment verfügbar. Bauzeit, Kosten, Angriffe auf das neue Segment und Wiederaufbau sind noch offen.

**Wegwahl.** Die [Rundensteuerung](Nachtschicht/Source/Nachtschicht/RampEncounter.cpp) verwendet die linearen Splines `RunnerPath` und `EastPath` von `NS_Ansturm`. Der Direktweg hat Vorrang. Schneidet er die um 1,20 m Läuferbreite je Seite erweiterte Grundfläche, gilt der Ostweg. Eine gemeinsame Sperre beider Wege ist in diesem Schritt ausgeschlossen. Alle Läufer folgen der in der Planung festgelegten Route. Bewegung, Schussfelder und Einschlagspunkte verwenden dieselbe Strecke. Beim Umbau der Karte die Startpunkte, den vorletzten Punkt am Tor und den letzten Punkt am Kern deckungsgleich halten. Die mittlere Sichtprobe liegt auf Punkt 3 des Direktwegs oder Punkt 6 des Ostwegs.

**Einzeltest ohne Geschützfeuer.** Die Strecke bis zum Kern wächst von 64,43 auf 86,95 m. Bei 4,4 m/s ergibt sich ein Umweg von 5,12 s. Bei 60 simulierten Bildern pro Sekunde erreichte der Läufer das Tor nach 12,47 s beziehungsweise 17,58 s. Die Abweichung zur Prognose liegt innerhalb eines Bildes.

**Welle mit zwölf Läufern.** Beide Versuche verwenden den gleichen Weg zum Messpunkt und aktive Geschütze ohne Pilotenfeuer. Für den Ostweg steht die Mauer quer auf X −5, Y −27. Die Zahlen gelten für diese Position. Auch der Standort der Mauer kann die Schusslinie verändern.

| Plätze | Kern ohne Mauer | Kern mit Mauer | Tor auf dem Ostweg | Treffer je Turm auf dem Ostweg |
|---|---:|---:|---|---|
| A+B | 60 | 100 | hält | 86 + 82 |
| A+C | 0 | 100 | hält | 90 + 78 |
| A+D | 80 | 0 | fällt nach 42,84 s | 96 + 64 |
| B+C | 0 | 100 | hält | 88 + 80 |
| B+D | 60 | 20 | fällt nach 46,61 s | 94 + 74 |
| C+D | 0 | 0 | fällt nach 38,88 s | 81 + 58 |

Der Umweg hilft A+C und schadet A+D. In A+C landet der Turm im Tal drei zusätzliche Treffer. Das reicht, um die Welle vor dem Durchbruch abzufangen. In A+D sinkt die Trefferzahl am Tor von 84 auf 64. Die zwölf zusätzlichen Treffer von A gleichen das nur teilweise aus. Für den Spieltest lohnt sich deshalb der Blick auf die gemeinsamen Schussfelder nach dem Setzen der Mauer.

**Prüfung.** [Wall.Detour](Nachtschicht/Source/Nachtschicht/Tests/WallTest.cpp) prüft ungültige Platzierung, Vorschau, Kollision, freie Strecke, Wegwahl, Neustart, Drehung, Versetzen und Entfernen. [Wall.Pairs und Wave.Pairs](Nachtschicht/Source/Nachtschicht/Tests/WaveTest.cpp) vergleichen alle sechs Paare. Die Kampfwerte auf dem Ostweg stimmen bei 30, 60 und 120 simulierten Bildern pro Sekunde überein. Das Paket liegt neben dem Stand aus 1i. Zum Spielen nur die erste Zeile ohne Fortsetzungszeichen ausführen.

```bash
/mnt/data_ssd/Unreal/Builds/Nachtschicht-2a/Linux/Nachtschicht.sh \
  -RenderOffScreen -ResX=1440 -ResY=810 -unattended -nosound -noanalytics \
  -UseFixedTimeStep -fps=60 -WallScreenshots -ExecCmds="Automation RunTests Nachtschicht.Wall;Quit"
```

<a id="baudrohne"></a>

### Bauauftrag und Baudrohne · Schritt 2b

**Versuch.** Wie viel von einer Welle erreicht noch den Direktweg, wenn der Spieler den Angriff gleich nach dem Bauauftrag startet? Die Vergleichsposition bleibt bei X −5, Y −27, quer zum Direktweg. Die Türme A+C bleiben für diesen Versuch ausgeschaltet.

| Start der Welle | Erster Läufer | Weitere Läufer |
|---|---|---|
| Sofort nach dem Klick | Passiert die Baustelle und durchbricht das Tor nach 16,87 s | Der zweite kommt ebenfalls durch. Ab dem dritten nehmen alle den Ostweg. |
| Nach Fertigstellung | Erreicht das Tor über den Ostweg nach rund 17,6 s | Alle nehmen den Ostweg. |

**Bauablauf.** Der [Bauauftrag](Nachtschicht/Source/Nachtschicht/RampWall.cpp) reserviert das einzige Segment. Die [Drohne](Nachtschicht/Source/Nachtschicht/ConstructionDrone.cpp) fliegt in 1,8 s vom Kern zum markierten Fundament, klappt die Druckarme aus und zieht in 3,7 s sechs Bahnen. Erst beim blauen Lichtimpuls erhält die Mauer Kollision und sperrt auch Schüsse. Die Schussfelder werden neu berechnet. Laufende Salven und Ladepausen der Türme bleiben erhalten. Die Drohne fliegt selbstständig zurück. Die Planung verbraucht keine Missionszeit.

**Freigabe.** Beide Wege trennen sich direkt am Start. Die [Angriffssteuerung](Nachtschicht/Source/Nachtschicht/RampEncounter.cpp) legt die Route jeweils beim Loslaufen fest. Hat sich ein lebender Läufer bereits für den Direktweg entschieden, wartet die Drohne, bis er die Baustelle samt Sicherheitsabstand passiert hat. Währenddessen wartet der nächste fällige Läufer am Start. Danach gilt wieder der normale Abstand von drei Sekunden. Steht der Pilot im Fundament, bleibt die Baustelle offen und die Gegner laufen weiter. Am gemeinsamen Tor zählt für den Abstand zwischen zwei Läufern die verbleibende Strecke zum Kern.

**Bedienung.** Vor dem Angriff bricht **M** gefolgt von **Rechtsklick** den Auftrag ab. Beim Versetzen wird die bisherige Mauer sofort entfernt. **R** verwirft angefangene Aufträge und erhält fertige Segmente. Weitere Aufträge, Materialverbrauch und Angriffe auf die Baustelle sind noch offen.

**Prüfung.** [Wall.Construction und Wall.Detour](Nachtschicht/Source/Nachtschicht/Tests/WallTest.cpp) prüfen Reservierung, Abbruch, Neustart, belegtes Fundament, offene Schusslinien und die Wegwahl vor und nach Fertigstellung. Beim Sofortstart wurde die Mauer nach rund 6,8 s Wellenzeit freigegeben. Bis zum Verlust des Kerns starteten zwei Läufer direkt und sechs über den Ostweg. Bei 30, 60 und 120 simulierten Bildern pro Sekunde blieben Verteilung und Torbruch gleich. Die beiden Vergleichsreihen aus 2a gelten weiterhin für das freie Tal und die vor dem Start fertiggestellte Mauer.

```bash
/mnt/data_ssd/Unreal/Builds/Nachtschicht-2b/Linux/Nachtschicht.sh \
  -RenderOffScreen -ResX=1440 -ResY=810 -unattended -nosound -noanalytics \
  -UseFixedTimeStep -fps=60 -WallScreenshots -ExecCmds="Automation RunTests Nachtschicht.Wall;Quit"
```

<a id="blockade"></a>

### Blockade und Durchbruch · Schritt 2c

**Versuch.** Wann nehmen die Läufer den längeren Weg und welche Mauer greifen sie zuerst an? Für die Vergleichsläufe stehen A+C mit abgeschalteten Geschützen auf der Rampe. Der Pilot schießt nicht. Vor dem Start sind alle Aufträge abgeschlossen. Die Zeitwerte messen den Fall des oberen Tors ab Wellenstart.

| Baufolge auf dem Raster | Weg | Zerstörte Talabschnitte in Reihenfolge | Tor fällt nach |
|---|---|---|---:|
| 1 bei (−5, −27), 2 bei (15, −27) | Direkt | 1 | 22,37 s |
| Zusätzlich 3 bei (−5, −32) | Osten | 2 | 27,48 s |
| Zusätzlich 4 bei (15, −32) | Direkt | 3, dann 1 | 27,87 s |

Der dritte Bau verlängert die Zeit bis zum Torbruch um 5,11 Sekunden, weil der Angriff in den Osten wechselt. Der vierte Bau bringt nur noch 0,39 Sekunden. Mit aktiven Türmen könnte sich die vierte Mauer trotzdem lohnen, wenn die neue Route besser unter Feuer liegt.

**Wegwahl.** Ein offener Weg hat Vorrang. Sind beide Wege versperrt, vergleicht die [Bauplanung](Nachtschicht/Source/Nachtschicht/RampWall.cpp) die Laufzeit plus die Zahl der noch nötigen Bisse auf jedem Weg. Bei Gleichstand gewinnt der Direktweg. Ein [Segment](Nachtschicht/Source/Nachtschicht/ValleyWall.cpp) hat zunächst 100 Strukturpunkte. Fünf Bisse zu je 20 Schaden kosten zusammen 5,5 Sekunden. Das rote Kreuz in der Bauvorschau markiert den ersten Kontakt auf der gewählten Strecke. Turmfeuer und Wartezeiten hinter anderen Läufern bleiben bei der Schätzung außen vor.

**Im Kampf.** Die [Angriffssteuerung](Nachtschicht/Source/Nachtschicht/RampEncounter.cpp) wählt den Weg bei jedem Start. Ein Läufer beißt die erste intakte Mauer vor sich. Der nächste wartet mit 4,05 m Abstand. Bei null Strukturpunkten verschwinden Verkleidung und Kollision gemeinsam. Die Läufer rücken sofort in die Lücke vor. Die neue Schussfeldberechnung lässt die Ladezustände der Geschütze unangetastet. Schon gestartete Läufer behalten ihre Route. Auch der Ostweg kann jetzt während einer Welle geschlossen werden. Ein fälliger Start wartet bei Bedarf auf genügend Platz, damit niemand beim Wechsel auf die kürzere Strecke zurückspringt.

**Bedienung.** Die Drohne baut bis zu vier Segmente nacheinander. Linksklick fügt im Baumodus ein Segment hinzu. Rechtsklick entfernt die Mauer unter dem Mauszeiger oder bricht einen laufenden Auftrag ab. **R** stellt die fertigen Segmente samt voller Struktur wieder her. Der Wiederaufbau durch die Drohne während des Spiels gehört zu 2d.

**Prüfung.** [Wall.Blockade](Nachtschicht/Source/Nachtschicht/Tests/BlockadeTest.cpp) prüft die drei Aufstellungen, die späte Sperrung des Ostwegs, die Vorschau, die Zielreihenfolge, die Kollision für Bewegung und Schüsse, den Neustart und das gezielte Entfernen. Die gemessenen Zeiten stimmen bei 30, 60 und 120 simulierten Bildern pro Sekunde überein. Die Aufnahmen `BlockadePlan`, `BlockadeAttack` und `BlockadeBreach` landen unter `Linux/Nachtschicht/Saved/Screenshots/Linux` im Paket.

```bash
/mnt/data_ssd/Unreal/Builds/Nachtschicht-2c/Linux/Nachtschicht.sh \
  -RenderOffScreen -ResX=1440 -ResY=810 -unattended -nosound -noanalytics \
  -UseFixedTimeStep -fps=60 -WallScreenshots -forcelogflush -ExecCmds="Automation RunTests Nachtschicht.Wall;Quit"
```

<a id="brecher"></a>

### Brecher und Wiederaufbau · Schritt 2d

**Spielversuch.** Wie lange bleibt eine Bresche für die Verstärkung offen? Auf `L_Rampe` steht ein Segment quer bei X −5, Y −27. Die Geschütze A+C bleiben ausgeschaltet. **G** ersetzt den ersten Läufer durch den Brecher und aktiviert den Wiederaufbau. Mit **H** lässt sich der Wiederaufbau in der Planung separat umschalten. Wer **G** erneut drückt, kehrt zur normalen Gruppe ohne automatische Reparatur zurück.

**Angriff.** Der [Brecher](Nachtschicht/Source/Nachtschicht/AlienRunner.cpp) hat 200 Trefferpunkte, bewegt sich mit 3,52 m/s und folgt dem Direktweg auch bei freiem Ostweg. Die orange Raute markiert die nächste erreichbare Mauer auf seiner Strecke. Er senkt den Kopf und rammt alle 1,1 s mit 50 Schaden. Gegen das obere Tor und den Kern gelten weiterhin 20 Schaden. Die [Angriffssteuerung](Nachtschicht/Source/Nachtschicht/RampEncounter.cpp) lässt nach der Vierergruppe sieben zusätzliche Sekunden bis zum nächsten Start. Das gibt der Drohne ein Zeitfenster. Die insgesamt zwölf Gegner und die 60 Sekunden für die Probe bleiben gleich.

**Reparatur.** Die [Drohne](Nachtschicht/Source/Nachtschicht/ConstructionDrone.cpp) verwendet den gespeicherten Bauplan. Ein Auftrag beginnt, wenn der Pilot das Fundament freigibt und alle lebenden Gegner auf dem betroffenen Weg die Stelle samt Sicherheitsabstand passiert haben. Ein neu anrückender Gegner unterbricht den Druck. Fortschritt und Reserven bleiben erhalten. Die Drohne hält keine Starts auf. Erst nach dem Abschluss werden die Kollision und die vollen 100 Strukturpunkte desselben Segments wiederhergestellt. Dabei wird eines von zwei Ersatzsegmenten verbraucht. Die Reserve ist ein vorläufiges Budget pro Versuch. Strom und Materiallager werden später angebunden.

**Messung ohne Gegenfeuer.** Die Zeit läuft ab Wellenstart. Bei 60 simulierten Bildern pro Sekunde trifft der Brecher die Mauer nach 4,37 s und öffnet sie nach 5,47 s. Der zweite Gegner ist zu diesem Zeitpunkt bereits auf dem Ostweg. Nummer 3 und 4 laufen durch die Bresche. Die Drohne schließt die Lücke nach 19,12 s, Nummer 5 startet nach 22,05 s wieder nach Osten. Die Reihenfolge blieb bei 30 und 120 simulierten Bildern pro Sekunde gleich.

**Prüfung.** [Wall.Breaker](Nachtschicht/Source/Nachtschicht/Tests/BreakerTest.cpp) vergleicht dieselbe Welle mit und ohne Wiederaufbau. Der Test prüft die markierte Mauer, die beiden Treffer, die Unterbrechung, Schusslinien und Bewegung, die Identität des wiederhergestellten Segments und die Route der Verstärkung. Im Einzeltest mit drei Segmenten auf dem Direktweg öffnet der Brecher alle drei nacheinander. Die Drohne schließt zwei Lücken. Die dritte bleibt bei leerer Reserve offen.

#### Erster Lasttest beim Durchbruch

Das [Messskript](tools/benchmark-breach.sh) startet das gepackte Linux-Spiel viermal nacheinander. Auf der RTX 5090 lief die Tageslichtszene mit Vulkan, 1440 × 810 Pixeln, Qualitätsstufe 3 und ausgeschaltetem Hardware-Raytracing. Die Simulation läuft mit festem Zeitschritt von 1/60 s. Für die tatsächlichen Bildabstände misst der Test die verstrichene Zeit zwischen zwei aufeinanderfolgenden Spielwelt-Updates. Je Lauf werden 390 Bilder von Sekunde 2 bis 8,5 erfasst. P95 ist die Zeit, die 95 Prozent der Messwerte einhalten. Der Spitzenwert umfasst den Durchbruch und die folgenden 0,25 Sekunden Spielzeit.

```bash
./tools/benchmark-breach.sh /mnt/data_ssd/Unreal/Builds/Nachtschicht-2d
```

Der [Lasttest](Nachtschicht/Source/Nachtschicht/Tests/BreachLoad.h) erzeugt zusätzliche animierte Läufer in einer kompakten Formation. Sie warten auf den Durchbruch und bewegen sich danach durch die Öffnung. Dafür werden die Modelle verkleinert. Die Brecherwelle und die tatsächliche Zerstörung des Segments laufen parallel. Die Zusatzfiguren haben keine eigene Kampf-KI, keine Kollision und nehmen nicht an der Zielauswahl teil. Die Anzahl bezeichnet die animierten Zusatzfiguren. Verdeckung durch andere Objekte wird dabei nicht herausgerechnet.

| Kamera | Zusatzfiguren | Bilder ≤ 16,67 ms | P95 Bildabstand | P95 Spiel-Thread | P95 Render-Thread | P95 GPU | Spitze beim Bruch |
|---|---:|---:|---:|---:|---:|---:|---:|
| Übersicht | 0 | 100 % | 2,81 ms | 0,94 ms | 2,39 ms | 1,97 ms | 3,05 ms |
| Übersicht | 100 | 99,5 % | 9,76 ms | 4,22 ms | 9,83 ms | 2,84 ms | 8,67 ms |
| Übersicht | 300 | 0,3 % | 24,85 ms | 8,80 ms | 24,71 ms | 4,10 ms | 23,29 ms |
| Verfolger | 100 | 99,7 % | 9,42 ms | 4,27 ms | 9,34 ms | 2,65 ms | 9,76 ms |

Die Zeiten der Threads und der GPU überlappen sich. Die Spalten lassen sich daher nicht addieren. Die Übersicht mit 300 zusätzlichen Modellen verfehlt das vorläufige 60-FPS-Ziel bereits bei Tageslicht. In diesem Lauf lag der höchste Bildabstand beim Bruch unter dem P95 des gesamten Messfensters. Der stärkste Hinweis auf einen Engpass ist der Render-Thread. Vor größeren Gruppen lohnt ein Vergleich mit weniger einzelnen Mesh-Komponenten pro Tier und vereinfachter Animation in der Distanz.

**Wegberechnung separat.** Nach dem Durchbruch berechnet der Test 50-mal je 100, 300, 1.000 und 3.000 Wegentscheidungen auf derselben geöffneten Strecke. Die vier Durchgänge ergaben für 3.000 Abfragen P95-Werte von 0,015 bis 0,025 ms. Hier greift die schnelle Rückkehr bei freiem Direktweg. Die teuerste Verzweigung bei zwei geschlossenen Wegen bleibt separat zu messen. Für 1.000 und 3.000 sichtbare Gegner, vollständige Kampf-KI und die spätere Nachtszene mit Wetter liegen noch keine Bildzeiten vor.

<a id="aussenposten"></a>

### Erzquelle und Außenposten · Schritt 3a

Auf `L_Rampe` wechselt **E** in der Vorbereitung zwischen Probenauftrag und Expedition. Das Depot liegt im Umkreis von sechs Metern um den Startpunkt des Piloten. Das Paket ist am Rücken des Exoskeletts sichtbar. Mit dem Start der Welle steht der Auftrag fest. Beide Varianten verwenden denselben Messkreis und dieselben Gegner.

**Vermessung und Bau.** Der Pilot muss drei Sekunden am Boden im Messkreis bleiben. Verlässt er ihn vorher, beginnt der Scan erneut. Nach der Vermessung bleibt der Befund erhalten. Standortwahl und Baubefehl erfordern weiterhin Bodenkontakt im Kreis. Die beiden Fundamente liegen relativ zum Messmast bei (−5,50 m, −1,00 m) und (+3,90 m, −5,65 m). [AOreOutpost](Nachtschicht/Source/Nachtschicht/OreOutpost.cpp) erzeugt Ader und Station aus den vorhandenen Blockout-Materialien.

Die Drohne im Paket braucht eine Sekunde für den Anflug und vier für den Druck. Die Mauerdrohne bleibt verfügbar. Ein belegtes Fundament verhindert die Auftragsvergabe. Betritt der Pilot die Baustelle während des Drucks, wartet die Drohne mit der Inbetriebnahme, bis er Platz macht. Dann schaltet die Station die Kollision ein und das Signallicht leuchtet auf.

**Wertung.** Die Station muss spätestens 60 Sekunden nach Wellenbeginn aktiv sein. Die Verteidigung kann länger dauern. Ein früher Sieg über die Läufer lässt die verbleibende Zeit für den Bau. Der Verlust des Hauptkerns beendet den Versuch sofort. **R** entfernt auch einen halbfertigen Bau, erhält die Auftragswahl und stellt das Paket wieder her. Ein abgeschlossener Durchgang bleibt mit Scan- und Bauzeit im Vergleich. Abbau, Angriffe auf den Außenposten und dauerhafte Speicherung stehen noch aus.

**Messung mit A+B.** Der [Spieltest](Nachtschicht/Source/Nachtschicht/Tests/OutpostTest.cpp) läuft über den Steg, wählt Platz 2 und lässt die Türme allein kämpfen. Im zweiten Durchgang prüft er Platz 1, einen Baubefehl aus der Ferne und ein besetztes Fundament. Die Werte sind Simulationszeiten bei festem Zeitschritt.

| FPS | Scan fertig | Station aktiv | Welle abgewehrt |
|---:|---:|---:|---:|
| 30 | 15,20 s | 20,23 s | 49,87 s |
| 60 | 15,23 s | 20,25 s | 49,87 s |
| 120 | 15,25 s | 20,26 s | 49,87 s |

Der Test wechselt nach dem Scan einmal den Standort und bestätigt ihn im nächsten Bild. Die Bauzeit ab Auftragsvergabe beträgt in allen drei Läufen fünf Sekunden. Alle 14 Automatisierungstests bestanden im Editor bei 60 FPS mit NullRHI. Der Außenpostentest im gepackten Linux-Spiel mit Vulkan bei 1440 × 810 ergab dieselben Zeiten wie der 60-FPS-Lauf im Editor.

```bash
/mnt/data_ssd/Unreal/Builds/Nachtschicht-3a/Linux/Nachtschicht.sh \
  -RenderOffScreen -ResX=1440 -ResY=810 -unattended -nosound -noanalytics \
  -UseFixedTimeStep -fps=60 -OutpostScreenshots \
  -ExecCmds="Automation RunTests Nachtschicht.Outpost;Quit"
```

<a id="erzbohrer"></a>

### Bohrer und Pufferlager · Schritt 3b

**Förderung.** Beide Standorte nutzen dieselbe Spalte. Sobald der Stationskern aktiv ist, fördert der Bohrer alle drei Sekunden ein Erz. So lässt sich innerhalb der kurzen Welle bereits ein Förderstopp beobachten. Die Rate ist ein Testwert für die Rampe. Die im GDD beschriebene Erholung der Quelle und endliche Erzlinsen folgen später.

[FOreProduction](Nachtschicht/Source/Nachtschicht/OreProduction.h) hält die Bestände in Lager, Anzug und Basis sowie die verstrichene Zeit im laufenden Zyklus. Die Welle aktualisiert diese Werte in Schritten von 1/120 Sekunde. Nach dem vierten Erz stehen Bohrkopf und Zeitzähler still. Wird Platz frei, dauert die nächste Einheit wieder drei Sekunden. Eine Entnahme während eines laufenden Zyklus erhält dessen Fortschritt.

**Transport.** Am Messmast oder bis vier Meter um den aktiven Stationskern lädt **E** bei Bodenkontakt so viel Erz ein, wie im Anzug noch Platz hat. Zwei Kisten passen hinein. Im Umkreis von sechs Metern um den Startpunkt übergibt **E** die Fracht an die Basis. Die Ergebnisanzeige hält alle drei Bestände am Wellenende fest. Ein Neustart leert die laufenden Bestände. Die Lieferung ist freiwillig und hat noch keinen Einfluss auf Munition oder Sieg.

**Prüflauf.** [Nachtschicht.Outpost.Field](Nachtschicht/Source/Nachtschicht/Tests/OutpostTest.cpp) wählt A+B und die Felsnische. Der Pilot wartet, bis das Lager voll ist, nimmt zwei Erz und läuft über beide Stegabschnitte zurück. Ein Entladeversuch auf dem Weg bleibt wirkungslos. Das Lager füllt sich während des Rückwegs wieder. Ein zweiter Tastendruck am Depot darf die Lieferung nicht verdoppeln.

| Simulierte FPS | Bohrer aktiv | Lager voll | Lieferung an Basis | Wellenende |
|---:|---:|---:|---:|---:|
| 30 | 20,23 s | 32,23 s | 45,23 s | 49,87 s |
| 60 | 20,25 s | 32,25 s | 45,25 s | 49,87 s |
| 120 | 20,26 s | 32,26 s | 45,28 s | 49,87 s |

Alle drei Durchgänge endeten mit vier Erz im Stationslager, leerem Anzug und zwei Erz in der Basis. `Nachtschicht.Outpost.Production` prüft zusätzlich Teilentnahmen, Restzeiten, Kapazitätsgrenzen und die Mengenbilanz bei großen Zeitschritten. Alle 15 Tests liefen bei 60 FPS mit NullRHI erfolgreich durch. Im gepackten Linux-Spiel mit Vulkan bestanden beide Außenpostentests mit denselben Zeiten wie beim 60-FPS-Lauf im Editor. Der Editor ließ sich auch in einer frischen Projektkopie mit erzwungenem Unity-Build kompilieren. Dafür wurden gleichnamige lokale Bezeichner in Drohne, HUD und Pilotenwaffe präzisiert.

```bash
/mnt/data_ssd/Unreal/Builds/Nachtschicht-3b/Linux/Nachtschicht.sh \
  -RenderOffScreen -ResX=1440 -ResY=810 -unattended -nosound -noanalytics \
  -UseFixedTimeStep -fps=60 -OutpostScreenshots \
  -ExecCmds="Automation RunTests Nachtschicht.Outpost;Quit"
```

<a id="foerderband"></a>

### Erste automatische Erzlieferung · Schritt 3c

**Standortwahl.** Auf `L_Rampe` schließt das Baupaket den Stationskern automatisch an den Wareneingang der Basis an. [AOreConveyor](Nachtschicht/Source/Nachtschicht/OreConveyor.cpp) verwendet für Vorschau, Bandsegmente und Kisten dieselben Streckenpunkte. Die Trassen verlaufen auf unterschiedlichen Seiten des Stegs. Mit **B** lässt sich nach dem Bau die gesamte Strecke überblicken. Für diesen Versuchsaufbau sind die Trassen fest vorgegeben. Ab [3h](#bandkollision) blockieren die Schienen und der Wareneingang den Piloten. Die Anlage nimmt weiterhin keinen Schaden.

| Standort | Strecke | Fahrzeit bei 7,5 m/s | Erste Ankunft ab Inbetriebnahme ohne Pause |
|---|---:|---:|---:|
| 1 · Erzfeld | 58,40 m | 7,79 s | 10,79 s |
| 2 · Felsnische | 76,33 m | 10,18 s | 13,18 s |

**Transport und Bilanz.** Der Bohrer braucht drei Sekunden für die erste Kiste. Der Verlader holt sie sofort ab, wenn das Band läuft. Danach lässt er mindestens vier Sekunden Abstand. Bis zu drei Kisten sind gleichzeitig unterwegs. Die kürzere Strecke verkürzt die Wartezeit auf die erste Lieferung. Bei ununterbrochenem Betrieb bestimmt an beiden Standorten der Verlader den langfristigen Durchsatz.

[FOreProduction](Nachtschicht/Source/Nachtschicht/OreProduction.h) zieht beim Verladen eine Einheit vom Lager ab und merkt sich die Ankunft auf der Banduhr. Bei Ankunft verschwindet die Kiste aus der Frachtliste und der Basisbestand steigt um eins. **C** hält die Banduhr und die Beladung an. Der Bohrer läuft bis zum vollen Puffer weiter. Der Pilot kann mit **E** nur Erz aus dem Lager holen. Für diesen Schritt gilt jederzeit die Bilanz

```text
Gefördert = Lager + Anzug + unterwegs + Basis
```

Die Auswertung friert den Bestand am Wellenende ein, einschließlich der unterwegs befindlichen Kisten. **R** entfernt die aktuelle Strecke samt Fracht und setzt die Vorräte zurück. Der letzte abgeschlossene Versuch bleibt im Vergleich erhalten. Speichern und Laden über das Spielende hinaus sowie die Verarbeitung des Erzes folgen später.

**Prüfung.** [Nachtschicht.Outpost.Conveyor und BeltRules](Nachtschicht/Source/Nachtschicht/Tests/ConveyorTest.cpp) prüfen beide Strecken. Der Pilot wird für den Streckentest direkt in den Messkreis versetzt. Am Erzfeld kontrolliert der Test die Mengenbilanz während der ganzen Produktion. Bei der Felsnische pausiert er eine laufende Lieferung, prüft den Lagerzuwachs und setzt den Versuch mitten im Transport zurück. Der separate Test `Outpost.Field` läuft den Steg weiterhin in beide Richtungen ab und prüft den Handtransport bei angehaltenem Band.

Alle 17 Tests bestanden bei 60 FPS mit NullRHI, die vier Außenpostentests zusätzlich bei 30 und 120 FPS. Im gepackten Linux-Spiel mit Vulkan bei 1440 × 810 und 60 FPS bestanden alle vier Außenpostentests mit denselben Fahrzeiten. Der erzwungene Unity-Build in einer frischen Projektkopie war erfolgreich.

```bash
/mnt/data_ssd/Unreal/Builds/Nachtschicht-3c/Linux/Nachtschicht.sh \
  -RenderOffScreen -ResX=1440 -ResY=810 -unattended -nosound -noanalytics \
  -UseFixedTimeStep -fps=60 -OutpostScreenshots \
  -ExecCmds="Automation RunTests Nachtschicht.Outpost;Quit"
```

<a id="schmelze"></a>

### Schmelze und Legierungen · Schritt 3d

**Vom Erz zum Barren.** Bei der Auswahl des Baupakets erscheint neben dem Hauptkern eine betriebsbereite Schmelze. Sie verarbeitet Erz aus dem gemeinsamen Basisvorrat. Sobald zwei Erz vorliegen, wandern beide in den Tiegel. Nach drei Sekunden entsteht ein Legierungsbarren. Reicht der Vorrat aus, beginnt sofort die nächste Charge. Rezept und Dauer sind Testwerte für die kurze Rampe.

**Lieferstopp.** Mit **C** bleibt das Förderband stehen. Die Schmelze verarbeitet bereits geliefertes Erz weiter. Bei weniger als zwei freien Einheiten wartet sie nach dem laufenden Guss. Eine Lieferung per **E** kann das fehlende Erz ergänzen. Nach einer Pause beginnt der nächste Guss mit der vollen Produktionszeit.

[FAlloySmelter](Nachtschicht/Source/Nachtschicht/OreProduction.h) zählt verfügbares Erz, Restzeit und fertige Barren. Die Simulation verarbeitet die Zeit bis zur nächsten Bandankunft, bevor sie die neue Kiste gutschreibt. [ABaseSmelter](Nachtschicht/Source/Nachtschicht/BaseSmelter.cpp) leitet Tiegelbewegung, Glut, Metallstrahl und Funken aus dem Fortschritt ab. Die Ablage zeigt bis zu sechs Barren. Das HUD zeigt den gesamten Bestand. Die Siegbedingungen bleiben unverändert. **R** verwirft auch laufende Chargen und erhält die letzte abgeschlossene Bilanz im Vergleich.

```text
Geliefertes Erz = freies Erz + Erz im Ofen + 2 × fertige Barren
Gefördertes Erz = Lager + Anzug + unterwegs + geliefertes Erz
```

**Prüflauf.** Im [Förderbandtest](Nachtschicht/Source/Nachtschicht/Tests/ConveyorTest.cpp) startet der Pilot zur Zeitmessung direkt am Messpunkt. Am Erzfeld läuft das Band durch. Bei der Felsnische hält der Test es während der ersten Fahrt für etwa fünf Sekunden an. Nach Beginn der ersten Charge folgt ein zweiter Halt. Die laufende Charge wird fertig, die nächste beginnt erst nach Wiederanlauf und zwei weiteren Lieferungen. Beim Zurücksetzen ist sie noch im Ofen.

| Simulierte FPS | Erzfeld · Start | Erster Barren | Felsnische mit Pausen · Start | Erster Barren |
|---:|---:|---:|---:|---:|
| 30 | 22,97 s | 25,97 s | 30,37 s | 33,37 s |
| 60 | 22,95 s | 25,95 s | 30,30 s | 33,30 s |
| 120 | 22,94 s | 25,94 s | 30,32 s | 33,32 s |

Der [Handtransporttest](Nachtschicht/Source/Nachtschicht/Tests/OutpostTest.cpp) läuft den Steg in beide Richtungen. Bei 60 FPS gab der Pilot seine zwei Erz nach 45,25 Sekunden ab. Vor Wellenende bei 49,87 Sekunden lag ein fertiger Barren vor. Der [Regeltest](Nachtschicht/Source/Nachtschicht/Tests/SmelterTest.cpp) kombiniert beide Lieferwege und prüft aufeinanderfolgende Chargen sowie große Zeitschritte.

Alle 18 Tests bestanden bei 60 FPS mit NullRHI, die fünf Außenpostentests zusätzlich bei 30 und 120 FPS. Im gepackten Linux-Spiel mit Vulkan bei 1440 × 810 und 60 FPS bestanden alle fünf Außenpostentests mit denselben Gusszeiten. Der erzwungene Unity-Build in einer frischen Projektkopie war erfolgreich.

```bash
/mnt/data_ssd/Unreal/Builds/Nachtschicht-3d/Linux/Nachtschicht.sh \
  -RenderOffScreen -ResX=1440 -ResY=810 -unattended -nosound -noanalytics \
  -UseFixedTimeStep -fps=60 -OutpostScreenshots \
  -ExecCmds="Automation RunTests Nachtschicht.Outpost;Quit"
```

<a id="stromleitung"></a>
### 3e · Stromleitung zum Außenposten

**Spielversuch.** Das erste Baupaket enthält eine Leitung mit 80 m Reichweite und drei optionalen Masten. Nach Fertigstellung des Stationskerns steht der Bohrer still. **L** öffnet die Übersicht mit dem Anschluss am Empfangstor der Basis als Start und dem Stationsrelais als Ziel. **Enter** oder ein Klick auf das Ziel bestätigt. Die Direktleitung erreicht beide Standorte. **P** schaltet die gebaute Leitung aus und wieder ein. **C** bleibt der unabhängige Bandschalter.

**Trasse.** [FPowerRoute](Nachtschicht/Source/Nachtschicht/PowerRoute.h) speichert die Anschlüsse und Masten im lokalen Koordinatensystem der Rampe. Der Mausstrahl trifft die Stegebene auf 8 m Höhe. Auf den beiden markierten Flächen zwischen den Bandtrassen lassen sich Masten ohne Raster setzen. Mindestabstand 3 m, Reihenfolge von der Basis zur Station. Die Vorschau misst die geraden Spannweiten zwischen den Mastköpfen. Der Durchhang des [Kabels](Nachtschicht/Source/Nachtschicht/OutpostCable.cpp) ist rein optisch. Die Masten blockieren den Piloten im Prototyp noch nicht.

**Bedienung.** Linksklick setzt einen Mast, Rechtsklick nimmt den letzten zurück und schließt bei leerem Entwurf die Planung. Erneutes **L** oder ein Kamerawechsel verwirft den Entwurf. Beim Umbau bleibt die alte Leitung bis zur Bestätigung im bisherigen Schaltzustand. Die Bestätigung schaltet die neue Leitung ein. Der Entwurf sperrt Schießen und Kraftsprung. Die Welle und die Produktion laufen weiter.

**Betrieb.** Nur der Bohrer hängt an der Außenleitung. [FOreProduction](Nachtschicht/Source/Nachtschicht/OreProduction.h) hält die Bohrzeit bei fehlender Versorgung fest. Der Pilot kann weiterhin Erz entnehmen. Das Band transportiert auch gepuffertes Erz und die Schmelze schließt ihre Chargen ab. Die Ergebniszeile „Ohne Strom“ summiert die Zeit ohne Anschluss und alle Abschaltungen ab Fertigstellung der Station. Der Vergleichswert bleibt beim Neustart erhalten. Leistungslimits, Gegnerangriffe auf Masten und Akkus folgen später.

**Prüflauf.** Der [Feldtest](Nachtschicht/Source/Nachtschicht/Tests/PowerTest.cpp) setzt einen Mast am Stegknick, nimmt ihn zurück, setzt ihn neu und bestätigt am Stationsrelais. Ein zweiter Entwurf wird verworfen. Während der ersten Fahrt fällt die Leitung für gut sieben Sekunden aus. Die Kiste erreicht die Basis, der Bohrer behält seinen Fortschritt. Die nächste Kiste fährt nach der Restzeit ab.

| Simulierte FPS | Bohrzeit vor Ausfall | Restzeit nach Einschalten |
|---:|---:|---:|
| 30 | 1,433 s | 1,567 s |
| 60 | 1,400 s | 1,600 s |
| 120 | 1,392 s | 1,608 s |

Die Abschaltung erfolgt beim nächsten Eingabebild. Die Summe beider Zeiten beträgt jeweils drei Sekunden. Alle 20 Projekttests bestanden mit NullRHI bei 60 FPS, die sieben Außenpostentests zusätzlich bei 30 und 120 FPS. Im gepackten Linux-Spiel mit Vulkan bei 1440 × 810 und 60 FPS bestanden alle sieben Außenpostentests. Die Mausplatzierung ergab 67,82 m Leitung über den Stegknick, der Bohrer lief nach 1,600 s Restzeit in den nächsten Zyklus.

```bash
/mnt/data_ssd/Unreal/Builds/Nachtschicht-3e/Linux/Nachtschicht.sh \
  -RenderOffScreen -ResX=1440 -ResY=810 -unattended -nosound -noanalytics \
  -UseFixedTimeStep -fps=60 -OutpostScreenshots \
  -ExecCmds="Automation RunTests Nachtschicht.Outpost;Quit"
```

<a id="standardmunition"></a>
### 3f · Standardmunition

**Startvorrat.** Die Maschinenkanonen führen je 96 Patronen. Die bisherige A+B-Welle verbraucht je 84 Schuss, auf dem Ostweg erreichte ein einzelner Turm bis zu 96. Für die Rampe wählen wir deshalb 32 volle Dreiersalven statt der im GDD für die spätere Spielbalance vorgeschlagenen 30. Mit dem Baupaket schaltet **N** vor dem Start auf einen knappen Vorrat von 72 Patronen pro Turm und wieder zurück. **R** behält diese Wahl bei. Beim Zurücklegen des Pakets gilt wieder der volle Vorrat.

**Werkstatt.** Die [Schmelze](Nachtschicht/Source/Nachtschicht/OreProduction.h) zählt alle gegossenen Barren. Die Presse reserviert einen freien Barren, sobald die Munitionsreserve leer ist, und produziert in zwei Sekunden 60 Schuss. Metall und Arbeitszeit werden erst ab Gussende angerechnet. Freie Barren bleiben auf der Ablage. Die [Presse am Hauptkern](Nachtschicht/Source/Nachtschicht/BaseSmelter.cpp) arbeitet auch dann weiter, wenn das Band hält oder die Außenleitung ausfällt. Die erste Ausbaustufe fasst eine Kiste. Solange Patronen im Lager liegen, bleiben weitere Barren frei.

**Verteilung.** Die [Kanone](Nachtschicht/Source/Nachtschicht/Autocannon.cpp) verbraucht pro abgegebenem Schuss genau eine Patrone. Die Sichtprüfung in der Planung bleibt unabhängig vom Magazin. Ab 48 Schuss oder weniger meldet ein Turm Bedarf. Die [Werkstatt](Nachtschicht/Source/Nachtschicht/StandardAmmo.h) prüft beide Anfragen nach dem Feuern im selben Simulationsschritt. Das leerere Magazin hat Vorrang. Bei gleichem Stand teilen sich die Türme den Rest so gleichmäßig wie möglich. Eine leere Kanone setzt selbstständig wieder ein. Diese lokale Verteilung ist sofortig. Es gibt noch keine Fahrt zu entfernten Geschützen.

**Bilanz.** Gegossene Barren verteilen sich auf freie Barren, die laufende Pressung und fertige Kisten. Jede Kiste enthält 60 Schuss. Zusammen ergeben Nachladungen und Reserve die gesamte Produktion. Pro Turm müssen Startmunition und Nachladungen genau der Summe aus abgegebenen Schüssen und Magazinrest entsprechen.

**Vergleich.** Der [Feldtest](Nachtschicht/Source/Nachtschicht/Tests/AmmoTest.cpp) läuft mit dem Baupaket zu Fuß zum Erzfeld und verbindet die Station nach rund einer Sekunde. Im ersten Versuch trennt er die Leitung sofort wieder. Beide Versuche verwenden A+B ohne Mauer, 72 Schuss je Turm und keinen Pilotenbeschuss.

| Simulierte FPS | Ohne Strom · Kern fällt | Mit Strom · erste Nachladung | Mit Strom · Wellenende | Kernpunkte | Magazinreste A / B |
|---:|---:|---:|---:|---:|---:|
| 30 | 51,908 s | 41,033 s | 49,867 s | 60 | 49 / 47 |
| 60 | 51,908 s | 41,050 s | 49,867 s | 60 | 49 / 47 |
| 120 | 51,908 s | 41,050 s | 49,867 s | 60 | 49 / 47 |

Ohne Strom waren beide Magazine leer. Mit Strom lieferten zwei Barren 120 Schuss. Bei 60 FPS gingen aus der ersten Kiste 31 Patronen an A und 29 an B. Danach hatten beide Türme je 34 Schuss. Mit vollen Startmagazinen hielt A+B im regulären Vergleich auch ohne Nachschub mit 60 Kernpunkten.

Bei 60 FPS bestanden alle 22 Projekttests mit NullRHI, die neun Außenpostentests zusätzlich bei 30 und 120 FPS. Im gepackten Linux-Spiel bestanden alle neun Außenpostentests mit Vulkan bei 1440 × 810 und 60 FPS. Beide Versuche lieferten dieselben Zeiten und Bestände wie der 60-FPS-Lauf im Editor.

```bash
/mnt/data_ssd/Unreal/Builds/Nachtschicht-3f/Linux/Nachtschicht.sh \
  -RenderOffScreen -ResX=1440 -ResY=810 -unattended -nosound -noanalytics \
  -UseFixedTimeStep -fps=60 -OutpostScreenshots \
  -ExecCmds="Automation RunTests Nachtschicht.Outpost;Quit"
```

<a id="spielstand"></a>
### 3g · Speichern und Laden auf der Rampe

**Bedienung.** **F6** speichert eine laufende Welle mit oder ohne Außenposten. Der Einzeltest und die Bauplanung vor dem Start sind ausgenommen. **F7** funktioniert auch nach einem Neustart, mitten im Kampf und in der Auswertung. Die Welle läuft nach dem Laden direkt weiter. **R** lässt die Datei unangetastet. Der Hinweis am unteren Bildschirmrand zeigt den Zeitpunkt der Aufnahme oder eine Fehlermeldung. F5 und F9 sind in dieser Unreal-Installation bereits für Debugansicht und Screenshot belegt.

**Datei.** Ein einzelner lokaler Speicherplatz liegt unter `Saved/SaveGames/Rampe.sav` im jeweiligen Projektverzeichnis. Im Linux-Paket ist das `Linux/Nachtschicht/Saved/SaveGames/Rampe.sav`. Editor und jedes separat entpackte Spiel haben eigene Verzeichnisse. Automatisierte Tests verwenden ausschließlich `Saved/Automation/Rampe.sav`.

**Format.** Der [Spielstand](Nachtschicht/Source/Nachtschicht/RampCheckpoint.cpp) enthält eine Kennung für die Rampe, Versionsnummer 1, die Werte für den Spielablauf und eine CRC-Prüfsumme gegen versehentliche Beschädigung. Die Dateigröße ist auf 32 KiB begrenzt. Beim Speichern wird zuerst eine temporäre Datei im selben Verzeichnis geschrieben. Unter Linux ersetzt das abschließende Umbenennen den bisherigen Stand. Beim Laden liest das Spiel in eine separate Datenstruktur. Es prüft unter anderem die Version, die Anzahl der Einträge, Platznummern, Frachtzeiten und die Bilanzen von Erz und Munition, bevor es die aktuelle Welle ersetzt. Eine Migration zwischen Formatversionen gibt es bisher nicht.

**Wiederherstellung.** Die [Rundensteuerung](Nachtschicht/Source/Nachtschicht/RampSave.cpp) verwendet für diese feste Karte die Nummern der Turmplätze und Fundamente, die Reihenfolge der Mauersegmente und die Startreihenfolge der Gegner. Referenzen auf laufende Unreal-Objekte stehen nicht in der Datei.

| Bereich | Gespeicherte Werte und Verhalten beim Laden |
|---|---|
| Kampf | Zeit bis zum nächsten Start, Restzeit des Simulationsschritts, Tor und Kern, Brecher, Gegnerleben, Weg, Strecke und Bissfortschritt. Die Türme behalten Ausrichtung, Salvenstand, Ladepause und Patronen. |
| Bau | Zellen und Orientierung der Mauern, Strukturpunkte, Bauauftrag, Druckfortschritt und Rückflug. Die Wegkreuzungen werden aus den Plänen neu berechnet. Die Drohne am Außenposten verwendet den ursprünglichen Startpunkt des Baupakets. |
| Versorgung | Stromtrasse mit Masten und Schaltzustand, Lager, Bohrer, Fracht im Anzug, Banduhr und absolute Ankunftszeiten auf dieser Uhr. Die Strecke wird aus dem Fundament neu aufgebaut. Das Laden löst keine Lieferung aus. |
| Verarbeitung | Freies und reserviertes Erz, verbleibende Zeit bis zum Guss, Barren, Pressenfortschritt, Munitionsreserve und Nachladungen. |
| Pilot | Position, Bewegung, Kameramodus, Zoom, Sprungzustand, Abklingzeiten und Treffer. Maustasten, unbestätigte Bauvorschauen und kurzlebige Effekte werden verworfen. Der Rundenvergleich bleibt an die Sitzung gebunden. |

**Vergleichstest.** Der [Transporttest](Nachtschicht/Source/Nachtschicht/Tests/CheckpointTest.cpp) speichert zunächst während eines Gusses und überschreibt den Stand während des Pressens. Zwei Kisten stehen auf dem Band, der Pilot trägt Erz und der Bohrer ist abgeschaltet. Eine veränderte Testdatei wird ohne Verlust der laufenden Welle abgewiesen. Der Test lässt den ursprünglichen Versuch zu Ende laufen, wechselt Turmaufstellung und Gegnerwahl und lädt dann die Datei. Die erste Kiste wird bei Erreichen ihrer Ankunftszeit genau einmal gutgeschrieben.

| Simulierte FPS | Speicherzeit | Erz geliefert am Ende | Nachgeladen | Magazinreste A / B | Kernpunkte | Wellenende |
|---:|---:|---:|---:|---:|---:|---:|
| 30 | 26,567 s | 8 | 108 | 60 / 72 | 60 | 49,867 s |
| 60 | 26,500 s | 8 | 108 | 60 / 72 | 60 | 49,867 s |
| 120 | 26,467 s | 8 | 108 | 60 / 72 | 60 | 49,867 s |

Die Resultate stimmen jeweils vor und nach dem Laden überein. Für die Messung startet der Pilot direkt am Messpunkt. Der [Mauertest](Nachtschicht/Source/Nachtschicht/Tests/BuildSaveTest.cpp) speichert bei 16,533 s während einer Reparatur. Nach dem Entfernen der ursprünglichen Mauer stellt das Laden die offene Bresche und den Druckauftrag wieder her. Bei 60 FPS blockiert das Segment ab 19,117 s wieder den Weg.

Alle 24 Projekttests bestanden mit NullRHI bei 60 FPS. Die elf Außenpostentests bestanden zusätzlich bei 30 und 120 FPS sowie im gepackten Linux-Spiel mit Vulkan bei 1440 × 810 und 60 FPS. Der zweite Prozess lud die 957 Byte große Testdatei aus dem ersten Lauf und erreichte dieselben Bestände und dasselbe Wellenende.

```bash
game=/mnt/data_ssd/Unreal/Builds/Nachtschicht-3g/Linux/Nachtschicht.sh
"$game" -RenderOffScreen -ResX=1440 -ResY=810 -unattended -nosound -noanalytics \
  -UseFixedTimeStep -fps=60 -OutpostScreenshots -ExecCmds="Automation RunTests Nachtschicht.Outpost;Quit"
"$game" -RenderOffScreen -ResX=1440 -ResY=810 -unattended -nosound -noanalytics \
  -UseFixedTimeStep -fps=60 -ResumeRampTest -ExecCmds="Automation RunTests Nachtschicht.Outpost.Checkpoint;Quit"
```

<a id="bandkollision"></a>
### 3h · Kollision am Förderband

**Bau.** Beim Aussetzen des Baupakets bereitet [AOreConveyor](Nachtschicht/Source/Nachtschicht/OreConveyor.cpp) die gewählte Strecke verdeckt vor. Fünf gedrehte Quader folgen den geraden Abschnitten bis zur Oberkante der Schienen. Ein sechster umschließt den Wareneingang. Die Anlage prüft nach fünf Sekunden dieselben sechs Volumen auf Belegung. Steht der Pilot im Weg, zeichnet das HUD den Umriss des belegten Abschnitts rot auf den Boden. Sobald der Weg frei ist, geht die Station innerhalb der laufenden Auftragsfrist automatisch in Betrieb.

**Bewegung.** Die Quader blockieren nur den Kanal `Pawn`. Der Anzug kann an der Schiene entlanglaufen. Kameraführung und Sichtlinien bleiben unverändert. Die Kisten haben weiterhin keine eigene Kollision. **C** stoppt die Fracht, die Schienen bleiben fest. **R** entfernt auch die Kollisionskörper. Beim Laden entsteht die Geometrie aus der Standortwahl. Erst eine aktive Station schaltet die Sperren ein. Das Dateiformat bleibt bei Version 1.

**Prüflauf.** [Nachtschicht.Outpost.BeltCollision](Nachtschicht/Source/Nachtschicht/Tests/BeltCollisionTest.cpp) stellt den Piloten während des Baus zuerst an die innere Schiene, im zweiten Versuch in den äußeren Wareneingang. Er speichert die blockierte Baustelle, gibt sie frei und lädt den Stand erneut. Nach der Inbetriebnahme läuft der Pilot vom Depot zum Messpunkt und wieder zurück. Der Test fährt den Anzug quer gegen die Schiene, hält das Band an und prüft nach Speichern, Reset und Laden Position und Kollision. Die Mitte des Anzugs bleibt dabei 1,77 m von der Bandmitte entfernt. Das entspricht der halben Schienenbreite zuzüglich 92 cm Kapselradius.

| Simulierte FPS | Erzfeld hin / zurück | Felsnische hin / zurück |
|---:|---:|---:|
| 30 | 12,067 / 11,533 s | 12,067 / 11,600 s |
| 60 | 12,067 / 11,583 s | 12,017 / 11,583 s |
| 120 | 12,050 / 11,575 s | 12,017 / 11,600 s |

Alle 25 Projekttests bestanden mit NullRHI bei 60 FPS, die zwölf Außenpostentests zusätzlich bei 30 und 120 FPS. Im Linux-Paket mit Vulkan bei 1440 × 810 und 60 FPS bestanden alle zwölf Außenpostentests. Nach einem Prozessneustart ergab der Spielstand bei 26,500 s erneut acht gelieferte Erzeinheiten, 108 nachgeladene Patronen und 60 Kernpunkte bei Wellenende nach 49,867 s.

**Mastsignale.** Bei abgeschalteter Leitung verwenden die [Masten](Nachtschicht/Source/Nachtschicht/OutpostCable.cpp) nun das bernsteinfarbene Material `MI_Amber`. Im Spielbild `PowerOff.png` sind die gelben Mastköpfe bei dunkler Leitung sichtbar. Die in 3g reproduzierte Warnung über das fehlende Material-Flag `InstancedStaticMeshes` von `M_Ember` blieb aus.

```bash
game=/mnt/data_ssd/Unreal/Builds/Nachtschicht-3h/Linux/Nachtschicht.sh
"$game" -RenderOffScreen -ResX=1440 -ResY=810 -unattended -nosound -noanalytics \
  -UseFixedTimeStep -fps=60 -OutpostScreenshots -ExecCmds="Automation RunTests Nachtschicht.Outpost;Quit"
"$game" -RenderOffScreen -ResX=1440 -ResY=810 -unattended -nosound -noanalytics \
  -UseFixedTimeStep -fps=60 -ResumeRampTest -ExecCmds="Automation RunTests Nachtschicht.Outpost.Checkpoint;Quit"
```

<a id="frachtgondel"></a>
### 4a · Erste Frachtgondel

**Versuchsaufbau.** Auf der Westseite von `L_Rampe` liegen zwei feste Stationen. Die Talstation im Pumpgrund hat acht Einheiten Kondensat im Lager. Die Bergstation am Sattel ist leer. Die Ladung von vier Einheiten entspricht dem Normalbetrieb im [Rechenbeispiel zur zweiten Nacht](GDD.md#rechenbeispiel-für-die-zweite-nacht). Für den Rampentest sind die Fahrzeiten verkürzt. Pumpe, Rohr, Raffinerie und Stromverbrauch folgen später. Die Anlage transportiert nur Fracht. Der Pilot kann noch nicht mitfahren.

**Auftrag.** Vor dem Start wählt **K** ohne Baupaket den Gondelauftrag anstelle der Probe. Die Leertaste startet Welle und Seilbahn. Die erste Lieferung muss innerhalb der 60 Sekunden eintreffen und der Kern muss die Welle überstehen. Während der Welle hält **K** nur die Seilbahn an und setzt sie wieder in Gang. **B** wechselt zwischen Streckenübersicht und Pilot. **R** behält den Auftrag bei und stellt beide Ladungen im Tal bereit.

**Transport.** [FGondola](Nachtschicht/Source/Nachtschicht/Gondola.h) verwendet eine eigene Uhr für zwei Umläufe. Solange die Talstation einen festen Anfangsbestand und die Bergstation keinen Verbraucher hat, lassen sich alle drei Bestände aus dieser Uhr bestimmen. Die Summe bleibt acht. Beim Anschluss der Pumpe in 4b braucht das Tal einen veränderlichen Lagerbestand.

| Betriebszeit | Vorgang | Pumpgrund | Gondel | Sattel |
|---:|---|---:|---:|---:|
| 0 s | Bereit zum Beladen | 8 | 0 | 0 |
| 2 s | Erste Abfahrt | 4 | 4 | 0 |
| 11 s | Erste Ankunft | 4 | 0 | 4 |
| 13–20 s | Leere Rückfahrt | 4 | 0 | 4 |
| 22 s | Zweite Abfahrt | 0 | 4 | 4 |
| 31 s | Zweite Ankunft | 0 | 0 | 8 |
| 40 s | Gondel wieder im Tal | 0 | 0 | 8 |

**Darstellung.** [AFreightLine](Nachtschicht/Source/Nachtschicht/FreightLine.cpp) spannt zwei Seile mit 1,50 m Durchhang zwischen den Portalen. Der Höhenunterschied zwischen den Ladeflächen beträgt 9,20 m. Seile und Laufrollen verwenden dieselbe Kurve. Der Korb bleibt waagerecht. Die Anzeige folgt der Bewegung einschließlich Anfahren und Abbremsen. Bei der Ankunft wechselt der Satz aus vier Behältern direkt auf die Ablage am Sattel.

**Spielstand.** Dateiversion 2 ergänzt die Auftragswahl, den Schaltzustand und die Betriebszeit am Ende der bisherigen Nutzdaten. Der Lader akzeptiert weiterhin Version 1 und lässt dann die Seilbahn deaktiviert. Der gespeicherte 3h-Teststand mit zwei Erzkisten bei 26,567 s lief im neuen Editor-Build bis zum bisherigen Wellenende bei 49,867 s. Die älteren Builds können Version 2 nicht lesen.

**Prüflauf.** Die [Gondeltests](Nachtschicht/Source/Nachtschicht/Tests/GondolaTest.cpp) prüfen die Übergaben auf beiden Seiten der Zeitgrenzen, die Lieferfrist bei Stillstand und den vollständigen Ablauf mit A+B. Im Feldtest hält die Gondel auf halber Strecke. Der Test speichert, fährt bis zur leeren Rückfahrt, setzt die Welle zurück und wechselt zum Probenauftrag. Nach dem Laden steht die Gondel mit vier Behältern an derselben Stelle. Die erste Lieferung erfolgt in beiden Durchgängen nach genau elf Betriebssekunden.

Alle 27 Projekttests bestanden mit NullRHI bei 60 FPS. Beide Versorgungstests bestanden zusätzlich bei 30 und 120 FPS sowie im gepackten Linux-Spiel mit Vulkan bei 1440 × 810 und 60 FPS. Durch die kurze Testpause traf die erste Lieferung bei 11,533 s, 11,517 s bzw. 11,508 s Wellenzeit ein (30, 60 bzw. 120 FPS). Ein zweiter Linux-Prozess lud den 717 Byte großen Teststand und bestätigte dieselbe erste Ankunft bei 11,517 s. Im Linux-Spiel standen bei Wellenende nach 49,87 s acht Behälter am Sattel, die Gondel war leer und der Kern hatte 60 Punkte.

```bash
game=/mnt/data_ssd/Unreal/Builds/Nachtschicht-4a/Linux/Nachtschicht.sh
"$game" -RenderOffScreen -ResX=1440 -ResY=810 -unattended -nosound -noanalytics \
  -UseFixedTimeStep -fps=60 -GondolaScreenshots -ExecCmds="Automation RunTests Nachtschicht.Supply;Quit"
"$game" -RenderOffScreen -ResX=1440 -ResY=810 -unattended -nosound -noanalytics \
  -UseFixedTimeStep -fps=60 -ResumeGondolaTest -ExecCmds="Automation RunTests Nachtschicht.Supply.Gondola;Quit"
```

<a id="kondensatpumpe"></a>

### 4b · Kondensatpumpe und Rohr

**Förderung.** Beide Stationen starten leer. Die Pumpe im Pumpgrund braucht drei Sekunden für einen Hub. Der Transport durch das Rohr dauert eine weitere Sekunde. **P** hält einen laufenden Hub an. Bereits abgegebenes Kondensat erreicht die Talstation auch bei ausgeschalteter Pumpe. **K** hält die Seilbahn unabhängig davon an. Bei acht Einheiten im Tal ruht die Förderung, bis die nächste Abfahrt vier Plätze freigibt. Eine manuell abgeschaltete Pumpe bleibt dabei aus.

**Bestände.** [FGondola](Nachtschicht/Source/Nachtschicht/Gondola.h) zählt alle am Rohrende eingetroffenen Einheiten. Abzüglich der fahrenden und der am Sattel angekommenen Fracht ergibt sich der Talbestand. Die Betriebszeit der Gondel läuft beim Warten auf vier Behälter und bei manuellem Halt nicht weiter. [AFreightLine](Nachtschicht/Source/Nachtschicht/FreightLine.cpp) zeigt den Kolben, den Fluss im Rohr und jeden Behälter im Tal. Am Sattel sind bis zu acht Behälter sichtbar. Die Anzeige zählt den gesamten Vorrat.

| Wellenzeit ohne Eingriff | Vorgang | Tal | Gondel | Sattel |
|---:|---|---:|---:|---:|
| 4 s | Erster Behälter am Rohrende | 1 | 0 | 0 |
| 16 s | Beladen beginnt | 4 | 0 | 0 |
| 18 s | Erste Abfahrt | 0 | 4 | 0 |
| 27 s | Erste Lieferung | 2 | 0 | 4 |
| 36 s | Gondel wieder im Tal | 5 | 0 | 4 |
| 38 s | Zweite Abfahrt | 1 | 4 | 4 |

**Längere Welle für den Spieltest.** Der Gondelauftrag wählt die lange Welle vor. In der Planung schaltet **U** auch beim Probenauftrag und beim Außenposten die Dauer um. Die kurze Welle behält zwölf Gegner, drei Sekunden Abstand und 60 Sekunden Auftragsfrist. Die lange Welle hat 40 Gegner, 4,25 Sekunden Abstand und 180 Sekunden Auftragsfrist. Ein erfüllter Auftrag endet mit der erfolgreichen Verteidigung. In der langen Welle wechselt jeder Turm automatisch bis zu drei Ersatzmagazine mit je 96 Schuss ein. Diese Reserve zählt getrennt von den Lieferungen der Munitionspresse.

**Spielstand.** [Dateiversion 3](Nachtschicht/Source/Nachtschicht/RampCheckpoint.cpp) ergänzt Pumpenschalter, Fortschritt von Hub und Rohrtransport, eingegangene Menge und verbrauchte Ersatzmagazine. Die gespeicherte Wellengröße bestimmt den Zeitplan. Bei Version 2 mit aktiver Seilbahn zählen die acht ursprünglichen Behälter als bereits eingegangen. Version 1 startet ohne Seilbahn. Beide älteren Versionen behalten die kurze Welle.

**Prüfläufe.** Die [Versorgungstests](Nachtschicht/Source/Nachtschicht/Tests/GondolaTest.cpp) prüfen die erste Lieferung nach 27 Sekunden ohne Eingriff und den Wiederanlauf nach einem vollen Lager. Im Feldtest bleibt die Seilbahn zunächst bis Sekunde 33 stehen. Über der Schlucht hält der Test Pumpe und Gondel an und speichert. Nach erneutem Laden erreicht dieselbe Ladung den Sattel nach elf Betriebssekunden. Ein zweiter Speicherpunkt nach 102 Sekunden lädt mit 25 gestarteten Läufern und den bereits angebrochenen Ersatzmagazinen.

Alle 27 Projekttests bestanden mit NullRHI bei 60 FPS. Beide Versorgungstests bestanden auch bei 120 FPS mit NullRHI und im Linux-Paket mit Vulkan bei 1440 × 810 und 30 FPS. Die erste Lieferung mit Testpausen traf bei 44,567 / 44,533 / 44,517 Sekunden Wellenzeit ein (30 / 60 / 120 FPS). In allen drei Läufen hielt A+B den Kern mit 100 Punkten bis zum Sieg nach 172,367 Sekunden. Von 36 geförderten Einheiten lagen acht im Tal und 28 am Sattel. Turm A verbrauchte drei Ersatzmagazine, Turm B zwei.

Ein zweiter Linux-Prozess lud den 945 Byte großen Spielstand mit angehaltener Gondel und abgeschalteter Pumpe. Erste Ankunft, Wellenende, Bestände und Kernpunkte stimmten mit dem ersten Linux-Lauf überein.

```bash
game=/mnt/data_ssd/Unreal/Builds/Nachtschicht-4b/Linux/Nachtschicht.sh
"$game" -RenderOffScreen -ResX=1440 -ResY=810 -unattended -nosound -noanalytics \
  -UseFixedTimeStep -fps=30 -GondolaScreenshots -ExecCmds="Automation RunTests Nachtschicht.Supply;Quit"
"$game" -RenderOffScreen -ResX=1440 -ResY=810 -unattended -nosound -noanalytics \
  -UseFixedTimeStep -fps=30 -ResumeGondolaTest -ExecCmds="Automation RunTests Nachtschicht.Supply.Gondola;Quit"
```

<a id="raffinerie"></a>

### 4c · Raffinerie am Sattel

**Ablauf.** Im Gondelauftrag startet die Raffinerie automatisch mit der ersten Lieferung. Das Rezept folgt dem [Rechenbeispiel zur zweiten Nacht](GDD.md#rechenbeispiel-für-die-zweite-nacht). Für den Rampentest dauert jeder Durchlauf acht Sekunden, damit sich Vorrat und Produktionsfortschritt beobachten lassen. Der Tank beginnt leer. Der Treibstoff bleibt bis zum Wellenende im Lager. Die Siegbedingung aus 4b bleibt erhalten.

| Zeit ohne Eingriff | Ereignis | Kondensat frei | In Arbeit | Treibstoff | Restlaufzeit ohne Nachschub |
|---:|---|---:|---:|---:|---:|
| 27 s | Vier Behälter kommen an | 2 | 2 | 0 | 16 s |
| 35 s | Zweiter Durchlauf beginnt | 0 | 2 | 1 | 8 s |
| 43 s | Lager leer | 0 | 0 | 2 | 0 s |
| 47 s | Zweite Ladung kommt an | 2 | 2 | 2 | 16 s |

**Unterbrechungen.** [FCondensateRefinery](Nachtschicht/Source/Nachtschicht/Gondola.h) reserviert bei jedem Start zwei Einheiten und schreibt beim Abschluss einen Treibstoff gut. **J** hält die Verarbeitung mit ihrer Restzeit an. **K** stoppt die Seilbahn und **P** schaltet die Pumpe. Auch wenn beide stillstehen, verarbeitet die Raffinerie den vorhandenen Vorrat. Bei einem Zeitschritt über die Ankunft hinweg steht die neue Fracht erst ab dem Entladezeitpunkt zur Verfügung.

**Anzeige.** Die [Anlage](Nachtschicht/Source/Nachtschicht/FreightLine.cpp) zeigt bis zu acht freie Behälter am Anleger. Ein goldener Ring steigt während der Verarbeitung an der Kolonne auf. Der Tank zeigt die ersten 16 Einheiten Treibstoff. Das [HUD](Nachtschicht/Source/Nachtschicht/RampHUD.cpp) zählt den gesamten Bestand und zeigt die verbleibende Produktionszeit aus laufendem Durchgang und freien Behältern. Die Abrechnung trennt insgesamt geliefertes Kondensat, freie und reservierte Mengen sowie fertigen Treibstoff.

**Spielstand.** [Version 4](Nachtschicht/Source/Nachtschicht/RampCheckpoint.cpp) speichert Schalter, Restzeit und Treibstoff. Der freie Bestand ergibt sich aus der gelieferten Menge abzüglich reservierter und verbrauchter Einheiten. Beim Laden älterer Spielstände ist das bisher gelieferte Kondensat vollständig verfügbar. Der 945 Byte große Teststand aus 4b mit angehaltener Gondel lief im Editor bei 30 FPS bis zum Sieg.

**Prüfläufe.** Die [Versorgungstests](Nachtschicht/Source/Nachtschicht/Tests/GondolaTest.cpp) prüfen unter anderem die exakten Übergaben bei 27, 35 und 43 Sekunden, zwei Lieferungen bei angehaltener Raffinerie und den Wiederanlauf. Im Feldtest hält **J** bei Sekunde 96 den sechsten Durchlauf an. Der Test speichert bei Sekunde 102, lässt die Raffinerie weiterlaufen und lädt bei Sekunde 104. Nach dem Laden sind fünf Treibstoff im Tank und die angehaltene Verarbeitung setzt nach **J** mit exakt der gespeicherten Restzeit fort.

Alle 28 Projekttests bestanden mit NullRHI bei 60 FPS. Die drei Versorgungstests bestanden auch bei 120 FPS und im Linux-Paket mit Vulkan bei 1440 × 810 und 30 FPS. In allen Läufen verteidigte A+B den Kern mit 100 Punkten bis zum Sieg bei 172,367 Sekunden. Von 36 geförderten Einheiten lagen acht im Tal. Von den 28 gelieferten Einheiten waren 24 zu zwölf Treibstoff verarbeitet, zwei in Arbeit und zwei frei.

Beim ersten Neustart fehlte die Abschlussmeldung im Log. Ein erneuter Linux-Start mit Screenshots lud den 961 Byte großen Spielstand über der Schlucht und bestätigte dieselbe erste Ankunft bei 44,567 Sekunden, dieselben Endbestände und den Sieg.

```bash
game=/mnt/data_ssd/Unreal/Builds/Nachtschicht-4c/Linux/Nachtschicht.sh
"$game" -RenderOffScreen -ResX=1440 -ResY=810 -unattended -nosound -noanalytics \
  -UseFixedTimeStep -fps=30 -GondolaScreenshots -ExecCmds="Automation RunTests Nachtschicht.Supply;Quit"
"$game" -RenderOffScreen -ResX=1440 -ResY=810 -unattended -nosound -noanalytics \
  -UseFixedTimeStep -fps=30 -ResumeGondolaTest -GondolaScreenshots -ExecCmds="Automation RunTests Nachtschicht.Supply.Gondola;Quit"
```

<a id="drohnenreserve"></a>

### 4d · Drohnenreserve

**Einsatz.** Im Gondelauftrag steht eine Kampfdrohne neben der Bergstation bereit. Mit **X** schickt der Spieler sie zur Rampe. Der Tank enthält zum Start sechs Einheiten Treibstoff wie im [Rechenbeispiel zur zweiten Nacht](GDD.md#rechenbeispiel-für-die-zweite-nacht). Ein Flug kostet sechs Einheiten einschließlich Rückkehr. Solange die Drohne unterwegs ist oder der Tank weniger als sechs Einheiten enthält, bleibt ein weiterer Startbefehl wirkungslos. Die Baudrohne für die Mauer hat weiterhin ihren eigenen Auftrag.

| Zeit ab Start | Verhalten |
|---|---|
| 0 bis 3 s | Der Tank gibt den Treibstoff ab. Die Drohne steigt auf und fliegt zur Rampe. |
| 3 bis 27 s | Die Drohne schwebt über der Stellung und schießt bei freier Sicht auf den vordersten erreichbaren Gegner. |
| 27 bis 30 s | Die Drohne stellt das Feuer ein und kehrt zum Sattel zurück. |
| Ab 30 s | Sobald genügend Treibstoff im Tank ist, kann der Spieler erneut starten. |

**Versorgung.** [FDroneReserve](Nachtschicht/Source/Nachtschicht/DroneReserve.h) zählt die Starts. Der Tankinhalt ergibt sich aus Startreserve und hergestelltem Treibstoff abzüglich sechs Einheiten pro Start. Damit bleibt die Kondensatbilanz der Raffinerie auch nach einem Verbrauch nachvollziehbar. Ohne Unterbrechung entstehen um Sekunde 35, 43, 55, 63, 75 und 83 die ersten sechs Einheiten. Nach dem ersten Flug reicht die dritte verarbeitete Lieferung für einen weiteren Start. Das HUD zeigt die Zahl der noch finanzierbaren Starts und während des Flugs die Zeit bis zur Landung.

**Kampf.** [ARampEncounter](Nachtschicht/Source/Nachtschicht/RampEncounter.cpp) prüft im festen Kampfschritt die Reichweite von 39 Metern und die Sichtlinie vom Geschütz aus. Ein Treffer verursacht zehn Schaden. Zwischen zwei Schüssen liegen mindestens 0,75 Sekunden. Die Drohne benötigt keine Turmmagazine. [AFreightLine](Nachtschicht/Source/Nachtschicht/FreightLine.cpp) stellt den Landeplatz, die Flugbahn, die Triebwerke und die Schüsse dar. Die Abrechnung führt Treffer und Abschüsse der Drohne getrennt von den Pilotentreffern auf.

**Spielstand.** [Version 5](Nachtschicht/Source/Nachtschicht/RampCheckpoint.cpp) speichert die Zahl der Flüge, Treffer und Abschüsse sowie die verbleibende Flugzeit, die Schusspause und den letzten Zielpunkt. Die Position folgt aus der Flugzeit. Beim Laden wird der laufende Flug ohne erneute Abbuchung fortgesetzt. Ältere Gondelspielstände beginnen mit ungenutzter Startreserve und behalten die bisherige Produktion.

**Prüfläufe.** Die [Versorgungstests](Nachtschicht/Source/Nachtschicht/Tests/GondolaTest.cpp) prüfen die Flugphasen bei stillstehender Versorgung, die Ablehnung eines zweiten Starts während des Flugs und den Start mit dem sechsten produzierten Treibstoff. Im Feldtest startet die Drohne nach 33 Sekunden. Der Test hält die beladene Gondel über der Schlucht an und speichert während der Verteidigung. Nach dem Laden prüft er Position, Restzeit, Treffer und Schusspause. Nach dem ersten Rückflug reichen die zwei hergestellten Einheiten noch nicht für einen neuen Start. Bei Sekunde 108 startet die Drohne erneut und bei Sekunde 138 ist sie zurück.

Alle 29 Projekttests bestanden mit NullRHI bei 60 FPS. Die vier Versorgungstests bestanden auch bei 120 FPS und im Linux-Paket mit Vulkan bei 1440 × 810 und 30 FPS. Nach einem Neustart lud das Linux-Spiel den 1013 Byte großen Spielstand während des ersten Flugs. In allen Läufen erzielte die Drohne in zwei Einsätzen 15 Treffer und einen Abschuss. Der Kern hatte bei Wellenende nach 172,508 Sekunden noch 100 Punkte. Die Raffinerie produzierte zwölf Einheiten Treibstoff. Zusammen mit der Startreserve blieben nach zwei Flügen sechs Einheiten im Tank.

```bash
game=/mnt/data_ssd/Unreal/Builds/Nachtschicht-4d/Linux/Nachtschicht.sh
"$game" -RenderOffScreen -ResX=1440 -ResY=810 -unattended -nosound -noanalytics \
  -UseFixedTimeStep -fps=30 -GondolaScreenshots -ExecCmds="Automation RunTests Nachtschicht.Supply;Quit"
"$game" -RenderOffScreen -ResX=1440 -ResY=810 -unattended -nosound -noanalytics \
  -UseFixedTimeStep -fps=30 -ResumeGondolaTest -GondolaScreenshots -ExecCmds="Automation RunTests Nachtschicht.Supply.Gondola;Quit"
```

### Speicheraufteilung

| Ort | Empfohlener Inhalt |
|---|---|
| System-NVMe, Samsung 990 PRO | Engine, aktiver Projektordner einschließlich `Content`, `Source`, `Intermediate` und `Binaries`. Lokaler Zen-Cache zunächst am Standardort. Bei der Prüfung waren noch rund 91 GiB frei. |
| `/mnt/data_ssd/Unreal/SourceAssets` | Große Quelldateien vor dem Import, etwa Blender-Dateien, hochauflösende Texturen und Referenzmaterial. Für spätere Reimporte den Pfad stabil halten. |
| `/mnt/data_ssd/Unreal/Builds` | Ausgabeordner für verpackte Testversionen. Die ADATA SE920 hat rund 2,5 TiB frei und ist aktuell mit 5 Gbit/s per USB verbunden. Das ist die ausgehandelte Verbindungsgeschwindigkeit. Der tatsächliche Datendurchsatz wurde nicht gemessen. |

**Option bei Platzmangel.** Der [lokale Zen-Speicher](https://dev.epicgames.com/documentation/en-us/unreal-engine/using-zen-storage-server-as-cooked-output-store-for-unreal-engine) unter `~/.config/Epic/UnrealEngine/Common/Zen/Data` belegte bei der Prüfung erst 279 MiB. Bei Wachstum kann er auch auf die zweite SSD. Alle Unreal-Instanzen vorher schließen. Prüfen, dass `/mnt/data_ssd` eingehängt und beschreibbar ist. Für einen Teststart `-ZenDataPath=/mnt/data_ssd/Unreal/Zen/Data` an den Editoraufruf anhängen. Zen ist ein gemeinsam genutzter Dienst. Den gewählten Pfad und den Status von `ZenLocal` im Startprotokoll prüfen. Der neue Cache muss sich erst füllen. Die SSD während der Nutzung angeschlossen lassen. Für den Standardpfad wieder ohne den Parameter starten.

Seit Schritt 1i liegt das Linux-Paket auf der zweiten SSD. Projekt und Zen-Cache bleiben auf der Systemplatte. Die Pfade für Quelldateien und einen ausgelagerten Cache sind Vorschläge.

## Linux-Projekt und Versionsverwaltung

Das Projekt liegt unter `~/Coding/tower-defense/Nachtschicht`. Die Versionsgeschichte umfasst auch Entwurf, Roadmap und Werkzeuge im übergeordneten Repository.

- Projektdatei, Quellcode, Konfiguration, Karten und verwendete Inhalte gemeinsam sichern. Generierte Builds, temporäre Dateien und lokale Caches außerhalb der Versionsgeschichte halten.
- [Git LFS](.gitattributes) verwaltet Unreal-Assets (`.uasset`) und Karten (`.umap`). Vor dem Ausbau der Welt die erste Karte aus einem frischen Klon öffnen.
- Nach einem spielbaren Zwischenstand festhalten, welche Karte startet und welcher Test gelang. Eine separate Sicherung der Projektdateien schützt zusätzlich vor Verlust des Arbeitslaufwerks.

### Git und Git LFS

Das lokale Repository verwendet `main` als Hauptbranch und [Isvinter/tower-defense](https://github.com/Isvinter/tower-defense) als `origin`. Für den Wiederherstellungstest wurde das Projekt in einem temporären lokalen Repository versioniert und frisch geklont. Git LFS stellte die Karte, den GameMode-Blueprint und sechs Materialinstanzen wieder her. `git lfs fsck`, Neuaufbau und Geometrietest waren erfolgreich.

## Plattform und Werkzeuge

**Unreal Engine 5.9 unter Linux** ist für diese Zielsetzung meine erste Wahl. Epic hat [5.9 am 10. Dezember 2026 veröffentlicht](https://www.unrealengine.com/news/unreal-engine-5-9-is-now-available?lang=en). Der [Linux Quickstart](https://dev.epicgames.com/documentation/en-us/unreal-engine/linux-development-quickstart-for-unreal-engine) beschreibt vorkompilierte Pakete und den Eigenbau. Zum Lernen würde ich das vorkompilierte Paket und ein C++-Projekt mit Blueprints verwenden.

Der vorgesehene Entwicklungsrechner mit Ryzen 9 7950X3D, 64 GB RAM, RTX 5090 und NVMe bietet gegenüber [Epics empfohlenen Linux-Spezifikationen](https://dev.epicgames.com/documentation/unreal-engine/linux-development-requirements-for-unreal-engine?lang=en-US) reichlich Spielraum. Epic dokumentiert [Lumen mit Hardware-Raytracing auf Linux über Vulkan](https://dev.epicgames.com/documentation/en-us/unreal-engine/lumen-technical-details-in-unreal-engine?application_version=5.9). Dafür Shader Model 6 und den installierten Grafiktreiber prüfen. Die Zielhardware der Spieler und die erreichbare Bildrate sind offen.

| Bereich | Vorschlag |
|---|---|
| Blueprints | Kamera, Eingaben, erste Kanone, Bauvorschau und Wellenablauf visuell zusammenstellen. Einen kleinen Ablauf komplett zum Laufen bringen. |
| C++ | Wenn die Regeln feststehen, wiederverwendbare Logik für Schadensberechnung, Zielsuche, Vorräte und Fracht auslagern. Werte für Kosten und Reichweiten im Editor änderbar lassen. |
| Python | Später für Importe, Datenprüfung und Hilfen im Editor einsetzen. [Epics Python-Integration](https://dev.epicgames.com/documentation/en-us/unreal-engine/scripting-the-unreal-editor-using-python) steht nur im Editor zur Verfügung. |
| Wege und Höhe | Im ersten Versuch feste Wegpunkte. Erst mit veränderbaren Mauern Alternativwege und angreifbare Blockaden modellieren. Die Vorschau muss dieselben Regeln wie die Gegner verwenden. |
| Produktion | Pro Verbindung Frachtmenge, Kapazität und Ankunftszeit speichern. Sichtbare Kisten und Gondeln stellen diesen Zustand dar. Für den Transport braucht es keine Physiksimulation jeder einzelnen Erzladung. |
| Fauna im Spielstand | Nestzustand, gesicherte Flächen, ausgerückte Gruppen, erreichte Industriemeilensteine, angekündigte Erstbegegnungen und Ausgang der Bossnacht dauerhaft speichern. |
| Dauerhafte Welt | Während eines Stromausfalls, eines Bauauftrags und einer Gondelfahrt speichern. Nach dem Laden müssen Fracht, Vorräte, Magazine, Akkuladung, Prioritäten, Anzugmodule, Baufortschritt, reserviertes Material, Trassen, freigeschaltete Wege und angekündigte Wellen erhalten sein. |

### Einzelspieler und eine mögliche spätere Koop-Version

Die erste Fassung soll vollständig lokal spielbar sein, einschließlich freier Planungspause, Zeitbeschleunigung und eigenem Spielstand. Für eine mögliche spätere Koop-Version reichen zunächst drei Entscheidungen im Programmaufbau.

- Die Welt speichert Basis, Stationen, Forschung, Probenarchiv und Schwierigkeitsgrad. Beim Piloten liegen Charakterlevel, persönliche Ausrüstung und Position.
- Bau-, Forschungs- und Ausrüstungsbefehle nennen den handelnden Piloten und das Ziel. Die Spielsimulation prüft Kosten und Voraussetzungen an einer Stelle. Die Oberfläche zeigt das Ergebnis an.
- Kamera, Eingaben und geöffnete Menüs gehören zur lokalen Ansicht. Ein laufender Auftrag bleibt erhalten, wenn der Spieler das Menü schließt oder die Kamera wechselt.

Netzwerkcode, Sitzungsverwaltung und Synchronisation sind für die erste Fassung ausgeklammert. Vor einer Koop-Entwicklung müssen insbesondere Zeitsteuerung, Rechte an gemeinsamen Vorräten und das Verhalten beim Beitritt geklärt werden. Die Trennung erleichtert den späteren Umbau, garantiert aber keinen einfachen Wechsel.

### Große Welt und entfernte Außenposten

Für die Geländedetails bietet Unreal mit dem [PCG-Werkzeugkasten](https://dev.epicgames.com/documentation/unreal-engine/procedural-content-generation-framework-node-reference-in-unreal-engine) Funktionen zum Verteilen und Filtern von Objekten. Für die erste Rampe genügt Handarbeit. Sobald die begehbare Welt wächst, kann [World Partition](https://dev.epicgames.com/documentation/en-us/unreal-engine/world-settings-in-unreal-engine) entfernte Teile der Karte entladen. Der Zustand von Anlagen, Waren und Gefechten muss unabhängig von der geladenen Grafik erhalten bleiben.

**Kontrollversuch.** Dieselbe Welle einmal vor Ort beobachten und einmal während einer Expedition fern der Basis laufen lassen. Bei identischen Befehlen und gleichem Zufallsstart müssen dieselben Verteidigungslinien halten oder fallen. Auch bei einer Kamerafahrt mitten im Angriff dürfen Gegner, Fracht und Drohnenreserven weder verschwinden noch doppelt erscheinen.

### Wie viele Gegner sind möglich?

EXOR beschreibt in seinem [Technikbericht vom 2. Dezember 2020](https://store.steampowered.com/news/posts/?appids=780310&enddate=1610551831&feed=steam_community_announcements) einen Benchmark von *The Riftbreaker* mit etwa 6.000 angreifenden Kreaturen in der hauseigenen Engine. Die Zahl der im selben Bild sichtbaren Tiere bleibt darin offen. Für unser Spiel sind drei getrennte Werte wichtig.

| Messwert | Was zählt? | Bedeutung |
|---|---|---|
| Welle insgesamt | Alle Gegner vom ersten Erscheinen bis zum Ende der Welle | Dauer und möglicher Treibstoffbedarf |
| Gleichzeitig aktiv | Alle lebenden Gegner, deren Bewegung und Kampf berechnet werden | Rechenaufwand für Wege, Zielauswahl und Treffer |
| Gleichzeitig sichtbar | Alle aus der aktuellen Perspektive tatsächlich gezeichneten Gegner | Eindruck der Masse und Aufwand für Animation, Licht und Schatten |

**Früher Lasttest ab Schritt 2.** Die gleiche Rampe mit 100, 300, 1.000 und versuchsweise 3.000 gleichzeitig aktiven Läufern belasten. Dies sind Messpunkte, keine zugesagten Spielwerte. Eine feste Kamera blickt auf den Engpass, eine zweite zeigt mehrere Höhen. Während des Angriffs fällt ein Mauerstück, sodass viele Gegner zugleich den Weg ändern müssen.

1. Im eigenständig gestarteten Linux-Build zuerst einfache Modelle bei Tageslicht messen. Dann dieselbe Welle mit animierten Gegnern, Geschützfeuer, Regen und Suchscheinwerfern bei Nacht wiederholen. Hardware-Raytracing jeweils ein- und ausschalten.
2. Auflösung, Grafikprofil, aktive und sichtbare Gegner sowie CPU- und GPU-Bildzeiten festhalten. Als vorläufiges Ziel für 60 Bilder pro Sekunde sollten mindestens 95 von 100 Bildern in etwa 16,7 Millisekunden fertig sein. Einzelne lange Aussetzer beim Mauerbruch separat erfassen.
3. Stockt die Wegfindung, gemeinsame Routen bis zur nächsten Abzweigung testen. Bei hoher Grafiklast zuerst Schatten, Animationen und Effekte entfernter Tiere vereinfachen. [Unreals MassGameplay](https://dev.epicgames.com/documentation/en-us/unreal-engine/overview-of-mass-gameplay-in-unreal-engine) bietet getrennte Detailstufen für Darstellung und Simulation und ist bei gemessenem Bedarf ein Kandidat.
4. Bei jeder Laststufe prüfen, ob Gegner stecken bleiben, Türme zuverlässig treffen und Durchbrüche noch zu erkennen sind. Wenn eine größere Welle gewünscht ist, kann der Nachschub in zeitlich versetzten Gruppen über mehrere Routen eintreffen. Bereits sichtbare Gegner bleiben angreifbar.

**Alternative.** Wenn kurze Lernschleifen und ein einfacherer Grafikstil wichtiger werden, wäre Godot mit GDScript einen Versuch wert. Der [Forward+-Renderer bietet unter anderem dynamische indirekte Beleuchtung mit SDFGI](https://docs.godotengine.org/en/stable/tutorials/3d/environment_and_post_processing.html). Für das gewünschte Zusammenspiel von C++, hochwertigen Nachtbildern und Hardware-Raytracing würde ich zunächst bei Unreal bleiben und den ersten Prototyp nur einmal bauen.
