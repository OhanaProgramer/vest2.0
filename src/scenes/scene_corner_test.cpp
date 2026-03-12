#include "scenes/scene_corner_test.h"

#include <FastLED.h>

#include "config/app_config.h"
#include "display/display_driver.h"

namespace {

void drawCorners(DisplayDriver& display) {
    // Validated corner markers for the current working layout:
    // - Red   = (0,0)
    // - Green = (31,0)
    // - Blue  = (0,15)
    // - White = (31,15)
    display.setPixel(0, 0, CRGB::Red);
    display.setPixel(AppConfig::kScreenWidth - 1, 0, CRGB::Green);
    display.setPixel(0, AppConfig::kScreenHeight - 1, CRGB::Blue);
    display.setPixel(AppConfig::kScreenWidth - 1, AppConfig::kScreenHeight - 1, CRGB::White);

    // Seam markers:
    // - Orange = (0,7)  top panel last row
    // - Purple = (0,8)  bottom panel first row
    display.setPixel(0, AppConfig::kPanelLogicalHeight - 1, CRGB::Orange);
    display.setPixel(0, AppConfig::kPanelLogicalHeight, CRGB::Purple);
}

}  // namespace

const char* SceneCornerTest::name() const {
    return "corner_test";
}

void SceneCornerTest::onEnter(DisplayDriver& display, uint32_t nowMs) {
    m_lastBlinkMs = nowMs;
    m_centerOn = false;

    display.clear();
    drawCorners(display);
    display.show();
}

void SceneCornerTest::update(DisplayDriver& display, uint32_t nowMs) {
    if (nowMs - m_lastBlinkMs < 250U) {
        return;
    }

    m_lastBlinkMs = nowMs;
    m_centerOn = !m_centerOn;

    display.clear();
    drawCorners(display);

    const uint8_t cx = AppConfig::kScreenWidth / 2;
    const uint8_t cy = AppConfig::kScreenHeight / 2;
    display.setPixel(cx, cy, m_centerOn ? CRGB::Yellow : CRGB::Black);

    display.show();
}
