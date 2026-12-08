#pragma once

#include <Arduino.h>

// Raspberry Pi Pico 2 / RP2350 display wiring.
// Arduino-Pico maps the global SPI object to SPI0.
namespace DisplayConfig
{
constexpr uint8_t PIN_SPI_SCK  = 18; // GP18: SPI0 SCK
constexpr uint8_t PIN_SPI_MOSI = 19; // GP19: SPI0 TX / MOSI
constexpr uint8_t PIN_SPI_MISO = 16; // GP16: SPI0 RX / MISO (optional)
constexpr uint8_t PIN_TFT_CS   = 17; // Chip select, controlled by display driver
constexpr uint8_t PIN_TFT_DC   = 20; // Data / command
constexpr uint8_t PIN_TFT_RST  = 21; // Hardware reset

// Rotation 1 is commonly landscape (320 x 240) for ILI9341 modules.
// Change to 0, 2, or 3 to match the physical mounting.
constexpr uint8_t DISPLAY_ROTATION = 1;

constexpr uint32_t SERIAL_BAUD_RATE = 115200;
constexpr uint32_t SERIAL_MENU_POLL_INTERVAL_MS = 10;
}
