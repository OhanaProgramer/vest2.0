#include "display/draw_primitives.h"

#include "display/display_driver.h"

namespace DrawPrimitives {

void drawPixel(DisplayDriver& display, uint8_t x, uint8_t y, const CRGB& color) {
    // 📘 Teach-mode:
    // Primitives always draw in screen coordinates.
    display.setPixel(x, y, color);
}

void drawRect(DisplayDriver& display, uint8_t x, uint8_t y, uint8_t w, uint8_t h, const CRGB& color) {
    if (w == 0 || h == 0) {
        return;
    }

    // ---------------------------------------------------------
    // SECTION: Rectangle Border Rasterization
    // ---------------------------------------------------------
    // 📘 Teach-mode:
    // We draw only the border edges here.
    // Driver/mapping layers handle clipping via setPixel bounds checks.
    const uint8_t maxX = static_cast<uint8_t>(x + w - 1);
    const uint8_t maxY = static_cast<uint8_t>(y + h - 1);

    for (uint8_t px = x; px <= maxX; ++px) {
        display.setPixel(px, y, color);
        display.setPixel(px, maxY, color);
    }

    for (uint8_t py = y; py <= maxY; ++py) {
        display.setPixel(x, py, color);
        display.setPixel(maxX, py, color);
    }
}

}  // namespace DrawPrimitives
