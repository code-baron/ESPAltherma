# ESPAltherma fork

- For Waveshare HAT or EVU work, read [PROJECT_CONTEXT.md](PROJECT_CONTEXT.md) and [hardware/HAT/README.md](hardware/HAT/README.md) first. Use the current pin map there. Earlier sketches show alternatives.
- Preserve other boards and the default PlatformIO target. Keep EVU sensing optional, relays disabled and the installation read-only unless explicitly requested. Do not infer restored power from predictions.
- Keep local credentials, network identifiers, device backups and private Home Assistant exports out of Git.
- For prediction changes, run the host test from the project root using the commands below. For firmware changes also build the affected targets, including the Waveshare profile when applicable.
- For hardware changes review pin numbering from both sides, check the two isolated grounds and keep the PDF, CSV and archive synchronized. A passing DRC does not establish physical clearance or electrical safety.

```sh
g++ -std=c++11 -Wall -Wextra -Werror -Iinclude scripts/tests/evu_test.cpp -o /tmp/evu-test
/tmp/evu-test
pio run -e web-waveshare-s3
kicad-cli pcb drc --exit-code-violations hardware/HAT/ESPAltherma-HAT.kicad_pcb -o /tmp/hat-drc.txt
```
