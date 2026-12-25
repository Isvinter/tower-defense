# NACHTSCHICHT

**Game Design Document · Designstand 1.0 · 24. Dezember 2026**  
Arbeitstitel für ein Sci-Fi-Aufbauspiel mit Tower Defense und direkt gesteuerter Spielfigur.

**Schnelleinstieg** · [Nächster Arbeitsschritt](ROADMAP.md) · [Technischer Entwurf](TDD.md) · [Erster Spieltest](#rampe)

Version 1.0 hält die gemeinsame Spielidee fest. Die Detailwerte sind Vorschläge für Spieltests. Endgültige Namen, Spielzeiten und Balance ergeben sich aus den Durchläufen.

> Regen trommelt auf das Dach der Bergstation. Aus dem schwarzen Schacht steigt die letzte Frachtgondel auf. Du könntest die Förderung jetzt drosseln. Aber dann reicht der Treibstoff nur für einen Drohneneinsatz. Du lässt die Pumpen laufen. Ein Suchscheinwerfer streicht über die gegenüberliegende Felswand. Für einen Augenblick bewegt sich die ganze Wand.

## 1 · Das Spiel in einer Entscheidung

**Kann ich mich heute Nacht weit genug von meiner Festung entfernen, um die andere Seite der Schlucht zu erschließen?**

Auf einem fremden Planeten reagiert die nachtaktive Fauna auf Vibrationen. Ihre Wanderungen sind vorhersehbar. Welche Nester durch die eigene Industrie aufgeschreckt werden, liegt dagegen in deiner Hand. Du kannst in einer ruhigen Nacht eine Schlucht erkunden, bei einer großen Wanderung deiner Festung beim Feuern zusehen oder mit einer Tiefbohrung selbst den nächsten Angriff auslösen.

Die zentrale Fantasie ist der Blick vom gegenüberliegenden Kraterrand auf die eigene, funktionierende Festung. Du hast gerade einen neuen Außenposten verankert. Auf der anderen Seite der Schlucht feuern die Türme in genau der Reihenfolge, die du geplant hast. Ein Brecher kommt bis zur zweiten Mauer. Du beobachtest ihn kurz, lässt die Drohnen in Reserve und setzt die Expedition fort.

**Der Maßstab für gute Verteidigung** ist die Zeit, die sie dir draußen verschafft. Eine bekannte Welle soll bei guter Planung ohne einen einzigen Schuss der Spielfigur zu gewinnen sein. Wenn jede Nacht eine persönliche Rettungsaktion verlangt, hat der Aufbau zu wenig Gewicht.

### Was gesetzt ist und was wir ausprobieren

| Festgelegte Richtung | Vorschlag für die erste Fassung |
|---|---|
| Endlosspiel mit dauerhafter Hauptbasis, Außenposten und persönlichen Expeditionen | Eigene Ausbauziele und optionale Belastungsproben für die Festung. Eine Kampagne kann später auf derselben Welt aufbauen. |
| Zum Start ausschließlich Einzelspieler, drei Schwierigkeitsgrade, etwa 30–40 Stunden Umfang | Auf dem mittleren Schwierigkeitsgrad erreicht die Basis in dieser Zeit das technologische Endgame. Danach läuft die Welt weiter. Koop bleibt eine spätere Option. |
| 10–15 Rohstoffe und ein klassischer Forschungsbaum mit Erkenntnissen aus Fauna und planetaren Materialien | Zwölf Rohstoffe, drei Technologiestufen und vier Forschungszweige. Biologische Werkstoffe sitzen im Inneren technischer Module. |
| Eine große zusammenhängende Welt. Technik und gefährliche Fauna begrenzen anfangs den Zugang. | Handgebaute Hauptwege, prozedural gestaltete Details und ausgewählte, veränderliche Nebenfunde |
| Sci-Fi, ein Biom, isometrisch wirkendes 3D, Klippen, Schluchten, Höhenvorteile und angreifbare Versorgung | Ein Basaltkrater mit mehreren Terrassen und einer tiefen, begehbaren Schlucht. Höhlen als mögliche Erweiterung. |
| Mensch in einem mächtigen modularen Exoskelett mit Ausrüstung und Charakterleveln | Ein schwerer Arbeits- und Kampfanzug kann einen Durchbruch allein stoppen. Mehrere Fronten erfordern eine funktionierende Festung. |
| Mauern, Geschütztürme, Abwehrdrohnen und Stromnetz | Verteidigungsabschnitte mit eigener Notstromversorgung und automatischen Prioritäten |
| Rasterbau, frei geführte Leitungen und sichtbare Baudrohnen | Lokales Raster pro Terrasse, schichtweiser Aufbau und eine gemeinsame Warteschlange für Bau und Reparatur |
| Munition für ballistische Waffen, aufwendiger Nachschub für schwere Geschütze, Strom für Energiewaffen | Großzügige Standardmagazine, begrenzte Artilleriegranaten und gut sichtbare Stromspitzen |
| Alle Spielerbauten sind zerstörbar. Verluste sollen überschaubar bleiben. | Nachvollziehbare Angriffsziele, gespeicherte Baupläne und ein begrenztes Reparaturbudget |
| Langsam nachwachsende Grundvorräte und erschöpfliche hochwertige Vorkommen | Dauerhafte Grundversorgung für den Wiederaufbau, reiche Lagerstätten für große Bauvorhaben |
| Abbau, sichtbare Bänder, Rohre und Seilbahnen, automatisch vernetzte Stationen, Treibstoff, Tech-Tiers | Kurze Produktionsketten, lokales Stationslager und wählbare Förderleistung |
| Wechsel aus ruhigen Nächten, planbaren Wellen und selbst ausgelösten Angriffen | Drei-Nächte-Prognose mit getrennter Anzeige für Migration, Industrie und Projekte |
| Fremdartiges, biologisch plausibles Ökosystem mit deutlichem Horror | Tiere reagieren auf die Erschütterungen und Abwärme der Anlagen. Fraßspuren, Häutungen und Warnlaute kündigen ihre Nähe an. |
| Eroberbare Nestgebiete, sichere Basisflächen und eine bleibende Bedrohung von außen | Geräumte Nester bleiben leer. Wanderungen erreichen den Krater über sichtbare Zugänge aus dem Hinterland. |
| Industrie und Meilensteine wecken neue Gegnertypen. Elitegegner gehören in reguläre Wellen, Bosse bleiben selten. | Jede neue Art verlangt eine andere Aufstellung. Der erste Geothermiestandort löst eine einmalige Begegnung aus. |
| Große Gegnermassen, möglichst bis in die Tausende | Schwärme über mehrere Höhen und Zugänge verteilen. Die tragfähige Größe entscheidet ein Lasttest. |
| Sehr düstere Industrieästhetik, Tag und Nacht, Regen und dynamisches Licht | Nasser Basalt, schmale Lichtkegel und vereinzelte biologische Lichtsignale. Wetter wirkt zunächst auf Bild und Ton. |
| Entwicklung unter Linux, UE 5.9 als Kandidat | PC, Maus und Tastatur, Entwicklung zunächst allein |

Die rechte Spalte, der Arbeitstitel, die Geschichte und die konkreten Balancewerte sind Diskussionsvorschläge. Die Entwicklung unter Linux legt die späteren Verkaufsplattformen noch offen. *The Riftbreaker* ist die grobe Referenz für den Wechsel zwischen persönlicher Erkundung und Basisbau sowie für die Übersicht im Forschungsbaum. Bei der Produktion interessiert uns an *Satisfactory* vor allem das Vergnügen, eine selbst entworfene Anlage in Betrieb zu sehen.

## 2 · Eine Welt für das Endlosspiel

Im Krater gibt es keinen letzten Angriff. Innerhalb der erreichbaren Gebiete bestimmt der Spieler die Reihenfolge der Expansion. Der Spieler setzt sich eigene Ziele. Anfangs ist es die erste Nacht ohne eigenes Eingreifen. Später versorgt er drei Außenposten über zwei unabhängige Routen oder verteidigt den Sattel bei gleichzeitiger Volllast im Tal. Weitere Karten und eine lose Kampagne sind spätere Optionen.

### Umfang eines Spielstands

Auf dem mittleren Schwierigkeitsgrad soll ein erster Durchlauf nach **30–40 aktiven Spielstunden** eine weitgehend selbstständige Festung mit erschlossenem Hochplateau und einsatzbereiter Spitzentechnik hervorbringen. Als messbarer Meilenstein dient der erste betriebsbereite Sender. Den Sendepuls auszulösen bleibt freiwillig. Auch wer andere Zweige bevorzugt, spielt auf demselben Spielstand weiter.

| Abschnitt | Richtwert | Was sich im Spiel verändert |
|---|---:|---|
| Landung | 2–3 Std. | Die erste Mauer hält, während der Pilot die Erzterrasse vermisst. Ein Außenposten liefert Erz. |
| Abstieg zum Pumpgrund | 5–7 Std. | Die erste automatisierte Treibstofflinie versorgt Drohnen. Der Spieler sichert eine verwundbare Strecke. |
| Zugang zum Gegenkamm | 8–10 Std. | Der Pilot erobert die Steinbrücke oder erschließt den Wartungssteg. Messdaten und eine zweite Route ermöglichen größere Expeditionen. |
| Ausbau des Kraterrands | 8–10 Std. | Mehrere Stationen teilen sich Energie und Fracht. Der Spieler bereitet die Verteidigung gegen Eliteverbände vor. |
| Hochplateau | 7–10 Std. | Brückenbau, Spezialwerkstoffe und redundante Versorgung ermöglichen den Senderbetrieb. Geothermie und die zugehörige Bossbegegnung bleiben optional. |

Die Abschnitte sind nach Spielschwerpunkten gegliedert. Ihre Zeiten dienen der Inhaltsplanung. Erreicht ein Tester den Gegenkamm früh, darf er sofort davon profitieren. Wenn sich der letzte Abschnitt zieht, zuerst neue Entscheidungen über Standorte und Routen prüfen. Lange Laborwartezeiten würden das Problem verdecken.

### Drei Schwierigkeitsgrade

| Modus | Reguläre Wanderungen | Was der Spieler einplanen muss |
|---|---|---|
| **Erkundung** | Längere Ruhephasen, eine Hauptfront gleichzeitig, Elite mit weniger Begleitung | Zeit für ausgedehnte Expeditionen und den Wiederaufbau. Volllast und Großprojekte können weitere Fronten öffnen. |
| **Expedition** | Referenz für das Balancing. Nach Erschließung des Gegenkamms gelegentlich zwei versetzte Angriffe. | Eine vorbereitete Stellung hält die erste Front. Die Reserve kann rechtzeitig zur zweiten wechseln. |
| **Belagerung** | Kürzere Erholung nach großen Wellen, später überlappende Angriffe aus zwei Richtungen und gemischte Elitegruppen | Zwei unabhängig versorgte Stellungen, bewusst platzierte Reserven und eine Ersatzroute für kritische Fracht |

Die Unterschiede betreffen vor allem den Druck auf die Verteidigungsplanung. Rohstofferträge, Forschungskosten, Trefferpunkte einzelner Arten, Planungspause und Vorwarnung bleiben zunächst gleich. Alle drei Modi respektieren geräumte Nester, angekündigte Ruhephasen und die Reihenfolge der industriellen Auslöser.

### Der erste Blick vom Sattel

Schon vom Landeplatz sieht man auf der anderen Seite der Schlucht ein rotes Positionslicht. Der direkte Weg ist zu weit für die Kletterleine. Durch das Fernglas erkennt man zwei Alternativen. Im Norden führt eine natürliche Steinbrücke durch ein Brutgebiet. Im Süden verschwindet ein Wartungssteg im ätzenden Dampf. Beide Wege führen zur selben Messstation. Wer früh hinüberkommt, kann den Standort der späteren Seilbahn selbst wählen.

```text
                       NORDEN
           Steinbrücke und Brutgebiet
          /                          \
  Sattel mit Kern · · · Schlucht · · · Gegenkamm mit Messstation
       |  \                          /            |
       |   Wartungssteg im Säureschlot       Felsspalte
       |                                          |
  Erzterrasse ── Serpentinen ── Pumpgrund     Hochplateau
  (erstes Erz)                   (Tiefe)     mit Senderplatz

  · · ·  mögliche Seilbahn nach Erkundung beider Ufer
```

| Ort | Was den Zugang begrenzt | Was der Spieler gewinnt |
|---|---|---|
| Erzterrasse | Zu Fuß mit Startausrüstung erreichbar | Erster Bohrer, erste Probe und Bandanschluss für Stufe II |
| Pumpgrund | Langer, offener Serpentinenweg. Zur Förderung braucht es die Pumpe aus Stufe II. | Treibstoff und eine Aufgabe für die erste vertikale Frachtlinie |
| Nördliche Steinbrücke | Schwere Tiere bewachen die Engstelle. Ihre Patrouillen lassen kurze Lücken. | Früher Zugang für geschickte Spieler, später eine gut zu sichernde Landroute |
| Südlicher Wartungssteg | Der Dampf überfordert den Anzug. Ein Filter aus Stufe II ermöglicht die Passage. | Verlässlicher Zugang für Spieler, die zuerst ihre Industrie ausbauen |
| Gegenkamm | Über eine der beiden Routen erreichbar | Messdaten für Stufe III und ein Standort für das andere Ende der Seilbahn |
| Hochplateau | Die breite Felsspalte verlangt Brückentechnik aus Stufe III. | Freies Feld für Fernfeuer, Platz für den optionalen Sender |

Die Nordroute belohnt Können und Risikobereitschaft. Wer sich früh vorbeischleicht, kann die Daten sichern, muss für Stufe III aber noch die Treibstofflinie aufbauen. Die Südroute belohnt Vorbereitung. Material für den Filter ist auf der Startseite verfügbar. Die Felsspalte dient als echte technische Grenze. Weder ein Sprungupgrade noch eine Seilbahn ohne bereits erkundete Gegenstation überbrückt sie. Neue Hindernisse zeigen beim Scannen, was fehlt.

**Maßstab in Reisezeit.** Als erste Testwerte liegen zwischen Sattel und Erzterrasse 30–45 Sekunden Fußweg. Die erste vorsichtige Erkundung des Gegenkamms soll einen Großteil des sechsminütigen Tages beanspruchen. Nach dem Bau der Seilbahn soll dieselbe Strecke in weniger als einer Minute zu bewältigen sein. Die Erschließung verändert damit, was der Spieler an einem Tag schafft.

### Was das Endlosspiel trägt

- **Alte Standorte bleiben nützlich.** Erz und Kondensat sammeln sich langsam wieder an. Ergiebige Einschlüsse lassen sich einmalig abbauen. Nach ihrer Erschöpfung kann der Spieler die Anlage im Grundbetrieb weiterlaufen lassen oder den Standort zum Verteiler und Stützpunkt umbauen.
- **Gefahr wächst mit der Erschließung.** Der erste industrielle Anschluss eines Kraterrings öffnet neue Angriffswege. Weitere Meilensteine bringen neue Arten in die Wellen. Die Vorschau zeigt die Folgen vor der Inbetriebnahme. Wer nur erkundet oder seine Festung umbaut, löst keine neue Eskalationsstufe aus. Bekannte Wellen bleiben mit der Zeit beherrschbar.
- **Die nächste Herausforderung ist freiwillig.** Auf dem Hochplateau fordert ein Sendepuls eine zusätzliche Angriffsnacht heraus. Die Vorschau nennt Fronten und Gegnertypen. Der Spieler kann denselben Angriff wiederholen, nach einem Umbau vergleichen oder eine schwerere Variante anwählen. Das Protokoll vergleicht Durchbrüche, Materialverluste und persönliche Eingriffe.
- **Langzeittest.** Nach der letzten Technikstufe beobachten wir, ob sich Spieler aus eigenem Antrieb neue Ziele setzen. Wenn nur noch Vorräte anwachsen, zuerst Varianten mit wechselnden Angriffsrichtungen und bedrohten Transportachsen prüfen.

**Spätere Kampagne.** Das rote Licht könnte zu einer verschollenen Expedition gehören. Drei erfolgreiche Sendepulse würden nach und nach Teile ihrer letzten Übertragung rekonstruieren. Diese Handlung kann später hinzukommen, ohne den bestehenden Spielstand abzuschließen.

**Verlust und Erholung.** Fällt der Kern, endet der Versuch und der letzte Spielstand vor der Dämmerung kann geladen werden. Bei kritischem Anzugschaden bringt eine Rettungskapsel den Piloten zurück zum Kern. Während der Reparatur fehlt er an der Front. Eine zerstörte Außenanlage bleibt als reparierbares Wrack liegen. Eine schwache Erzquelle und der Hilfsgenerator am Kern sichern den Wiederaufbau. So darf man einen Außenposten bewusst aufgeben.

### Gelände als Spielregel

| Ort | Vorteil | Risiko und Gegenmittel |
|---|---|---|
| Kraterrand · oben | Weite Sicht über das Vorfeld, Platz für Sender und Feuerunterstützung | Direkt unter der Kante entsteht ein toter Winkel. Eine zweite Stellung kann quer zum Hang schießen. |
| Sattel · Mitte | Kern, Raffinerie und Hangar liegen an einer gut zu verteidigenden Rampe | Die Rampe bündelt Angriffe. Ein Durchbruch trifft mehrere Gebäude in kurzer Folge. |
| Spalt · unten | Ergiebige Vorkommen und kurze Schusswege auf enge Passagen | Felsrippen verdecken anrückende Gegner. Seilbahn und Talstation brauchen Schutz. |

```text
Schematischer Schnitt durch den Krater

    Optionaler Sender + Fernfeuer                    OBERER RAND
    ────────────────┐
                    ╲  Rampe
                     ╲   Kern ─ Raffinerie ─ Hangar   SATTEL
                      ───────────────┬───────────── ← Hauptangriff
                         Serpentine  ╲  Förderseil
                              ╲       ╲
                               ╲       Pumpe ── Erz   SPALT
                                ─────────────────── ← Nebenschwarm
```

**Eine Verbindung mit zwei Aufgaben.** Zwischen zwei Stationen pendeln Frachtgondeln. Die Figur kann sich in beide Richtungen einklinken. Angreifer können die Endstationen und bei langen Spannweiten eine Stütze auf einem Felsvorsprung zerstören. Fällt ein Bauteil aus, stehen Transport und Schnellweg still. Der längere Fußweg bleibt offen. Die letzte Gondelfahrt vor einem Durchbruch soll sich riskant anfühlen.

**Schusslinien.** Direktfeuer prüft vom Geschützrohr zum Ziel, ob Fels oder hohe Bauten die Flugbahn sperren. Niedrige eigene Mauersegmente erlauben Feuer darüber, sofern das Rohr hoch genug liegt. Höhe gibt keinen pauschalen Schadensbonus. Ein höherer Standort kann früher feuern und direkt unter sich blind sein. Die Bauvorschau markiert erreichbare Wegabschnitte durchgehend, verdeckte gestrichelt. Zwei gleich teure Stellungen sollten verschiedene Teile derselben Route beherrschen.

**Bauen in die Höhe.** Zuerst werden handgeformte Terrassen auf einem lokalen Raster bebaut. Anschließend kommen erhöhbare Geschützsockel und kurze Brücken zwischen passenden Kanten hinzu. Brücken eröffnen auch Bodenfeinden einen Weg. Frei stapelbare Geschosse bleiben eine eigene Designentscheidung, weil sie Sicht, Zielen, Wegebau und Bauauswahl gleichzeitig verändern.

### Vom Bauplan zur fertigen Stellung

| Platzierung | Bauteile | Bedienung |
|---|---|---|
| Auf dem Raster der gewählten Terrasse | Fundamente, Gebäude, Türme, Mauern und Tore | Gebäude drehen und einrasten lassen. Eine gezogene Mauer wird in einzeln reparierbare Segmente aufgeteilt. |
| Frei zwischen Anschlüssen | Stromleitungen, Rohre und Förderbänder | Anfang und Ende einrasten, bei Bedarf Zwischenpunkte frei setzen. Die Vorschau zeigt Kosten, Steigung und Hindernisse. |
| Gemischt | Seilbahnen | Stationen auf Fundamenten, Stützen frei auf tragfähigem Boden. Die Vorschau prüft die gesamte Trasse. |

**Ein Auftrag für die ganze Stellung.** Der Spieler zieht eine Mauer, setzt ein Tor und zwei Türme und führt eine Leitung um einen Felsvorsprung. Schon vor der Bestätigung zeigt die Vorschau Materialbedarf und erwartete Fertigstellung. Beim nächsten Angriff fehlen noch 20 Sekunden für den zweiten Turm? Dann lässt sich das Tor vorziehen. Ein Hologramm reserviert Baufläche. Für Gegner bleibt der Weg bis zur Fertigstellung des jeweiligen Mauersegments offen.

**Sichtbarer Aufbau.** Eine Baudrohne klappt ihre Druckarme aus und zieht glühende Bahnen über das Fundament. Das Tragwerk wächst Schicht für Schicht. Danach setzt sie die vorgefertigte Waffe ein, verriegelt die Verkleidung und fährt den Lauf zur Kalibrierung aus. Ein kurzes Aufleuchten der Statuslampe signalisiert Einsatzbereitschaft. Im Regen verdampft Wasser an den frischen Nähten. Die Bauphase lässt sich auch aus der Übersicht erkennen.

**Betrieb.** Das erste Baupaket enthält eine geladene Baudrohne, die den Stationskern errichten kann. Weitere Baudrohnen arbeiten parallel an verschiedenen Aufträgen. Sie laden am lokalen Baudock und benötigen im Gegensatz zu Abwehrdrohnen keinen Treibstoff. Legierungen werden bei Auftragsbeginn reserviert und abschnittsweise verbaut. Wird ein Bau abgebrochen, steht der unverbaute Anteil wieder zur Verfügung. Beim Ausfall einer Drohne kann eine andere an der letzten fertigen Schicht übernehmen. Beschuss kann den Rohbau beschädigen.

## 3 · Expeditionen und Außenposten

Die Spielfigur ist die einzige Einheit, die unbekanntes Gebiet erschließen kann. Die Basis finanziert Ausrüstung und Baupakete. Gute Verteidigung verschafft Zeit für längere Expeditionen. Deren Ertrag verändert wiederum die Basis.

| Nur vor Ort mit der Figur | Was danach selbstständig läuft |
|---|---|
| An einer Felskante einen sicheren Abstieg suchen, eine Kletterleine setzen und unten die Verankerung befestigen | Die Leine bleibt als Abkürzung für spätere Besuche erhalten. |
| Eine Lagerstätte mit dem Bodenscanner vermessen und den Bohrpunkt wählen | Der Bohrer arbeitet, solange Lager und Transport Kapazität haben. |
| Ein Baupaket aus der Hauptbasis mitnehmen und den Stationskern platzieren | Im erschlossenen Bereich sind Ausbau, Reparaturaufträge und Produktionsplanung aus der Ferne möglich. |
| Eine verlassene Messstation untersuchen und ihren Speicher bergen | Das Labor archiviert die Messdaten für die Freigabe von Stufe III. |

Ein Förderposten besteht anfangs aus **Stationskern mit Pufferlager, Förderanlage und Anschluss**. Der Spieler wählt zwischen einer geschützten Nische mit langem Transportweg und dem direkten Zugang zum reichen Vorkommen. An exponierten Stellen lohnen sich Mauern und Geschütze. Außenposten sollen unterschiedliche Aufgaben haben. Ein Pumpwerk liefert Treibstoff, ein Beobachtungsposten verrät die Angriffsrichtung früher, ein Brückenkopf erschließt den nächsten Kraterring.

### Beispiel einer Expedition ab Stufe II · der zweite Zugang

1. Vom Sattel sieht man ein Erzfeld jenseits der Schlucht. Ein direkter Seilbahnanschluss bräuchte eine exponierte Stütze. Es gibt auch einen längeren Weg über eine natürliche Steinbrücke.
2. Der Spieler prüft die Wellenprognose, stellt die Turmprioritäten ein und weist dem Hangar eine Reserve zu. Dann verlässt er die Basis mit einem Baupaket.
3. Hinter der Steinbrücke bewacht ein gepanzertes Tier den Zugang. Die Figur kann es im offenen Gelände bekämpfen oder mit der Kletterleine über einen seitlichen Absatz umgehen.
4. Bei Einbruch der Nacht ist der neue Stationskern verankert. Eine Meldung zeigt, dass die erste Mauer unter Beschuss steht. Die zweite Linie ist intakt. Der Spieler bleibt draußen und schließt die Route an.
5. Am Morgen trifft die erste Erzladung ein. Vom neuen Posten führt nun eine schnelle Rückroute zur Hauptbasis. Die zuvor lange Reise hat die Karte dauerhaft verändert.

### Ein Nest räumen und die Steinbrücke erobern

Wer sich an den Wächtern vorbeischleicht, erreicht früh die Messstation. Wer die Steinbrücke als dauerhafte Versorgungsroute will, kann die Brutkammer unter ihrem nördlichen Widerlager räumen. Vor der Expedition zeigt der Scanner, welche Patrouillen und welche Angriffsroute von diesem Nest ausgehen.

1. **Aufspüren.** Schleifspuren und leere Panzer führen zu zwei Felsspalten. Der Pilot verfolgt die Vibrationen mit dem Bodenscanner. Beide Ausgänge gehören zu derselben Kammer.
2. **Öffnen.** Der Pilot zieht die verkrustete Nestabdeckung mit der Winde auf. Die Abdeckung gibt langsam nach. In dieser Zeit kann er abbrechen oder die örtlichen Wächter in eine vorbereitete Stellung locken.
3. **Räumen.** Der Spieler beseitigt die Brut im freigelegten Hohlraum und besiegt oder vertreibt die verbliebenen Wächter. Die Kamera kann dabei über der Oberfläche bleiben. Ein begehbares Höhlensystem ist dafür optional.
4. **Nutzen.** Beide Ausgänge verstummen dauerhaft. Die örtlichen Patrouillen entfallen, die bisher versperrte Baufläche am Brückenkopf wird frei. Hier lässt sich jetzt eine zweite Stromleitung auf dem kurzen Weg über die Brücke verlegen.

### Woher nach der Eroberung noch Gefahr kommt

| Bereich | Was die Eroberung sichert | Was gefährlich bleibt |
|---|---|---|
| Befriedete Fläche innerhalb der Basis | Das geräumte, vom eigenen Verteidigungsring umschlossene Gelände bleibt frei von Nestern und neu auftauchenden Gegnern. Auch ein Stromausfall ändert daran nichts. | Durch eine offene Flanke oder eine geschlagene Bresche können Tiere von außen eindringen. |
| Erschlossene Region außerhalb der Basis | Geräumte Nester und ihre lokalen Verstärkungen bleiben dauerhaft weg. Auf der Karte erlöschen die zugehörigen Routen. | Durchziehende Tiere können Straßen kreuzen. Ein Außenposten an einem Wanderweg braucht weiterhin Schutz. |
| Kraterrand und tiefe Schluchten | Der Spieler kann Engpässe befestigen und Wanderungen früh erkennen. | Über mehrere feste Pässe aus dem unzugänglichen Hinterland erreichen weitere Verbände die Karte. Eine Mauer am Pass wird von außen angegriffen. |

**Der Geländegewinn muss messbar bleiben.** In einer Testnacht kommen zwei Gruppen aus dem Nordpass und eine dritte von der Brutkammer. Nach deren Räumung bleiben bei derselben Wanderung zwei Gruppen. Die fehlenden Tiere werden an keiner anderen Stelle ersetzt. Bereits ausgerückte Tiere bleiben unterwegs. Lockt eine Pumpe später unter Volllast Tiere aus dem Hinterland an, zeigt die Vorschau den längeren Anmarschweg. Auch nach Räumung aller zugänglichen Nester gibt es weiterhin ruhige Nächte und angekündigte Wanderungen.

**Option Höhle.** Eine erste Höhle wäre ein kurzer Seitenweg unter der Steinbrücke mit einem seltenen Fund und einem zweiten Ausgang hinter dem Nest. Beim Betreten blendet das Felsdach lokal aus. Die Außenwelt läuft weiter. Vor einer ganzen Unterwelt zuerst testen, ob Wechsel der Kamerasicht, Rückweg und Außenalarme verständlich bleiben.

### Handarbeit und prozedurale Werkzeuge

Eine prozedurale Welt mit Schluchten und Seilbahnen ist möglich. Der schwierige Teil ist, die Spielbarkeit jeder erzeugten Kombination sicherzustellen. Eine Schlucht kann geometrisch korrekt aussehen und trotzdem auf beiden Seiten zu wenig Baufläche bieten. Eine perfekt platzierte Erzader ist wertlos, wenn das zu ihrem Abbau benötigte Werkzeug erst dahinter liegt.

| Ebene | Vorgehen | Beispiel |
|---|---|---|
| Von Hand entwerfen | Alle für Fortschritt und taktische Entscheidungen wichtigen Stellen | Höhen, Passagen, Hauptvorkommen, Bauflächen, Silhouetten und Sicht vom Sattel zum roten Licht |
| Im Editor prozedural ausgestalten | Nach Höhe, Neigung und Feuchtigkeit verteilen. Das Ergebnis prüfen und für die erste Karte festhalten. | Geröll unter Abbruchkanten, Algen an nassen Wänden, Pfützen in Senken |
| Später pro Spielstand variieren | Nur aus geprüften Nebenstandorten wählen und die Auswahl speichern | Zusätzliche Erzadern, optionale Höhleneingänge, kleine Nester und Wracks |

**Freiheit beim Seilbahnbau.** An beiden Ufern gibt es mehrere geeignete Bauflächen. Der Spieler setzt die Stationen innerhalb dieser Flächen selbst. Die Vorschau prüft Abstand, Durchhang des beladenen Seils und Platz für die Gondel entlang der ganzen Strecke. Ein Fels im Weg erfordert eine andere Linienführung oder eine Stütze. Die Vorschau markiert die Engstelle direkt im Gelände.

**Prüfung jeder Kartenvariante.** Mit Startausrüstung müssen Erz und Probe erreichbar sein. Anschließend muss der sichere Weg zum Filter und weiter zur Messstation offenstehen. Mindestens eine baubare Trasse muss mit der verfügbaren Technik funktionieren. Die Rückkehr zu Fuß bleibt nach einem Seilbahnausfall möglich. Kein zufälliges Objekt darf Pflichtwege, Stationsflächen oder die Sicht auf das erste Fernziel blockieren.

## 4 · Vom Morgen bis zur nächsten Schicht

Ein Testzyklus in der kurzen Demo dauert zehn Minuten. Über 30–40 Stunden ergäbe das ohne Pausen oder Beschleunigung 180–240 Nächte. Für längere Spieltests vergleichen wir deshalb den kurzen Takt mit einem 30-Minuten-Zyklus und mehr Tageslicht für Expeditionen. Das entspricht 60–80 Nächten, von denen ein Teil ruhig bleibt. Eine Expedition darf sich über mehrere Zyklen erstrecken. Die Planungspause ist jederzeit verfügbar. Der erste Morgen beginnt ohne Zeitdruck, bis der Spieler die Anlage startet. Die folgende Tabelle zeigt einen Tag mit angekündigtem Angriff in der Demo.

| Zeit | Was der Spieler tut | Was das Spiel sichtbar macht |
|---|---|---|
| 0–3 min | Nachtschäden begutachten, Proben bergen, vom Rand zum nächsten Vorkommen springen | Spuren der letzten Welle, Schäden und Engpässe |
| 3–6 min | Förderstation anschließen, eine Mauer versetzen, Türme ausrichten | Frachtfluss, tote Winkel, erwartete Treibstoffreserve |
| 6–7 min | Dämmerung. Fördermodus wählen, Drohnen reservieren, Stellung beziehen | Angriffsziele, ungefähre Stärke, Richtung und Zeitpunkt der ersten Kontakte |
| 7–10 min | Den Plan beobachten oder eine Expedition fortsetzen. Bei Gefahr Reserve freigeben, zurückkehren oder die Pumpe räumen. | Zeit bis zur nächsten Gondel, Zustand der Verteidigung, verbleibende Einsätze |
| Am Morgen | Nachsehen, was durchkam, und die nächste Investition planen | Beispielsweise „Der Brecher stand 14 Sekunden im toten Winkel.“ |

Ein Nachtangriff hat ein begrenztes Aufgebot. Bei Tagesanbruch endet der Nachschub, verbleibende Gegner müssen abgewehrt werden. Der Spieler kann den ruhigen Teil des Tages nach eigener Freigabe beschleunigen.

### Drei Ursachen für Angriffe

| Auslöser | Vorwarnung | Einfluss des Spielers |
|---|---|---|
| Wanderung der Fauna | Der Kalender zeigt für die nächsten drei Nächte Ruhe, kleinen Zug oder große Welle. Die Route lässt sich spätestens am Morgen des Angriffs erkennen. | Auskundschaften, verteidigen, die ruhigen Phasen für lange Expeditionen nutzen |
| Laufende Industrie | Die Betriebsanzeige nennt die bedrohte Anlage und zeigt die entstehende Nebenroute schon beim Umschalten. | Normale Förderung bleibt unter der Reizschwelle. Mehrere Nächte Volllast können jede Nacht einen lokalen Angriff auslösen. |
| Großprojekt | Vor dem Start erscheinen Ziel, Dauer und alle gleichzeitig erwarteten Angriffe. | Tiefbohrung oder Sendepuls in eine ruhige Nacht legen oder bewusst Risiko bündeln |

Eine Tiefbohrung erschließt nach einer erfolgreich verteidigten Nacht eine endliche, besonders reiche Erzlinse unter einem bestehenden Bohrer. Der Scanner zeigt im Voraus, wo sich die Bohrung lohnt. Bei einem Abbruch bleibt die bisherige Förderung erhalten.

Im Kalender ist eine Nacht ohne Wanderung zunächst ruhig. Ein Symbol an der Pumpe oder am Sender zeigt sofort, wenn sich das durch eigene Entscheidungen ändert. Die Vorschau fasst alle aktiven Fronten zusammen. Kein versteckter Zufallsangriff hebt die Prognose auf. Lokale Tiere im unerforschten Gelände bleiben gefährlich.

### Was die Industrie weckt

Ein Meilenstein verändert, **wer künftig angreifen kann**. Die aktuelle Förderleistung beeinflusst, **wer heute Nacht tatsächlich kommt**. Bereits im Gelände lebende Wächter kann der Pilot bei einer Expedition früher antreffen. Die Tiere kennen weder den Forschungsstand des Spielers noch seine bevorzugten Waffen.

| Erstmaliges Ereignis | Vorzeichen im Gelände | Neue Gefahr in künftigen Wellen | Erste Gegenmaßnahme |
|---|---|---|---|
| Die erste Erzförderung läuft an | Kleine Tiere fliehen aus dem Geröll. Klicklaute antworten dem Bohrer. | Läufer folgen den Erschütterungen über offene Wege. | Freie Schussbahn über den Zulauf |
| Der erste Erzposten liefert an die Hauptbasis | Schwere Stirnplatten haben Furchen in den Basalt geschabt. | Brecher stoßen zu Läufergruppen und öffnen den direkten Weg durch Mauern. | Seitliches Feuer auf die ungeschützten Flanken |
| Die erste Kondensatpumpe nimmt den Betrieb auf | An feuchten Steilwänden hängen leere Häute. Der Scanner markiert die dazugehörigen Risse. | Kletterer folgen den Vibrationen von Pumpen und Seilrollen an der Wand entlang. | Schräg zur Wand platzierte Türme oder eine Drohnenreserve |
| Die Seilbahn transportiert erstmals Kondensat aus dem Pumpgrund | Tiefe Rufe folgen dem Takt der Gondeln. | Der **Rufer** treibt als Elite ganze Gruppen zum Sprint an. | Freie Sicht auf Überhänge oder ein Bremsfeld |
| Die erste Tiefbohrung erreicht eine reiche Schicht | Aus der Tiefe antworten zeitversetzte Schläge. | Ausgewachsene **Schildrücken** begleiten als Elite einzelne reguläre Wellen. | Kreuzfeuer von zwei Höhen oder schwere Artillerie |
| Das erste Geothermiekraftwerk speist Strom ein | Die warmen Quellen verstummen. Eine breite Spur wandert vom Kraterrand zum Kraftwerk. | Einmalige Bossbegegnung mit dem **Schlotwanderer** | Zweite Verteidigungslinie, seitliche Geschütze und eine unabhängige Stromquelle |

Der Kalender kündigt die erste Beteiligung einer Art mindestens einen vollen Spieltag vorher an. Freiwillig ausgelöste Zusatzangriffe nutzen nur Arten, die für diese Nacht schon angekündigt oder früher aufgetreten sind. Bis zur ersten solchen Nacht zeigt die Vorschau, ab wann riskante Betriebsarten verfügbar werden. Bereits veröffentlichte ruhige Nächte bleiben erhalten. Bei mehreren raschen Meilensteinen verteilen sich die ersten Begegnungen auf getrennte Angriffsnächte. Der Abbau und Wiederaufbau eines Kraftwerks löst das Ereignis kein zweites Mal aus. Eine gedrosselte Anlage kann spätere lokale Angriffe vermeiden. Bereits geweckte Populationen bleiben Teil der Welt.

**Beispiel für die Reihenfolge.** Die erste Pumpe geht erst nach der Tiefbohrung in Betrieb. In diesem Spielstand kann der erste Schildrücken vor den ersten Kletterern auftauchen. Auch in Nacht 30 behalten bekannte Läufer ihre ursprüngliche Panzerung. Die Herausforderung entsteht aus dem Zusammenspiel der Arten und den neuen Angriffswegen.

**Beispiel für fünf Nächte im mittleren Spiel**

| Nacht | Natürliche Aktivität | Eigene Entscheidung | Was tatsächlich passiert |
|---|---|---|---|
| 1 | Ruhe | Normalbetrieb, lange Expedition | Die Basis bleibt unbehelligt. |
| 2 | Kleiner Zug zum Sattel | Pumpe auf Volllast | Die Türme halten den Sattel, die Drohnen sichern das Tal. |
| 3 | Ruhe | Tiefbohrung am neuen Posten starten | Der Spieler bestimmt den Ort des Kampfes und kann die neue Stellung beobachten. |
| 4 | Große Welle | Industrie drosseln, Projekte aufschieben | Die gesamte Reserve steht für die Hauptfront bereit. |
| 5 | Kleiner Zug | Normalbetrieb, neue Route erkunden | Die verbesserte Verteidigung arbeitet allein. |

### Die Produktion bestimmt die zweite Front

Ein Schalter pro Förderposten reicht für den ersten Wirtschaftstest. Im **Volllastbetrieb** liefert die Anlage nachts mehr Rohstoff und ruft einen zusätzlichen Schwarm. Eine angekündigte Wanderung bleibt unabhängig davon gleich. Vereinzelte blasse Lichtimpulse in den Felsspalten verraten die Richtung des Schwarms. Ein anschwellender tiefer Ton signalisiert das Ende der Planungszeit.

Bei Einbruch der Nacht wird der angekündigte Schwarm ausgelöst. Im ersten Test gilt der gewählte Modus für die gesamte Nacht. Wenn die Pumpe fällt, ziehen die Überlebenden über die Serpentine zum Kern. Die Vorschau zeigt auch diese Folgeroute. Wer auf Expedition gehen will, kann die Pumpe gefahrlos im Normalbetrieb belassen, sofern die angekündigte Hauptroute ausreichend gesichert ist.

**Option zum Ausprobieren.** Wenn Volllast immer nur mehr Arbeit bringt, könnte ein Teil einer Wanderung zur lauten Anlage abbiegen. Damit könnte ein absichtlich lauter Außenposten eine bedrohte Kernfront entlasten. Die veränderte Route müsste bereits vor dem Umschalten sichtbar sein.

## 5 · Wirtschaft, die man beim Kämpfen versteht

### Zwölf Rohstoffe über den gesamten Spielverlauf

Für den Grundbetrieb genügen Erz und Kondensat. Die übrigen Materialien werden für konkrete Ausbauvorhaben geliefert. Legierungen, Treibstoff und Munition sind verarbeitete Güter. Einmalige Scans und Forschungsproben landen im Laborarchiv und belegen keinen Frachtplatz.

| Rohstoff | Fundort und Gewinnung | Wichtigster Einsatz |
|---|---|---|
| 1 · Metallerz, kurz Erz | Bohrer an Basaltspalten und Erzlinsen | Die Schmelze liefert Legierungen für Bauten, Reparaturen und Munition. |
| 2 · Flüchtiges Kondensat | Pumpen an Sickerquellen und Druckkammern | Die Raffinerie liefert Treibstoff für Drohnen, Notstrom und Sendepulse. |
| 3 · Kupfererz | Flache Adern an der Erzterrasse | Hochleistungsleitungen und leistungsfähigere Turmantriebe |
| 4 · Filtermineral | Poröse Ablagerungen am zugänglichen Rand des Säureschlots | Geschlossene Filterkartusche für den südlichen Wartungssteg |
| 5 · Quarzkristalle | Kristallbänke am Sattel und Gegenkamm | Optik für Beobachtungsposten und verbesserte Zielerfassung |
| 6 · Speichersalze | Sole aus Nebenbecken im Pumpgrund | Stationsakkus für den Inselbetrieb |
| 7 · Titanerz | Freiliegende Schichten am Gegenkamm | Brückenträger und verstärkte Verankerungen |
| 8 · Wolframerz | Tiefe Einschlüsse an der Erzterrasse und Adern am Gegenkamm | Verschleißfeste Auskleidung für den schweren Bogenwerfer |
| 9 · Graphit | Dunkle Schichten am oberen Kraterrand | Hitzeschutz für Geothermieanlagen und verbesserte Anzugkühlung |
| 10 · Resonanzkristalle | Geschützte Felstaschen auf dem Hochplateau | Frequenzstabilisierung im Sender |
| 11 · Panzerlamellen | Abgeworfene Platten der Brecher an ihren Fraßplätzen | Druckverteilung im Inneren einer optionalen Verbundpanzerung |
| 12 · Haftfasern | Leere Häute der Kletterer an feuchten Felswänden | Austauschbare Reibbeläge in den Klemmbacken der Seilwinde |

**Wie viel davon läuft gleichzeitig?** Standardleitungen, die Grundausstattung des Anzugs und die ersten Türme lassen sich allein mit Legierungen bauen. Für eine Brücke bestellt die Werkstatt Titan und Legierungen aus dem Stationslager. Sobald die Brücke steht, fällt kein laufender Titanverbrauch an. Die meisten Spezialwerkstoffe reisen als einzelne Frachtaufträge auf bestehenden Linien mit. Für den ersten Test gilt eine Obergrenze von drei eingesetzten Materialien pro Bauauftrag.

**Ersatz im Endlosspiel.** Häufig benötigte Mineralien haben langsame Grundquellen. Seltene Einschlüsse können sich vollständig erschöpfen. Nach der ersten Materialanalyse kann die Werkstatt für freigeschaltete Baupläne fehlende Spezialwerkstoffe durch industrielle Ersatzteile aus Legierungen ersetzen. Das kostet mehr Material und Fertigungszeit. Der erste Fund bleibt wertvoll, und auch nach der Räumung aller Nester lässt sich die Ausrüstung instand halten.

### Wann lohnt sich der nächste Außenposten?

**Grundvorkommen.** Erz sammelt sich als mineralische Ablagerung an aktiven Spalten, Kondensat sickert aus tieferen Schichten nach. Jede Quelle hat einen begrenzten Vorrat und eine feste Erholungsrate. Der Bohrer drosselt sich bei leerem Vorrat automatisch auf den natürlichen Nachschub. Wer mehr Maschinen an dieselbe Spalte setzt, leert sie schneller. Für dauerhaft mehr Ertrag braucht es eine zweite Quelle.

**Reiche Vorkommen.** Erzlinsen und unter Druck stehende Kondensatkammern liefern ein Vielfaches der normalen Fördermenge und erschöpfen sich dauerhaft. Sie speisen dieselben Produktionsketten. So bleiben auch im späten Endlosspiel alle Gebäude und Ausrüstungsstücke herstellbar. Das Labor archiviert einmal analysierte Proben.

**Beispiel für einen Ausbau.** Eine Spalte liefert dauerhaft 2 Erz pro Minute. Eine Tiefbohrung legt zusätzlich 120 Erz frei, die der Bohrer mit 6 Erz pro Minute abbauen kann. Für 20 Minuten steigt die Gesamtförderung auf 8 Erz pro Minute. Danach fällt sie automatisch auf 2 zurück. Die Anzeige nennt Restmenge, geschätzte Laufzeit und Ertrag nach Erschöpfung. Ist das Lager voll, pausiert der Abbau und die Linse bleibt erhalten.

### Was man baut und was die Station übernimmt

1. **Förderwege selbst verlegen.** Ein Band bringt Erz zum Eingang der Schmelze oder ins Stationslager. Ein Rohr führt von der Pumpe zur Verladestation. Anschlüsse rasten ein. Länge, Gelände und Engstellen bestimmen die Strecke. Auf der Karte sieht man fahrende Erzkisten und Gondeln. Lauflichter am Rohr zeigen die Flussrichtung.
2. **Innerhalb der Station automatisch verteilen.** Maschinen auf zusammenhängenden Stationsfundamenten teilen ein lokales Lager. Die Raffinerie entnimmt angeliefertes Kondensat und stellt Treibstoff bereit. Der Hangar tankt daraus selbstständig. Der Spieler kann eine direkte Leitung zu einem priorisierten Verbraucher legen. Es gibt keinen Zwang, jedes Gebäude einzeln zu verkabeln.
3. **Zwischen Stationen Kapazität planen.** Über Land transportieren Förderbänder Kisten und Rohre Flüssigkeiten. Die Seilbahn transportiert beides über Schluchten, Flüssigkeiten in automatisch befüllten Behältern. Der Spieler legt Endpunkte, Stützen, bevorzugte Fracht und bei Bedarf eine Ersatzroute fest. Nur physisch verbundene Standorte tauschen Güter aus. Das erste Baupaket enthält Material für ein kurzes Förderband und eine Stromleitung bis zur Erzterrasse.

**Beispiel.** Pumpe → kurzes Rohr → Talstation → Seilbahn → Lager am Sattel → automatische Raffination und Betankung. Fällt bei getrennter Stromtrasse die Seilbahnstütze aus, zeigt das Lager den verbleibenden Vorrat, etwa „Noch ein Start verfügbar“. Die Pumpe füllt ihren Puffer und stellt dann die Förderung ein. Nach der Reparatur läuft der Transport wieder an. Ein zweiter Weg über die Steinbrücke kostet mehr Material und kann diesen Ausfall abfangen.

**Grenze der Komplexität.** Die Werkstatt verarbeitet Legierungen direkt zu fertiger Munition. Für Hülsen, Geschosse und Zünder sind keine separaten Fertigungslinien nötig. Magazinwechsel und Verteilung innerhalb einer Station erfolgen automatisch.

### Wie viel Nachschub braucht eine Stellung?

| Waffenklasse | Versorgung | Was der Spieler plant |
|---|---|---|
| Ballistische Standardwaffen | Die Werkstatt im Kern fertigt aus Legierungen automatisch Standardmunition bis zum eingestellten Sollbestand. Lokale Lager füllen die Magazine nach. | Außenposten erhalten Nachschub mit der Rückfahrt einer bereits eingerichteten Frachtlinie. Ein eigenes Munitionsband zu jedem Turm entfällt. |
| Schwere Artillerie | Eine Munitionsfabrik fertigt teure Granaten in kleinen Stückzahlen. Ein eigener Anschluss am Geschütz nimmt sie per Förderband vom Magazin entgegen. | Produktionskapazität, geschützte Zufahrt und Feuerfreigabe. Der Bogenwerfer spart seine letzten beiden Granaten standardmäßig für Brecher auf. |
| Energiewaffen | Eine Impulskanone lädt ihren Kondensator aus dem Stromnetz. Bei Dauerfeuer steigt die Last. | Gleichzeitiges Feuern mehrerer Türme bei der Netzplanung berücksichtigen. Nach einer Trennung kann jeder Turm nur noch seine gespeicherte Ladung abgeben. |

**Standardmunition soll verzeihen.** Als erster Testwert fasst ein Maschinenkanonenturm 30 Feuerstöße. Eine gewöhnliche Welle beansprucht im Mittel 12. Damit übersteht ein voll bestückter Turm zwei solche Wellen ohne Nachschub und hat sechs Feuerstöße übrig. Ab halbem Magazin fordert er automatisch Munition an. Bei knappem Vorrat meldet die Station einmal die voraussichtliche Lücke für die nächste Welle. Die Werkstatt priorisiert Standardmunition vor neuen Artillerieaufträgen und respektiert die Materialreserve für Reparaturen.

**Waffenmix bei Ausfällen.** Die ballistische Maschinenkanone hat einen kleinen internen Akku für Zielerfassung und Antrieb. Bei Netzausfall kann sie ihr geladenes Magazin noch abfeuern. Nachladen erfordert wieder Strom. So lässt sich eine wichtige Zufahrt auch dann absichern, wenn die Impulskanonen ihre Ladung verbraucht haben.

### Rechenbeispiel für die zweite Nacht

Die Nacht beginnt mit **6 Treibstoff** im Hangar. Ein Einsatz einer vorhandenen Drohne kostet **6 Treibstoff** für **30 Sekunden** und umfasst die Rückkehr. Die Pumpe liefert im Minutentakt, die erste Lieferung kommt nach 60 Sekunden. Für diesen Vergleich sind genügend Kondensat und Strom vorhanden, das Notstromaggregat bleibt aus. Bei Ankunft werden zwei Einheiten Kondensat sofort zu einer Einheit Treibstoff raffiniert.

| Betriebsart | Kondensat pro Lieferung | Treibstoff nach 0 / 60 / 120 s ohne Verbrauch | Mögliche Einsätze vor Nachtende |
|---|---:|---|---:|
| Normal | 4 | 6 / 8 / 10 | 1 |
| Volllast | 8 | 6 / 10 / 14 | 2 und ein zusätzlicher Schwarm |

Die Lieferung bei Sekunde 180 zählt zum Morgen. Fällt die Seilbahn vor der zweiten Lieferung aus, fehlt selbst unter Volllast der zweite Einsatz. Ein größerer, vorab gefüllter Tank oder eine zweite Route kann diese Abhängigkeit später reduzieren. Die Zahlen sind ein Versuchsaufbau. Wichtig ist, ob der Spieler vor dem Umschalten den zweiten Einsatz und dessen Risiko erkennt.

**Gegenprobe.** Wer tagsüber Vorräte anlegt, soll davon profitieren. Wenn sich Volllast nie lohnt, zunächst Hangarkapazität, Nachschub und den Verbrauch für Notstrom gemeinsam prüfen.

### Stromnetz und automatische Notversorgung

Innerhalb einer Station verteilen Fundamente den Strom automatisch. Zwischen Stationen zieht der Spieler Leitungen über Masten und Verteiler. Eine Leitung entlang der Seilbahn spart Baumaterial. Ein Treffer auf eine gemeinsame Stütze kann dann Fracht und Strom gleichzeitig unterbrechen. Eine zweite Leitung über die Steinbrücke bietet Sicherheit und kostet Platz und Legierungen.

| Bauteil | Aufgabe im Spiel |
|---|---|
| Hilfsgenerator im Kern | Versorgt den Kern und eine kleine Werkstatt dauerhaft. Aus Material der örtlichen Erzquelle lassen sich auch bei einem Netzausfall Ersatzleitungen fertigen. |
| Kraftwerk | Erzeugt die reguläre Leistung. Ein späteres Geothermiekraftwerk nutzt aktive Spalten und macht einen entfernten Standort wertvoll. |
| Verteiler | Verbindet Abschnitte. Bei einem Leitungsbruch sucht das Netz automatisch einen intakten Weg. Nur abgetrennte Abschnitte sind auf lokale Reserven angewiesen. |
| Akku | Lädt mit überschüssiger Leistung und überbrückt Ausfälle sofort. Die Anzeige übersetzt den Ladezustand in verbleibende Zeit bei aktueller Last. |
| Notstromaggregat | Startet bei Bedarf automatisch und verbrennt lokal gelagerten Drohnentreibstoff. Eine einstellbare Mindestreserve schützt den nächsten Drohnenstart. |

**Einmal planen, automatisch reagieren.** Das Standardprofil hält zuerst Tore, Geschütze und den Hangar am Netz. Danach folgen Transport und Produktion, zuletzt die großflächige Beleuchtung. Bei einem Ausfall bleiben eigenversorgte Notlichter an. Der Spieler kann pro Station die Reihenfolge ändern, etwa an einem Pumpwerk die letzte Fracht vor der Schmelze priorisieren. Nach der Reparatur fahren abgeschaltete Verbraucher selbstständig wieder an.

**Eine Nacht am Pumpgrund.** Noch 75 Sekunden bis zum Ende der Welle. Ein Kletterer kappt die Stromleitung. Die nächste Gondel soll in 40 Sekunden abfahren. Die Talstation hat 3 kWh im Akku, ihre Verteidigung benötigt 120 kW, Pumpe und Verladung zusammen 60 kW. Das Aggregat ist noch nicht gebaut.

| Voreinstellung | Laufzeit im Inselbetrieb | Folge |
|---|---:|---|
| Produktion und Verteidigung weiterbetreiben | 60 Sekunden | Die nächste Gondel kann noch abfahren. Für die letzten 15 Sekunden fehlen die Türme. |
| Produktion sofort pausieren | 90 Sekunden | Die Geschütze bleiben bis zum Ende der Welle versorgt. Die nächste Lieferung verspätet sich. |

Beim zweiten Profil lautet die Warnung „Pumpgrund getrennt · Abwehr noch 90 s · Fracht pausiert“. Wer die Station gut vorbereitet hat, kann draußen bleiben. Wer vor Ort ist, kann mit dem Exoskelett die Leitung überbrücken.

## 6 · Verteidigungsplanung

Vor dem Aufbruch sollte eine Frage mit einem Blick beantwortet sein. **Welche Linie hält, wenn ich nicht da bin?** Die Vorschau zeigt gesichtete Gegnertypen, ihre Wege und die eigenen Feuerbereiche. Sie verrät keine garantierte Siegwahrscheinlichkeit.

| Bauteil | Aufgabe | Was beim Platzieren zählt |
|---|---|---|
| Mauer und Tor | Gegner verzögern, in überlappende Schussfelder führen, Rückweg offenhalten | Länge des Umwegs und erwarteter Angriffspunkt bei Blockade |
| Maschinenkanonenturm | Läufer mit ballistischen Feuerstößen abfangen | Lange freie Schussbahn und ein gefülltes Magazin |
| Impulskanone | Schnelle Einzelziele mit präzisen Energieschüssen treffen | Freie Sicht und genügend Netzleistung bei gleichzeitigem Feuer |
| Schwerer Bogenwerfer | Gruppen und Brecher hinter Felskanten indirekt treffen | Mindestreichweite, Beobachter und geschützte Granatenzufuhr |
| Bremsfeld | Gegner im gemeinsamen Schussfeld halten | Vor einer Biegung oder vor dem Tor besonders wirksam |
| Drohnenhangar | Eine vorbereitete Reserve über Höhenunterschiede hinweg einsetzen | Flugzeit zum Einsatzort und Treibstoffvorrat |

**Wege und Mauern.** Läufer nehmen kurze offene Wege. Versperrt eine Mauer den letzten Weg, greifen sie eine erreichbare Blockade an. Brecher bevorzugen die markierte Mauer auf dem direkten Weg. Bei langen Umwegen soll ein Durchbruch attraktiver werden. Die Bauvorschau zeichnet den jeweils erwarteten Weg und den ersten Angriffspunkt ein. Ein geschlossener Mauerring ist zulässig.

### Zerstörung und Wiederaufbau

**Alles Gebaute ist angreifbar.** Das gilt auch für Fundamente, Brücken, Baudocks, Baustellen, Kabel, Rohre und einzelne Bandsegmente. Läufer verfolgen ihr angekündigtes Ziel und räumen Hindernisse aus dem Weg. Ein frei zugängliches Förderband daneben lassen sie in Ruhe. Brecher öffnen eine Bresche und ziehen hindurch. Kletterer können gezielt eine vorher markierte Stütze angreifen. Treffer auf benachbarte Strukturen bleiben lokal begrenzt. Ein zerstörtes Fundament legt die Anlage darüber still, bis es ersetzt ist.

**Der Bauplan überlebt.** Bei null Strukturpunkten fällt das Bauteil aus. Position, Ausrichtung, Anschlüsse und Einstellungen bleiben im Bauplan gespeichert. Zerstörte Mauersegmente sind passierbar. Der Spieler kann eine ganze beschädigte Strecke mit einem Auftrag wiederherstellen, einzelne Abschnitte abwählen oder die alte Trasse aufgeben.

**Die Station räumt selbst auf.** Sobald der betroffene Abschnitt frei von Feinden ist, arbeiten Baudrohnen im Rahmen eines einstellbaren Materialbudgets. Zuerst stellen sie die für den Wiederaufbau nötige Stromversorgung her, dann geschlossene Verteidigungslinien, anschließend Fracht und Produktion. Ein erneut angegriffener Auftrag pausiert. Das verhindert, dass die Drohnen immer wieder in dieselbe Bresche fliegen und den Vorrat aufbrauchen. Fehlen Strom, Drohnen oder Material, bündelt die Station die offenen Arbeiten in einer Meldung.

**Wenn das Baudock fällt.** Eine geladene Baudrohne aus der Nachbarstation kann den ersten Verteiler und das Dock wieder aufbauen. Außerhalb ihrer Reichweite bringt der Pilot ein Baupaket zum bestehenden Bauplan. Der Verlust des Hauptkerns bleibt die Niederlagebedingung.

### Beispiel einer Angriffsnacht am Gegenkamm

1. Eine beschädigte Stütze stoppt den Munitionsnachschub vom Sattel. Beide Maschinenkanonentürme haben noch je 18 Feuerstöße. Für den angekündigten Läuferzug rechnet die Station mit je 12. Der Pilot setzt seine Expedition zum Hochplateau fort.
2. Der Bogenwerfer hält seine letzten beiden Granaten zurück, bis ein Brecher vor dem Tor auftaucht. Ein Kletterer trennt den Verteiler der vorderen Stellung. Die Impulskanone gibt ihren letzten geladenen Schuss ab. Die Maschinenkanonen halten den Zugang weiter unter Feuer.
3. Ein Mauersegment fällt. Die zweite Linie fängt die Läufer ab. Nach dem Kampf stellt eine geladene Baudrohne den Verteiler wieder her, schließt die Lücke und repariert die Seilbahnstütze. Beim nächsten Transport werden die Magazine automatisch aufgefüllt.
4. Am Morgen verlegt der Spieler eine zweite Stromleitung auf der geschützten Seite der Schlucht. Die Erfahrung aus der Nacht führt zu einem dauerhaften Ausbau.

### Warum die Tiere angreifen

An den warmen Spalten des Kraters wachsen dunkle, feuchte Beläge. Kleine Weidetiere schaben sie ab und ziehen bei Gefahr in großen Gruppen durch das Geröll. Die räuberischen Läufer orten deren Schritte mit empfindlichen Beinfortsätzen. Ein Bohrer imitiert diesen Rhythmus. Der Spieler kann eine bevorstehende Jagd erkennen, wenn plötzlich alle Weidetiere gleichzeitig aus einer Senke fliehen.

Brecher hebeln mit ihrem gepanzerten Kopf Basaltplatten an, um an die weichen Kolonien darunter zu gelangen. Dieselbe Bewegung hebt ein Mauersegment aus dem Fundament. Kletterer jagen an feuchten Wänden und packen vibrierende Gegenstände mit ihren Greifbeinen. Das erklärt den Angriff auf eine laufende Seilrolle. Eine ruhende Ersatzstütze nebenan ist für sie wenig interessant. Die Prognose zeigt, wie sich das Stilllegen einer Linie vor dem Angriff auswirkt.

Für den ersten Test reichen wenige sichtbare Wechselwirkungen. Eine fliehende Herde verrät die Richtung eines Rudels. Ein Brecher legt beim Fressen einen neuen Unterschlupf für Kleintiere frei. Auf der taktischen Karte stehen Patrouillen, Zugänge und Wanderwege im Vordergrund.

### Elite in normalen Wellen

**Schildrücken.** Alte Brecher tragen überlappende mineralische Rückenplatten. Ihr breiter Körper bietet nachfolgenden Läufern Deckung gegen direktes Feuer von vorn. Die Läufer sammeln sich hinter dem Tier und brechen seitlich aus, sobald es eine Mauer erreicht. Im Regen erkennt man den Schildrücken an der gezackten Rückenlinie und hört, wie seine Platten bei jedem Schritt aneinanderschlagen.

Die erste Elitewelle ersetzt einen Teil der gewöhnlichen Läufer durch einen Schildrücken. Eine Kanone am Gegenhang kann an den Platten vorbeifeuern. Ein Bogenwerfer trifft die Gruppe dahinter. Ist der Pilot vor Ort, kann er das Tier mit der verstärkten Winde kurz quer zur Schussrichtung drehen. Eine vorbereitete Stellung muss auch ohne ihn funktionieren. Für die Turmsteuerung zählt der Schildrücken als Brecher.

**Rufer.** Sobald die erste Seilbahn flüssige Fracht aus dem Pumpgrund befördert, lockt das tiefe Dröhnen der beladenen Gondeln eine große Klettererart an. Der Rufer hängt sich unter einen Überhang, bläht zwei helle Kehlsäcke auf und gibt einen pulsierenden Jagdruf ab. Daraufhin sprinten die Läufer in Hörweite gleichzeitig los. Eine seitlich platzierte Impulskanone oder eine Drohne kann den Ruf während des Einatmens unterbrechen. Ein Bremsfeld fängt den Ansturm ab, wenn der Ruf gelingt.

Beide Varianten können nach ihrem ersten Auftreten reguläre Wellen begleiten. Die Prognose benennt sie zusammen mit dem bedrohten Abschnitt. In den ersten Tests tritt höchstens eine Eliteart pro Front auf. Ein gemeinsamer Angriff beider Arten bleibt eine spätere Herausforderung.

### Seltene Bossbegegnung · der Schlotwanderer

Unter dem äußeren Kraterrand ruht ein riesiges Tier, das warme Quellen entlang unterirdischer Wasserläufe aufsucht. Die erste industrielle Geothermie verändert die Strömung. Auf dem Weg zur neuen Wärmequelle drückt es seine Vorderbeine tief in den Boden. Sekunden später schwappt in den Entwässerungsrinnen der Basis das Wasser über den Rand.

1. **Vorbereiten.** Vor der Inbetriebnahme warnt die Messstation vor einem ungewöhnlich großen Tier. Die Vorschau zeigt Termin, Anmarschweg und Kraftwerk als Ziel. Der Schlotwanderer übernimmt die nächste noch unverplante Angriffsnacht anstelle einer regulären Wanderung. Wer vorher bereit sein will, kann die Inbetriebnahme aufschieben.
2. **Den Anlauf brechen.** Das Tier senkt den Kopf und stemmt die Vorderbeine gegen den Boden. Die bedrohten Mauersegmente werden markiert. Gezieltes Feuer auf die seitlichen Gelenke kann den Anlauf stoppen. Gelingt das nicht, bricht ein begrenzter Abschnitt der ersten Linie.
3. **Die Atempause nutzen.** Nach dem Anlauf spreizen sich die Rückenplatten zur Kühlung. Geschütze von erhöhten Seitenpositionen haben jetzt freie Schussbahn. Die Zielpriorität „Schwachstellen“ übernimmt diese Aufgabe auch bei Abwesenheit des Piloten.
4. **Folgen.** Hält die Stellung, zieht sich das verletzte Tier in die Tiefe zurück. Erreicht es das Kraftwerk und zerstört es, versiegt der auslösende Wärmestrom und es wandert ab. Reparaturen und ein zeitweiliger Stromengpass bleiben als Konsequenz. Die Begegnung ist in beiden Fällen abgeschlossen.

Für die erste Welt ist zunächst **eine** solche Begegnung vorgesehen. Die gewöhnlichen Wellen bleiben durch Elitegegner und wechselnde Kombinationen anspruchsvoll. Wiederholte Sendepulse rufen den Schlotwanderer nicht zurück.

**Wie ein Schwarm groß wirkt.** Der erste Suchscheinwerfer erfasst Läufer auf dem Schluchtboden. Hinter ihnen füllt sich die Serpentine, während an der gegenüberliegenden Wand Kletterer zur Stütze aufsteigen. Alle drei Gruppen sind im selben Kamerabild sichtbar. Die schmale Rampe begrenzt, wie viele Läufer gleichzeitig am Tor kämpfen. Wer die Zufahrt von oben unter Feuer nimmt, kann die nachrückenden Gruppen schon vor dem Engpass ausdünnen.

**Drohnenbefehle.** Eine Staffel bekommt einen Schutzbereich, eine Auslösebedingung und eine Reserve. Beispiel für zwei mögliche Einsätze im Hangar – „Wenn Gegner die erste Mauer am Sattel passieren, starte eine Drohne. Halte einen Einsatz für meinen Befehl zurück.“ Pro Durchbruch startet höchstens eine automatische Reaktion, bis der Bereich wieder frei ist. Ein manueller Befehl aus der Ferne kann die Reserve freigeben. Ein zerstörtes Chassis kostet Legierungen, eine sichere Rückkehr nur den bereits verbuchten Treibstoff.

**Aufmerksamkeit ist knapp.** Der Treffer auf die erste Mauer bleibt ein Symbol auf der Karte. Ein automatischer Drohnenstart bei einem Durchbruch bekommt einen kurzen Ton. Erst wenn die letzte Linie oder eine ungeschützte Station bedroht ist, erscheint ein dringender Alarm. Ein Tastendruck zeigt die Front, Loslassen bringt die Kamera zur Figur zurück. Einzelspieler können in der Planungspause den Grund des Alarms prüfen und Befehle erteilen.

**Am Morgen.** Auf der Karte bleiben die Route des ersten Durchbruchs, die dort wirksamen Türme und der Grund für einen ausgebliebenen Drohnenstart abrufbar. Ein gutes Ergebnis kann auch heißen, dass kein einziger Schuss der Reserve nötig war.

## 7 · Spielfigur und Fortschritt

**Ein Mensch steuert ein schweres, modulares Exoskelett.** Als erste Größenprobe ist der aufgerichtete Anzug rund 3,5 Meter hoch. Der Pilot sitzt geschützt hinter einer gepanzerten Frontscheibe auf Brusthöhe. Seine Armbewegungen übertragen sich auf kräftige Greifer. Breite Füße, lastabhängig arbeitende Hydraulik und ein tief liegendes Kraftaggregat machen verständlich, wie die Maschine eine schwere Kanone abfängt oder einen Stationskern absetzt.

Schon im Startzustand kann der Pilot eine Gruppe Läufer niederwalzen, einen Brecher am Tor abfangen und dessen Panzerung mit dem Greifer aufreißen. Beim Feuern stemmt sich der Anzug in den Boden. Bei der Landung nach einem Sprung verdrängt er Wasser und stößt leichte Gegner zur Seite. Aus der Spielkamera müssen Stand, Bewegungsrichtung und das ausgerüstete Werkzeug erkennbar sein.

**Ein Werkzeug für drei Aufgaben.** Mit der Seilwinde zieht der Pilot eine Frachtkapsel auf eine Terrasse, sich selbst an einem geprüften Ankerpunkt die Felswand hinauf oder einen gepanzerten Gegner aus dem Schutz einer Felsrippe ins Schussfeld der Türme. Für den ersten Versuch genügen feste Anker und eine kurze Zugbewegung. Die Kletterleine bleibt anschließend als dauerhafte Aufstiegshilfe zurück.

| Ausrüstungsplatz | Start | Spätere Wahl |
|---|---|---|
| Waffenarm | Schwere Maschinenkanone mit kurzen, präzisen Feuerstößen | Panzerbrecher gegen große Tiere oder Streukanone für enge Zugänge |
| Greifarm | Hydraulischer Greifer mit Seilwinde | Verstärkte Winde für große Gegner oder ausklappbarer Schutzschild |
| Beine | Kraftsprung und gedämpfte Landung | Größere Sprungweite oder Bodenanker, die Rückstoß und Wegschieben abfangen |
| Rücken | Kühlpaket für längeres Dauerfeuer | Zusatzkühlung für den Kampf oder Strombrücke für den Betrieb eines abgetrennten Verteilers |

Scanner, Stationsbau und einfache Kletterfunktion bleiben bei jeder Ausrüstung verfügbar. Module lassen sich in der Werkstatt vor der Expedition wechseln. Ballistische Waffen am Exoskelett beziehen ihre Munition automatisch beim Besuch einer versorgten Station. Der Bordvorrat soll eine längere Expedition abdecken. Energiewaffen beziehen Strom aus dem eigenen Kraftaggregat. Der Pilot kann jederzeit gehen, klettern und sich mit dem Greifer wehren.

**Was die Kraft begrenzt.** Dauerfeuer, Kraftsprünge und die Strombrücke erzeugen Abwärme. Bei hoher Temperatur sinkt zuerst die Feuerrate. Eine gut sichtbare Warnung lässt Zeit, den Einsatz der schweren Systeme zu dosieren. Die Strombrücke versorgt einen angeschlossenen Verteiler nur, solange der Anzug am Kabel bleibt. Der Pilot kann also die Türme am Laufen halten oder das Kabel lösen und selbst in den Durchbruch springen.

**Balanceziel.** Ein einzelner Brecher darf sich wie eine Gelegenheit anfühlen, die Kraft des Anzugs auszuspielen. Zwei gleichzeitige Angriffe an weit auseinanderliegenden Stellungen machen die Planung entscheidend. Ein gut ausgebauter Verteidigungsring hält auch ohne den Piloten. Persönliches Eingreifen spart Material, rettet eine exponierte Anlage oder ermöglicht einen riskanteren Ausbau.

**Charakterlevel** belohnen erstmals vermessene Vorkommen, geborgene Daten und erfolgreich angeschlossene Außenposten. Der erste Levelaufstieg bietet beispielsweise mehr Reichweite beim Scannen oder eine zweite Ladung für den Kraftsprung. Für die Erfahrung aus verteidigten Wellen ist es egal, ob die Figur selbst geschossen hat. So lohnt sich ein Ausflug auch während eines Angriffs.

### Klassischer Forschungsbaum

Im Labor sind alle Technologien mit Verbindungslinien und Voraussetzungen sichtbar. Wer auf ein fernes Ziel wie den Bogenwerfer klickt, sieht den vollständigen Weg dorthin. Fehlende Funde lassen sich als Expeditionsziel markieren. Bereits untersuchte Arten bleiben im Archiv. Die Wahl des nächsten Projekts legt die Reihenfolge fest. Alle Zweige lassen sich im selben Spielstand abschließen.

| Stufe | Voraussetzung | Festung | Versorgung und Erkundung |
|---|---|---|---|
| I · Landung | Start | Mauer, Tor, Maschinenkanonenturm und Impulskanone | Basislabor, Baudock mit Baudrohne, Kernwerkstatt, Hilfsgenerator, Kraftwerk, Verteiler, Leitungen, Erzbohrer, Schmelze, Stationskern und Förderband |
| II · Erschließung | Erzprobe von der Terrasse analysiert und erste Erzlieferung vom Außenposten | Bremsfeld und Drohnenhangar | Akku, Notstromaggregat, Anzugfilter, Strombrücke, Pumpe, Raffinerie, Förderseilbahn und Tiefbohrung |
| III · Kraterrand | Messdaten vom Gegenkamm und erste Treibstofflieferung aus eigener Produktion | Schwerer Bogenwerfer mit Munitionsfabrik und Magazin, erhöhter Geschützsockel | Geothermie, Brückenbau und optionaler Sender |

Einmal erreichte Stufen bleiben bei Versorgungsunterbrechungen erhalten. Die Stufen öffnen Forschungsprojekte. Pfeile zeigen die Reihenfolge. In Klammern stehen zusätzliche Voraussetzungen wie Funde oder Projekte anderer Zweige. Die abgebildeten Pfade sind der erste Entwurf für vier Zweige.

```text
Basislabor I
├─ Verteidigung
│  ├─ Bewegungsanalyse II (Läuferscan) → Bremsfeld II
│  ├─ Feuerleitung II (Quarzprobe)
│  │  ├─ Erhöhter Geschützsockel III
│  │  └─ Bogenwerfer III (Wolframprobe, Brecheranalyse)
│  └─ Drohnenhangar II (Raffinerie) → koordinierte Einsätze mehrerer Staffeln III
├─ Industrie und Logistik
│  ├─ Pumpe II → Raffinerie II → Notstromaggregat II
│  ├─ Förderseilbahn II → Brückenbau III (Titanprobe) → Sender III (Resonanzkristall)
│  └─ Tiefbohrung II → Geothermie III (Graphitprobe)
├─ Energie und Sensorik
│  ├─ Hochleistungsleitung II (Kupferprobe) → Stationsakku II (Speichersalz)
│  └─ Beobachtungsposten II (Quarzprobe) → Ortung von Rufern III (Rufaufnahme)
└─ Exoskelett
   ├─ Anzugfilter II (Filtermineral)
   ├─ Strombrücke II (Hochleistungsleitung)
   ├─ Brecheranalyse II (Panzerlamelle) → Verbundpanzerung III
   └─ Klettereranalyse II (Haftfasern) → verstärkte Winde III
```

**Vom Fund zum Einsatz.** Der Pilot scannt die Abdrücke eines Brechers und birgt eine abgeworfene Panzerlamelle. Die Untersuchung im Labor zeigt, wie die überlappenden Schichten einen Aufprall verteilen. In Stufe III kann der Spieler dieses Prinzip in zwei Zweigen nutzen. Die Werkstatt baut eine stoßdämpfende Innenschicht für den Anzug. Die Feuerleitung des Bogenwerfers nutzt die Messdaten, um Brecher während ihres Anlaufs zu erfassen. Der zweite Zweig braucht dafür keine weitere Lamelle.

**Das Labor arbeitet während der Expedition.** Ein Projekt benötigt die vorherigen Technologien, die angegebenen Archivfunde und Strom. Es läuft im Hintergrund, während der Spieler baut oder erkundet. Ein Stromausfall pausiert den Fortschritt. Der nächste Auftrag beginnt automatisch, sobald die Voraussetzungen erfüllt sind. Für ein bereits untersuchtes Tier sind keine weiteren Abschüsse nötig. Die Werkstatt zeigt separat, welches Material für den tatsächlichen Bau fehlt.

**Keine Sackgassen.** Das erste Labor ist Teil des Kerns. Die Erzprobe liegt am Startweg. Alle Materialien für den südlichen Zugang sind vor dem Säureschlot erreichbar. Titan liegt auf der zugänglichen Seite der Felsspalte, der Resonanzkristall dahinter. Scans, Fraßspuren und Häutungsreste lassen sich auch nach einer Nesträumung finden. Der Schlotwanderer liefert keine Pflichttechnologie.

An der Erzterrasse liegen bereits vor dem ersten Angriff Spuren von Läufern und abgeworfene Brecherplatten. Ein Scan der Spuren zählt für die Bewegungsanalyse. Die frühe Abkürzung durch das Brutgebiet bleibt erhalten. Wer den Gegenkamm vor Stufe II erreicht, behält die Messdaten, bis die Treibstofflinie steht.

## 8 · Kamera, Steuerung und Atmosphäre

- **Erkunden.** WASD bewegt die Figur relativ zum Bildschirm. Die Maus zielt auf die sichtbare Oberfläche, ein Höhenindikator markiert das gewählte Ziel. Der Kraftsprung hilft beim Ausweichen und beim Überqueren kleiner Lücken. Eine Landemarkierung warnt vor unerreichbaren Absätzen.
- **Bauen.** Eine geneigte Perspektivkamera mit schmalem Blickwinkel vermittelt den isometrischen Eindruck. Vier feste Drehwinkel und Zoom helfen hinter Klippen. Die gewählte Terrasse rastet ein. Höhere Felsen zwischen Kamera und Baufläche werden lokal ausgeblendet. Ein Tastendruck wechselt die Ebene unter dem Cursor.
- **Beobachten.** Im herausgezoomten Überblick bleiben Gegnerform, Schussrichtungen, Frachtfluss und Durchbrüche ablesbar. Dezente Symbole zeigen die Höhenlage. Die Kamera springt bei Alarmen nur auf Wunsch.

### Bild und Ton · Industrie im Dauerregen

*Alien* ist die Stimmungsreferenz für die Enge, die abgenutzte Technik und die Beklemmung. Im offenen Krater entsteht dieses Gefühl durch steile Wände und tiefe Schatten. Die eigenen Maschinen sind aus der Ferne der einzige vertraute Anblick.

**Gestaltungsregel für biologische Werkstoffe.** Die Verbundpanzerung trägt außen verschraubte Metallplatten, eine Seriennummer und eine Lackmarkierung. Erst im Werkstattquerschnitt sieht man die verarbeiteten Lamellen zwischen zwei Trägerplatten. Ebenso sitzen die Haftfasern als gepresster Belag in einer mechanischen Klemme. Form, Bewegung und Klang bleiben industriell. Biologische Komponenten brauchen einen erkennbaren technischen Zweck.

| Element | Gestaltungsregel |
|---|---|
| Tageslicht | Tief hängende Wolken, kaltes Streiflicht auf nassem Basalt, heller Dampf aus Spalten. Die verschiedenen Terrassen bleiben klar voneinander getrennt. |
| Basis bei Nacht | Schmutzig weiße Flutlichter an den Mauern, warmes Licht aus Wartungsluken, rote Positionslichter an Seilbahnstützen. Kabel, Schweißnähte und ablaufendes Wasser zeigen die Größe der Maschinen. |
| Fauna | Fremdartige, asymmetrische Silhouetten. Feuchte Rückenplatten fangen kurz das Licht. Biolumineszenz bleibt selten und kündigt Aktivität an. |
| Regen und Nebel | Nieselregen geht in Starkregen über. Wind treibt Wasser durch Suchscheinwerfer. Nebel sammelt sich am Schluchtboden. Nasse Oberflächen reflektieren Mündungsfeuer kurz und lokal. |
| Ton | Regentropfen auf Blech, tiefe Pumpenschläge, Seilrollen im Wind. Fällt die Förderlinie aus, ist zuerst die plötzliche Stille zu hören. Ein eigener Warnklang bleibt auch bei starkem Regen erkennbar. |

**Licht als sichtbarer Fortschritt.** Bei der ersten Expedition sieht man unten nur den Lichtkegel des eigenen Anzugs. Nach dem Anschluss des Pumpwerks zeichnen Wartungslampen den ganzen Weg bis zum Sattel nach. Eine ausgefallene Strecke wird dunkel, die Notbeleuchtung an der beschädigten Stütze blinkt. So erkennt man selbst aus der Ferne, was die eigene Arbeit verändert hat.

**Horror am Pumpgrund.** Beim ersten Kontrollgang streift der Suchscheinwerfer eine Reihe leerer Häute an der Felswand. Die Pumpe schlägt dreimal. Aus der Schlucht kommen drei leisere Schläge zurück. Der Pilot schaltet die Pumpe ab. Die Schläge gehen weiter, jetzt direkt unter dem Steg. Im Licht zieht sich eine der vermeintlich leeren Häute langsam zusammen. Wer stehen bleibt und scannt, erkennt den Kletterweg frühzeitig und kann ihn auf der Karte markieren. Die Szene verrät eine echte Gefahr, die der Spieler später wiedererkennen kann.

**Spielbarkeit bei Dunkelheit.** Ein Brecher muss auch zwischen zwei Lichtkegeln erkennbar bleiben. Helle Bodenkanten, schwaches Gegenlicht und eine zuschaltbare taktische Ansicht sichern die Orientierung. Bauvorschau und Zielerfassung bleiben wetterunabhängig. Kamerawackeln und Lichtblitze sind regelbar. Als spätere Wetterregel wäre vorhergesagter Seitenwind mit verringerter Frachtleistung denkbar, sofern er Expeditionen selten unterbricht.

<a id="rampe"></a>

## 9 · Was zuerst spielbar werden soll

### Erster Versuch · die unbeaufsichtigte Rampe

Eine kleine Karte aus einfachen 3D-Formen genügt. Oben auf dem Sattel stehen Kern und Mauer. Unten laufen Gegner hinter einer Felsrippe entlang und biegen anschließend zur Rampe ab. Die Figur kann über einen Seitenpfad zu einem Messpunkt auf der gegenüberliegenden Klippe laufen. Von dort sieht man die eigene Verteidigung.

**Spielregeln für einen Durchlauf**

1. Vor dem Start zwei identische Kanonen auf vier möglichen Plätzen verteilen. Zwei liegen erhöht, eine Position liegt im Tal und eine am Tor. Die Vorschau zeigt je Platz die tatsächlich erreichbaren Wegabschnitte.
2. Eine festgelegte Gruppe Läufer über dieselbe Route schicken. Die Figur kann zielen und schießen. Der Messpunkt wird bei Angriffsbeginn aktiv. Die Figur muss dort drei Sekunden lang scannen. Das Zeitfenster läuft ab Angriffsbeginn für 60 Sekunden, auch wenn die Türme alle Angreifer früher erledigen. Der Durchlauf gelingt, sobald alle Angreifer abgewehrt sind, der Kern noch steht und die Probe geborgen ist. Das Zeitlimit gilt nur für die Probe.
3. Nach dem Durchlauf die erste Lücke in der Verteidigung zeigen. Mit einem Tastendruck dieselbe Welle erneut starten, diesmal mit veränderter Aufstellung.

**Erfolgskriterien.** Mindestens eine Aufstellung schützt den Kern selbstständig. Bei einer schwächeren Aufstellung kann der Pilot die Probe sichern und rechtzeitig zurückkehren, um den Kern zu retten. Bei identischem Budget muss das Versetzen einer Kanone einen erkennbaren Unterschied machen. Wenn alle Türme oben immer gewinnen, zuerst Felskanten und Sichtlinien anpassen. Wenn die Figur jede Welle alleine besiegt, die Gegner räumlich verteilen.

### Ausbau in spielbaren Schritten

| Schritt | Neu spielbar | Frage für den nächsten Test |
|---|---|---|
| 1 · Rampe | Einfache Karte, schweres Exoskelett mit Maschinenkanone und Kraftsprung, zwei Türme, feste Welle, Messpunkt | Fühlt sich die Figur mächtig an und kann ich trotzdem der Verteidigung vertrauen? |
| 2 · Befestigung | Rastermauern, eine sichtbare Baudrohne, zwei Wege, Brecher, Zerstörung und Wiederaufbau | Erkenne ich, wann die Mauer wirklich sperrt und wie ich die Bresche wieder schließe? |
| 3 · Außenposten | Vermessen, Baupaket, Erzband, Schmelze, frei gezogene Stromleitung, Standardmunition, Speichern und Laden | Bleibt der Posten nach Erschöpfung der Erzlinse einsatzfähig und lädt er selbstständig nach? |
| 4 · Versorgung | Pumpe, Rohr, eine Seilbahn mit verwundbarer Stütze, Raffinerie, Drohnenreserve, Akku und Prioritäten | Kann ich vor dem Leitungsbruch vorhersagen, welche Türme weiterfeuern und welche Lieferung ausfällt? |
| 5 · Zusammenhängende Demo | Drei Nächte, ein Großprojekt, eine neue Technologiestufe, ein Ausrüstungswechsel, Regen und Nachtbeleuchtung | Macht es Spaß, nach der ersten Nacht die Verteidigung umzubauen und danach weiter weg zu gehen? |

Die Demo verdichtet die ersten Stunden des Endlosspiels zu einem etwa 30-minütigen Test. Leicht erreichbare Vorkommen und vorbereitete Baupakete verkürzen die Aufbauphase. Die Demo beginnt auf „Expedition“. Der erste Bohrer läuft beim Start des Kalenders an, sodass die Läufer für Nacht zwei rechtzeitig angekündigt werden können. Nacht eins bleibt im Normalbetrieb ruhig und ermöglicht den ersten Posten. Nacht zwei prüft die Hauptfront und die Folgen einer möglichen Volllastentscheidung. Für Nacht drei kann der Spieler eine Tiefbohrung starten. Danach läuft der Kalender weiter. Für den Langzeittest dieselbe Basis über mindestens 20 Nächte behalten und prüfen, wann Spieler freiwillig expandieren, welche Engpässe sie lösen und wie oft sie zurückkehren müssen. Der Sender, große Klettererrudel, Höhlen und frei gebaute Brücken kommen später.

**Spieltests für Forschung und Umfang.** Im kurzen Durchlauf sind nur die ersten Projekte der Stufe II enthalten. Für die spätere Vollversion gelten folgende Prüffälle.

| Versuch | Erwartetes Ergebnis |
|---|---|
| Den Südweg wählen und jeden freiwilligen Kampf vermeiden | Der Pilot kann Filter, Brückenbau und Sender mit Funden aus der Welt erreichen. |
| Zuerst die Steinbrücke räumen und früh am Gegenkamm scannen | Messdaten und Häutungsreste bleiben verfügbar. Das Labor erkennt den Fund, sobald die übrigen Voraussetzungen erfüllt sind. |
| Während eines Laborprojekts den Strom trennen, speichern und laden | Nach Rückkehr der Versorgung läuft das Projekt mit dem bisherigen Fortschritt weiter. Die Probe bleibt archiviert. |
| Dieselbe Basis auf allen drei Schwierigkeitsgraden testen | Die Zahl gleichzeitig bedrohter Abschnitte unterscheidet sich. Forschung, Grundversorgung und Warnzeiten bleiben vergleichbar. |
| Im Modus „Expedition“ bis zum betriebsbereiten Sender spielen | Aktive Zeit, Anzahl der Angriffsnächte und reine Wartezeit getrennt erfassen. Den Zielkorridor von 30–40 Stunden erst nach mehreren vollständigen Durchläufen beurteilen. |

**Tests für die Fauna.** Für die erste Demo genügt das Nest an der Steinbrücke als optionale Expedition nach den drei Testnächten. Nach der Demo folgen der Schildrücken, später der Rufer und zuletzt die Bossbegegnung.

| Versuch | Erwartetes Ergebnis |
|---|---|
| Dieselbe Wanderung mit aktivem und geräumtem Nest spielen | Der örtliche Trupp entfällt. Die übrigen Gruppen behalten Stärke und Herkunft. Die Baufläche bleibt nach dem Laden frei. |
| Alle erreichbaren Nester räumen, den Strom abschalten und die nächste Wanderung abwarten | Die Basis bleibt innen frei. Fernwanderer kommen ausschließlich über die angekündigten Zugänge und müssen an der Verteidigung vorbei. |
| Mehrere Meilensteine am selben Tag erreichen | Die erste Begegnung mit jeder Art hat mindestens einen Tag Vorlauf. Keine angekündigte Ruhephase fällt aus. |
| Dieselbe Elitewelle zweimal ohne den Piloten spielen | Ein zweiter Schusswinkel gegen den Schildrücken oder eine veränderte Zielpriorität gegen den Rufer wirkt sich erkennbar aus. |
| Vor und nach der Bossnacht laden, das Kraftwerk neu bauen und Sendepulse wiederholen | Die Begegnung bleibt vor ihrem Termin angekündigt und nach ihrem Abschluss erledigt. |

**Test für den Wiederaufbau.** Dieselbe Welle einmal mit intakter Versorgung und einmal mit zerstörter Stütze durchspielen. Eine gewöhnliche Nacht mit vollem Lager soll ohne manuelle Nachschubbefehle gelingen. Bei einem isolierten Schaden und ausreichender Reserve muss die Station die alte Verbindung ohne erneutes Platzieren herstellen. Bei wiederholten Angriffen darf die Reparatur das eingestellte Budget nie überschreiten. Schwere Artillerie wird separat nach der ersten Demo getestet.

**Beim Zuschauen protokollieren.** Wie häufig bricht jemand eine Expedition ab? Welcher Alarm war dafür verantwortlich? Was hat der Spieler nach einer Niederlage umgebaut? Erkennt er eine unterbrochene Lieferkette vor dem nächsten Drohnenstart? Der stärkste Hinweis auf einen gelungenen Test ist, wenn jemand nach der Verbesserung seiner Mauern freiwillig tiefer in die Schlucht geht.

## 10 · Umfang und Prioritäten

| Ziel | Was dafür spielbar sein muss | Was warten kann |
|---|---|---|
| Erste Rampe | Eine Welle, eine Route, vier Bauplätze, zwei gleiche Türme, ein Pilot und ein Messpunkt | Freies Bauen, Produktion, persistente Welt und aufwendige Grafik |
| Drei-Nächte-Demo | Eine kleine zusammenhängende Region mit einer durchgehenden Kette vom Erzposten bis zur Drohnenreserve, erste Forschung und eine regnerische Nacht | Übrige Rohstoffe, kompletter Forschungsbaum, weitere Schwierigkeitsgrade und Boss |
| Erste vollständige Einzelspielerfassung | Ein Biom, dauerhafte Welt, drei Schwierigkeitsgrade, Gebietseroberung, Forschung bis zum Hochplateau und anschließendes Endlosspiel | Weitere Karten, Kampagne, Wettereinfluss auf die Wirtschaft und Koop |

Die Größe der Welt und der Wellen folgt aus den Spieltests. Der [technische Entwurf](TDD.md) beschreibt die Messungen und die [Roadmap](ROADMAP.md) ordnet die Arbeit in einzeln prüfbare Schritte. Die erste Rampe bleibt als Vergleichskarte erhalten, während die Welt wächst.

## 11 · Offene Designentscheidungen für die nächste Runde

| Frage | Erster Versuch | Worauf achten? |
|---|---|---|
| Wie lange darf eine Expedition dauern? | Ein nahes Ziel vor Einbruch der Nacht, ein fernes Ziel erfordert eine Übernachtung außerhalb. | Werden ferne Orte aufgeschoben, obwohl die Basis stark ist? |
| Wie teuer darf der Verlust einer Strecke sein? | Station bleibt als Wrack erhalten. Der Gegner unterbricht Lieferungen und die schnelle Rückkehr. | Führt das zu interessanten Umleitungen oder ständigem Reparaturzwang? |
| Wie frei soll der Spieler Gegner umlenken können? | Kurze Umwege funktionieren. Bei vollständiger Blockade greifen Gegner die Mauer an. | Entstehen unterschiedliche Festungen oder immer dieselben langen Labyrinthe? |
| Was motiviert nach der letzten Freischaltung? | Neue Versorgungswege, freiwillige Sendepulse und wechselnde Angriffsrichtungen | Bauen Spieler ihre Festung auch nach 20 Nächten aus eigenem Antrieb um? |
| Wie groß und beweglich soll das Exoskelett sein? | Rund 3,5 Meter Höhe, kraftvolle Schritte, kurze Sprünge, Winde an festen Ankern | Wirkt der Anzug schwer und reagiert er trotzdem direkt? Passen Torbreite, Anker und Gondel zur Größe? |
| Was macht eine Eroberung wertvoll? | Ein Nest räumen, den Brückenkopf bebauen und die kürzere Versorgungsroute nutzen. | Fühlt sich die Region auch dann erobert an, wenn eine angekündigte Wanderung die Brücke überquert? |
| Wie viel Notstromplanung macht Spaß? | Pro Station ein voreingestelltes Profil, optional anpassbare Prioritäten und Treibstoffreserve | Können Spieler beim ersten Leitungsausfall ohne Menüarbeit draußen bleiben? |
