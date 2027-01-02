# Relaismodul am Waveshare-HAT

**Stand 02.01.2027 · ESPAltherma 2 · Waveshare ESP32-S3-POE-ETH ohne Kamera**

J3 ist für zwei Steuereingänge einer externen Relaisplatine reserviert. Der HAT enthält keinen Relaistreiber. Im vorliegenden Aufbau bleibt J3 frei, die Firmware bleibt im Lesebetrieb. Hersteller, Bestellnummer und Abmessungen der Relaisplatine sind bislang nicht belegt.

## Anschluss am HAT

Die Tabelle beschreibt **J3 am HAT**. Am späteren Modul können die Kontakte anders angeordnet sein. Pin 1 ist das quadratische Pad. Die Lochnamen gelten in der Draufsicht mit RJ45 oben.

| J3 | Netz | Anbindung am ESP | Plan im Git-Stand `a81cd4e` | Lokaler Montageplan |
| --- | --- | --- | --- | --- |
| 1 | GND | ESP-GND über H1.5 | D11 | E12 |
| 2 | IN1 | GPIO1 über H2.3, Boardpin 25 | D12 | F12 |
| 3 | IN2 | GPIO2 über H2.2, Boardpin 26 | D13 | G12 |
| 4 | VBUS | Boardpin 40 | D14 über J1.1 | H12 über J1.4 |

**Für CAD und Kabelbaum den Planstand angeben.** Im [veröffentlichten Layout](HAT/ESPAltherma-HAT.kicad_pcb) liegt J3 längs einer Spalte. Im späteren lokalen Montageplan liegt J3 quer in Reihe 12, Öffnung zu Reihe 16. Pin 1 liegt dort von oben links und in der gespiegelten Lötansicht rechts. Die lokale Variante ist hier als Vergleich erfasst. Die [Drahtliste](HAT/Drahtliste.csv) und der [PDF-Plan](HAT/ESPAltherma-HAT.pdf) im genannten Git-Stand zeigen die frühere Variante. Die vier J3-Netze stimmen überein. J1 ist unterschiedlich belegt.

## Vorgaben für die weitere Arbeit

- **Gehäuse** · Für eine spätere Erweiterung einen herausnehmbaren Träger oberhalb des ESP vorsehen. J3 und J4 müssen mit gesteckten Kabeln zugänglich bleiben. Ohne bestätigtes Modul keine Bohrungen, Abstandshalter oder Klemmenausschnitte festlegen.
- **Elektrik** · J3 gehört zur ESP-Seite. J4 gehört zur isolierten X10A-Seite. ESP-GND und WP-GND getrennt halten. VBUS ist keine Zusage über die verfügbare Leistung unter PoE. Vor Anschluss die Versorgung unter Last, die Eingangsbeschaltung einschließlich möglicher Pull-ups und die Verträglichkeit mit 3,3-V-GPIOs prüfen. Keine Spule direkt an einem GPIO betreiben.
- **Firmware** · Die Reservierung von GPIO1 und GPIO2 legt weder die Schaltfunktion noch den aktiven Pegel fest. Frühere Vorschläge mit GPIO15 und GPIO18 gelten nicht für J3. Die [Vorgabewerte](../include/config.h) für `thermPin`, `coolPin`, `safetyPin`, `sg1Pin` und `sg2Pin` bleiben jeweils `-1`. Keine Schalthandlung aus dem EVU-Signal oder einer Prognose ableiten.

## Fehlende Moduldaten

Für eine eindeutige Zuordnung Hersteller, Artikelnummer und Platinenrevision oder ein beschriftetes Foto von Vorder- und Rückseite ergänzen. Ein Aufdruck auf dem Relaisgehäuse allein beschreibt die Treiberschaltung und das Lochbild der Platine nicht.

| Für den nächsten Entwurf | Am ausgewählten Modul zu erfassen |
| --- | --- |
| Bauraum | Platinenlänge, Breite, Dicke, Höhe über und unter der Platine mit Steckern und Schraubklemmen |
| Befestigung | Bohrungsdurchmesser und Mittelpunkte in mm von derselben markierten Platinenecke aus, Ansicht und Achsen angeben |
| Verkabelung | Position und Reihenfolge der Anschlüsse, Kabeleinführung, Platz zum Lösen der Klemmen und Biegeradius |
| Treiber | Versorgung, Strom im Ruhezustand und mit beiden Kanälen aktiv, Eingangspegel und Eingangsstrom, Verhalten bei Reset und Spannungsausfall |
| Funktion | Kanalzuordnung und Ruhezustand der Kontakte separat bestätigen |

## Quellen

- [Projektübergabe](../PROJECT_CONTEXT.md), [Montagehinweise](HAT/README.md) und [Entwurfsstand der J3-Signale](../doc/evu-prototype.md#current-hat-wiring-supersedes-earlier-connector-drafts).
- Lokaler Montageplan vom 29.12.2026, abgeglichen anhand der vier J3-Pads und der zugehörigen Einträge in der lokalen Drahtliste. Die Positionsangaben beziehen sich auf den HAT.
- [Waveshare, Varianten des ESP32-S3-ETH](https://docs.waveshare.com/ESP32-S3-ETH) und [Espressif, ESP32-S3-Datenblatt, Tabelle 5-4](https://documentation.espressif.com/esp32-s3_datasheet_en.pdf). Diese Quellen betreffen die Steuerseite.
