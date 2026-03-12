#include "scenes/scene_arrow.h"

#include <FastLED.h>

#include "display/display_driver.h"

namespace {

constexpr uint16_t kFrameIntervalMs = 70;

// ---------------------------------------------------------
// SECTION: Arrow Raster Helper
// ---------------------------------------------------------
// 📘 Teach-mode:
// Draw a thick right-pointing arrow in screen-space coordinates.
void drawRightArrow(DisplayDriver& display, const CRGB& color) {
    // Shaft: 16x4 block.
    for (uint8_t x = 4; x <= 19; ++x) {
        for (uint8_t y = 6; y <= 9; ++y) {
            display.setPixel(x, y, color);
        }
    }

    // Head: triangle widening to center.
    uint8_t headWidth = 2;
    for (uint8_t x = 20; x <= 27; ++x) {
        const uint8_t yMin = static_cast<uint8_t>(8 - (headWidth / 2));
        const uint8_t yMax = static_cast<uint8_t>(8 + (headWidth / 2));
        for (uint8_t y = yMin; y <= yMax; ++y) {
            display.setPixel(x, y, color);
        }

        if (x < 23) {
            headWidth = static_cast<uint8_t>(headWidth + 2);
        } else if (headWidth > 2) {
            headWidth = static_cast<uint8_t>(headWidth - 2);
        }
    }
}

}  // namespace

const char* SceneArrow::name() const {
    return "arrow";
}

void SceneArrow::onEnter(DisplayDriver& display, uint32_t nowMs) {
    (void)display;
    m_lastFrameMs = nowMs;
}

void SceneArrow::update(DisplayDriver& display, uint32_t nowMs) {
    if (nowMs - m_lastFrameMs < kFrameIntervalMs) {
        return;
    }

    m_lastFrameMs = nowMs;

    // ---------------------------------------------------------
    // SECTION: Mild Pulse
    // ---------------------------------------------------------
    // 📘 Teach-mode:
    // Keep movement subtle so the directional signal remains readable.
    const uint8_t wave = sin8(static_cast<uint8_t>(nowMs / 10U));
    const uint8_t level = static_cast<uint8_t>(140U + ((static_cast<uint16_t>(wave) * 90U) / 255U));
    const CRGB arrowColor(level, level, 0);

    display.clear();
    drawRightArrow(display, arrowColor);
    display.show();
}
