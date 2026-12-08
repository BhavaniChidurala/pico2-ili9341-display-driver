# Hardware Connections and Electrical Notes

## Signal mapping

| Display signal | Pico 2 pin | Direction relative to Pico |
|---|---|---|
| SCK | GP18 | Output |
| MOSI / SDI | GP19 | Output |
| MISO / SDO | GP16 | Input; optional for write-only operation |
| CS | GP17 | Output |
| DC | GP20 | Output |
| RESET | GP21 | Output |
| VCC | 3V3(OUT) only when module requires 3.3 V | Power |
| GND | GND | Ground |
| LED / BL | Per module datasheet | Backlight supply/control |

## Connection procedure

1. Identify the exact display breakout board and read its pin labels and electrical specification.
2. Connect Pico GND to display GND.
3. Connect SCK, MOSI, CS, DC, and RESET to the specified GPIO pins.
4. Connect MISO only if the module exposes it and readback is required. This application only writes graphics.
5. Connect VCC and backlight only according to the module's power requirements.
6. Inspect for shorts before connecting USB power.

## Electrical cautions

- RP2350 GPIO is 3.3 V logic and must not receive 5 V signals.
- A display board's `VCC=5V` claim may refer to its input supply, not 5 V logic tolerance. Verify whether it includes level shifting.
- Some modules require 3.3 V on VCC; powering these from 5 V can damage them.
- Backlight current can exceed what a GPIO should source. Use the module's onboard driver or a suitable transistor/driver circuit when specified.
- Do not infer LED/BL polarity or current requirement from the label alone.
- SPI wires should be short and share a sound ground return.
