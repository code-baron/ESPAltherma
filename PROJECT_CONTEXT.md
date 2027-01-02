# ESPAltherma · Projektübergabe für den Waveshare-HAT

Stand 29.12.2026 · Fork code-baron/ESPAltherma · Basis feature/waveshare-s3-w5500 (5bbe21e).

## Hier weiterarbeiten

Für Arbeiten am [Relaismodul an J3](hardware/RELAIS.md) zuerst die beiden Planstände abgleichen. J3 ist für zwei Signale reserviert. Modulmaße und Treiber sind noch offen. Die Relais bleiben deaktiviert.

1. [Bauplan](hardware/HAT/ESPAltherma-HAT.pdf) auf Seite 5 in Originalgröße ausdrucken und 50-mm-Strecke prüfen. Vor dem Zuschnitt Modulbreite, Reihenabstand, JST-Serie, seitlichen Überstand und Zugang zu GPIO38, PoE und Antennenkabel am echten Aufbau prüfen.
2. [KiCad-Layout](hardware/HAT/ESPAltherma-HAT.kicad_pcb) anpassen. [Montagehinweise](hardware/HAT/README.md) und [Drahtliste](hardware/HAT/Drahtliste.csv) gehören dazu. Eigenständiges Layout ohne Schaltplandatei. Ein Schaltplan und das spätere Gehäuse sind noch offen.
3. Galvanisch getrennte UART und Versorgungserkennung zunächst auf dem Tisch prüfen. Danach X10A auslesen und Messwerte nach einer echten Abschaltung verifizieren. Erst dann EVU-Funktionen im Betrieb erproben.

## Anlage und bisheriger Test

Daikin Altherma EKHBX016AB6WN mit 6-kW-Zusatzheizung und ERHQ014AAW18. Witterungsgeführte Heizkurve ohne Heizungspuffer, separate Raumregelung über drei Möhlenhoff EZR Home BSF 20202 in Home Assistant. Kühlung selten, Warmwasserbereitung länger außer Betrieb. Smart Grid entfällt. Keine Änderung der Heizkurve oder Steuerung durch das Modul vorgesehen.

ESPAltherma 2.0.0-dev auf Waveshare ESP32-S3-POE-ETH ohne Kamera. PlatformIO-Profil web-waveshare-s3, Gerätekennung waveshare-s3-w5500. Ethernet mit W5500 wurde getestet, WLAN und MQTT-Discovery in Home Assistant funktionierten ebenfalls. Im vorläufigen UART-Aufbau lieferte X10A plausible Temperaturen. Die Kombination mit dem neuen HAT ist noch ungetestet.

Automatische Erkennung PROTOCOL_S_ROTEX bei Schlüssel S|50:0|56:1. Register 0x50 ohne Antwort, 0x53 bis 0x56 lesbar. Profil vorerst beibehalten. Die Zuordnung von 0x56 bleibt offen (422A, Anzeige 42,2578). Warmwassersollwert 50 °C, externer HA-Fühler einmal 6,6 °C. Keine gesicherte Korrelation. Zeitgleiche Verläufe erfassen, bevor ein Sensor benannt wird.

## Verbindlicher Entwurfsstand A für die Passprobe

- PoE-Seite, 20 × 16 Einzelaugen im 2,54-mm-Raster. H1/H2 an Boardpins 14–20 und 27–21. ESP-GND über 18 und 23. GPIO39 freihalten. Externe 2,4-GHz-Folienantenne an IPEX Gen 1 vorgesehen. Vor Umschaltung und Gehäusebau Stecker, Koaxführung und Empfang prüfen.
- J1 unten mit VBUS und 3V3. J2 unten mit RX16, TX17 und optional GPIO21. J3 oben mit ESP-GND, GPIO1, GPIO2 und VBUS. J4 oben mit WP-5V, WP-TX, WP-RX, frei, WP-GND. Positionen 1–5 wie X10A. WP-5V nur auf der WP-Seite verwenden. Keine Verbindung zu VBUS oder ESP-GND.
- ADuM1201 für UART, CNY17-3 für Versorgung. GPIO38 bevorzugt, alternativ ausschließlich GPIO21 über J2.3. LOW bedeutet X10A versorgt. HIGH kann auch einen Kabelausfall anzeigen. Relais bleiben abgesteckt und in der Firmware auf -1. Vor Nutzung VBUS unter PoE, Treiber und Logikpegel prüfen.
- Ältere GPIO- und Montagestudien in doc/evu-prototype.md sind historisch. Bei Abweichungen gilt das Layout A.

## EVU und Home Assistant

Die Wärmepumpe wird zweimal täglich etwa eine Stunde komplett abgeschaltet. Der ESP bleibt durch PoE versorgt. [Prototyp](include/evu.h) und [Tests](scripts/tests/evu_test.cpp) laufen getrennt von der Firmware. [Technische Notizen](doc/evu-prototype.md) enthalten die Kriterien für die zwei Lernfenster.

Geplant sind getrennte Zustände für gemessene Versorgung, Datenfrische und Prognose. Restzeit bis zur Sperre und bis zur erwarteten Freigabe in Minuten anzeigen. Vorwarnungen zunächst 10 bzw. 5 Minuten, später konfigurierbar. Bei fehlender Grundlage unbekannt melden. Entprellung, Uhrzeit und Sommerzeit, Speicherung, MQTT-Discovery, Weboberfläche und Tests nach Neustarts stehen aus. Keine Schalthandlung aus einer Prognose ableiten. Für einen späteren Upstream-Beitrag Hardware, optionale EVU-Funktion und allgemeine Ethernet-Unterstützung getrennt prüfen.
