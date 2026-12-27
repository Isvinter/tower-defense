# NACHTSCHICHT · Wiedereinstieg

[Spielidee und Regeln](GDD.md) · [Technischer Entwurf und Testprotokoll](TDD.md)

**Stand vom 27. Dezember 2026** · Eine Drohne vom Sattel kann die Rampe verteidigen. Die Raffinerie liefert Treibstoff für weitere Einsätze. [Drohnenreserve](TDD.md#drohnenreserve) · [Raffinerie](TDD.md#raffinerie) · [Pumpe und lange Welle](TDD.md#kondensatpumpe) · [Linux-Paket bauen](TDD.md#linux-paket)

**Spieltest · 4d Drohnenreserve**

```bash
/mnt/data_ssd/Unreal/Builds/Nachtschicht-4d/Linux/Nachtschicht.sh
```

1. Mit **1** und **2** A+B wählen, das Baupaket liegen lassen. Mit **K** zum Gondelauftrag wechseln und mit **Leertaste** die lange Welle starten. **U** schaltet vor dem Start auf die kurze Welle um.
2. Drücke **X**, während die Läufer auf die Rampe zulaufen. Beim Start verbraucht die Drohne die sechs Einheiten im Tank. Sie fliegt drei Sekunden zur Rampe, verteidigt sie 24 Sekunden und kehrt in drei Sekunden zum Sattel zurück. Die Anzeige zählt bis zur Landung herunter.
3. Halte mit **K** die Gondel während der ersten Bergfahrt an. Die Drohne kehrt auch ohne Nachschub zurück. Für den nächsten Start fehlen jetzt sechs Einheiten. **K** setzt die Fahrt fort. Mit **P** und **J** lassen sich Pumpe und Raffinerie getrennt schalten.
4. Nach drei verarbeiteten Ladungen reicht der Treibstoff für einen weiteren Flug. Ohne Unterbrechungen ist das bei 1:23 Minuten der Fall. Mit **X** erneut starten, während des Flugs mit **F6** speichern und nach der Landung mit **F7** laden. Die Drohne setzt den Einsatz mit der gespeicherten Restzeit fort.
5. In der Abrechnung kannst du Produktion, Tank, Flüge, Treffer und Abschüsse vergleichen. **R** setzt die Welle zurück und stellt die Startreserve wieder her.

**Früherer Spieltest · 4c Raffinerie am Sattel**

```bash
/mnt/data_ssd/Unreal/Builds/Nachtschicht-4c/Linux/Nachtschicht.sh
```

1. Mit **1** und **2** A+B wählen, das Baupaket liegen lassen. Mit **K** zum Gondelauftrag wechseln und mit **Leertaste** die lange Welle starten. **U** schaltet vor dem Start auf die kurze Welle um.
2. Nach 27 Sekunden kommen vier Behälter am Sattel an. Die Raffinerie nimmt zwei in Arbeit. Die anderen beiden stehen noch auf dem Anleger. Der goldene Ring zeigt den Fortschritt.
3. Halte mit **K** die Seilbahn an. Unten in der Mitte siehst du, wie lange der Vorrat reicht. Bei Sekunde 35 und 43 steigt der Treibstoff jeweils um eins. Danach wartet die Raffinerie auf Nachschub.
4. Starte die Seilbahn mit **K** wieder. Halte die Raffinerie mitten im nächsten Durchlauf mit **J** an. Die Gondel liefert weiter. Mit **P** schaltest du die Pumpe unabhängig davon ein und aus.
5. Mit **F6** speichern, mit **J** weiterverarbeiten und mit **F7** laden. Die Raffinerie sollte wieder angehalten sein und dieselbe Restzeit anzeigen. **R** setzt den Versuch zurück. Für den Sieg zählen weiterhin die erste Lieferung innerhalb der Frist und die Verteidigung des Kerns.

**Früherer Spieltest · 4b Kondensatpumpe und Rohr**

```bash
/mnt/data_ssd/Unreal/Builds/Nachtschicht-4b/Linux/Nachtschicht.sh
```

1. Mit **1** und **2** A+B wählen. Das Baupaket an der Basis lassen. **K** wählt den Gondelauftrag mit langer Welle. **U** wechselt vor dem Start zwischen 40 Läufern alle 4,25 Sekunden und 12 Läufern alle 3 Sekunden. Mit **Leertaste** starten.
2. Beobachte das blaue Kondensat im Rohr. Alle vier Sekunden kommt ein Behälter an. Ohne Eingriff fährt die erste Ladung nach 18 Sekunden ab und erreicht nach 27 Sekunden den Sattel. Für den Sieg muss eine Lieferung innerhalb von 180 Sekunden ankommen und der Kern die Welle überstehen. In der kurzen Welle gilt eine Minute.
3. Halte mit **K** die Seilbahn an. Bei acht Behältern im Tal stoppt die Pumpe automatisch. Mit **K** weiterfahren lassen. Sobald die Gondel die nächste Ladung mitnimmt, läuft die Pumpe wieder an.
4. Schalte mit **P** die Pumpe aus. Was schon im Rohr ist, kommt noch an. Die Gondel fährt weiter, solange vier Behälter für eine Abfahrt bereitstehen. **P** schaltet die Pumpe wieder ein.
5. **B** wechselt zwischen Pilot und Übersicht. Mit **F6** speichern und mit **F7** laden. **R** leert die Lager und behält die Auswahl bei. In der Planung schaltet **K** zurück zum Probenauftrag. Dort ist die lange Welle über **U** ebenfalls verfügbar.

**Früherer Spieltest · 4a Erste Frachtgondel**

```bash
/mnt/data_ssd/Unreal/Builds/Nachtschicht-4a/Linux/Nachtschicht.sh
```

1. **1** und **2** für A+B wählen. Das Baupaket an der Basis lassen. Mit **K** zum Gondelauftrag wechseln und mit **Leertaste** starten. Die Kamera zeigt beide Stationen. Für den Sieg muss eine Ladung innerhalb von 60 Sekunden ankommen und der Kern die Welle überstehen.
2. Rechts im Pumpgrund stehen acht blaue Behälter. Nach zwei Sekunden gehen vier davon auf die Gondel. Links am Sattel bleibt der Vorrat bis zur Ankunft bei null.
3. Über der Schlucht **K** zum Anhalten und **F6** zum Speichern drücken. Die Welle läuft weiter. Mit **K** weiterfahren lassen. Bei der Ankunft wechselt der Bestand am Sattel auf vier. Die Gondel kehrt leer zurück.
4. **F7** lädt die angehaltene Gondel mit ihrer Ladung. Mit **K** wieder starten. Nach der ersten Lieferung müssen wieder vier Behälter oben stehen, nach der zweiten acht. Mit **B** zwischen Pilot und Streckenübersicht wechseln.
5. **R** stellt beide Ladungen im Tal bereit. In der Planung schaltet **K** zurück zum Probenauftrag. Dort lässt sich mit **E** wieder das Baupaket für den Erzaußenposten aufnehmen.

**Früherer Spieltest · 3h Kollision am Förderband**

```bash
/mnt/data_ssd/Unreal/Builds/Nachtschicht-3h/Linux/Nachtschicht.sh
```

1. **1** und **2** für A+B, **E** fürs Baupaket, **Leertaste** zum Start. Mit **S+D** bis zum Knick und **W+D** über den Steg zum Messmast laufen. Drei Sekunden im Kreis bleiben und mit **E** am Erzfeld bauen.
2. Direkt mit **S+A** ein Stück zurück auf den Steg laufen. Mit **W+A** an den inneren Rand gehen. Stehst du nach fünf Sekunden auf der Trasse, markiert eine rote Linie die belegte Fläche. Mit **S+D** zur Stegmitte zurückgehen. Die Drohne schließt den Bau selbstständig ab.
3. **L** und **Enter** schließen die Stromleitung an. Gegen die Schiene laufen und mit **C** das Band anhalten. Der Anzug bleibt an der Schiene stehen. **F6** speichert, **R** entfernt die Trasse, **F7** bringt dich ans stehende Band zurück.
4. Mit **C** wieder einschalten. Über die Stegmitte mit **S+A** bis zum Knick und **W+A** an der Warenannahme vorbei zum Kern laufen. Danach den Hinweg wiederholen. Mit **R** neu starten und vor dem Bau mit **Q** die Felsnische wählen. Diesmal verläuft das Band außen.

**Früherer Spieltest · 3g Speichern und Laden**

```bash
/mnt/data_ssd/Unreal/Builds/Nachtschicht-3g/Linux/Nachtschicht.sh
```

1. **1** und **2** für A+B. Am Start **E** fürs Baupaket, dann **Leertaste**. Mit **S+D** bis zum Knick und mit **W+D** über den Steg zum Messmast laufen. Drei Sekunden im Kreis bleiben, mit **E** bauen.
2. Mit **L** und **Enter** die Stromleitung anschließen. Sobald mindestens eine Kiste fährt, **C** zum Anhalten des Bandes und **P** zum Abschalten des Bohrers drücken. Die Position der Kisten und den Bohrfortschritt merken.
3. **F6** speichert die laufende Welle. Die Bestätigung zeigt die Zeit der Aufnahme. Es gibt einen lokalen Speicherplatz. Erneutes Speichern ersetzt den bisherigen Stand.
4. Zum Vergleich mit **P** und **C** den Betrieb wieder aufnehmen. Nach dem Wellenende, nach **R** oder direkt nach einem Neustart desselben Spiels mit **F7** laden. Die Welle läuft sofort weiter. Band und Bohrer stehen wieder still, die Kisten warten an der gespeicherten Stelle.
5. Mit **P** und **C** wieder einschalten. Die erste Kiste darf den gelieferten Bestand genau einmal erhöhen. Auch bei einem erneuten Laden bleibt die Datei unverändert.

Der Einzeltest mit **V** und die Planung vor dem Start erzeugen keinen neuen Spielstand. Die Speicherdatei im Linux-Paket liegt unter `Linux/Nachtschicht/Saved/SaveGames/Rampe.sav`. Der Editor verwendet sein eigenes Projektverzeichnis.

**Früherer Spieltest · 3f Standardmunition**

```bash
/mnt/data_ssd/Unreal/Builds/Nachtschicht-3f/Linux/Nachtschicht.sh
```

1. **1** und **2** für A+B. Am Start mit **E** das Baupaket aufnehmen. **N** wechselt vor dem Start zwischen 96 Schuss je Turm und dem knappen Vorrat von 72. Für den Vergleich 72 wählen.
2. **Leertaste** drücken, mit **S+D** bis zum Knick laufen und mit **W+D** über den Steg zum Messmast. Nach drei Sekunden im Kreis mit **E** am Erzfeld bauen.
3. **Ohne Nachschub** den Strom abgeschaltet lassen und mit **B** die Übersicht öffnen. Die Magazine links beobachten. Ohne Eingriff gehen den Türmen vor dem letzten Angriff die Patronen aus.
4. **Mit Nachschub** per **R** und **Leertaste** neu starten. Baupaket, Plätze und Startmunition bleiben ausgewählt. Wieder am Erzfeld bauen, dann gleich nach Fertigstellung **L** und **Enter** drücken. Die Schmelze gibt den ersten Barren direkt an die Presse weiter. Links siehst du die Liefermengen pro Turm, rechts am Ende die beiden Versuche im Vergleich.
5. Als Gegenprobe mit **R** und **N** auf volle Magazine zurückschalten. Damit schafft A+B die normale Welle auch ohne Erzlieferung, wenn der Pilot den Stationskern rechtzeitig errichtet.

**Früherer Spieltest · 3e Stromleitung zum Außenposten**

```bash
/mnt/data_ssd/Unreal/Builds/Nachtschicht-3e/Linux/Nachtschicht.sh
```

1. **1** und **2** für A+B, **E** fürs Baupaket, **Leertaste** zum Start. Mit **S+D** bis zum Knick laufen, mit **W+D** über den Steg zum Messmast. Drei Sekunden im Kreis bleiben, optional mit **Q** die Felsnische wählen und mit **E** bauen.
2. Nach fünf Sekunden steht der Außenposten. Der Bohrer wartet auf Strom. **L** öffnet die Planung in der Übersicht. Die Leitung beginnt automatisch am Empfangstor der Basis. **Enter** verbindet beide Anschlüsse direkt.
3. Für eine eigene Trasse mit **L** erneut planen. Mit **Linksklick** entlang der markierten Flächen auf dem Steg bis zu drei Masten von der Basis in Richtung Bohrer setzen. Mit **Rechtsklick** den letzten Mast entfernen. **Enter** oder ein Klick auf den gelben Anschluss am Außenposten übernimmt die Trasse. **L** verwirft den Entwurf. Die Welle läuft weiter.
4. Sobald die erste Kiste fährt, **P** drücken. Der Bohrer hält an, die Kiste fährt weiter. Nach der Ankunft wartet die Schmelze auf das zweite Erz. Nochmals **P** drücken und den angefangenen Bohrzyklus beobachten. **C** schaltet unabhängig davon das Band.
5. Mit **B** zurück zum Piloten. **R** setzt die Runde inklusive Leitung zurück. In der Auswertung zählt „Ohne Strom“ ab Fertigstellung des Außenpostens.

Das Baupaket enthält versuchsweise 80 m Leitung. Der Umbau kostet keine Legierungen. Die Welle lässt sich wie bisher mit einem fertigen Stationskern und erfolgreicher Verteidigung gewinnen.

**Früherer Spieltest · 3d Schmelze und Legierungen**

```bash
/mnt/data_ssd/Unreal/Builds/Nachtschicht-3d/Linux/Nachtschicht.sh
```

1. Mit **1** und **2** A+B wählen, per **E** das Baupaket aufnehmen, mit **Leertaste** starten. Mit **S+D** bis zum Knick laufen und mit **W+D** über den Steg zum Messmast.
2. Drei Sekunden im Kreis bleiben. Mit **E** am Erzfeld bauen. Nach Inbetriebnahme mit **B** die gesamte Strecke beobachten. Die Schmelze steht neben dem Hauptkern. Rechts oben siehst du ihren Zustand.
3. Sobald die zweite Kiste ankommt, mit **C** das Band anhalten. Der Tiegel kippt, Metall fließt in die Form und der erste Barren liegt nach drei Sekunden auf der Ablage. Ohne neue Lieferung wartet der Ofen.
4. Mit **C** das Band wieder starten. Nach zwei weiteren Lieferungen beginnt der nächste Durchgang. Die Auswertung zeigt geliefertes Erz, freien Vorrat, Erz im Ofen und fertige Barren.
5. **Für die Nahansicht** mit **R** und **Leertaste** neu starten. Wieder am Messmast bauen und gleich nach Inbetriebnahme mit **C** das Band anhalten. Sobald zwei Erz im Lager sind, mit **E** einladen. Mit **S+A** über den Steg, dann mit **W+A** zum Startpunkt laufen und per **E** abliefern. Beim Guss mit dem Mausrad heranzoomen.

Die Schmelze arbeitet in diesem Test automatisch, sobald Erz ankommt. Die Legierungen bleiben für die Auswertung liegen. Munition, Stromverbrauch und dauerhafte Speicherung folgen später.

**Früherer Spieltest · 3c Erste automatische Erzlieferung**

```bash
/mnt/data_ssd/Unreal/Builds/Nachtschicht-3c/Linux/Nachtschicht.sh
```

1. Mit **1** und **2** A+B wählen, per **E** das Baupaket aufnehmen und mit **Leertaste** starten. Mit **S+D** bis zum Knick laufen, dann mit **W+D** über den Steg zum Messmast.
2. Drei Sekunden im Kreis bleiben. Mit **Q** die Fahrzeiten vergleichen. Platz 1 am Erzfeld wählen und mit **E** bauen.
3. Mit **B** in die Übersicht wechseln. Die erste Kiste fährt drei Sekunden nach Inbetriebnahme los. Beobachte die goldenen Markierungen in der Anzeige und die Kisten auf dem Steg. Der Basisbestand steigt erst am Ziel.
4. Mit **C** das Band während der Fahrt anhalten. Die Kisten bleiben stehen. Der Bohrer füllt das Lager weiter. Am Messmast kannst du mit **E** weiterhin selbst Erz aufnehmen. Mit **C** weiterfahren lassen.
5. **R** setzt den Versuch zurück. Das Baupaket bleibt am Anzug. Mit **Leertaste** neu starten und diesmal die Felsnische wählen. Wie viel Erz kommt bis zum Wellenende an, wenn du nach dem Bau sofort zur Verteidigung zurückkehrst?

Beide Trassen verlaufen fest am Stegrand. Das Band startet automatisch. Die Lieferung bleibt freiwillig und die Türme haben weiterhin unbegrenzten Nachschub.

**Früherer Spieltest · 3b Bohrer und Pufferlager**

```bash
/mnt/data_ssd/Unreal/Builds/Nachtschicht-3b/Linux/Nachtschicht.sh
```

1. Mit **1** und **2** A+B wählen, mit **E** das Baupaket aufnehmen, mit **Leertaste** starten. Mit **S+D** bis zum Knick und dann mit **W+D** über den Steg laufen.
2. Drei Sekunden im Kreis bleiben. Mit **Q** bei Bedarf den Standort wechseln und mit **E** den Bau bestätigen. Nach fünf Sekunden startet der Bohrer von selbst.
3. **Förderstopp testen.** Am Messmast zwölf Sekunden warten. Am Kern stehen vier Kisten, die Anzeige meldet „Lager voll“ und der Bohrer steht. Mit **E** zwei Erz aufnehmen. Die Kisten sitzen jetzt am Anzug. Nach sechs Sekunden ist das Lager wieder voll.
4. **Lieferung testen.** Mit **R** neu starten und das Paket am Anzug lassen. Diesmal gleich bei zwei Erz mit **E** beladen und umkehren. Mit **S+A** über den Steg, dann **W+A** zum Startpunkt. Dort vor Wellenende mit **E** abliefern. Auf dem Rückweg zeigt die Anzeige, wie das entfernte Lager nachfüllt.
5. Im Ergebnis die Mengen im Lager, am Anzug und in der Basis vergleichen. **R** leert alle drei Bestände. Ohne Baupaket bleibt der bisherige Probenauftrag spielbar.

Die Lieferung ist freiwillig. Die Wertung endet wie in 3a, sobald die Basis die Welle überstanden hat und der Stationskern steht. Zum Testen läuft die Förderung beschleunigt. Beide Standorte liefern gleich viel Erz.

**Früherer Spieltest · 3a Erzquelle und Außenposten**

```bash
/mnt/data_ssd/Unreal/Builds/Nachtschicht-3a/Linux/Nachtschicht.sh
```

1. Mit **1** und **2** die Türme A+B wählen. An der Basis mit **E** das Baupaket mitnehmen. **Leertaste** startet Welle und Auftrag. Ohne Paket bleibt es beim Probenauftrag.
2. Mit **S+D** bis zum Knick laufen, D halten und von S auf W wechseln. Im Kreis am Messmast drei Sekunden am Boden bleiben.
3. **Q** wechselt zwischen Platz 1 am Erzfeld und Platz 2 in der Felsnische. Im Kreis **E** drücken, sobald der gewünschte Platz orange markiert ist. Die Drohne baut fünf Sekunden lang selbstständig. Der Pilot kann sofort umkehren. Die Fläche muss zur Inbetriebnahme frei sein.
4. Die Station muss innerhalb von 60 Sekunden aktiv sein und die Basis die Welle überstehen. Mit **B** die Verteidigung beobachten. Nach der Welle zeigt der Vergleich die Zeitpunkte für Scan und Stationskern.
5. **R** entfernt die Station und gibt das Paket für den nächsten Durchgang zurück. Den anderen Standort ausprobieren oder mit **E** das Paket an der Basis ablegen. **V** wechselt zum Einzeltest und legt das Paket ebenfalls ab.

**Für den Spieltest** · Ist beim Blick auf den Gegenhang klar, wann du die Drohne allein lassen kannst? Probiere danach A+C und entscheide, wann du zum Tor zurückkehrst. Die beiden Standorte unterscheiden sich vorerst nur in ihrer Lage. Förderung und Lager folgen in 3b.

**Früherer Spieltest · 2d Brecher und Wiederaufbau**

```bash
/mnt/data_ssd/Unreal/Builds/Nachtschicht-2d/Linux/Nachtschicht.sh
```

1. **1** und **3** für A+C wählen und mit **T** die Türme ausschalten. **G** schaltet auf die Brecherwelle und aktiviert den Wiederaufbau. **H** schaltet die Reparatur separat ein oder aus.
2. **M** öffnen und bei **X −5, Y −27** mit einem Linksklick quer bauen. Die Drohne fertig bauen lassen. Die orange Raute zeigt das Ziel des Brechers. Die farbige Linie zeigt, welchen Weg die normalen Läufer nehmen.
3. **Leertaste** startet die Welle. Mit **F** dem Brecher folgen. Er geht trotz des offenen Ostwegs geradeaus und stößt zweimal gegen die Mauer. Nach dem Durchbruch mit **B** zurück in die Übersicht wechseln.
4. Die nächsten Läufer nutzen die Bresche. Beobachte die Drohne und den Zähler der Ersatzsegmente. Sobald die Mauer wieder steht, nehmen die Verstärkungen den Ostweg. Mit **R**, dann **H** und **Leertaste** denselben Angriff ohne Wiederaufbau vergleichen.
5. Als zweiten Versuch mit **R**, **H** und **T** wieder Verteidigung und Drohne einschalten. Wie lange hält der Kern, wenn der Pilot am Messpunkt bleibt?

**Grenzfall.** Mit **V** auf den Einzeltest wechseln, **G** und Wiederaufbau aktiviert lassen. Zwei weitere Segmente bei **X −5, Y −32** und **X −5, Y −22** ergänzen. Nach drei Durchbrüchen reichen die zwei Ersatzsegmente für die ersten beiden Lücken. **R** stellt alle fertigen Segmente und die Reserve wieder her. Ohne Brecher und ohne automatischen Wiederaufbau gelten die Regeln aus 2c.

**Früherer Spieltest · 2c Blockade und Durchbruch**

```bash
/mnt/data_ssd/Unreal/Builds/Nachtschicht-2c/Linux/Nachtschicht.sh
```

1. **1** und **3** für A+C wählen. Mit **T** die Türme ausschalten, damit du den Durchbruch beobachten kannst.
2. **M** öffnet die Bauplanung. Per **Linksklick** ein Segment quer bei **X −5, Y −27** platzieren. Die Drohne braucht 5,5 Sekunden. Nach dem blauen Lichtimpuls mit **M** erneut öffnen und das zweite Segment bei **X 15, Y −27** bauen. Beide Male die voreingestellte Ausrichtung beibehalten.
3. Das rote Kreuz in der Vorschau zeigt den erwarteten ersten Angriffspunkt. Nach dem zweiten Lichtimpuls mit **Leertaste** starten. Die Läufer reißen die erste Mauer auf dem Direktweg ein. In der Übersicht sieht man die Trefferpunkte und die nachrückenden Läufer. **F** folgt dem vordersten Läufer.
4. Mit **R** zurücksetzen und bei **X −5, Y −32** eine zweite Linie auf dem Direktweg ergänzen. Jetzt lohnt sich der Ostweg trotz Umweg. Noch einmal zurücksetzen und auch den Osten bei **X 15, Y −32** verstärken. Auf dem Direktweg fallen nun zuerst Segment 3 und dann Segment 1.
5. Mit **R** und **T** den Versuch mit aktiven Türmen wiederholen. Welcher Aufbau hält die Läufer am längsten im gemeinsamen Schussfeld?

**Bedienung.** Die Drohne baut bis zu vier Segmente nacheinander. **Q** dreht die Vorschau. **M** und **Rechtsklick** auf eine Mauer entfernen gezielt dieses Segment. Bei laufendem Auftrag bricht **M** gefolgt von **Rechtsklick** den Auftrag ab. **R** verwirft angefangene Bauten und stellt fertige Segmente für den nächsten Versuch wieder her. Ein früher Start ist weiterhin möglich.

**Früherer Spieltest · 2b Bauauftrag und Baudrohne**

```bash
/mnt/data_ssd/Unreal/Builds/Nachtschicht-2b/Linux/Nachtschicht.sh
```

1. **1** und **3** für A+C wählen. Im Wellenmodus bleiben und mit **T** die Türme ausschalten, um die Laufwege zu beobachten.
2. Mit **M** den Mauerbau öffnen. Die Maus zwischen Läufer und Turm C auf **X −5, Y −27** bewegen. Die Vorschau sollte grün sein und den Ostweg in Orange zeigen. **Q** dreht das Segment um 90°. Für den ersten Versuch quer zum Weg bauen.
3. **Linksklick** beauftragt die Drohne. **Sofort die Leertaste drücken** und in der Übersicht bleiben. Die ersten beiden Läufer passieren die Baustelle. Sobald die Mauer aufleuchtet, nehmen alle folgenden Läufer den Ostweg. Die Anzeige links zählt beide Gruppen.
4. Nach Fertigstellung mit **R** zurücksetzen und direkt wieder starten. Jetzt laufen alle von Anfang an nach Osten. **F** folgt dem ersten Läufer.
5. Für einen Blick auf die Drohne **R**, dann **M** und **Rechtsklick** zum Entfernen. Erneut bauen und vor dem Start 5,5 Sekunden warten. Die Schussfelder wechseln beim Abschluss. Mit **T** die Türme wieder einschalten und A+C mit und ohne Mauer vergleichen.

In Version 2b lässt sich im Tal ein einzelnes Segment auf dem Raster platzieren. **M** und **Rechtsklick** brechen einen laufenden Auftrag in der Planung ab. Beim Versetzen fällt die alte Mauer mit dem neuen Auftrag weg. **R** verwirft angefangene Aufträge und behält fertige Mauern. Während des Angriffs arbeitet die Drohne weiter, der Bauplan bleibt gesperrt.

**Spieltest · 1i Ohne Editor**

Das Spiel auf der Daten-SSD startet direkt in der Bauplanung.

```bash
/mnt/data_ssd/Unreal/Builds/Nachtschicht-1i/Linux/Nachtschicht.sh
```

Für einen Fensterstart `-windowed -ResX=1440 -ResY=810` anhängen. Die beiden Runden aus 1h in einer Sitzung spielen. **R** öffnet die Planung erneut. **Esc** beendet das Spiel. Der Vergleich bleibt bis zum Beenden erhalten.

**Spieltest · 1h Vergleich**

1. **1** und **3** für A+C wählen, dann mit der **Leertaste** starten. Mit **S + D** über den Steg, am Knick mit **W + D** zum Mast. Drei Sekunden im Kreis bleiben. Mit **B** zuschauen und die Waffe ruhen lassen.
2. Nach dem Ergebnis mit **R** zurück zur Planung. **3** entfernt den Turm im Tal, **4** setzt ihn ans Tor. Mit A+D denselben Weg laufen und wieder nur zuschauen.
3. Rechts oben stehen „Jetzt“ und „Zuvor“ nebeneinander. Wie viele Türme hatten freie Sicht am Tor? Welcher Läufer hat es aufgebrochen? Wie viele kamen bis zum Kern? Bei A+D sollten 80 Kernpunkte übrig sein.
4. Für den direkten Vergleich mit und ohne Piloten A+C zweimal hintereinander spielen. Beim zweiten Versuch nach dem Scan eingreifen wie in 1g. **R** während eines laufenden Versuchs behält das letzte vollständige Ergebnis. Der Einzeltest mit **V** zählt separat.

**Spieltest · 1g Eingreifen**

1. Mit **1** und **3** die Plätze A+C wählen und mit der **Leertaste** starten. Mit **S + D** über den Steg, am Knick mit **W + D** zum Mast. Drei Sekunden im Kreis bleiben.
2. Nach „PROBE GESICHERT“ mit **B** in den Überblick wechseln. Die **rechte Maustaste** halten und auf die freie Fläche zwischen Platz B und der Schlucht zielen. Bei „LANDUNG FREI“ loslassen. Ein ungültiges Ziel kostet keine Ladung.
3. Die fünf Sekunden Ladezeit zählen ab dem Absprung. Beim zweiten Sprung auf der Kernseite des Tors neben dem rechten Pfosten landen. **B** holt die Kamera wieder zum Piloten.
4. Auf den durchgebrochenen Läufer zielen. Sobald das Fadenkreuz grün wird, mit der **linken Maustaste** eine Salve abgeben. Gedrückthalten wiederholt die Salven. Bei „BLOCKIERT“ die Schussposition wechseln. Während **F** einem Läufer folgt, ruhen beide Fähigkeiten.
5. Mit **R** dieselbe Aufstellung noch einmal ohne Eingreifen spielen. Schaffst du es beim nächsten Versuch, schon das Tor zu retten?

**Spieltest · 1f Welle und Probe**

1. Nach **Play** die Plätze A und D mit **1** und **4** wählen. Die **Leertaste** startet Welle und Scanfenster gleichzeitig.
2. Mit **S + D** vom Kern über den Steg laufen. Am Knick D halten und von S auf W wechseln. Auf dem Gegenhang beim hellen Mast im markierten Kreis drei Sekunden bleiben. Der Scan beginnt automatisch. Wer den Kreis zu früh verlässt, muss neu ansetzen.
3. Sobald „PROBE GESICHERT“ erscheint, mit **B** die Verteidigung beobachten. Der Kern muss die ganze Welle überstehen. Die 60 Sekunden gelten nur für die Probe. Ist die Welle zuerst vorbei, bleibt die restliche Zeit für den Scan.
4. Zum Vergleich mit **R** zurücksetzen. Mit **4** den Turm am Tor entfernen und mit **3** ins Tal versetzen. Wann kommt der erste Läufer durch?

**V** wechselt vor dem Start zwischen Welle und Einzeltest. Für die folgenden Versuche 1e bis 1c den Einzeltest wählen. **R** behält Modus, Aufstellung und die Einstellung der Geschütze bei.

**Spieltest · 1e Platzwahl**

Nach **Play** öffnet sich die Bauplanung. Die Maus über eine Zeile halten, um das einzelne Schussfeld zu sehen. Die Balken laufen von links nach rechts vom Zulauf zum Tor. Die Häkchen stehen für freie Schusslinien an den drei beschrifteten Stellen.

1. **1** und **4** drücken oder Westkante und Tor anklicken. Den Mauszeiger neben die Liste und die Bauplätze bewegen. Türkis markiert einen Turm, Orange beide. Die rot gestrichelte Lücke liegt am Klippenfuß. Mit der **Leertaste** den Angriff starten.
2. Nach dem Sieg mit **R** zur Planung zurückkehren. Die Auswahl bleibt stehen. Mit **4** den Turm am Tor entfernen, mit **3** im Tal aufstellen und erneut starten. Wann fällt der Läufer diesmal?
3. Mit **B** zwischen Übersicht und Pilot wechseln. **F** folgt dem Läufer. WASD führt zum Piloten zurück. **T** schaltet vor dem Start beide Geschütze für einen Kontrolllauf aus oder wieder ein. Auch diese Einstellung bleibt nach **R** erhalten.

**Spieltest · 1d Deckung**

Für den Blick auf die Felsrippe **2** und **4** wählen. Nach der ersten Salve verliert B die Sicht, während D anfangs den Zulauf nicht erreicht. Der Einzeltest mit nur B läuft weiterhin in [Nachtschicht.Turret.Cover](Nachtschicht/Source/Nachtschicht/Tests/TurretTest.cpp).

**Spieltest · 1c Ein Läufer**

Zwei Plätze wählen und die Geschütze mit **T** auf „AUS“ stellen. **F** legt die Kamera auf den Läufer. Mit dem Mausrad heranzoomen, dann mit der **Leertaste** den Angriff starten. Beim zweiten Durchgang vom Kern aus beobachten. **F** oder WASD bringt die Kamera zum Piloten zurück. **R** setzt den Versuch jederzeit zurück. Zum erneuten Starten die Leertaste drücken.

Für diesen Versuch die Pilotenwaffe ruhen lassen. Der erste Versuch zeigt, wie viel Zeit ein einzelner Läufer ohne Gegenwehr braucht. Im Grafiktest darauf achten, ob jeder Biss erkennbar ist und der Durchbruch auch aus der Entfernung auffällt.

**Spieltest · 1b Pilot und Kamera**

Auf **Play** klicken und die Spielfläche fokussieren. WASD bewegt den Piloten relativ zum Bildschirm. Mit **S + D** gerade zum Steg laufen. Am Knick D halten und von S auf W wechseln. Am Messpunkt mit dem Mausrad herauszoomen. Sind Kern und Rampenkuppe gut zu erkennen? Zurück geht es mit **S + A**, dann **W + A**. Bei einem Sturz in die Schlucht setzt das Spiel den Piloten am Kern ab. **Esc** beendet den Test.

```bash
~/UnrealEngine/Engine/Binaries/Linux/UnrealEditor ~/Coding/tower-defense/Nachtschicht/Nachtschicht.uproject -culture=en-US
```

**Für den nächsten Kameratest** · Den vorhandenen Mausradzoom im Kampf ausprobieren. Die Grenzen so abstimmen, dass sich sowohl der Pilot als auch die entfernte Stellung gut beobachten lassen.

**Vorschlag für 4e · Verwundbare Seilbahnstütze**

Eine beschädigte Stütze soll die Gondel mit ihrer Ladung über der Schlucht stoppen. Die Raffinerie verarbeitet den Restvorrat. Nach der Reparatur fährt die Gondel weiter. Vergleiche, wann mit und ohne Ausfall wieder genug Treibstoff für die Drohne vorhanden ist.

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
| ☑ | 1e · Platzwahl | Zwei Türme lassen sich auf vier Plätze verteilen. Vorschau und tatsächlicher Beschuss stimmen an den drei Prüfpunkten überein. |
| ☑ | 1f · Welle und Probe | Angriff und Scanfenster beginnen gemeinsam. Eine früh gewonnene Welle lässt dem Piloten die restliche Zeit für die Probe. |
| ☑ | 1g · Eingreifen | Mit Maschinenkanone und Kraftsprung kann der Pilot nach dem Scan zur Mauer zurückkehren und einen Durchbruch abfangen. |
| ☑ | 1h · Vergleich | Alle sechs Aufstellungen sind im [Testprotokoll](TDD.md#vergleich-mit-sechs-aufstellungen) erfasst. Drei halten allein, A+C lässt sich mit Eingreifen retten. |
| ☑ | 1i · Spielbarer Stand | Die Karte startet unter Linux außerhalb des Editors. Ein zweiter Durchgang ist ohne Editor möglich. |

## Meilenstein 2 · Befestigung

| Erledigt | Schritt | Woran der Fortschritt sichtbar wird |
|---|---|---|
| ☑ | 2a · Mauer und Ostweg | Ein gesetztes Segment lenkt den Läufer um die Felsrippe. Vorschau und Laufzeit stimmen überein. |
| ☑ | 2b · Bauauftrag und Baudrohne | Das Hologramm reserviert Baufläche. Erst das fertige Segment sperrt den Weg. |
| ☑ | 2c · Blockade und Durchbruch | Mehrere Segmente können beide Wege sperren. Der Gegner greift eine erreichbare Blockade an und nutzt die Bresche. |
| ☑ | 2d · Brecher und Wiederaufbau | Ein Brecher greift eine markierte Mauer an. Die Baudrohne stellt zerstörte Segmente aus dem Bauplan wieder her. Einen ersten Lasttest beim Durchbruch protokollieren. |

## Meilenstein 3 · Außenposten

| Erledigt | Schritt | Woran der Fortschritt sichtbar wird |
|---|---|---|
| ☑ | 3a · Erzquelle und Außenposten | Der Pilot vermisst die Lagerstätte, wählt vor Ort das Fundament und lässt den Stationskern errichten. |
| ☑ | 3b · Bohrer und Pufferlager | Der Bohrer stoppt bei vollem Lager und läuft nach einer Entnahme selbstständig wieder an. |
| ☑ | 3c · Automatische Lieferung | Die erste Kiste erreicht die Basis, während der Pilot weiterkämpft. |
| ☑ | 3d · Schmelze und Legierungen | Aus zwei Erz entsteht in drei Sekunden ein Legierungsbarren. |
| ☑ | 3e · Stromleitung | Die Leitung versorgt den Bohrer. Bei Stromausfall bleibt sein Fortschritt erhalten. |
| ☑ | 3f · Standardmunition | Die erste Legierung führt zu automatischem Munitionsnachschub. |
| ☑ | 3g · Speichern und Laden | Beim Laden mitten im Transport bleiben Fracht und alle Vorräte erhalten. |
| ☑ | 3h · Förderbandkollision | Die feste Trasse hat eine erkennbare Grenze und lässt den Steg passierbar. |

## Meilenstein 4 · Versorgung

| Erledigt | Schritt | Woran der Fortschritt sichtbar wird |
|---|---|---|
| ☑ | 4a · Erste Frachtgondel | Die Gondel fährt beladen zum Sattel und leer zurück. Beim Laden über der Schlucht bleibt die Fracht erhalten. |
| ☑ | 4b · Kondensatpumpe und Rohr | Die Pumpe füllt das Lager der Talstation, hält bei vollem Puffer an und läuft nach der Abfahrt wieder an. |
| ☑ | 4c · Raffinerie am Sattel | Die erste Ladung reicht für zwei Einheiten Treibstoff. Auch bei stehender Seilbahn ist die verbleibende Produktionszeit sichtbar. |
| ☑ | 4d · Drohnenreserve | Eine Drohne startet mit sechs Einheiten Treibstoff und kehrt nach 30 Sekunden zum Sattel zurück. |
| ☐ | 4e · Verwundbare Seilbahnstütze (Vorschlag) | Nach der Reparatur setzt die Gondel die unterbrochene Fahrt mit derselben Ladung fort. |

## Danach

| Meilenstein | Erster kleiner Schritt | Spielbarer Abschluss |
|---|---|---|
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
