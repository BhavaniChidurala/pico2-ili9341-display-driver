# Working Principle

1. **Pin routing:** The Arduino-Pico core routes SPI0 SCK to GP18, TX/MOSI to GP19, and RX/MISO to GP16.
2. **Bus startup:** `SPI.begin()` enables the SPI peripheral after the pin routing is configured.
3. **Controller startup:** `tft.begin()` executes the ILI9341 initialization sequence through the Adafruit driver.
4. **Orientation:** `setRotation()` selects the logical coordinate orientation.
5. **Drawing:** Application functions call Adafruit GFX methods. The ILI9341 driver converts drawing requests into controller commands and pixel writes.
6. **Storage/display:** The controller stores incoming pixels in GRAM and continuously drives the TFT panel.
7. **Menu:** Serial characters select a page. The main loop redraws only when the selected page differs from the rendered page.

## Throughput considerations

A 240 × 320 RGB565 image contains 153,600 bytes of pixel data. Ignoring command overhead, sending that payload over a 10 MHz SPI link would take at least about 122.9 ms (153,600 × 8 / 10,000,000). This is a theoretical transfer-time illustration, not a measured result; actual throughput depends on SPI clock, driver implementation, transaction overhead, and module behavior.

The project uses direct drawing rather than a full framebuffer to conserve SRAM. For smooth animation, partial updates and transfer batching are preferable to repeatedly transmitting an entire screen.
