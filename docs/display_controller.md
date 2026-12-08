# ILI9341 Display Controller

## Role of the controller

The ILI9341 is a TFT-LCD controller and driver. It receives commands and pixel data over its host interface, stores pixel values in internal display RAM (GRAM), and drives the attached panel.

## Command and data model

Commands configure the controller or select operations. Parameters configure the selected command. Pixel data updates the selected GRAM address window. The D/CX signal distinguishes command bytes from data bytes.

## Initialization

The controller requires a startup command sequence that configures power, timing, pixel format, memory access direction, and display operation. The Adafruit ILI9341 library implements this sequence in `begin()`. The application then sets the desired rotation and draws content.

## RGB565

RGB565 packs a color into 16 bits:
- Red: 5 bits
- Green: 6 bits
- Blue: 5 bits

Conceptually, the fields are `RRRRRGGGGGGBBBBB`. Adafruit GFX exposes named colors such as `ILI9341_RED`, `ILI9341_CYAN`, and `ILI9341_WHITE`.

## Rotation and coordinates

GFX coordinates start at the logical top-left corner `(0, 0)`. `setRotation(0..3)` changes the memory access orientation. With landscape rotations, logical width and height commonly become 320 × 240; portrait rotations commonly report 240 × 320. The native panel matrix remains 240 × 320.

## Module compatibility

A board marketed as a 2.4-inch TFT may use a different controller or a different host interface. Confirm the controller marking or module documentation before assuming ILI9341 compatibility.
