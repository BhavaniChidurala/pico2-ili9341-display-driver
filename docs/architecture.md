# Firmware Architecture

## Layering

| Layer | Responsibility | Implementation |
|---|---|---|
| Board configuration | Pin mapping, rotation, serial rate | `include/display_config.h` |
| Hardware transport | SPI0 routing and startup | `initializeDisplay()` |
| Display driver | ILI9341 commands, address windows, pixels | Adafruit ILI9341 |
| Graphics API | Lines, shapes, text, color | Adafruit GFX |
| Application pages | Graphics, text, colors, information, display test | `draw*()` functions |
| Input/menu | Serial command parsing and page state | `updateMenu()`, `handleButtonInput()` |

## Main execution

`setup()` starts USB serial, initializes SPI and the display, then draws a startup screen. `loop()` polls the serial terminal and checks whether the page state changed. It calls the renderer only on a state transition, preventing unnecessary repeated full-page drawing.

## State model

`DisplayPage` enumerates the five application pages. `currentPage` records the requested page and `renderedPage` records the last page drawn. A mismatch triggers one page render.

## Memory model

The application does not allocate a 240 × 320 full-screen framebuffer. Drawing operations are sent through the display driver to the controller's GRAM. This reduces SRAM usage but means many individual drawing operations can create multiple SPI transactions.
