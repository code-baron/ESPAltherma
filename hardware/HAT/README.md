# ESPAltherma · Lochraster-HAT A

ESPAltherma-HAT.kicad_pcb im Leiterplatteneditor öffnen. Raster 2,54 mm (100 mil), zum Verschieben mit Leiterbahnen D verwenden. Die Platine ist ein eigenständiger Verdrahtungsplan mit eingebetteten, vereinfachten Footprints. Kein verknüpfter Schaltplan, keine Fertigungsdaten. Freie Löcher auf User.Drawings sind nur grafische Hilfen. F.Cu und B.Cu stehen für isolierte Drähte auf Ober- bzw. Unterseite. Bei der Lötansicht die Boardansicht horizontal spiegeln. Den PDF-Plan nach Änderungen nicht ungeprüft weiterverwenden.

Die RJ45-Kante liegt oben. H1.1 ist Boardpin 14, H2.1 Boardpin 27. J1, J2 und beide Buchsenleisten sitzen unten. F1 ist der Lochname für H1.1. Die EVU-Alternative mit GPIO21 ersetzt die Brücke F1–I4 durch D6–I4. Niemals beide Varianten zugleich bestücken. U1A/B sind getrennte Leisten für ein einziges Modul. Die Umrisse geben nur den ungefähren Platzbedarf an. U2 Pin 1 liegt auf R5, die Kerbe zeigt zu Reihe 6.

Getrennte Kleinspannungsversorgungen. Keine elektrische Verbindung der beiden Massen. Front und Rückseite der Lochrasterplatine müssen an jedem benutzten Loch sicher verbunden sein. Isolierte Drähte nur an Endpunkten abisolieren. Bei einseitiger Platine alle Leitungen mit den Lötaugen verbinden, ggf. über freie Löcher durchführen. Kein Anschluss an Netzspannung. J3 bleibt extern frei. Seine Pins sind elektrisch direkt mit ESP und VBUS verbunden. Kein Treiber integriert. Kein 5-V-Relaismodul ohne Pegelprüfung anschließen. J1.1 kann bis zur Relaisprüfung frei bleiben.

Kontrollquellen
- https://docs.waveshare.com/ESP32-S3-ETH
- https://www.vishay.com/docs/83606/cny17.pdf
- https://www.analog.com/media/en/technical-documentation/data-sheets/adum1200_1201.pdf
