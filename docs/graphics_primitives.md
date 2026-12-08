# Graphics Primitives and Rendering

## Adafruit GFX methods used

| Primitive | API | Purpose |
|---|---|---|
| Pixel | `drawPixel(x, y, color)` | One pixel |
| Horizontal line | `drawFastHLine(x, y, w, color)` | Horizontal segment |
| Vertical line | `drawFastVLine(x, y, h, color)` | Vertical segment |
| Line | `drawLine(x0, y0, x1, y1, color)` | Arbitrary line |
| Rectangle | `drawRect(...)` | Outline rectangle |
| Filled rectangle | `fillRect(...)` | Solid rectangle |
| Circle | `drawCircle(...)` | Outline circle |
| Filled circle | `fillCircle(...)` | Solid circle |
| Triangle | `drawTriangle(...)` | Outline triangle |
| Filled triangle | `fillTriangle(...)` | Solid triangle |
| Rounded rectangle | `drawRoundRect(...)` | Rounded outline |
| Filled rounded rectangle | `fillRoundRect(...)` | Solid rounded rectangle |

## Text

`setCursor(x, y)` sets the text cursor, `setTextSize()` scales the built-in font, and `setTextColor()` selects foreground and optionally background color. `print()` and `println()` use the Arduino Print interface.

The helper `drawTextLine()` groups cursor, size, and color configuration for simple text rows.

## Framebuffer versus direct drawing

A full RGB565 framebuffer for 240 × 320 pixels requires:

\[
240 \times 320 \times 2 = 153{,}600 \text{ bytes}
\]

This project does not allocate that buffer. The Adafruit driver sends drawing operations directly to the display controller's GRAM. This saves MCU RAM, but drawing many small primitives may incur transaction overhead.

## Update optimization

- Redraw a page only when the menu state changes.
- Prefer filled or fast-line operations for large simple areas.
- Group related drawing operations when possible.
- Avoid repeatedly clearing the whole screen for small dynamic changes.
- For future animated interfaces, update only dirty regions and measure SPI transfer time on the actual hardware.
