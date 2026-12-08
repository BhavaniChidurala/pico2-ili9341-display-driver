# Troubleshooting

| Issue | Likely cause | Check |
|---|---|---|
| `SPI.setSCK` not declared | Wrong Arduino core | Select Earle Philhower Arduino-Pico, not the Arduino Mbed core |
| `Adafruit_ILI9341` not found | Library missing | Install Adafruit ILI9341 Library |
| GFX header missing | Library missing | Install Adafruit GFX Library |
| Constructor mismatch | Old/incompatible library version | Update Adafruit ILI9341 and inspect installed `Adafruit_ILI9341.h` |
| Blank display | Power, reset, CS, DC, or controller mismatch | Verify wiring and exact module controller |
| Backlight only | Controller not initialized or SPI signals wrong | Check SCK/MOSI/CS/DC/RESET and SPI0 pin mapping |
| Wrong orientation | Rotation setting | Try rotation values 0, 1, 2, and 3 |
| Distorted colors | Module configuration or controller mismatch | Verify ILI9341 and panel specifications |
| Unstable image | Long wires, poor ground, supply instability | Shorten wiring and verify power integrity |
| No serial menu | Port not selected or terminal not connected | Open the Pico USB serial port at 115200 baud |

## Debug sequence

1. Confirm the selected board is Raspberry Pi Pico 2 using Arduino-Pico.
2. Confirm both Adafruit libraries and their dependencies are installed.
3. Check the module's controller and power requirements.
4. Verify GP18, GP19, GP17, GP20, and GP21 wiring.
5. Confirm common ground and safe logic levels.
6. Test each rotation setting.
7. Open the correct serial port and send `h`.
