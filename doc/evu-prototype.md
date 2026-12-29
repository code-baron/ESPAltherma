# EVU outage prediction prototype

The policy in `include/evu.h` has no hardware dependencies or control outputs. It is not yet linked to the firmware. From the repository root run

```sh
g++ -std=c++11 -Wall -Wextra -Werror -Iinclude scripts/tests/evu_test.cpp -o /tmp/evu-test && /tmp/evu-test
```

## Assumptions under test

- Learn from completed X10A power losses with both edges observed. Exclude boot gaps, invalid clock and incomplete events. A power loss alone cannot identify its cause.
- For each candidate, look for similar start and duration (within five minutes each) on at least three of the four previous local dates. No weekday model yet. Treat two daily slots as independent candidates. The test times are synthetic.
- Supply UTC timestamps to the countdown. Round positive remaining seconds up to minutes. Map -1 to unknown. A power-on countdown is time until forecast loss, not compressor runtime.
- Default warnings are 10 minutes before power loss and 5 minutes before return. Zero disables each warning independently. After 5 minutes past the predicted return, report overdue while power remains absent.

## Integration checklist

1. Confirm board markings and the installed optocoupler. Keep input optional and disabled by default. Bench-test with two independent supplies, verify isolation and both UART directions before connection to X10A. Do not retain the common ground or divider across the isolator.
2. Debounce input, record transitions, distinguish signal loss from stale data, and wait for fresh responses after power returns. Never infer restored power from time alone.
3. Add a bounded event history, flash writes on completed events, calendar handling including DST, slot deduplication and selection, missed-slot handling and confidence calibration. Test reboot during outage and clock jumps.
4. Add optional web settings, MQTT discovery and HA availability. Keep power status separate from predictions. No relay switching. Verify with a real shutdown and restart before enabling forecasts.

## Waveshare mechanical draft

![HAT concept](images/HAT-Konzept.png)

The original PoE module stays on the RJ45 face. Fit the removable perfboard on the USB face. Check pin tails near PoE, component clearance, antenna and card access before soldering. Use the [manufacturer pinout](https://docs.waveshare.com/ESP32-S3-ETH) for the actual revision.

Use the CNY17-3 on GPIO21 (header pin 35). Connect WP-5V via 1.8 kΩ to pin 1, WP-GND to pin 2, ESP-GND to pin 4 and GPIO21 to pin 5 with a 10 kΩ pull-up to ESP-3V3. Leave pins 3 and 6 open. LOW indicates X10A power present. HIGH alone cannot distinguish a supply outage from an unplugged cable. Keep the two grounds isolated.

![X10A sense circuit](images/CNY17-3-X10A.png)

GPIO4/5/6 are SD signals. Header pins 32–36 provide RX16, GND, TX17, sense21 and 3V3. Reserve GPIO18 and GPIO15 (pins 31 and 29) for optional relay driver inputs only when the camera is absent. Leave pin 30 (RUN) unconnected. No firmware configuration is changed.

## Alternative PoE-side HAT (pending clearance check)

![Candidate header positions](images/HAT-PoE-Pins.png)

Use this alternative only with the camera absent. Check the actual PoE board outline first. If headers 32–36 are covered, try RX GPIO1 (25), TX GPIO2 (26), sense GPIO38 (14), GND (28). Carry 3V3 from pin 36 via an insulated lead on the USB side if necessary. The previous diagrams describe the original GPIO choices. No firmware defaults changed. Defer relay allocation until measurements are available.

## PoE-side fit update — preferred layout

The user reports the HAT can start at header pins 14 and 27. The two opposing seven-position rows are 14–20 and 27–21. This supersedes the earlier GND pin 28 proposal. Only the following contacts are wired on the HAT.

| Header position | Board marking | Connection |
| --- | --- | --- |
| 14 | IO38 | CNY17-3 collector (active low for power present) |
| 18 | GND | ESP ground |
| 23 | GND | ESP ground |
| 25 | IO1 | ESP32-RX from VOA |
| 26 | IO2 | ESP32-TX to VIB |
| 36 | 3V3 | Separate insulated supply lead for VDD1 and pull-up |

No camera. Leave unused HAT pads isolated. Leave GPIO39 free. Verify antenna clearance before cutting. The seven centers span 15.24 mm, not the board cut length.

Optional separate relay harness from connector-accessible pins 40 (VBUS), 38 (GND), 29 (GPIO15, heat), 31 (GPIO18, cool). Check supply budget, driver compatibility and reset behavior before use. Keep relay settings disabled (-1). Current UART still uses 16/17 until rewired and reconfigured.

## Current HAT wiring (supersedes earlier connector drafts)

Use polarized JST connectors on the HAT. Positions below follow the connector numbering, not the view from the solder side. Verify the footprint against the actual JST series. Use different keyed housing sizes for J1 through J4 (2, 3, 4 and 5 positions). Leave optional J2 contact 3 empty when using GPIO38.

| Connector | Face | Contacts in order |
| --- | --- | --- |
| J1 | bottom, angled | VBUS (40), 3V3 (36) |
| J2 | bottom, angled | ESP32-RX (GPIO16), ESP32-TX (GPIO17), optional sense (GPIO21) |
| J3 | top, angled | ESP-GND, IN1, IN2, VBUS |
| J4 | top, angled | WP-5V, WP-TX, WP-RX, NC (empty), WP-GND (X10A 1–5 one-to-one) |

ESP ground comes from header pins 18 and 23. Never operate with J1 alone. Route the CNY17-3 collector to either GPIO38 (preferred) or GPIO21. Reserve GPIO1 and GPIO2 for relay drivers, disabled pending electrical tests. Keep ESP-GND separate from WP-GND. X10A pin 4 stays empty. At the board end any omitted pin used as a key must be off center.

### External Wi-Fi antenna

Plan for a 2.4 GHz adhesive flex antenna with an IPEX Gen 1 connector. With USB and PoE disconnected, move the existing 0 Ω selector from vertical to horizontal as shown in the [Waveshare FAQ](https://docs.waveshare.com/ESP32-S3-ETH/FAQ). Do not bridge both positions. Fit the coax before installing the HAT. Allow clearance for the plug and a gentle cable bend away from header pins. Measure the antenna and cable before sizing the enclosure. Reserve a flat area on a plastic wall away from metal and the PoE module. Test reception at the final location with the covers closed before bonding the antenna.
