# NACHTSCHICHT · Wiedereinstieg

[Spielidee und Regeln](GDD.md) · [Technischer Entwurf und Testprotokoll](TDD.md)

**Stand vom 25. Dezember 2026** · Auf `L_Rampe` in [Nachtschicht](Nachtschicht/Nachtschicht.uproject) hält ein Maschinenkanonenturm auf Platz B einen Läufer kurz vor dem Tor auf. Ohne Verteidigung fällt der Kern nach rund 25 Sekunden. [Build, Tests und Speicherplanung](TDD.md#linux-check)

**Spieltest · 1d Ein Turm**

Auf **Play** klicken und die Spielfläche fokussieren. **B** öffnet die Übersicht. Mit der **Leertaste** den Angriff starten. Nach der ersten Salve verschwindet der Läufer hinter der Felsrippe. Die Anzeige wechselt auf „VERDECKT“. Bleiben die 85 Trefferpunkte des Läufers bis zum Ende der Deckung stehen? Ist auch ohne Anzeige zu erkennen, weshalb der Turm pausiert?

Mit **R** zurücksetzen. Für den Vergleich vor dem nächsten Start mit **T** den Turm abschalten. Die Einstellung bleibt beim Zurücksetzen erhalten. **B** oder WASD führt aus der Übersicht zum Piloten zurück. Der bisherige Zoom des Piloten bleibt erhalten.

**Spieltest · 1c Ein Läufer**

Für diesen Versuch muss der Turm auf „AUS“ stehen. **F** legt die Kamera auf den Läufer. Mit dem Mausrad heranzoomen, dann mit der **Leertaste** den Angriff starten. Beim zweiten Durchgang vom Kern aus beobachten. **F** oder WASD bringt die Kamera zum Piloten zurück. **R** setzt den Versuch jederzeit zurück. Zum erneuten Starten die Leertaste drücken.

Der Pilot kann noch nicht schießen. Der erste Versuch zeigt, wie viel Zeit ein einzelner Läufer ohne Gegenwehr braucht. Im Grafiktest darauf achten, ob jeder Biss erkennbar ist und der Durchbruch auch aus der Entfernung auffällt.

**Spieltest · 1b Pilot und Kamera**

Auf **Play** klicken und die Spielfläche fokussieren. WASD bewegt den Piloten relativ zum Bildschirm. Mit **S + D** gerade zum Steg laufen. Am Knick D halten und von S auf W wechseln. Am Messpunkt mit dem Mausrad herauszoomen. Sind Kern und Rampenkuppe gut zu erkennen? Zurück geht es mit **S + A**, dann **W + A**. Bei einem Sturz in die Schlucht setzt das Spiel den Piloten am Kern ab. **Esc** beendet den Test.

```bash
~/UnrealEngine/Engine/Binaries/Linux/UnrealEditor ~/Coding/tower-defense/Nachtschicht/Nachtschicht.uproject -culture=en-US
```

**Für den nächsten Kameratest** · Den vorhandenen Mausradzoom im Kampf ausprobieren. Die Grenzen so abstimmen, dass sich sowohl der Pilot als auch die entfernte Stellung gut beobachten lassen.

**Nächster Schritt · 1e Platzwahl**

Vor dem Start zwei der vier Bauplätze wählen. An drei Punkten der Route vergleichen, ob die Vorschau dieselben freien und verdeckten Schusslinien zeigt wie der Turm im Angriff.

**Erste spielerische Frage**  
Kann ich vom anderen Ende der Schlucht aus zusehen, wie meine zwei Kanonen den Kern halten, während ich eine Probe nehme?

## Bis zur ersten spielbaren Rampe

Jede Zeile ist ein möglicher Haltepunkt. Die Reihenfolge folgt den Abhängigkeiten. Es gibt keine Wochenziele.

| Erledigt | Schritt | Woran der Fortschritt sichtbar wird |
|---|---|---|
| ☑ | 0a · Editor und Projekt | Ein lokales C++-Projekt mit Blueprints öffnet sich erneut. Version und Startweg sind festgehalten. |
| ☑ | 0b · Lokale Wiederherstellung | Die erste Karte lässt sich aus einer zweiten lokalen Projektkopie öffnen. |
| ☑ | 1a · Gelände | Rampe, Felsrippe und zwei Höhen sind angelegt. Der Sichtstrahl vom Messpunkt erreicht den Kern. |
| ☑ | 1b · Pilot | Mit WASD und einer schrägen Kamera kommt der Pilot vom Kern zum Messpunkt und wieder zurück. |
| ☑ | 1c · Ein Läufer | Ein Gegner folgt der Route, durchbricht die feste Mauer und zerstört den ungeschützten Kern. Ein Neustart setzt alles zurück. |
| ☑ | 1d · Ein Turm | Der Turm trifft einen sichtbaren Läufer. Hinter der Felsrippe schweigt er. |
| ☐ | 1e · Platzwahl | Zwei Türme lassen sich auf vier Plätze verteilen. Vorschau und tatsächlicher Beschuss stimmen an den drei Prüfpunkten überein. |
| ☐ | 1f · Welle und Probe | Angriff und Scanfenster beginnen gemeinsam. Eine früh gewonnene Welle lässt dem Piloten die restliche Zeit für die Probe. |
| ☐ | 1g · Eingreifen | Mit Maschinenkanone und Kraftsprung kann der Pilot nach dem Scan zur Mauer zurückkehren und einen Durchbruch abfangen. |
| ☐ | 1h · Vergleich | Alle sechs Aufstellungen sind im [Testprotokoll](TDD.md) erfasst. Eine hält allein, eine schwächere lässt sich mit Eingreifen retten. |
| ☐ | 1i · Spielbarer Stand | Die Karte startet unter Linux außerhalb des Editors. Ein zweiter Durchgang ist ohne Editor möglich. |

**Entscheidung nach der Rampe.** Lässt sich anhand des Geländes erklären, warum eine andere Stellung besser funktioniert? Wenn ja, beginnt der freie Mauerbau. Andernfalls bekommt die Rampe einen weiteren Durchgang mit veränderten Sichtlinien. Ein spannender, wiederholbarer Kampf auf dieser einen Karte ist bereits ein eigenständig spielbares Zwischenziel.

## Danach

| Meilenstein | Erster kleiner Schritt | Spielbarer Abschluss |
|---|---|---|
| 2 · Befestigung | Ein Mauersegment lenkt einen Läufer auf eine zweite Route. | Baudrohne, Brecher, Zerstörung und Wiederaufbau funktionieren. Einen ersten Lasttest beim Mauerbruch protokollieren. |
| 3 · Außenposten | Der Pilot vermisst eine Erzquelle und setzt den Stationskern. | Die erste Erzlieferung führt zu automatischem Munitionsnachschub. Laden mitten im Transport erhält alle Bestände. |
| 4 · Versorgung | Eine beladene Gondel fährt vom Pumpgrund zum Sattel. | Stromleitung und Seilbahn lassen sich getrennt unterbrechen. Akku und Drohnenreserve sichern die Stellung ohne Eingriff. |
| 5 · Drei Nächte | Im Labor die erste Probe analysieren und eine Technik der Stufe II freischalten. | Eine ruhige Nacht, eine Verteidigung und eine freiwillige Tiefbohrung spielen. Beim ersten Regentest bleiben Ziele und Brennpunkte lesbar. |

Nach der Demo entscheiden Spieltests über die nächste Erweiterung. Die vollständige Welt, zwölf Rohstoffe, Elitegegner und 30–40 Stunden bis zur Spitzentechnik bleiben Ziele für das Gesamtspiel. Koop und eine Kampagne bleiben offen.

## Nach einer Unterbrechung

Der kurze Eintrag oben ist der aktuelle Stand. Nach einer Arbeitseinheit reicht es, den erledigten Schritt abzuhaken und den Eintrag zu ersetzen. Wenn etwas halb fertig ist, die genaue Stelle und das beobachtete Problem festhalten.

> **Letzter funktionierender Stand** · Version, Karte, Startweg  
> **Zuletzt geprüft** · Aktion und sichtbares Ergebnis  
> **Als Nächstes** · ein konkreter Schritt mit Kennung  
> **Offen** · nur falls ein Hindernis besteht

Beim Wiedereinstieg zuerst den letzten funktionierenden Stand öffnen und die zuletzt geprüfte Aktion wiederholen. Danach mit der offenen Zeile weitermachen.
