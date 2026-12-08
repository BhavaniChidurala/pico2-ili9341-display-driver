# Raspberry Pi Pico 2 - ILI9341 TFT Display Driver and Graphics Interface

A modular Arduino-Pico project for interfacing a 240 × 320 ILI9341 TFT module with the Raspberry Pi Pico 2 (RP2350) over SPI. The project demonstrates display initialization, RGB565 graphics, text layout, a color-bar test, system information, and a serial-controlled menu.

> **Hardware note:** ILI9341 breakout boards are not electrically identical. Confirm the exact module's supply, logic-level, and backlight requirements before connecting it. Pico 2 GPIO is 3.3 V only; do not assume a display module is 5 V tolerant.

## 1. Project overview

The Pico 2 operates as an SPI master and sends commands and pixel data to the ILI9341 display controller. The Adafruit ILI9341 library handles controller initialization and display transactions, while Adafruit GFX provides drawing primitives and text rendering.

The application is organized into hardware configuration, display initialization, page rendering, and menu input. The menu is controlled through the USB serial terminal. Commands `1` through `5` select a page; `n` and `p` move forward and backward.

## 2. Project objectives

- Configure the Pico 2 SPI0 peripheral on the requested GPIO pins.
- Initialize an ILI9341 240 × 320 TFT.
- Demonstrate pixels, lines, rectangles, circles, triangles, and rounded rectangles.
- Render text, numbers, and floating-point values at different sizes and colors.
- Display eight RGB565 color test regions.
- Show board and interface information.
- Implement a simple non-blocking serial menu.
- Keep pin configuration separate from application logic.

## 3. Hardware specifications

| Item | Specification |
|---|---|
| MCU | RP2350 |
| Development board | Raspberry Pi Pico 2 |
| Display controller | ILI9341 |
| Display format | 240 × 320 pixels, as specified for the target module |
| Interface | SPI, master mode |
| SPI peripheral | Arduino-Pico `SPI` object (SPI0) |
| Logic level | Pico 2 GPIO is 3.3 V |
| Input control | USB serial terminal |

The physical panel orientation and visible dimensions depend on the particular display module and its assembly.

## 4. Software requirements

- Arduino IDE 2.x
- Earle Philhower **Arduino-Pico** board package
- Adafruit GFX Library
- Adafruit ILI9341 Library
- USB data cable

Install the libraries through Arduino IDE Library Manager. The sketch uses the Adafruit GFX and Adafruit ILI9341 public APIs; no unrelated display library is required.

## 5. Wiring and pin configuration

| ILI9341 module | Pico 2 GPIO | Purpose |
|---|---:|---|
| SCK | GP18 | SPI0 clock |
| MOSI / SDI | GP19 | SPI0 controller-to-display data |
| MISO / SDO | GP16 | SPI0 display-to-controller data; optional for write-only modules |
| CS | GP17 | Display chip select |
| DC / D-C | GP20 | Command/data selection |
| RESET / RES | GP21 | Hardware reset |
| VCC | 3V3(OUT) only if module specifies 3.3 V input | Module power |
| GND | GND | Common ground |
| LED / BL | Module-approved backlight supply | Backlight |

The sketch uses `SPI.setSCK(18)`, `SPI.setTX(19)`, and `SPI.setRX(16)` before `SPI.begin()`. The Adafruit driver controls CS as a GPIO through the constructor; no hardware SPI CS pin assignment is needed.

**Important electrical checks:**
- Pico 2 GPIO pins are not 5 V tolerant. Do not connect a 5 V logic signal to any Pico GPIO.
- Some display breakouts accept 5 V at VCC because they include a regulator and level shifting; others require 3.3 V. Follow the exact board schematic or vendor datasheet.
- The backlight pin may be connected directly to the supply, through a resistor, or through a transistor depending on the module. Do not assume it can be driven directly from a GPIO.
- MISO is not required for a write-only graphics application if the module does not expose or need readback. The configured RX pin is harmless if no MISO wire is connected.
- Connect grounds together. Power down before changing wiring.

See [hardware_connections.md](docs/hardware_connections.md).

## 6. Arduino IDE installation and setup

1. Install Arduino IDE 2.x.
2. Open **File → Preferences** and add the Arduino-Pico Boards Manager URL from the official Arduino-Pico documentation:
   `https://github.com/earlephilhower/arduino-pico/releases/download/global/package_rp2040_index.json`
3. Open **Tools → Board → Boards Manager**, search for `pico`, and install **Raspberry Pi Pico/RP2040/RP2350** by Earle F. Philhower.
4. Open **Sketch → Include Library → Manage Libraries**.
5. Install **Adafruit GFX Library** and **Adafruit ILI9341**. Accept any dependency installation requested by Library Manager (for example, Adafruit BusIO).
6. Select **Tools → Board → Raspberry Pi RP2350 Boards → Raspberry Pi Pico 2** (wording can vary slightly with core release).
7. Connect the Pico 2. Select the detected port. If the board is not enumerated, enter BOOTSEL mode while connecting USB and follow the board package's upload workflow.

Official core documentation: [Arduino-Pico](https://arduino-pico.readthedocs.io/).

## 7. Compilation and upload

The repository preserves the requested `src/main.ino` and `include/display_config.h` layout. Arduino IDE sketches conventionally require the `.ino` file to be in a sketch directory whose name matches the `.ino` basename. For a straightforward IDE build:

1. Create a sketch directory named `main`.
2. Copy `src/main.ino` into `main/main.ino`.
3. Copy `include/display_config.h` into `main/display_config.h`.
4. Change the include in `main.ino` to `#include "display_config.h"` (or keep the original relative include if your toolchain resolves it).
5. Open `main/main.ino`, select Raspberry Pi Pico 2 and the correct port, then click **Verify**.
6. Click **Upload**.

The source itself is maintained in the repository's requested `src/` and `include/` locations. For reproducible builds, an Arduino CLI build can use the same sketch-folder arrangement. The source has been statically reviewed in this environment; a full compile against a locally installed board core/libraries and physical display test has not been performed.

## 8. Display initialization

`initializeDisplay()` assigns the SPI0 pin mapping, starts SPI, constructs the Adafruit ILI9341 driver using the global `SPI` object, and calls `tft.begin()`. It then sets the rotation and clears the panel.

`setRotation()` changes the controller's memory access direction and the logical width/height exposed by the graphics library. Depending on rotation, the logical coordinate dimensions are 240 × 320 or 320 × 240. The selected rotation in this project is 1 (landscape on the common ILI9341 orientation); verify the physical orientation of your module.

## 9. SPI protocol

SPI is a synchronous serial bus. The Pico is the master and generates SCK. MOSI carries data from Pico to display; MISO carries data from display to Pico when readback is supported and used; CS selects the target device. The DC pin is specific to the display interface: LOW indicates an ILI9341 command byte and HIGH indicates parameter or pixel data.

The Adafruit driver manages command/data transitions, chip-select handling, and the controller's required command sequence. Application code should use the public graphics API rather than manually toggling DC for normal drawing.

See [spi_protocol.md](docs/spi_protocol.md).

## 10. ILI9341 controller overview

The ILI9341 is a TFT-LCD controller/driver IC. It accepts configuration commands and pixel data, maintains display GRAM (graphics RAM), and scans the stored image to the panel. The controller supports address-window operations and pixel formats including RGB565. The Adafruit ILI9341 library configures the controller and exposes a GFX-compatible drawing interface.

This project assumes the module really contains an ILI9341 controller. Some visually similar modules use different controllers and are not necessarily compatible.

See [display_controller.md](docs/display_controller.md).

## 11. Graphics demonstration

The **Graphics Demo** page demonstrates:
- Individual pixel placement.
- Horizontal and vertical lines.
- Outline and filled rectangles.
- Outline and filled circles.
- Outline and filled triangles.
- Rounded rectangles.
- A full-screen color fill followed by a composed drawing.

All drawing uses Adafruit GFX methods such as `drawPixel()`, `drawLine()`, `drawRect()`, `fillRect()`, `drawCircle()`, `fillCircle()`, `drawTriangle()`, `fillTriangle()`, `drawRoundRect()`, and `fillRoundRect()`.

## 12. Text rendering demonstration

The **Text Demo** page shows multiple text sizes and colors, aligned positions, an integer, and a floating-point value. `drawTextLine()` is a small layout helper that sets cursor position, text size, and foreground/background colors before printing.

Adafruit GFX uses a top-left origin for the logical screen coordinate system. Text cursor coordinates refer to the text baseline behavior defined by GFX, so the visible glyph area begins above the cursor's y coordinate.

## 13. Color test

The **Color Test** page renders eight labeled swatches:
- RED
- GREEN
- BLUE
- WHITE
- BLACK
- YELLOW
- CYAN
- MAGENTA

The colors use Adafruit GFX RGB565 constants. The screen is divided into regions; the page is intended as a visual check of color channels and panel rendering, not a calibrated colorimeter test.

## 14. Interactive menu

The serial menu supports:
- `1` — Graphics Demo
- `2` — Text Demo
- `3` — Color Test
- `4` — System Information
- `5` — Display Test
- `n` — Next page
- `p` — Previous page
- `h` — Print help

The menu input is polled from `Serial` in `updateMenu()`. A page is redrawn only when the selected page changes. The application does not wait in a blocking input loop.

## 15. System information screen

The information page displays:
- Project name
- MCU: RP2350
- Board: Raspberry Pi Pico 2
- Display: ILI9341
- Resolution: 240 × 320 (panel native specification)
- Communication: SPI

The displayed resolution describes the panel's native pixel matrix. The logical width and height returned by GFX can swap after rotation.

## 16. System architecture

```mermaid
flowchart LR
    USB[USB Serial Terminal] -->|Menu characters| APP[Application / Menu]
    APP --> GFX[Adafruit GFX API]
    GFX --> ILI[Adafruit ILI9341 Driver]
    ILI --> SPI[SPI0 on RP2350]
    SPI -->|SCK, MOSI, CS, DC, RESET| TFT[ILI9341 TFT]
    TFT --> PANEL[240 x 320 LCD Panel]
```

## 17. Flowcharts

### Display initialization

```mermaid
flowchart TD
    A([Power-up]) --> B[Configure SPI0 GPIO mapping]
    B --> C[Start SPI peripheral]
    C --> D[Construct ILI9341 driver]
    D --> E[Call tft.begin]
    E --> F[Set display rotation]
    F --> G[Clear display]
    G --> H[Render startup screen]
    H --> I([Enter application loop])
```

### SPI data transmission

```mermaid
flowchart TD
    A[Application requests drawing operation] --> B[Adafruit GFX computes primitive pixels]
    B --> C[ILI9341 driver selects address window]
    C --> D[CS active, DC selects command]
    D --> E[Transmit command over MOSI with SCK]
    E --> F[DC selects data]
    F --> G[Transmit parameters / RGB565 pixel data]
    G --> H[CS released]
    H --> I[Controller updates display GRAM]
```

### Menu state machine

```mermaid
stateDiagram-v2
    [*] --> Startup
    Startup --> Graphics: command 1
    Startup --> Text: command 2
    Startup --> Colors: command 3
    Startup --> Information: command 4
    Startup --> DisplayTest: command 5
    Graphics --> Text: n
    Text --> Colors: n
    Colors --> Information: n
    Information --> DisplayTest: n
    DisplayTest --> Graphics: n
    Graphics --> DisplayTest: p
    Text --> Graphics: p
    Colors --> Text: p
    Information --> Colors: p
    DisplayTest --> Information: p
```

### Graphics rendering flow

```mermaid
flowchart TD
    A[Page selection changes] --> B[Clear display once]
    B --> C[Draw static background and labels]
    C --> D[Draw requested primitives]
    D --> E[Return to non-blocking main loop]
    E --> F{New menu input?}
    F -- No --> E
    F -- Yes --> G[Update page state]
    G --> A
```

## 18. Troubleshooting

| Symptom | Possible cause | Recommended action |
|---|---|---|
| White or blank screen | Incorrect power, reset, CS, DC, or controller type | Verify module pin labels and wiring; confirm ILI9341 compatibility |
| Compile error for `Adafruit_ILI9341` constructor | Library version/API mismatch | Update Adafruit ILI9341 Library and check its installed header constructors |
| `SPI.setSCK` or `SPI.setTX` not found | Wrong board core selected | Install/select Earle Philhower Arduino-Pico core |
| Display has wrong orientation | Rotation setting differs from panel mounting | Try rotation values 0–3 and inspect `width()`/`height()` |
| Random pixels or unstable display | Wiring too long, poor ground, or SPI clock too high | Shorten wires, improve ground, and reduce SPI clock if supported by the installed library/core |
| Backlight is off but image may be present | Backlight supply/enable not connected | Check module documentation for LED/BL requirements |
| Serial menu does not respond | Wrong USB serial port or terminal settings | Open the Pico serial port and send `h` or a page digit |
| Colors look incorrect | RGB/BGR panel setting, wrong controller, or wiring | Confirm module/controller documentation and library compatibility |
| Upload fails | Board/port/BOOTSEL issue | Follow Arduino-Pico upload instructions and reselect the board port |

## 19. Limitations and assumptions

- The project assumes a 240 × 320 ILI9341 module with SPI interface. Modules with a different controller or parallel interface are outside scope.
- Module VCC and backlight wiring are intentionally not hard-coded beyond the stated safe checks; follow the exact module specification.
- SPI MISO is optional for this write-only example.
- The project uses library-managed drawing and does not allocate a full-screen framebuffer.
- The nominal panel resolution remains 240 × 320; logical width and height may swap with rotation.
- No measured frame rate, benchmark, or physical hardware test is claimed.
- The repository's source layout follows the requested structure. Arduino IDE's sketch naming convention may require copying the source and header into a conventional sketch folder as described above.

## 20. Future improvements

- Add a GPIO button or rotary encoder with non-blocking debounce.
- Add touch-controller support if the module includes a compatible touch IC.
- Add a configurable SPI clock and benchmark methodology.
- Add dirty-rectangle tracking for partial updates.
- Add bitmap and icon rendering from flash or SD card.
- Add a compact font and custom font examples.
- Add automated build checks using Arduino CLI and a pinned core/library version.
- Add hardware photographs and measured validation results after testing.

## 21. Resume-ready project description

**Raspberry Pi Pico 2 ILI9341 TFT Display Driver and Graphics Interface** — Developed a modular embedded C++ application for the RP2350-based Raspberry Pi Pico 2, interfacing with an ILI9341 TFT over SPI0. Integrated Adafruit GFX and ILI9341 libraries to implement controller initialization, RGB565 graphics primitives, text rendering, color-pattern testing, and a serial-driven menu. Applied GPIO-level SPI configuration, display rotation handling, modular firmware design, and non-blocking application input processing.

## 22. Repository structure

```text
pico2-ili9341-display-driver/
├── README.md
├── LICENSE
├── .gitignore
├── src/
│   └── main.ino
├── include/
│   └── display_config.h
├── docs/
│   ├── hardware_connections.md
│   ├── architecture.md
│   ├── spi_protocol.md
│   ├── display_controller.md
│   ├── graphics_primitives.md
│   ├── flowchart.md
│   ├── working_principle.md
│   └── troubleshooting.md
├── diagrams/
│   ├── system_block_diagram.mmd
│   ├── initialization_flowchart.mmd
│   └── display_data_flow.mmd
└── images/
    └── README.md
```

## 23. License

Released under the MIT License. See [LICENSE](LICENSE).
