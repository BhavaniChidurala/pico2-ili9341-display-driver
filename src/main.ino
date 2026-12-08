/*
 * Raspberry Pi Pico 2 - ILI9341 TFT Display Driver and Graphics Interface
 *
 * Target:
 *   Raspberry Pi Pico 2 (RP2350), Earle Philhower Arduino-Pico core
 *
 * Libraries:
 *   Adafruit GFX Library
 *   Adafruit ILI9341
 *
 * Serial menu:
 *   1 Graphics Demo | 2 Text Demo | 3 Color Test
 *   4 System Information | 5 Display Test
 *   n Next page | p Previous page | h Help
 */

#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include "../include/display_config.h"

// The driver controls CS/DC/reset as GPIO and uses SPI0 for clock/data.
// On Arduino-Pico, set the SPI0 pin mapping before SPI.begin().
Adafruit_ILI9341 tft(
    &SPI,
    DisplayConfig::PIN_TFT_CS,
    DisplayConfig::PIN_TFT_DC,
    DisplayConfig::PIN_TFT_RST
);

enum class DisplayPage : uint8_t
{
    Graphics = 0,
    Text,
    Colors,
    Information,
    DisplayTest,
    Count
};

DisplayPage currentPage = DisplayPage::Information;
DisplayPage renderedPage = DisplayPage::Count;
unsigned long lastMenuPollMs = 0UL;

void initializeDisplay();
void drawStartupScreen();
void drawCurrentPage();
void drawGraphicsDemo();
void drawTextDemo();
void drawColorTest();
void drawSystemInformation();
void drawDisplayTest();
void updateMenu();
void handleButtonInput(char command);
void printMenuHelp();
void drawTextLine(int16_t x, int16_t y, const char *text,
                  uint8_t textSize, uint16_t foreground,
                  uint16_t background);
void selectPage(DisplayPage page);
void drawPageTitle(const char *title);
void drawColorSwatch(int16_t x, int16_t y, int16_t w, int16_t h,
                     uint16_t color, const char *label);

void setup()
{
    Serial.begin(DisplayConfig::SERIAL_BAUD_RATE);

    // Wait briefly for USB serial, but do not wait indefinitely.
    const unsigned long startMs = millis();
    while (!Serial && (millis() - startMs < 1500UL))
    {
        // Bounded startup wait only; the application loop is non-blocking.
    }

    initializeDisplay();
    drawStartupScreen();
    printMenuHelp();
}

void loop()
{
    updateMenu();

    // Page rendering is event-driven: redraw only after a page change.
    if (currentPage != renderedPage)
    {
        drawCurrentPage();
        renderedPage = currentPage;
    }
}

void initializeDisplay()
{
    // Configure SPI0 GPIO routing before starting the peripheral.
    SPI.setSCK(DisplayConfig::PIN_SPI_SCK);
    SPI.setTX(DisplayConfig::PIN_SPI_MOSI);
    SPI.setRX(DisplayConfig::PIN_SPI_MISO);
    SPI.begin();

    tft.begin();
    tft.setRotation(DisplayConfig::DISPLAY_ROTATION);
    tft.fillScreen(ILI9341_BLACK);
}

void drawStartupScreen()
{
    tft.fillScreen(ILI9341_BLACK);
    tft.drawRect(4, 4, tft.width() - 8, tft.height() - 8, ILI9341_CYAN);
    tft.setTextColor(ILI9341_WHITE);
    tft.setTextSize(2);
    tft.setCursor(16, 30);
    tft.println(F("Pico 2 + ILI9341"));
    tft.setTextSize(1);
    tft.setCursor(16, 65);
    tft.println(F("SPI display interface ready"));
    tft.setCursor(16, 85);
    tft.println(F("RP2350 | 240 x 320 panel"));
    tft.setCursor(16, 120);
    tft.println(F("Open USB serial terminal"));
    tft.setCursor(16, 140);
    tft.println(F("Send h for menu commands"));
}

void drawCurrentPage()
{
    switch (currentPage)
    {
        case DisplayPage::Graphics:
            drawGraphicsDemo();
            break;
        case DisplayPage::Text:
            drawTextDemo();
            break;
        case DisplayPage::Colors:
            drawColorTest();
            break;
        case DisplayPage::Information:
            drawSystemInformation();
            break;
        case DisplayPage::DisplayTest:
            drawDisplayTest();
            break;
        default:
            currentPage = DisplayPage::Information;
            drawSystemInformation();
            break;
    }
}

void drawPageTitle(const char *title)
{
    tft.fillScreen(ILI9341_BLACK);
    tft.fillRect(0, 0, tft.width(), 28, ILI9341_DARKCYAN);
    tft.setTextColor(ILI9341_WHITE);
    tft.setTextSize(2);
    tft.setCursor(8, 7);
    tft.print(title);
}

void drawGraphicsDemo()
{
    drawPageTitle("Graphics Demo");

    const int16_t w = tft.width();
    const int16_t h = tft.height();

    // Pixel and line primitives.
    tft.drawPixel(12, 42, ILI9341_WHITE);
    tft.drawFastHLine(20, 42, w - 40, ILI9341_RED);
    tft.drawFastVLine(w / 2, 50, 35, ILI9341_GREEN);

    // Outline and filled rectangles.
    tft.drawRect(12, 58, 58, 36, ILI9341_YELLOW);
    tft.fillRect(80, 58, 58, 36, ILI9341_BLUE);

    // Outline and filled circles.
    tft.drawCircle(175, 76, 18, ILI9341_CYAN);
    tft.fillCircle(225, 76, 16, ILI9341_MAGENTA);

    // Outline and filled triangles.
    tft.drawTriangle(18, 145, 48, 105, 78, 145, ILI9341_ORANGE);
    tft.fillTriangle(95, 145, 125, 105, 155, 145, ILI9341_GREEN);

    // Rounded rectangle primitives.
    tft.drawRoundRect(170, 112, 62, 38, 8, ILI9341_WHITE);
    tft.fillRoundRect(12, 165, w - 24, 34, 7, ILI9341_DARKGREEN);

    tft.setTextSize(1);
    tft.setTextColor(ILI9341_WHITE);
    tft.setCursor(20, 178);
    tft.print(F("GFX primitives: pixel, lines, shapes"));
    tft.setCursor(12, h - 18);
    tft.print(F("Select another page: 1-5, n, p"));
}

void drawTextLine(int16_t x, int16_t y, const char *text,
                  uint8_t textSize, uint16_t foreground,
                  uint16_t background)
{
    // GFX cursor y is the text baseline reference, not the glyph top edge.
    tft.setCursor(x, y);
    tft.setTextSize(textSize);
    tft.setTextColor(foreground, background);
    tft.print(text);
}

void drawTextDemo()
{
    drawPageTitle("Text Demo");

    drawTextLine(12, 48, "Small text / white", 1, ILI9341_WHITE, ILI9341_BLACK);
    drawTextLine(12, 72, "Medium green", 2, ILI9341_GREEN, ILI9341_BLACK);
    drawTextLine(12, 112, "Large red", 3, ILI9341_RED, ILI9341_BLACK);

    tft.setTextSize(1);
    tft.setTextColor(ILI9341_CYAN);
    tft.setCursor(12, 166);
    tft.print(F("Integer value: "));
    tft.println(235);

    tft.setCursor(12, 184);
    tft.print(F("Float value: "));
    tft.println(3.14159F, 3);

    tft.setTextColor(ILI9341_YELLOW);
    tft.setCursor(12, 214);
    tft.print(F("Positioned at x=12, y=214"));
}

void drawColorSwatch(int16_t x, int16_t y, int16_t w, int16_t h,
                     uint16_t color, const char *label)
{
    tft.fillRect(x, y, w, h, color);
    tft.drawRect(x, y, w, h, ILI9341_WHITE);

    // Use black text on bright colors and white on black/blue/magenta.
    const uint16_t textColor =
        (color == ILI9341_BLACK || color == ILI9341_BLUE ||
         color == ILI9341_MAGENTA) ? ILI9341_WHITE : ILI9341_BLACK;

    tft.setTextSize(1);
    tft.setTextColor(textColor);
    tft.setCursor(x + 5, y + (h / 2) - 3);
    tft.print(label);
}

void drawColorTest()
{
    drawPageTitle("Color Test");

    const int16_t margin = 8;
    const int16_t gap = 6;
    const int16_t swatchW = (tft.width() - (2 * margin) - gap) / 2;
    const int16_t swatchH = 42;
    const int16_t startY = 40;

    drawColorSwatch(margin, startY, swatchW, swatchH, ILI9341_RED, "RED");
    drawColorSwatch(margin + swatchW + gap, startY, swatchW, swatchH, ILI9341_GREEN, "GREEN");
    drawColorSwatch(margin, startY + swatchH + gap, swatchW, swatchH, ILI9341_BLUE, "BLUE");
    drawColorSwatch(margin + swatchW + gap, startY + swatchH + gap, swatchW, swatchH, ILI9341_WHITE, "WHITE");
    drawColorSwatch(margin, startY + 2 * (swatchH + gap), swatchW, swatchH, ILI9341_BLACK, "BLACK");
    drawColorSwatch(margin + swatchW + gap, startY + 2 * (swatchH + gap), swatchW, swatchH, ILI9341_YELLOW, "YELLOW");
    drawColorSwatch(margin, startY + 3 * (swatchH + gap), swatchW, swatchH, ILI9341_CYAN, "CYAN");
    drawColorSwatch(margin + swatchW + gap, startY + 3 * (swatchH + gap), swatchW, swatchH, ILI9341_MAGENTA, "MAGENTA");
}

void drawSystemInformation()
{
    drawPageTitle("System Information");

    const int16_t x = 12;
    int16_t y = 48;
    const int16_t lineStep = 25;

    tft.setTextSize(1);
    tft.setTextColor(ILI9341_WHITE);
    tft.setCursor(x, y); tft.println(F("Project: Pico 2 ILI9341 Driver")); y += lineStep;
    tft.setCursor(x, y); tft.println(F("MCU: RP2350")); y += lineStep;
    tft.setCursor(x, y); tft.println(F("Board: Raspberry Pi Pico 2")); y += lineStep;
    tft.setCursor(x, y); tft.println(F("Display: ILI9341")); y += lineStep;
    tft.setCursor(x, y); tft.println(F("Panel: 240 x 320 pixels")); y += lineStep;
    tft.setCursor(x, y); tft.println(F("Communication: SPI0")); y += lineStep;
    tft.setCursor(x, y); tft.print(F("Logical size: "));
    tft.print(tft.width());
    tft.print(F(" x "));
    tft.println(tft.height());
}

void drawDisplayTest()
{
    // A simple panel-wide fill and border test. It is not a measured test.
    tft.fillScreen(ILI9341_NAVY);
    tft.drawRect(0, 0, tft.width(), tft.height(), ILI9341_WHITE);
    tft.drawRect(4, 4, tft.width() - 8, tft.height() - 8, ILI9341_YELLOW);

    tft.setTextColor(ILI9341_WHITE);
    tft.setTextSize(2);
    tft.setCursor(12, 20);
    tft.println(F("Display Test"));

    tft.setTextSize(1);
    tft.setCursor(12, 58);
    tft.println(F("Panel fill and border rendering"));
    tft.drawFastHLine(12, 82, tft.width() - 24, ILI9341_CYAN);
    tft.drawFastVLine(tft.width() / 2, 92, tft.height() - 110, ILI9341_GREEN);
    tft.fillCircle(tft.width() / 2, tft.height() / 2, 18, ILI9341_RED);
}

void printMenuHelp()
{
    Serial.println();
    Serial.println(F("Pico 2 ILI9341 Display Menu"));
    Serial.println(F("1: Graphics Demo"));
    Serial.println(F("2: Text Demo"));
    Serial.println(F("3: Color Test"));
    Serial.println(F("4: System Information"));
    Serial.println(F("5: Display Test"));
    Serial.println(F("n: Next page | p: Previous page | h: Help"));
}

void updateMenu()
{
    const unsigned long now = millis();
    if ((unsigned long)(now - lastMenuPollMs) < DisplayConfig::SERIAL_MENU_POLL_INTERVAL_MS)
    {
        return;
    }
    lastMenuPollMs = now;

    // Drain all available characters so terminal line endings are harmless.
    while (Serial.available() > 0)
    {
        const char command = static_cast<char>(Serial.read());
        if (command != '\r' && command != '\n')
        {
            handleButtonInput(command);
        }
    }
}

void handleButtonInput(char command)
{
    switch (command)
    {
        case '1': selectPage(DisplayPage::Graphics); break;
        case '2': selectPage(DisplayPage::Text); break;
        case '3': selectPage(DisplayPage::Colors); break;
        case '4': selectPage(DisplayPage::Information); break;
        case '5': selectPage(DisplayPage::DisplayTest); break;
        case 'n':
        case 'N':
        {
            const uint8_t next = (static_cast<uint8_t>(currentPage) + 1U) %
                                 static_cast<uint8_t>(DisplayPage::Count);
            selectPage(static_cast<DisplayPage>(next));
            break;
        }
        case 'p':
        case 'P':
        {
            const uint8_t count = static_cast<uint8_t>(DisplayPage::Count);
            const uint8_t previous =
                (static_cast<uint8_t>(currentPage) + count - 1U) % count;
            selectPage(static_cast<DisplayPage>(previous));
            break;
        }
        case 'h':
        case 'H':
            printMenuHelp();
            break;
        default:
            Serial.println(F("Unknown command. Send h for help."));
            break;
    }
}

void selectPage(DisplayPage page)
{
    if (page != currentPage)
    {
        currentPage = page;
        Serial.print(F("Selected page: "));
        Serial.println(static_cast<uint8_t>(page) + 1U);
    }
}
