# Projekt-Log ArduinoSystemMonitor

Tagebuch und ToDo-Liste. Neueste Einträge oben.

## ToDo

### Offen

- [ ] **Wokwi-Simulation als Pflicht-Prüfung** für `master` eintragen (Branch-Regel). Abwägen: Läuft die Wokwi-Lizenz ab, ist jeder Merge blockiert, bis ein neues Token gesetzt oder der Check wieder entfernt ist.
- [ ] **Wokwi-Lizenz:** klären, ob und wie sich die kostenlose Open-Source-Lizenz nach 30 Tagen verlängern lässt (Wokwi Discord/Support). Ablauf etwa Anfang Januar 2027, genaues Datum im Wokwi-Dashboard nachsehen.
- [ ] **Potentiometer an A0** ins `diagram.json` setzen, mit festem Wert. Danach die HARDWARE-Seite per Referenzbild prüfen (`take-screenshot` mit `compare-with`). Ohne Poti ist A0 offen und schwankt (gemessen: 33, dann 435).
- [ ] **Chip zur Laufzeit erkennen:** Die HARDWARE-Seite zeigt fest „Target: ATmega328P“, und SRAM, EEPROM und Flash stammen aus Konstanten zur Kompilierzeit. Ein abweichender Chip würde falsch angezeigt. Besser: die Signatur zur Laufzeit lesen (`boot_signature_byte_get()` aus `avr/boot.h`) und Name und Größen danach anzeigen. Bei unbekannter Signatur eine Warnung.
- [ ] **SRAM-Reserve beobachten:** nur 101 B Puffer bis zum Budget (statisch 595 von 696 B). Bei neuen Features zuerst prüfen; Optionen: weniger globale Objekte, kleinerer Serial-Puffer.
- [ ] Optional: **`gh` automatisch mit Konto `AndiChrist`** in diesem Ordner, per direnv und `.envrc` mit `GH_TOKEN` (`.envrc` in `.gitignore`).
- [ ] Optional: **Serial-Log aus Wokwi** (`wokwi-serial.log`) enthält nach der ersten Zeile keine Zeilenumbrüche. Rein kosmetisch, der Test selbst ist korrekt. Ursache klären.
- [ ] Optional: **Test auf echter Hardware in der CI:** Nano an einem selbst betriebenen Runner, gleiches Szenario über die serielle Schnittstelle. Nur, wenn die Simulation einmal etwas Wichtiges übersieht.

### Erledigt

- [x] 2026-12-09: Beide Nanos identifiziert und vermessen (siehe Eintrag unten)
- [x] 2026-12-08: Actions auf Node.js 24 angehoben (PR #3)
- [x] 2026-12-08: Projekt-Log angelegt (PR #4)
- [x] 2026-12-08: MIT-Lizenz, Komponententests, SRAM-Budget-Gate (PR #1)
- [x] 2026-12-08: Branch-Regel für `master`: Pflicht-Prüfungen, gilt auch für Admins, kein Force-Push
- [x] 2026-12-08: Wokwi-Simulation in der CI (PR #2)
- [x] 2026-12-08: CI auf PRs und Pushes auf `master` beschränkt (spart CI-Minuten)

---

## 2026-12-09: Hardware-Bestand, zwei Nanos verglichen

**Frage:** Verhalten sich der blaue und der rote Nano gleich? Der rote hat mehr LEDs, Versionsangaben gibt es auf keiner Platine.

**Hintergrund:** Der Nano ist ein offenes Hardware-Design, keine Norm. Nachbauten halten meist nur Maße und Pinbelegung ein. USB-Seriell-Chip, Bootloader, Mikrocontroller (auch ATmega168, 328PB oder LGT8F328P), Taktquelle, Spannungsregler und LEDs können abweichen.

### Messung (nur gelesen, nichts geschrieben)

| Merkmal | Blauer Nano | Roter Nano | Wie gemessen |
|---|---|---|---|
| USB-Seriell-Chip | CH340 (`1a86:7523`) | CH340 (`1a86:7523`) | USB-ID (`udevadm`, `lsusb`) |
| Mikrocontroller | ATmega328P (`0x1E950F`) | ATmega328P (`0x1E950F`) | Signatur über den Bootloader (`avrdude -n`) |
| Bootloader | alt (57600 Baud) | alt (57600 Baud) | antwortet mit 57600, nicht mit 115200 Baud |
| Seitenwechsel | 4004,3 ms (+0,107 %) | 4002,5 ms (+0,063 %); Wiederholung +0,064 % ±0,004 % | `scripts/clock_check.py`: Zeitpunkte der `PAGE`-Zeilen über ~65 s gegen die PC-Uhr |
| Taktquelle | Resonator | Resonator | Abweichung > 0,05 % (ein Quarz läge bei ~0,005 %) |
| LEDs | weniger | mehr | optisch |

### Ergebnis

- Für dieses Projekt sind beide Boards **gleichwertig**: gleicher Chip, gleicher Bootloader, `board = nanoatmega328` für beide.
- **Unterschiede:** LEDs (rein optisch) und die individuelle Taktabweichung. Die Uptime-Anzeige geht beim blauen Board ~1,5 min pro Tag nach, beim roten ~1 min.
- **Fingerabdruck:** Ein CH340 hat keine Seriennummer, die Boards sind über USB nicht unterscheidbar. Die Taktabweichung trennt sie aber sicher (Unterschied 0,044 %, Messfehler ±0,004 %). Neue Boards lassen sich mit `scripts/clock_check.py` selbst vermessen.
- Beide Boards laufen mit der Firmware samt seriellen `PAGE`-Zeilen (Stand nach PR #2).
- **Lehre:** Die Firmware zeigt an, wofür sie kompiliert wurde, nicht, welcher Chip verbaut ist. Daraus folgt das ToDo „Chip zur Laufzeit erkennen“.

---

## 2026-12-08: CI-Gate aufgebaut

**Ziel:** Ein Test auf GitHub als CI-Gate, ohne physischen Nano.

### Ergebnis

Die CI hat drei Jobs. Alle laufen bei jedem PR und jedem Push auf `master`:

| Job | Ebene | Prüft | Dauer |
|---|---|---|---|
| Component tests (host) | Komponente | Seitenrotation und Diagnoseregel, 9 Unity-Tests auf dem PC | ~15 s |
| Firmware build + SRAM budget | Build | Firmware baut, statischer RAM ≤ 696 B | ~20 s |
| Simulation (Wokwi) | Integration (Hardware simuliert) | Echte `.hex` auf simuliertem Nano + SSD1306: Start, 4 Seiten, Rücksprung; Screenshots als Nachweis | ~30 s |

Pflicht-Prüfungen für `master` sind derzeit nur die ersten beiden Jobs.

### Entscheidungen

- **Wokwi statt QEMU:** QEMU emuliert beim AVR kein I2C (TWI) und keinen ADC. `display.begin()` würde scheitern. Wokwi bringt Nano und SSD1306 fertig mit.
- **Wokwi statt simavr:** schneller zum Ziel. simavr bleibt die Ausweichlösung ohne Cloud, falls die Lizenz wegfällt. Das Szenario wartet nur auf serielle Zeilen, ein Wechsel wäre also ein Tausch des Runners.
- **Logik in `lib/MonitorCore`:** `PageScheduler` und `Diagnostics` haben keine Arduino-Abhängigkeit und lassen sich auf dem PC testen. Die Zeit wird übergeben statt mit `millis()` gelesen. So ist auch der `millis()`-Überlauf nach ~49,7 Tagen testbar.
- **Serielle Statuszeilen als Schnittstelle:** `BOOT …`, `PAGE n/4 NAME`, `ERROR OLED init failed`. Jede Zeile wird erst nach dem Zeichnen geschrieben. Der Simulator-Test wartet darauf statt auf feste Zeiten. Das Format nur zusammen mit dem Test ändern.
- **Kein Referenzbild-Vergleich (noch):** Jede Seite enthält Werte, die sich von Lauf zu Lauf oder Build zu Build ändern (Build-Zeit, Uptime, freier SRAM, offener A0-Eingang).
- **Fehlendes Token macht den Job rot, nicht übersprungen:** Ein Gate, das still nichts prüft, wäre schlimmer als ein rotes.
- **Simulation nur nach grünem Build:** Rote Builds verbrauchen keine Wokwi-Minuten.

### Erkenntnisse

- **PlatformIOs RAM-Anzeige täuscht:** „29 %“ (595 B) fehlt der Bildpuffer von 1 KB, den der SSD1306-Treiber erst zur Laufzeit anlegt. Real sind ~80 % belegt. Der Simulator bestätigt das: 415 B frei (Rechnung: 2048 − 595 − 1024 = 429 B, minus Stack).
- **Fehler behoben:** Die Diagnoseseite hat den freien SRAM zweimal gelesen. Anzeige und Bewertung konnten sich widersprechen.
- **Mutationsprobe:** 4 absichtlich eingebaute Fehler wurden alle von den Tests erkannt. Dabei fiel eine Lücke im Rollover-Test auf, die inzwischen geschlossen ist.
- **Wokwi-Eigenheiten:** `take-screenshot` legt den Pfad relativ zur Szenario-Datei an und erstellt keine Ordner. Ein CI-Token beginnt mit `wok_` und hat 44 Zeichen. Der CI-Check warnt, wenn das Format nicht passt.
- **Echter Nano:** CH340-Clone an `/dev/ttyUSB0`, alter Bootloader (`board = nanoatmega328`). Upload mit `pio run -t upload`. Auf echter Hardware geprüft: alle 4 Seiten im 4-Sekunden-Takt, „SYSTEM OK“, serielle Zeilen korrekt.

### Rahmenbedingungen

- **Wokwi-Kontingent:** 50 Minuten Simulationszeit in den jeweils letzten 30 Tagen. Ein Lauf kostet ~20 s, das reicht für ~150 Läufe.
- **Repo:** öffentlich, MIT-Lizenz. Beides ist Voraussetzung für die Open-Source-Lizenz von Wokwi.
- **GitHub-Konto:** Das Firmenkonto (`gh` aktiv) hat keinen Zugriff auf dieses private Projekt, gewollt getrennt. `gh`-Befehle hier mit `GH_TOKEN=$(gh auth token --user AndiChrist)`.
